#include "board.h"
#include <fsl_cache.h>
#include <fsl_gpio.h>
#include <fsl_edma.h>
#include <fsl_dmamux.h>

#define BOARD_ALIGN_DOWN(val, align) ((uintptr_t)(val) & ~((uintptr_t)(align) - 1))
#define BOARD_ALIGN_UP(val, align) (((uintptr_t)(val) + ((uintptr_t)(align) - 1)) & ~((uintptr_t)(align) - 1))

void BOARD_ConfigMPU(void)
{
    /* Disable I cache and D cache */
    L1CACHE_DisableICache();
    L1CACHE_DisableDCache();

    /* Disable MPU */
    ARM_MPU_Disable();

    /* Region 0 setting */
    MPU->RBAR = ARM_MPU_RBAR(0, 0xC0000000U);
    MPU->RASR = ARM_MPU_RASR(0, ARM_MPU_AP_FULL, 2, 0, 0, 0, 0, ARM_MPU_REGION_SIZE_512MB);

    /* Region 1 setting */
    MPU->RBAR = ARM_MPU_RBAR(1, 0x80000000U);
    MPU->RASR = ARM_MPU_RASR(0, ARM_MPU_AP_FULL, 2, 0, 0, 0, 0, ARM_MPU_REGION_SIZE_1GB);

    /* Region 2 setting */
    MPU->RBAR = ARM_MPU_RBAR(2, 0x00000000U);
    MPU->RASR = ARM_MPU_RASR(0, ARM_MPU_AP_FULL, 2, 0, 0, 0, 0, ARM_MPU_REGION_SIZE_1GB);

    /* Region 3 setting */
    MPU->RBAR = ARM_MPU_RBAR(3, 0x00000000U);
    MPU->RASR = ARM_MPU_RASR(0, ARM_MPU_AP_FULL, 0, 0, 1, 1, 0, ARM_MPU_REGION_SIZE_128KB);

    /* Region 4 setting - SRAM */
    MPU->RBAR = ARM_MPU_RBAR(4, 0x20000000U);
    MPU->RASR = ARM_MPU_RASR(0, ARM_MPU_AP_FULL, 1, 0, 0, 0, 0, ARM_MPU_REGION_SIZE_512KB);

#if defined(SDRAM_MPU_INIT)
    /* Region 5 setting - SDRAM */
    MPU->RBAR = ARM_MPU_RBAR(5, 0x80000000U);
    MPU->RASR = ARM_MPU_RASR(0, ARM_MPU_AP_FULL, 0, 0, 1, 1, 0, ARM_MPU_REGION_SIZE_16MB);

    /* Region 6 setting - noncacheable part of SDRAM */
    MPU->RBAR = ARM_MPU_RBAR(6, 0x80E00000U);
    MPU->RASR = ARM_MPU_RASR(0, ARM_MPU_AP_FULL, 1, 0, 0, 0, 0, ARM_MPU_REGION_SIZE_2MB);
#endif

    /* Enable MPU */
    ARM_MPU_Enable(MPU_CTRL_PRIVDEFENA_Msk);

    /* Enable I cache and D cache */
    L1CACHE_EnableDCache();
    L1CACHE_EnableICache();
}

void BOARD_ConfigPins(void)
{
    gpio_pin_config_t gpio_config = {
            .direction = kGPIO_DigitalInput,
            .outputLogic = 0,
            .interruptMode = kGPIO_NoIntmode
    };

    /* Initialize power button input pin */
    GPIO_PinInit(BOARD_POWER_BUTTON_GPIO, BOARD_POWER_BUTTON_GPIO_PIN, &gpio_config);

    /* Initialize e-ink busy pin */
    gpio_config.interruptMode = kGPIO_IntRisingEdge;
    GPIO_PinInit(BOARD_EINK_BUSY_GPIO, BOARD_EINK_BUSY_GPIO_PIN, &gpio_config);

    /* Initialize keypad controller IRQ pin */
    gpio_config.interruptMode = kGPIO_IntFallingEdge;
    GPIO_PinInit(BOARD_KEYPAD_IRQ_GPIO, BOARD_KEYPAD_IRQ_GPIO_PIN, &gpio_config);

    /* Initialize e-ink output pins */
    gpio_config.interruptMode = kGPIO_NoIntmode;
    gpio_config.direction = kGPIO_DigitalOutput;
    GPIO_PinInit(BOARD_EINK_CS_GPIO, BOARD_EINK_CS_GPIO_PIN, &gpio_config);
    GPIO_PinInit(BOARD_EINK_RESET_GPIO, BOARD_EINK_RESET_GPIO_PIN, &gpio_config);
    GPIO_PinInit(BOARD_EINK_FRONTLIGHT_GPIO, BOARD_EINK_FRONTLIGHT_GPIO_PIN, &gpio_config);

    /* Initialize keypad controller reset pin */
    GPIO_PinInit(BOARD_KEYPAD_RESET_GPIO, BOARD_KEYPAD_RESET_GPIO_PIN, &gpio_config);

    /* Initialize power hold pin */
    GPIO_PinInit(BOARD_POWER_HOLD_GPIO, BOARD_POWER_HOLD_GPIO_PIN, &gpio_config);

    /* Initialize modem power pin */
    GPIO_PinInit(BOARD_MODEM_POWER_ENABLE_GPIO, BOARD_MODEM_POWER_ENABLE_GPIO_PIN, &gpio_config);

    /* Initialize Bluetooth module shutdown pin */
    GPIO_PinInit(BOARD_BT_SHDN_GPIO, BOARD_BT_SHDN_GPIO_PIN, &gpio_config);
}

void BOARD_ConfigDMA(void)
{
    edma_config_t edma;
    EDMA_GetDefaultConfig(&edma);
    EDMA_Init(BOARD_BT_LPUART_DMA_BASE, &edma);
    DMAMUX_Init(BOARD_BT_LPUART_DMAMUX_BASE);
}

void BOARD_PowerSwitchEnable(bool enable)
{
    /* The circuit is designed in such way that this only controls the battery power, USB power (VBUS) is unaffected */
    GPIO_PinWrite(BOARD_POWER_HOLD_GPIO, BOARD_POWER_HOLD_GPIO_PIN, enable);
}

bool BOARD_IsMemInCacheableRegion(const void *ptr)
{
    extern char __sdram_cached_start[];
    extern char __sdram_cached_end[];

    if ((ptr >= (void *)__sdram_cached_start) && (ptr <= (void *)__sdram_cached_end)) {
        return true;
    }

    return false;
}

void BOARD_AlignAndCleanDCache_by_Addr(const void *ptr, size_t size)
{
    const uintptr_t addr = (uintptr_t)ptr;
    const uintptr_t start_addr = BOARD_ALIGN_DOWN(addr, __SCB_DCACHE_LINE_SIZE);
    const uintptr_t end_addr = BOARD_ALIGN_UP(addr + size, __SCB_DCACHE_LINE_SIZE);
    const uintptr_t size_aligned = end_addr - start_addr;

    SCB_CleanDCache_by_Addr((void *)start_addr, (int32_t)size_aligned);
}

void BOARD_AlignAndInvalidateDCache_by_Addr(const void *ptr, size_t size)
{
    const uintptr_t addr = (uintptr_t)ptr;
    const uintptr_t start_addr = BOARD_ALIGN_DOWN(addr, __SCB_DCACHE_LINE_SIZE);
    const uintptr_t end_addr = BOARD_ALIGN_UP(addr + size, __SCB_DCACHE_LINE_SIZE);
    const uintptr_t size_aligned = end_addr - start_addr;

    SCB_InvalidateDCache_by_Addr((void *)start_addr, (int32_t)size_aligned);
}

void BOARD_AlignAndCleanInvalidateDCache_by_Addr(const void *ptr, size_t size)
{
    const uintptr_t addr = (uintptr_t)ptr;
    const uintptr_t start_addr = BOARD_ALIGN_DOWN(addr, __SCB_DCACHE_LINE_SIZE);
    const uintptr_t end_addr = BOARD_ALIGN_UP(addr + size, __SCB_DCACHE_LINE_SIZE);
    const uintptr_t size_aligned = end_addr - start_addr;

    SCB_CleanInvalidateDCache_by_Addr((void *)start_addr, (int32_t)size_aligned);
}
