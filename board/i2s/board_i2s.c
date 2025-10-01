#include "board_i2s.h"
#include <board.h>
#include <fsl_common.h>
#include <fsl_dmamux.h>
#include <fsl_sai_edma.h>

#include <stdio.h>

#define BOARD_I2S_SAI_WORD_WIDTH kSAI_WordWidth16bits
#define BOARD_I2S_SAI_CHANNEL_MASK kSAI_Channel0Mask

#define BOARD_I2S_BUFFERS_COUNT 2 // Double buffering
#define BOARD_I2S_BUFFER_TOTAL_SIZE_SAMPLES (BOARD_I2S_BUFFER_SIZE_SAMPLES * BOARD_I2S_BUFFERS_COUNT)

AT_NONCACHEABLE_SECTION_ALIGN(static int16_t out_buffer[BOARD_I2S_BUFFER_TOTAL_SIZE_SAMPLES], 4);
static int16_t *volatile next_buffer = &out_buffer[0];

static edma_handle_t tx_dma_handle;
static sai_edma_handle_t tx_sai_handle;

static volatile bool buffer_ready;
static volatile bool stop_request;

static void board_i2s_sai_tx_callback(I2S_Type *base, sai_edma_handle_t *handle, status_t status, void *userData)
{
    int16_t *tx_ptr;

    if (next_buffer == &out_buffer[0]) {
        tx_ptr = &out_buffer[0];
        next_buffer = &out_buffer[BOARD_I2S_BUFFER_SIZE_SAMPLES];
    }
    else {
        tx_ptr = &out_buffer[BOARD_I2S_BUFFER_SIZE_SAMPLES];
        next_buffer = &out_buffer[0];
    }

    buffer_ready = true;

    if (stop_request) {
        printf("stopping\n");
        stop_request = false;
        next_buffer = &out_buffer[0];
        return;
    }

    sai_transfer_t tx_xfer = {
            .data = (uint8_t *)tx_ptr,
            .dataSize = BOARD_I2S_BUFFER_SIZE_BYTES
    };
    SAI_TransferSendEDMA(BOARD_AUDIO_I2S_SAI_BASE, &tx_sai_handle, &tx_xfer);
}

void board_i2s_init(void)
{
    /* Enable MCLK clock output */
    IOMUXC_GPR->GPR1 |= IOMUXC_GPR_GPR1_SAI2_MCLK_DIR_MASK;

    /* Initialize SAI */
    SAI_Init(BOARD_AUDIO_I2S_SAI_BASE);

    /* Configure and start Tx */
    sai_transceiver_t xcvr_cfg;
    SAI_GetClassicI2SConfig(&xcvr_cfg, BOARD_I2S_SAI_WORD_WIDTH, kSAI_Stereo, BOARD_I2S_SAI_CHANNEL_MASK);
    xcvr_cfg.masterSlave = kSAI_Slave;
    xcvr_cfg.syncMode = kSAI_ModeAsync;

    DMAMUX_SetSource(BOARD_AUDIO_I2S_DMAMUX_BASE, BOARD_AUDIO_I2S_DMA_CHANNEL_TX, kDmaRequestMuxSai2Tx);
    DMAMUX_EnableChannel(BOARD_AUDIO_I2S_DMAMUX_BASE, BOARD_AUDIO_I2S_DMA_CHANNEL_TX);

    EDMA_CreateHandle(&tx_dma_handle, BOARD_AUDIO_I2S_DMA_BASE, BOARD_AUDIO_I2S_DMA_CHANNEL_TX);

    SAI_TransferTxCreateHandleEDMA(BOARD_AUDIO_I2S_SAI_BASE, &tx_sai_handle, board_i2s_sai_tx_callback, NULL, &tx_dma_handle);
    SAI_TransferTxSetConfigEDMA(BOARD_AUDIO_I2S_SAI_BASE, &tx_sai_handle, &xcvr_cfg);
}

status_t board_i2s_start(void)
{
    sai_transfer_t tx_xfer = {
            .data = (uint8_t *)&out_buffer[0],
            .dataSize = BOARD_I2S_BUFFER_SIZE_BYTES
    };
    return SAI_TransferSendEDMA(BOARD_AUDIO_I2S_SAI_BASE, &tx_sai_handle, &tx_xfer);
}

void board_i2s_stop(void)
{
    printf("stop request\n");
    stop_request = true;
}

int16_t *board_i2s_get_next_buffer(void)
{
    if (buffer_ready) {
        buffer_ready = false;
        return next_buffer;
    }
    return NULL;
}
