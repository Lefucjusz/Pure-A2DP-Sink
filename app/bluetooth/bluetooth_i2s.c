#include "bluetooth_i2s.h"
#include <board_i2s.h>
#include <board_max98090.h>
#include <btstack.h>
#include <math.h>
#include <../../utils/utils/utils.h>

#define BLUETOOTH_I2S_TASK_INTERVAL_MS 5
#define BLUETOOTH_I2S_VOLUME_MAX 127 // Max value according to AVRCP spec

typedef void (*bluetooth_i2s_samples_callback_t)(int16_t *buffer, uint16_t samples_count, const btstack_audio_context_t *context);

typedef struct 
{
    bluetooth_i2s_samples_callback_t samples_callback;
    float volume;
    btstack_timer_source_t task_timer;
} bluetooth_i2s_ctx_t;

static bluetooth_i2s_ctx_t ctx;

static board_max98090_sample_rate_t bluetooth_i2s_sample_rate_to_codec(uint32_t sample_rate)
{
    switch (sample_rate) {
        case 8000:
            return BOARD_MAX98090_SAMPLE_RATE_8K;
        case 16000:
            return BOARD_MAX98090_SAMPLE_RATE_16K;
        case 32000:
            return BOARD_MAX98090_SAMPLE_RATE_32K;
        case 44100:
            return BOARD_MAX98090_SAMPLE_RATE_44K1;
        case 48000:
            return BOARD_MAX98090_SAMPLE_RATE_48K;
        case 96000:
            return BOARD_MAX98090_SAMPLE_RATE_96K;
        default:
            assert(false);
    }
}

static void bluetooth_i2s_scale_volume(int16_t *buffer, size_t frames_count)
{
    for (size_t i = 0; i < frames_count; ++i) {
        buffer[2 * i] *= ctx.volume;
        buffer[2 * i + 1] *= ctx.volume;
    }
}

static void bluetooth_i2s_try_fill_next_buffer(void)
{
    int16_t *buffer = board_i2s_get_next_buffer();
    if (buffer != NULL) {
        ctx.samples_callback(buffer, BOARD_I2S_BLOCK_SIZE_SAMPLES, NULL);
        bluetooth_i2s_scale_volume(buffer, BOARD_I2S_BLOCK_SIZE_SAMPLES);
    }
}

static void bluetooth_i2s_task(btstack_timer_source_t *ts)
{
    bluetooth_i2s_try_fill_next_buffer();

    /* Restart timer */
    btstack_run_loop_set_timer(ts, BLUETOOTH_I2S_TASK_INTERVAL_MS);
    btstack_run_loop_add_timer(ts);
}

static int bluetooth_i2s_audio_init(uint8_t channels, uint32_t sample_rate, bluetooth_i2s_samples_callback_t samples_callback)
{
    ctx.samples_callback = samples_callback;

    // TODO duplicate channels for mono

    board_max98090_init();
    board_max98090_set_sample_rate(bluetooth_i2s_sample_rate_to_codec(sample_rate));
    board_i2s_init();

    return 0;
}

static void bluetooth_i2s_start_stream(void)
{
    bluetooth_i2s_try_fill_next_buffer();

    /* Create timer that will repeatedly call I2S task function */
    btstack_run_loop_set_timer_handler(&ctx.task_timer, bluetooth_i2s_task);
    btstack_run_loop_set_timer(&ctx.task_timer, BLUETOOTH_I2S_TASK_INTERVAL_MS);
    btstack_run_loop_add_timer(&ctx.task_timer);

    /* Start playback */
    board_i2s_start();
}

static void bluetooth_i2s_stop_stream(void)
{
    board_i2s_stop();
    btstack_run_loop_remove_timer(&ctx.task_timer);
}

static void bluetooth_i2s_close(void)
{
    bluetooth_i2s_stop_stream();
}

static void bluetooth_i2s_audio_set_volume(uint8_t volume)
{
    if (volume == 0) {
        ctx.volume = 0.0f;
        return;
    }

    const float volume_normalized = volume / (float)BLUETOOTH_I2S_VOLUME_MAX;
    const float a = 3.1623e-3f;
    const float b = 5.757f;
    ctx.volume = a * expf(b * volume_normalized);
	ctx.volume = UTILS_CLAMP(ctx.volume, 0.0f, 1.0f);
}

static const btstack_audio_sink_t bluetooth_i2s_sink =
{
    .init = bluetooth_i2s_audio_init,
    .start_stream = bluetooth_i2s_start_stream,
    .stop_stream = bluetooth_i2s_stop_stream,
    .close = bluetooth_i2s_close,
    .set_volume = bluetooth_i2s_audio_set_volume
};

const btstack_audio_sink_t *bluetooth_i2s_get_instance(void)
{
    return &bluetooth_i2s_sink;
}
