#pragma once

#include <stdbool.h>
#include <stddef.h>

#define BOARD_DMA_MAX_XFER_SIZE 0x7FFFU

#define BOARD_AUDIO_I2S_DMAMUX_BASE     DMAMUX
#define BOARD_AUDIO_I2S_DMA_BASE        DMA0
#define BOARD_AUDIO_I2S_DMA_CHANNEL_TX  0U
#define BOARD_AUDIO_I2S_DMA_CHANNEL_RX  1U
#define BOARD_AUDIO_I2S_DMA_IRQn_TX     DMA0_DMA16_IRQn
#define BOARD_AUDIO_I2S_DMA_IRQn_RX     DMA1_DMA17_IRQn

#define BOARD_AUDIO_I2S_SAI_BASE SAI2

#define BOARD_EINK_LPSPI_DMAMUX_BASE        DMAMUX
#define BOARD_EINK_LPSPI_DMA_BASE           DMA0
#define BOARD_EINK_LPSPI_DMA_CHANNEL_TX     2U
#define BOARD_EINK_LPSPI_DMA_CHANNEL_RX     3U
#define BOARD_EINK_LPSPI_DMA_IRQn_TX        DMA2_DMA18_IRQn
#define BOARD_EINK_LPSPI_DMA_IRQn_RX        DMA3_DMA19_IRQn

#define BOARD_EINK_LPSPI_BASE           LPSPI1
#define BOARD_EINK_LPSPI_TX_SPEED_HZ    18000000U

#define BOARD_LPI2C_BASE        LPI2C2
#define BOARD_LPI2C_SPEED_HZ    100000U

#define BOARD_MMC_HOST_BASE USDHC2
#define BOARD_MMC_HOST_IRQ  USDHC2_IRQn

#define BOARD_BT_LPUART_DMAMUX_BASE         DMAMUX
#define BOARD_BT_LPUART_DMA_BASE            DMA0
#define BOARD_BT_LPUART_DMA_CHANNEL_TX      4U
#define BOARD_BT_LPUART_DMA_CHANNEL_RX      5U

#define BOARD_BT_LPUART_BASE  LPUART2

#define BOARD_EINK_FRONTLIGHT_GPIO      GPIO1
#define BOARD_EINK_FRONTLIGHT_GPIO_PIN  1U
#define BOARD_EINK_CS_GPIO              GPIO3
#define BOARD_EINK_CS_GPIO_PIN          13U
#define BOARD_EINK_RESET_GPIO           GPIO3
#define BOARD_EINK_RESET_GPIO_PIN       16U
#define BOARD_EINK_BUSY_GPIO            GPIO3
#define BOARD_EINK_BUSY_GPIO_PIN        17U
#define BOARD_EINK_BUSY_IRQ             GPIO3_Combined_16_31_IRQn

#define BOARD_POWER_BUTTON_GPIO     GPIO2
#define BOARD_POWER_BUTTON_GPIO_PIN 6U
#define BOARD_POWER_HOLD_GPIO       GPIO2
#define BOARD_POWER_HOLD_GPIO_PIN   7U

#define BOARD_MODEM_POWER_ENABLE_GPIO       GPIO2
#define BOARD_MODEM_POWER_ENABLE_GPIO_PIN   13U

#define BOARD_KEYPAD_IRQ_GPIO       GPIO2
#define BOARD_KEYPAD_IRQ_GPIO_PIN   28U
#define BOARD_KEYPAD_RESET_GPIO     GPIO2
#define BOARD_KEYPAD_RESET_GPIO_PIN 29U
#define BOARD_KEYPAD_IRQ            GPIO2_Combined_16_31_IRQn

#define BOARD_BT_SHDN_GPIO      GPIO2
#define BOARD_BT_SHDN_GPIO_PIN  (1U)

#define BOARD_EINK_DISPLAY_RES_X   600U
#define BOARD_EINK_DISPLAY_RES_Y   480U

void BOARD_ConfigMPU(void);
void BOARD_ConfigPins(void);
void BOARD_ConfigDMA(void);
void BOARD_PowerSwitchEnable(bool enable);

bool BOARD_IsMemInCacheableRegion(const void *ptr);
void BOARD_AlignAndCleanDCache_by_Addr(const void *ptr, size_t size);
void BOARD_AlignAndInvalidateDCache_by_Addr(const void *ptr, size_t size);
void BOARD_AlignAndCleanInvalidateDCache_by_Addr(const void *ptr, size_t size);