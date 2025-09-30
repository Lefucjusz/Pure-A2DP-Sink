#include <hal_uart_dma.h>
#include <board_bt_uart.h>

void hal_uart_dma_set_sleep(uint8_t sleep)
{
    // NOTE: not implemented as we don't use eHCILL
}

void hal_uart_dma_init(void)
{
    board_bt_uart_init();
}

void hal_uart_dma_set_block_received(void (*handler)(void))
{
    board_bt_uart_set_read_complete_callback(handler);
}

void hal_uart_dma_set_block_sent(void (*handler)(void))
{
    board_bt_uart_set_write_complete_callback(handler);
}

void hal_uart_dma_set_csr_irq_handler(void (*handler)(void))
{
    // NOTE: not implemented as we don't use eHCILL
}

int hal_uart_dma_set_baud(uint32_t baud)
{
    board_bt_uart_set_baud_rate(baud);
    return 0;
}

void hal_uart_dma_send_block(const uint8_t *data, uint16_t size)
{
    board_bt_uart_write(data, size);
}

void hal_uart_dma_receive_block(uint8_t *data, uint16_t size)
{
    board_bt_uart_read(data, size);
}
