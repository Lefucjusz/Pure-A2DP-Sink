#include <hal_cpu.h>
#include <fsl_common.h>
#include <board_sleep_mode.h>

void hal_cpu_disable_irqs(void)
{
    __disable_irq();
}

void hal_cpu_enable_irqs(void)
{
    __enable_irq();
}

void hal_cpu_enable_irqs_and_sleep(void)
{
    __enable_irq();
    board_sleep_mode_enter();
}
