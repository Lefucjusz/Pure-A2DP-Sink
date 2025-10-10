#include <board.h>
#include <board_sleep_mode.h>
#include <board_i2c.h>
#include <board_emmc.h>
#include <pin_mux.h>
#include <clock_config.h>
#include <peripherals.h>

#define SYSTEM_SYSTICK_SRC_CLOCK_HZ 100000
#define SYSTEM_SYSTICK_RATE_HZ 1000

static volatile uint32_t ticks;

static void system_systick_init(void)
{
    SysTick->LOAD = (SYSTEM_SYSTICK_SRC_CLOCK_HZ / SYSTEM_SYSTICK_RATE_HZ) - 1;
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk;

    NVIC_SetPriority(SysTick_IRQn, (1 << __NVIC_PRIO_BITS) - 1);
    NVIC_EnableIRQ(SysTick_IRQn);
}

void SysTick_Handler(void)
{
    ++ticks;
}

void system_init(void)
{
    PINMUX_InitPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();
    system_systick_init();
    board_sleep_mode_init();

    assert(board_i2c_init(BOARD_LPI2C_BASE, BOARD_LPI2C_SPEED_HZ) == kStatus_Success);
    assert(board_emmc_init() == kStatus_Success);
}

void system_deinit(void)
{
    // TODO
}

void __attribute__((noreturn)) system_stop(void)
{
    while (1);
}

void __attribute__((noreturn)) system_reset(void)
{
    NVIC_SystemReset();
    system_stop();
}

void __attribute__((noreturn)) system_power_down(void)
{
    BOARD_PowerSwitchEnable(false);
    system_stop();
}

uint32_t system_get_ticks(void)
{
    return ticks;
}

void system_delay_ms(uint32_t ms)
{
    const uint32_t start_ticks = system_get_ticks();
    while ((system_get_ticks() - start_ticks) < ms) {
        __asm__ __volatile__("nop\n");
    }
}
