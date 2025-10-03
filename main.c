#include <system.h>
#include <bluetooth.h>

__attribute__((noinline, used))
int main(void)
{
    /* Initialize the board */
    system_init();

    /* Start A2DP sink */
    bluetooth_init("Pure A2DP Bridge", "0000");
    bluetooth_run();

    /* Unreachable */
    while (1) {}
}
