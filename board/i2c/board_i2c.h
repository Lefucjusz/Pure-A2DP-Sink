#pragma once

#include <fsl_common.h>

status_t board_i2c_init(LPI2C_Type *base, uint32_t baudrate_hz);

status_t board_i2c_send(LPI2C_Type *base, uint8_t dev_addr, uint32_t subaddr, uint8_t subaddr_size, const uint8_t *buf, uint8_t size);
status_t board_i2c_receive(LPI2C_Type *base, uint8_t dev_addr, uint32_t subaddr, uint8_t subaddr_size, uint8_t *buf, uint8_t size);
