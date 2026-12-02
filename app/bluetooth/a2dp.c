#include "a2dp.h"
#include "a2dp_aac.h"
#include "bluetooth_i2s.h"
#include <btstack.h>
#include <btstack_resample.h>
#include <classic/a2dp_sink.h>
#include <aacdec.h>

#define BT_A2DP_SBC_HEADER_SIZE 12 // Without CRC
#define BT_A2DP_MEDIA_HEADER_SIZE 12 // Without CRC

#define BT_A2DP_RESAMPLING_FACTOR_NOMINAL 0x10000 // Fixed-point 2^16
#define BT_A2DP_RESAMPLING_COMPENSATION 0x00100

/* ==================== SBC ==================== */
#define BT_A2DP_MAX_SBC_FRAME_SIZE 120

#define BT_A2DP_SBC_FRAMES_COUNT_MIN 32
#define BT_A2DP_SBC_FRAMES_COUNT_MAX 64
#define BT_A2DP_SBC_ADDITIONAL_FRAMES 22

#define BT_A2DP_SBC_FRAME_STORAGE_SIZE ((BT_A2DP_SBC_FRAMES_COUNT_MAX + BT_A2DP_SBC_ADDITIONAL_FRAMES) * BT_A2DP_MAX_SBC_FRAME_SIZE)

/* ==================== AAC ==================== */
#define BT_A2DP_MAX_AAC_FRAME_SIZE 1536

#define BT_A2DP_AAC_FRAMES_COUNT_MIN 4
#define BT_A2DP_AAC_FRAMES_COUNT_MAX 8
#define BT_A2DP_AAC_ADDITIONAL_FRAMES 3
#define BT_A2DP_AAC_FRAME_LENGTH_SIZE sizeof(uint16_t) // Each frame in ring buffer is prepended with its length as uint16_t
#define BT_A2DP_AAC_MAX_FRAME_STORAGE_ENTRY_SIZE (BT_A2DP_MAX_AAC_FRAME_SIZE + BT_A2DP_AAC_FRAME_LENGTH_SIZE)

#define BT_A2DP_AAC_FRAME_STORAGE_SIZE ((BT_A2DP_AAC_FRAMES_COUNT_MAX + BT_A2DP_AAC_ADDITIONAL_FRAMES) * BT_A2DP_AAC_MAX_FRAME_STORAGE_ENTRY_SIZE)



#define BT_A2DP_AAC_SAMPLES_PER_FRAME 1024

#define BT_A2DP_SAMPLE_SIZE sizeof(int16_t) 
#define BT_A2DP_CHANNELS_PER_FRAME 2
#define BT_A2DP_BYTES_PER_FRAME (BT_A2DP_SAMPLE_SIZE * BT_A2DP_CHANNELS_PER_FRAME)
#define BT_A2DP_AUDIO_STORAGE_FRAMES (1024 + 64)

#define BT_A2DP_FRAMES_PER_PCM_BUFFER 1 // TODO this might be not needed

#define BT_A2DP_RESAMPLE_BUFFER_SIZE (BT_A2DP_AUDIO_STORAGE_FRAMES * BT_A2DP_BYTES_PER_FRAME)
#define BT_A2DP_PCM_BUFFER_STORAGE_SIZE (BT_A2DP_AUDIO_STORAGE_FRAMES * BT_A2DP_BYTES_PER_FRAME * BT_A2DP_FRAMES_PER_PCM_BUFFER)


typedef struct
{
    uint8_t seid;
    uint8_t codec_config[6];
    HAACDecoder decoder;
    uint8_t num_channels;
    uint32_t sampling_frequency;
    uint8_t frame[BT_A2DP_MAX_AAC_FRAME_SIZE];
    btstack_ring_buffer_t frame_ring_buffer;
    uint8_t frame_ring_buffer_storage[BT_A2DP_AAC_FRAME_STORAGE_SIZE];
    uint32_t frames_in_buffer;
    int16_t pcm_buffer[4096]; // TODO size
} bluetooth_aac_ctx_t;

typedef struct
{
    uint8_t seid;
    uint8_t codec_config[4];
    btstack_sbc_decoder_state_t decoder;
    uint8_t reconfigure;
    uint8_t num_channels;
    uint16_t sampling_frequency;
    uint8_t frame[BT_A2DP_MAX_SBC_FRAME_SIZE];
    uint32_t frame_size; // TODO is it needed?
    btstack_ring_buffer_t frame_ring_buffer;
    uint8_t frame_ring_buffer_storage[BT_A2DP_SBC_FRAME_STORAGE_SIZE];
} bluetooth_sbc_ctx_t;

typedef struct
{
    bluetooth_sbc_ctx_t sbc;
    bluetooth_aac_ctx_t aac;
    uint8_t active_seid;
    btstack_resample_t resampler;
    uint8_t resample_buffer[BT_A2DP_RESAMPLE_BUFFER_SIZE];
    btstack_ring_buffer_t pcm_ring_buffer;
    uint8_t pcm_ring_buffer_storage[BT_A2DP_PCM_BUFFER_STORAGE_SIZE];
    int16_t *request_buffer;
    uint32_t request_frames;
    bool stream_started;
    bool media_initialized;
} bluetooth_a2dp_ctx_t;

static bluetooth_a2dp_ctx_t ctx __attribute__((section(".sdram")));

/* All configurations with bitpool 2-53 are supported */
static const uint8_t sbc_capabilities[] =
{
    0xFF,
    0xFF,
    2, 53
};

/* MPEG-2 AAC LC + MPEG-4 AAC LC, 44.1kHz + 48kHz, Mono + Stereo, VBR, up to 320kbps.
 * See A2DP v1.4.1 spec for detailed description. */
static const uint8_t aac_capabilities[] =
{
    0xC0,
    0x01,
    0x8C,
    0x84,
    0xE2,
    0x00
};

static void bluetooth_a2dp_pcm_data_callback(int16_t *data, int num_frames, int num_channels, int sample_rate, void *context)
{
    /* Resample new frames */
    const uint32_t resampled_frames = btstack_resample_block(&ctx.resampler, data, num_frames, (int16_t *)ctx.resample_buffer);

    /* Store resampled frames in pending request buffer */
    const uint32_t frames_to_copy = btstack_min(resampled_frames, ctx.request_frames);
    const uint32_t bytes_to_copy = frames_to_copy * BT_A2DP_BYTES_PER_FRAME;
    if (frames_to_copy > 0) {
        memcpy(ctx.request_buffer, ctx.resample_buffer, bytes_to_copy);
        ctx.request_frames -= frames_to_copy;
        ctx.request_buffer += frames_to_copy * BT_A2DP_CHANNELS_PER_FRAME;
    }

    /* Store remaining frames in ring buffer */
    const uint32_t frames_to_store = resampled_frames - frames_to_copy;
    if (frames_to_store > 0) {
        const uint32_t bytes_to_store = frames_to_store * BT_A2DP_BYTES_PER_FRAME;
        btstack_ring_buffer_write(&ctx.pcm_ring_buffer, &ctx.resample_buffer[bytes_to_copy], bytes_to_store);
    }
}

static void bluetooth_a2dp_decode_aac_frames(void)
{
    uint32_t bytes_read;

    while ((ctx.request_frames > 0) && (ctx.aac.frames_in_buffer > 0)) {
        uint16_t frame_len;
        btstack_ring_buffer_read(&ctx.aac.frame_ring_buffer, (uint8_t *)&frame_len, sizeof(frame_len), &bytes_read); // Read frame length
        btstack_ring_buffer_read(&ctx.aac.frame_ring_buffer, ctx.aac.frame, frame_len, &bytes_read); // Read frame data
        ctx.aac.frames_in_buffer--;

        unsigned char *frame = ctx.aac.frame;
        int frame_size = frame_len;
        if (AACDecode(ctx.aac.decoder, &frame, &frame_size, ctx.aac.pcm_buffer) == ERR_AAC_NONE) {
            AACFrameInfo info;
            AACGetLastFrameInfo(ctx.aac.decoder, &info);
            bluetooth_a2dp_pcm_data_callback(ctx.aac.pcm_buffer, info.outputSamps / info.nChans, info.nChans, info.sampRateOut, NULL);
        }
    }
}

static void bluetooth_a2dp_decode_sbc_frames(void)
{
    uint32_t bytes_read;

    while ((ctx.request_frames > 0) && (btstack_ring_buffer_bytes_available(&ctx.sbc.frame_ring_buffer) >= ctx.sbc.frame_size)) {
        btstack_ring_buffer_read(&ctx.sbc.frame_ring_buffer, ctx.sbc.frame, ctx.sbc.frame_size, &bytes_read);
        btstack_sbc_decoder_process_data(&ctx.sbc.decoder, 0, ctx.sbc.frame, (int)ctx.sbc.frame_size);
    }
}

static void bluetooth_a2dp_read_samples_callback(int16_t *buffer, uint16_t num_frames, const btstack_audio_context_t *context)
{
    /* Fill from already decoded audio */
    const uint32_t bytes_to_read = num_frames * BT_A2DP_BYTES_PER_FRAME;
    uint32_t bytes_read;
    btstack_ring_buffer_read(&ctx.pcm_ring_buffer, (uint8_t *)buffer, bytes_to_read, &bytes_read);
    
    /* Update variables */
    const uint32_t samples_read = bytes_read / BT_A2DP_SAMPLE_SIZE;
    const uint32_t frames_read = bytes_read / BT_A2DP_BYTES_PER_FRAME;
    ctx.request_buffer = &buffer[samples_read];
    ctx.request_frames = num_frames - frames_read;

    /* Start decoding new frames, the remaining PCM frames from this request will be filled in decoder callback */
    if (ctx.active_seid == ctx.aac.seid) {
        bluetooth_a2dp_decode_aac_frames();
    }
    else {
        bluetooth_a2dp_decode_sbc_frames();
    }

    // TODO underrun protection
}

static void bluetooth_a2dp_aac_decoder_init(uint8_t num_channels, int sample_rate)
{
    AACFlushCodec(ctx.aac.decoder);

    AACFrameInfo frameInfo = {0};
    frameInfo.sampRateCore = sample_rate;
    frameInfo.nChans = num_channels;
    frameInfo.profile = AAC_PROFILE_LC;

    AACSetRawBlockParams(ctx.aac.decoder, 0, &frameInfo);
}

static void bluetooth_a2dp_media_processing_init(void)
{
    if (ctx.media_initialized) {
        return;
    }

    uint8_t num_channels;
    uint32_t sampling_frequency; // TODO check if needed

    if (ctx.active_seid == ctx.aac.seid) {
        num_channels = ctx.aac.num_channels;
        sampling_frequency = ctx.aac.sampling_frequency;

        bluetooth_a2dp_aac_decoder_init(num_channels, (int)sampling_frequency);
        btstack_ring_buffer_init(&ctx.aac.frame_ring_buffer, ctx.aac.frame_ring_buffer_storage, sizeof(ctx.aac.frame_ring_buffer_storage));
    }
    else {
        num_channels = ctx.sbc.num_channels;
        sampling_frequency = ctx.sbc.sampling_frequency;

        btstack_sbc_decoder_init(&ctx.sbc.decoder, SBC_MODE_STANDARD, bluetooth_a2dp_pcm_data_callback, NULL);
        btstack_ring_buffer_init(&ctx.sbc.frame_ring_buffer, ctx.sbc.frame_ring_buffer_storage, sizeof(ctx.sbc.frame_ring_buffer_storage));
    }

    btstack_ring_buffer_init(&ctx.pcm_ring_buffer, ctx.pcm_ring_buffer_storage, sizeof(ctx.pcm_ring_buffer_storage));
    btstack_resample_init(&ctx.resampler, num_channels);

    const btstack_audio_sink_t *audio = btstack_audio_sink_get_instance();
    if (audio != NULL) {
        audio->init(num_channels, sampling_frequency, bluetooth_a2dp_read_samples_callback);
    } 

    ctx.stream_started = false;
    ctx.media_initialized = true;
}

static void bluetooth_a2dp_media_processing_start(void)
{
    if (!ctx.media_initialized) {
        return;
    }

    const btstack_audio_sink_t *audio = btstack_audio_sink_get_instance();
    if (audio != NULL) {
        audio->start_stream();
    }

    ctx.stream_started = true;
}

static void bluetooth_a2dp_media_processing_pause(void)
{
    if (!ctx.media_initialized) {
        return;
    }

    ctx.stream_started = false;
    
    const btstack_audio_sink_t *audio = btstack_audio_sink_get_instance();
    if (audio != NULL) {
        audio->stop_stream();
    }

    if (ctx.active_seid == ctx.aac.seid) {
        // TODO reset AAC decoder?
    }
    else {
        btstack_ring_buffer_reset(&ctx.sbc.frame_ring_buffer);
    }

    btstack_ring_buffer_reset(&ctx.pcm_ring_buffer);
}

static void bluetooth_a2dp_media_processing_close(void)
{
    if (!ctx.media_initialized) {
        return;
    }

    ctx.media_initialized = false;
    ctx.stream_started = false;
    ctx.sbc.frame_size = 0; // TODO

    const btstack_audio_sink_t *audio = btstack_audio_sink_get_instance();
    if (audio != NULL) {
        audio->close();
    }
}

static void bluetooth_a2dp_packet_handler(uint8_t packet_type, uint16_t channel, uint8_t *packet, uint16_t size)
{
    if ((packet_type != HCI_EVENT_PACKET) || (hci_event_packet_get_type(packet) != HCI_EVENT_A2DP_META)) {
        return;
    }

    uint8_t status;

    const uint8_t event = hci_event_a2dp_meta_get_subevent_code(packet);
    switch (event) {
        case A2DP_SUBEVENT_SIGNALING_MEDIA_CODEC_SBC_CONFIGURATION:
            ctx.sbc.reconfigure = a2dp_subevent_signaling_media_codec_sbc_configuration_get_reconfigure(packet);
            ctx.sbc.num_channels = a2dp_subevent_signaling_media_codec_sbc_configuration_get_num_channels(packet);
            ctx.sbc.sampling_frequency = a2dp_subevent_signaling_media_codec_sbc_configuration_get_sampling_frequency(packet);

            break;

        case A2DP_SUBEVENT_SIGNALING_MEDIA_CODEC_MPEG_AAC_CONFIGURATION: {
            ctx.aac.num_channels = a2dp_subevent_signaling_media_codec_mpeg_aac_configuration_get_num_channels(packet);
            ctx.aac.sampling_frequency = a2dp_subevent_signaling_media_codec_mpeg_aac_configuration_get_sampling_frequency(packet);

            // uint8_t object_type = a2dp_subevent_signaling_media_codec_mpeg_aac_configuration_get_object_type(packet);
            // uint32_t sampling_frequency = a2dp_subevent_signaling_media_codec_mpeg_aac_configuration_get_sampling_frequency(packet);
            // uint8_t num_channels = a2dp_subevent_signaling_media_codec_mpeg_aac_configuration_get_num_channels(packet);
            // uint32_t bit_rate = a2dp_subevent_signaling_media_codec_mpeg_aac_configuration_get_bit_rate(packet);
            // uint8_t vbr = a2dp_subevent_signaling_media_codec_mpeg_aac_configuration_get_vbr(packet);
            // printf("A2DP Sink: AAC configured! Object Type: 0x%02x, Freq: %lu Hz, Channels: %u, Bitrate: %lu, VBR: %u\n", object_type, sampling_frequency, num_channels, bit_rate, vbr);
        }
        break;

        case A2DP_SUBEVENT_STREAM_ESTABLISHED:
            status = a2dp_subevent_stream_established_get_status(packet);
            if (status != ERROR_CODE_SUCCESS) {
                break;
            }

            /* Store active SEID to select proper decoder */
            ctx.active_seid = a2dp_subevent_stream_established_get_local_seid(packet);

            break;

        case A2DP_SUBEVENT_STREAM_STARTED:
            // if (ctx.sbc.reconfigure) {
            //     bluetooth_a2dp_media_processing_close(); // TODO codec-dependent
            // }
            bluetooth_a2dp_media_processing_init();
            break;

        case A2DP_SUBEVENT_STREAM_SUSPENDED:
            bluetooth_a2dp_media_processing_pause();
            break;

        case A2DP_SUBEVENT_STREAM_RELEASED:
            bluetooth_a2dp_media_processing_close();
            break;

        default:
            break;
    }
}

static bool bluetooth_a2dp_read_sbc_header(uint8_t *packet, uint16_t size, uint32_t *offset, avdtp_sbc_codec_header_t *header)
{
    uint32_t pos = *offset;

    if ((size - pos) < BT_A2DP_SBC_HEADER_SIZE) {
        return false;
    }

    header->fragmentation = get_bit16(packet[pos], 7);
    header->starting_packet = get_bit16(packet[pos], 6);
    header->last_packet = get_bit16(packet[pos], 5);
    header->num_frames = packet[pos] & 0x0F;
    pos++;

    *offset = pos;

    return true;
}

static bool bluetooth_a2dp_enqueue_aac_packet(uint8_t *packet, uint16_t size, uint32_t offset)
{
    const uint8_t *latm = &packet[offset];
    const uint16_t latm_size = size - offset;

    const uint16_t frame_len = bluetooth_a2dp_aac_parse_packet(latm, latm_size, ctx.aac.frame, sizeof(ctx.aac.frame));
    const uint32_t entry_size = sizeof(uint16_t) + frame_len;

    if (btstack_ring_buffer_bytes_free(&ctx.aac.frame_ring_buffer) >= entry_size) {
        btstack_ring_buffer_write(&ctx.aac.frame_ring_buffer, (uint8_t *)&frame_len, sizeof(frame_len));
        btstack_ring_buffer_write(&ctx.aac.frame_ring_buffer, ctx.aac.frame, frame_len);
        ++ctx.aac.frames_in_buffer;
    }

    return true;
}

static bool bluetooth_a2dp_enqueue_sbc_packet(uint8_t *packet, uint16_t size, uint32_t offset)
{
    avdtp_sbc_codec_header_t sbc_header;
    if (!bluetooth_a2dp_read_sbc_header(packet, size, &offset, &sbc_header)) {
        return false;
    }

    const uint32_t packet_length = size - offset;
    ctx.sbc.frame_size = packet_length / sbc_header.num_frames;
    btstack_ring_buffer_write(&ctx.sbc.frame_ring_buffer, &packet[offset], packet_length);

    return true;
}

static void bluetooth_a2dp_media_handler(uint8_t seid, uint8_t *packet, uint16_t size)
{

    uint32_t frames_in_buffer;
    uint32_t min_frames;
    uint32_t max_frames;

    /* Sanity check */
    if (size < BT_A2DP_MEDIA_HEADER_SIZE) {
        return;
    }

    if (seid == ctx.aac.seid) {
        if (!bluetooth_a2dp_enqueue_aac_packet(packet, size, BT_A2DP_MEDIA_HEADER_SIZE)) {
            return;
        }

        frames_in_buffer = ctx.aac.frames_in_buffer;
        min_frames = BT_A2DP_AAC_FRAMES_COUNT_MIN;
        max_frames = BT_A2DP_AAC_FRAMES_COUNT_MAX;
    }
    else {
        if (!bluetooth_a2dp_enqueue_sbc_packet(packet, size, BT_A2DP_MEDIA_HEADER_SIZE)) {
            return;
        }

        frames_in_buffer = btstack_ring_buffer_bytes_available(&ctx.sbc.frame_ring_buffer) / ctx.sbc.frame_size;
        min_frames = BT_A2DP_SBC_FRAMES_COUNT_MIN;
        max_frames = BT_A2DP_SBC_FRAMES_COUNT_MAX;
    }

    /* Decide on audio sync drift based on number of frames in queue */
    uint32_t resampling_factor = BT_A2DP_RESAMPLING_FACTOR_NOMINAL;
    if (frames_in_buffer < min_frames) {
        resampling_factor -= BT_A2DP_RESAMPLING_COMPENSATION; // Stretch samples
    }
    else if (frames_in_buffer > max_frames) {
        resampling_factor += BT_A2DP_RESAMPLING_COMPENSATION; // Compress samples
    }
    btstack_resample_set_factor(&ctx.resampler, resampling_factor);

    /* Start stream if not started yet and enough frames buffered */
    if (!ctx.stream_started && (frames_in_buffer >= min_frames)) {
        bluetooth_a2dp_media_processing_start();
    }
}

void bluetooth_a2dp_init(void)
{
    memset(&ctx, 0, sizeof(ctx));

    /* Create AAC decoder */
    ctx.aac.decoder = AACInitDecoder(); // TODO NULL check

    const btstack_audio_sink_t *inst = bluetooth_i2s_get_instance();
    btstack_audio_sink_set_instance(inst);

    a2dp_sink_init();

    a2dp_sink_register_packet_handler(bluetooth_a2dp_packet_handler);
    a2dp_sink_register_media_handler(bluetooth_a2dp_media_handler);

    /* Create mandatory SBC endpoint */
    const avdtp_stream_endpoint_t *sbc_ep = a2dp_sink_create_stream_endpoint(AVDTP_AUDIO, AVDTP_CODEC_SBC,
                                                                             sbc_capabilities, sizeof(sbc_capabilities),
                                                                             ctx.sbc.codec_config, sizeof(ctx.sbc.codec_config));
    ctx.sbc.seid = avdtp_local_seid(sbc_ep);

    /* Create optional AAC endpoint */
    const avdtp_stream_endpoint_t *aac_ep = a2dp_sink_create_stream_endpoint(AVDTP_AUDIO, AVDTP_CODEC_MPEG_2_4_AAC,
                                                                             aac_capabilities, sizeof(aac_capabilities),
                                                                             ctx.aac.codec_config, sizeof(ctx.aac.codec_config));
    ctx.aac.seid = avdtp_local_seid(aac_ep);
}
