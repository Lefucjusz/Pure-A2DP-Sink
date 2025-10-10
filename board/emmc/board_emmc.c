#include "board_emmc.h"
#include <board.h>

#define BOARD_MMC_HOST_BUFFER_SIZE_WORDS 128U
#define BOARD_MMC_HOST_SUPPORT_HS200_FREQ 180000000U

AT_NONCACHEABLE_SECTION_ALIGN(static uint32_t host_dma_buffer[BOARD_MMC_HOST_BUFFER_SIZE_WORDS], SDMMCHOST_DMA_DESCRIPTOR_BUFFER_ALIGN_SIZE);
static mmc_card_t card;
static sdmmchost_t host;

status_t board_emmc_init(void)
{
    /* Configure host */
    host.dmaDesBuffer = &host_dma_buffer;
    host.dmaDesBufferWordsNum = BOARD_MMC_HOST_BUFFER_SIZE_WORDS;
    host.enableCacheControl = kSDMMCHOST_CacheControlRWBuffer;
    host.hostController.base = BOARD_MMC_HOST_BASE;
    host.hostController.sourceClock_Hz = CLOCK_GetFreq(kCLOCK_SysPllPfd2Clk) / (CLOCK_GetDiv(kCLOCK_Usdhc2Div) + 1U);

    /* Configure card */
    card.host = &host;
    card.busWidth = kMMC_DataBusWidth8bit;
    card.busTiming = kMMC_HighSpeed200Timing;
    card.enablePreDefinedBlockCount = true;
    card.hostVoltageWindowVCC = kMMC_VoltageWindows270to360;
    card.hostVoltageWindowVCCQ = kMMC_VoltageWindow170to195;
    card.usrParam.ioStrength = NULL;
    card.usrParam.capability = kSDMMC_Support8BitWidth;
    card.usrParam.maxFreq = BOARD_MMC_HOST_SUPPORT_HS200_FREQ;

    return MMC_Init(&card);
}

mmc_card_t *board_emmc_get_handle(void)
{
    return &card;
}
