#include "a2dp_aac.h"
#include <utils/bit_reader.h>

static uint32_t bluetooth_a2dp_aac_get_latm_value(bit_reader_t *reader)
{
    uint32_t value = 0;

    const uint32_t bytes_for_value = bit_reader_read(reader, 2);
    for (uint32_t i = 0; i <= bytes_for_value; ++i) {
        value = (value << 8) | bit_reader_read(reader, 8);
    }

    return value;
}

uint16_t bluetooth_a2dp_aac_parse_packet(const uint8_t *latm, uint16_t latm_size, uint8_t *aac_frame, size_t aac_frame_max_size)
{
    bit_reader_t reader;
    bit_reader_init(&reader, latm, latm_size, 0);

    /* Read useSameStreamMux bit */
    uint32_t value = bit_reader_read(&reader, 1);

    /* Parse StreamMuxConfig if useSameStreamMux cleared */
    if (value == 0) {
        /* Read audioMuxVersion */
        const uint32_t audio_mux_version = bit_reader_read(&reader, 1);
        if (audio_mux_version == 1) {
            /* Read audioMuxVersionA -> always 0 */
            if (bit_reader_read(&reader, 1) != 0) {
                return 0;
            }

            /* Read taraBufferFullness */
            (void)bluetooth_a2dp_aac_get_latm_value(&reader);
        }

        /* allStreamsSameTimeFraming -> always 1 */
        if (bit_reader_read(&reader, 1) != 1) {
            return 0;
        }

        /* numSubFrames -> always 0 */
        if (bit_reader_read(&reader, 6) != 0) {
            return 0;
        }

        /* numProgram -> always 0 */
        if (bit_reader_read(&reader, 4) != 0) {
            return 0;
        }

        /* numLayer -> always 0 */
        if (bit_reader_read(&reader, 3) != 0) {
            return 0;
        }

        uint32_t asc_len = 0;
        if (audio_mux_version == 1) {
            asc_len = bluetooth_a2dp_aac_get_latm_value(&reader);
        }

        const size_t asc_start = bit_reader_get_bit_offset(&reader);

        /* objectType -> always 2 (AAC-LC) */
        if (bit_reader_read(&reader, 5) != 2) {
            return 0;
        }

        /* frequencyIndex -> always 3 (48kHz) or 4 (44.1kHz) */
        value = bit_reader_read(&reader, 4);
        if ((value != 3) && (value != 4)) {
            return 0;
        }

        /* channelConfiguration -> always 1 (Mono) or 2 (Stereo) */
        value = bit_reader_read(&reader, 4);
        if ((value != 1) && (value != 2)) {
            return 0;
        }

        /* GASpecificConfig -> always 0 */
        if (bit_reader_read(&reader, 3) != 0) {
            return 0;
        }

        /* Skip any additional ASC bits */
        if (audio_mux_version == 1) {
            bit_reader_set_bit_offset(&reader, asc_start + asc_len);
        }

        /* frameLengthType -> always 0 */
        if (bit_reader_read(&reader, 3) != 0) {
            return 0;
        }

        /* latmBufferFullness */
        (void)bit_reader_read(&reader, 8);

        /* otherDataPresent -> always 0 */
        if (bit_reader_read(&reader, 1) != 0) {
            return 0;
        }

        /* crcCheckPresent -> always 0 */
        if (bit_reader_read(&reader, 1) != 0) {
            return 0;
        }
    }

    /* Read PayloadLengthInfo */
    uint16_t payload_bytes = 0;
    do {
        value = bit_reader_read(&reader, 8);
        payload_bytes += value;
    } while (value == 255);

    /* Guard against too large frames */
    if (payload_bytes > aac_frame_max_size) {
        return 0;
    }

    /* Read AAC payload */
    for (size_t i = 0; i < payload_bytes; ++i) {
        aac_frame[i] = bit_reader_read(&reader, 8);
    }

    return payload_bytes;
}
