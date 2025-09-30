#include "board_i2s.h"
#include <board.h>
#include <fsl_common.h>
#include <fsl_dmamux.h>
#include <fsl_sai_edma.h>
#include <FreeRTOS.h>
#include <semphr.h>

#define BOARD_I2S_SAI_WORD_WIDTH kSAI_WordWidth16bits
#define BOARD_I2S_SAI_CHANNEL_MASK kSAI_Channel0Mask

#define BOARD_I2S_BUFFERS_COUNT 2 // Double buffering
#define BOARD_I2S_IN_BUFFER_TOTAL_SIZE_SAMPLES (BOARD_I2S_IN_BUFFER_SIZE_SAMPLES * BOARD_I2S_BUFFERS_COUNT)
#define BOARD_I2S_OUT_BUFFER_TOTAL_SIZE_SAMPLES (BOARD_I2S_OUT_BUFFER_SIZE_SAMPLES * BOARD_I2S_BUFFERS_COUNT)

/* Audio buffers */
AT_NONCACHEABLE_SECTION_ALIGN(static int16_t in_buffer[BOARD_I2S_IN_BUFFER_TOTAL_SIZE_SAMPLES], 4);
AT_NONCACHEABLE_SECTION_ALIGN(static int16_t out_buffer[BOARD_I2S_OUT_BUFFER_TOTAL_SIZE_SAMPLES], 4);

/* Pointers to buffers to be processed */
static int16_t *volatile in_ptr = &in_buffer[0];
static int16_t *volatile out_ptr = &out_buffer[0];

static edma_handle_t tx_dma_handle;
static sai_edma_handle_t tx_sai_handle;
static edma_handle_t rx_dma_handle;
static sai_edma_handle_t rx_sai_handle;

static SemaphoreHandle_t rx_data_ready_sem;

static void board_i2s_enable_sai_mclk_output(bool enable)
{
    if (enable) {
        IOMUXC_GPR->GPR1 |= IOMUXC_GPR_GPR1_SAI2_MCLK_DIR_MASK;
    }
    else {
        IOMUXC_GPR->GPR1 &= ~IOMUXC_GPR_GPR1_SAI2_MCLK_DIR_MASK;
    }
}

static void board_i2s_sai_tx_callback(I2S_Type *base, sai_edma_handle_t *handle, status_t status, void *userData)
{
    int16_t *tx_ptr;

    if (out_ptr == &out_buffer[0]) {
        tx_ptr = &out_buffer[0];
        out_ptr = &out_buffer[BOARD_I2S_OUT_BUFFER_SIZE_SAMPLES];
    }
    else {
        tx_ptr = &out_buffer[BOARD_I2S_OUT_BUFFER_SIZE_SAMPLES];
        out_ptr = &out_buffer[0];
    }

    sai_transfer_t tx_xfer = {
            .data = (uint8_t *)tx_ptr,
            .dataSize = BOARD_I2S_OUT_BUFFER_SIZE_BYTES
    };
    SAI_TransferSendEDMA(BOARD_AUDIO_I2S_SAI_BASE, &tx_sai_handle, &tx_xfer);
}

static void board_i2s_sai_rx_callback(I2S_Type *base, sai_edma_handle_t *handle, status_t status, void *userData)
{
    int16_t *rx_ptr;

    if (in_ptr == &in_buffer[0]) {
        rx_ptr = &in_buffer[0];
        in_ptr = &in_buffer[BOARD_I2S_IN_BUFFER_SIZE_SAMPLES];
    }
    else {
        rx_ptr = &in_buffer[BOARD_I2S_IN_BUFFER_SIZE_SAMPLES];
        in_ptr = &in_buffer[0];
    }

    sai_transfer_t rx_xfer = {
            .data = (uint8_t *)rx_ptr,
            .dataSize = BOARD_I2S_IN_BUFFER_SIZE_BYTES
    };
    SAI_TransferReceiveEDMA(BOARD_AUDIO_I2S_SAI_BASE, &rx_sai_handle, &rx_xfer);

    BaseType_t task_woken = pdFALSE;
    xSemaphoreGiveFromISR(rx_data_ready_sem, &task_woken);
    portYIELD_FROM_ISR(task_woken);
}

status_t board_i2s_start(void)
{
    status_t status;

    /* Create Rx ready semaphore */
    rx_data_ready_sem = xSemaphoreCreateBinary();
    if (rx_data_ready_sem == NULL) {
        return kStatus_Fail;
    }

    /* Enable MCLK clock output */
    board_i2s_enable_sai_mclk_output(true);

    /* Initialize SAI */
    SAI_Init(BOARD_AUDIO_I2S_SAI_BASE);

    /* Configure and start Tx */
    sai_transceiver_t xcvr_cfg;
    SAI_GetClassicI2SConfig(&xcvr_cfg, BOARD_I2S_SAI_WORD_WIDTH, kSAI_Stereo, BOARD_I2S_SAI_CHANNEL_MASK); // Stereo output
    xcvr_cfg.masterSlave = kSAI_Slave;
    xcvr_cfg.syncMode = kSAI_ModeAsync;

    DMAMUX_SetSource(BOARD_AUDIO_I2S_DMAMUX_BASE, BOARD_AUDIO_I2S_DMA_CHANNEL_TX, kDmaRequestMuxSai2Tx);
    DMAMUX_EnableChannel(BOARD_AUDIO_I2S_DMAMUX_BASE, BOARD_AUDIO_I2S_DMA_CHANNEL_TX);

    EDMA_CreateHandle(&tx_dma_handle, BOARD_AUDIO_I2S_DMA_BASE, BOARD_AUDIO_I2S_DMA_CHANNEL_TX);
    NVIC_SetPriority(BOARD_AUDIO_I2S_DMA_IRQn_TX, configLIBRARY_LOWEST_INTERRUPT_PRIORITY);

    SAI_TransferTxCreateHandleEDMA(BOARD_AUDIO_I2S_SAI_BASE, &tx_sai_handle, board_i2s_sai_tx_callback, NULL, &tx_dma_handle);
    SAI_TransferTxSetConfigEDMA(BOARD_AUDIO_I2S_SAI_BASE, &tx_sai_handle, &xcvr_cfg);

    sai_transfer_t tx_xfer = {
            .data = (uint8_t *)&out_buffer[0],
            .dataSize = BOARD_I2S_OUT_BUFFER_SIZE_BYTES
    };
    status = SAI_TransferSendEDMA(BOARD_AUDIO_I2S_SAI_BASE, &tx_sai_handle, &tx_xfer);
    if (status != kStatus_Success) {
        return status;
    }

    /* Rx */
    SAI_GetClassicI2SConfig(&xcvr_cfg, BOARD_I2S_SAI_WORD_WIDTH, kSAI_MonoLeft, BOARD_I2S_SAI_CHANNEL_MASK); // Mono input
    xcvr_cfg.masterSlave = kSAI_Slave;
    xcvr_cfg.syncMode = kSAI_ModeSync;

    DMAMUX_SetSource(BOARD_AUDIO_I2S_DMAMUX_BASE, BOARD_AUDIO_I2S_DMA_CHANNEL_RX, kDmaRequestMuxSai2Rx);
    DMAMUX_EnableChannel(BOARD_AUDIO_I2S_DMAMUX_BASE, BOARD_AUDIO_I2S_DMA_CHANNEL_RX);

    EDMA_CreateHandle(&rx_dma_handle, BOARD_AUDIO_I2S_DMA_BASE, BOARD_AUDIO_I2S_DMA_CHANNEL_RX);
    NVIC_SetPriority(BOARD_AUDIO_I2S_DMA_IRQn_RX, configLIBRARY_LOWEST_INTERRUPT_PRIORITY);

    SAI_TransferRxCreateHandleEDMA(BOARD_AUDIO_I2S_SAI_BASE, &rx_sai_handle, board_i2s_sai_rx_callback, NULL, &rx_dma_handle);
    SAI_TransferRxSetConfigEDMA(BOARD_AUDIO_I2S_SAI_BASE, &rx_sai_handle, &xcvr_cfg);

    sai_transfer_t rx_xfer = {
            .data = (uint8_t *)&in_buffer[0],
            .dataSize = BOARD_I2S_IN_BUFFER_SIZE_BYTES
    };
    status = SAI_TransferReceiveEDMA(BOARD_AUDIO_I2S_SAI_BASE, &rx_sai_handle, &rx_xfer);
    if (status != kStatus_Success) {
        return status;
    }

    return kStatus_Success;
}

// TODO deinit function

status_t board_i2s_get_buffers(const int16_t **input_buffer, int16_t **output_buffer)
{
    if ((input_buffer == NULL) || (output_buffer == NULL)) {
        return kStatus_InvalidArgument;
    }

    if (xSemaphoreTake(rx_data_ready_sem, portMAX_DELAY) != pdTRUE) {
        return kStatus_Fail;
    }

    *input_buffer = in_ptr;
    *output_buffer = out_ptr;

    return kStatus_Success;
}
