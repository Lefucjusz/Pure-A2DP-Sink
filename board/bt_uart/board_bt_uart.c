#include "board_bt_uart.h"
#include <board.h>
#include <fsl_dmamux.h>
#include <fsl_lpuart_edma.h>

static edma_handle_t edma_handle_tx;
static edma_handle_t edma_handle_rx;
static lpuart_edma_handle_t lpuart_edma_handle;

static board_bt_uart_complete_callback_t rx_complete_callback;
static board_bt_uart_complete_callback_t tx_complete_callback;

static uint32_t board_bt_uart_get_periph_clock(void)
{
    return CLOCK_GetOscFreq() / (CLOCK_GetDiv(kCLOCK_UartDiv) + 1U);
}

static void board_bt_uart_edma_callback(LPUART_Type *base, lpuart_edma_handle_t *handle, status_t status, void *userData)
{
    switch (status) {
        case kStatus_LPUART_RxIdle:
            LPUART_EnableRx(BOARD_BT_LPUART_BASE, false);
            // TODO invalidate cache somewhere
            if (rx_complete_callback != NULL) {
                rx_complete_callback();
            }
            break;
        case kStatus_LPUART_TxIdle:
            LPUART_EnableTx(BOARD_BT_LPUART_BASE, false);
            if (tx_complete_callback != NULL) {
                tx_complete_callback();
            }
            break;
        default:
            break;
    }
}

void board_bt_uart_init(void)
{
    /* Set UART config */
    lpuart_config_t uart_cfg;
    LPUART_GetDefaultConfig(&uart_cfg);
    uart_cfg.enableRxRTS = true;
    uart_cfg.enableTxCTS = true;

    /* Configure UART */
    LPUART_Init(BOARD_BT_LPUART_BASE, &uart_cfg, board_bt_uart_get_periph_clock());

//    BOARD_BT_LPUART_BASE->MODIR |= LPUART_MODIR_TXRTSPOL_MASK;

    /* Configure UART Tx DMA */
    DMAMUX_SetSource(BOARD_BT_LPUART_DMAMUX_BASE, BOARD_BT_LPUART_DMA_CHANNEL_TX, kDmaRequestMuxLPUART2Tx);
    DMAMUX_EnableChannel(BOARD_BT_LPUART_DMAMUX_BASE, BOARD_BT_LPUART_DMA_CHANNEL_TX);
    EDMA_CreateHandle(&edma_handle_tx, BOARD_BT_LPUART_DMA_BASE, BOARD_BT_LPUART_DMA_CHANNEL_TX);

    /* Configure UART Rx DMA */
    DMAMUX_SetSource(BOARD_BT_LPUART_DMAMUX_BASE, BOARD_BT_LPUART_DMA_CHANNEL_RX, kDmaRequestMuxLPUART2Rx);
    DMAMUX_EnableChannel(BOARD_BT_LPUART_DMAMUX_BASE, BOARD_BT_LPUART_DMA_CHANNEL_RX);
    EDMA_CreateHandle(&edma_handle_rx, BOARD_BT_LPUART_DMA_BASE, BOARD_BT_LPUART_DMA_CHANNEL_RX);

    /* Create EDMA handle */
    LPUART_TransferCreateHandleEDMA(BOARD_BT_LPUART_BASE, &lpuart_edma_handle, board_bt_uart_edma_callback, NULL, &edma_handle_tx, &edma_handle_rx);
}

status_t board_bt_uart_set_baud_rate(uint32_t baud_rate)
{
    return LPUART_SetBaudRate(BOARD_BT_LPUART_BASE, baud_rate, board_bt_uart_get_periph_clock());
}

status_t board_bt_uart_read(void *buffer, size_t size)
{
    if ((buffer == NULL) || (size == 0)) {
        return kStatus_Fail;
    }

    /* Flush and invalidate data cache before starting DMA transfer */
    if (BOARD_IsMemInCacheableRegion(buffer)) {
        BOARD_AlignAndCleanInvalidateDCache_by_Addr(buffer, size);
    }

    lpuart_transfer_t xfer = {
            .data = (uint8_t *)buffer,
            .dataSize = size
    };

    LPUART_EnableRx(BOARD_BT_LPUART_BASE, true);

    const status_t status = LPUART_ReceiveEDMA(BOARD_BT_LPUART_BASE, &lpuart_edma_handle, &xfer);
    if (status != kStatus_Success) {
        LPUART_EnableRx(BOARD_BT_LPUART_BASE, false);
    }

    return status;
}

status_t board_bt_uart_write(const void *buffer, size_t size)
{
    if ((buffer == NULL) || (size == 0)) {
        return kStatus_Fail;
    }

    /* Flush and invalidate data cache before starting DMA transfer */
    if (BOARD_IsMemInCacheableRegion(buffer)) {
        BOARD_AlignAndCleanInvalidateDCache_by_Addr(buffer, size);
    }

    lpuart_transfer_t xfer = {
            .data = (uint8_t *)buffer,
            .dataSize = size
    };

    LPUART_EnableTx(BOARD_BT_LPUART_BASE, true);

    const status_t status = LPUART_SendEDMA(BOARD_BT_LPUART_BASE, &lpuart_edma_handle, &xfer);
    if (status != kStatus_Success) {
        LPUART_EnableTx(BOARD_BT_LPUART_BASE, false);
    }

    return status;
}

void board_bt_uart_set_read_complete_callback(board_bt_uart_complete_callback_t callback)
{
    rx_complete_callback = callback;
}

void board_bt_uart_set_write_complete_callback(board_bt_uart_complete_callback_t callback)
{
    tx_complete_callback = callback;
}
