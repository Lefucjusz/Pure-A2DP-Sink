#pragma once

#include <stdint.h>
#include <stddef.h>

uint16_t bluetooth_a2dp_aac_parse_packet(const uint8_t *latm, uint16_t latm_size, uint8_t *aac_frame, size_t aac_frame_max_size);
