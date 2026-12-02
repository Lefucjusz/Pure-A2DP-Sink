#include <system.h>
#include <bluetooth.h>
#include <stdio.h>

__attribute__((noinline, used))
int main(void)
{
    /* Initialize the board */
    system_init();

    printf("System initialized\n");

    /* Start A2DP sink */
    bluetooth_init("A2DP Debug");
    bluetooth_run();

    /* Unreachable */
    while (1) {}
}
