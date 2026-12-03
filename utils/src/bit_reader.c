#include "../include/utils/bit_reader.h"
#include <errno.h>

int bit_reader_init(bit_reader_t *reader, const uint8_t *data, size_t data_size, size_t bit_offset)
{
    if ((reader == NULL) || (data == NULL) || (data_size == 0)) {
        return -EINVAL;
    }

    reader->data = data;
    reader->bit_size = data_size * 8;
    reader->bit_offset = bit_offset;

    return 0;
}

uint32_t bit_reader_read(bit_reader_t *reader, uint8_t count)
{
    if (reader == NULL) {
        return 0;
    }

    if ((reader->bit_offset + count) > reader->bit_size) {
        return 0;
    }

    uint32_t result = 0;
    for (uint8_t i = 0; i < count; i++) {
        const size_t byte_index = reader->bit_offset / 8;
        const uint8_t bit_index = 7 - (reader->bit_offset % 8);

        const uint8_t bit = (reader->data[byte_index] >> bit_index) & 0x01;

        result = (result << 1) | bit;

        ++reader->bit_offset;
    }

    return result;
}

int bit_reader_set_bit_offset(bit_reader_t *reader, size_t bit_offset)
{
    if ((reader == NULL) || (bit_offset > reader->bit_size)) {
        return -EINVAL;
    }

    reader->bit_offset = bit_offset;

    return 0;
}

size_t bit_reader_get_bit_offset(const bit_reader_t *reader)
{
    if (reader == NULL) {
        return 0;
    }

    return reader->bit_offset;
}
