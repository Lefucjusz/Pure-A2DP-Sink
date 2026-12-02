#pragma once

#include <stdint.h>
#include <stddef.h>

typedef struct
{
    const uint8_t *data;
    size_t bit_size;
    size_t bit_offset;
} bit_reader_t;

int bit_reader_init(bit_reader_t *reader, const uint8_t *data, size_t data_size, size_t bit_offset);
uint32_t bit_reader_read(bit_reader_t *reader, uint8_t count);

int bit_reader_set_bit_offset(bit_reader_t *reader, size_t bit_offset);
size_t bit_reader_get_bit_offset(const bit_reader_t *reader);
