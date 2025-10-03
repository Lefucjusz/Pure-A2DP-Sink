#include <hal_cpu.h>
#include <fsl_common.h>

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
//    __WFI(); // TODO this breaks everything, investigate it
}
