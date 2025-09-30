#pragma once

#include <fsl_common.h>

typedef void (*board_bt_uart_complete_callback_t)(void);

void board_bt_uart_init(void);
status_t board_bt_uart_set_baud_rate(uint32_t baud_rate);

status_t board_bt_uart_read(void *buffer, size_t size);
status_t board_bt_uart_write(const void *buffer, size_t size);

void board_bt_uart_set_read_complete_callback(board_bt_uart_complete_callback_t callback);
void board_bt_uart_set_write_complete_callback(board_bt_uart_complete_callback_t callback);
