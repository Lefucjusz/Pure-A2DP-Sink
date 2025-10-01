#pragma once

#include <fsl_common.h>

#define BOARD_I2S_BLOCK_SIZE_SAMPLES 1024
#define BOARD_I2S_BUFFER_SAMPLE_SIZE sizeof(int16_t)

#define BOARD_I2S_CHANNELS 2
#define BOARD_I2S_BUFFER_SIZE_SAMPLES (BOARD_I2S_BLOCK_SIZE_SAMPLES * BOARD_I2S_CHANNELS)
#define BOARD_I2S_BUFFER_SIZE_BYTES (BOARD_I2S_BUFFER_SIZE_SAMPLES * BOARD_I2S_BUFFER_SAMPLE_SIZE)

void board_i2s_init(void);

status_t board_i2s_start(void);
void board_i2s_stop(void);

int16_t *board_i2s_get_next_buffer(void);
