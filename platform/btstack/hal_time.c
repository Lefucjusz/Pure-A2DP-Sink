#include <hal_time_ms.h>
#include <system.h>

uint32_t hal_time_ms(void)
{
    return system_get_ticks();
}
