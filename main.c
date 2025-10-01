#include <system.h>
#include <bluetooth.h>

// TODO slow down CPU clock
// TODO add asserts
// TODO investigate pairing every time

__attribute__((noinline, used))
int main(void)
{
    /* Initialize the board */
    system_init();

    bluetooth_init("*testxd", "0000");
    bluetooth_run();

    while (1) {}
}
