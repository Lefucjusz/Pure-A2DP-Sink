#include <system.h>
#include <board.h>
#include <hci_transport_h4.h>
#include <hci_dump.h>
#include <btstack.h>
#include <btstack_run_loop_embedded.h>
#include <stdio.h>
#include <hci_dump_embedded_stdout.h>
#include <fsl_gpio.h>
#include <btstack_chipset_cc256x.h>

static const hci_transport_config_uart_t hci_cfg =
{
    .type = HCI_TRANSPORT_CONFIG_UART,
    .baudrate_init = 115200,
    .baudrate_main = 921600,
    .flowcontrol = BTSTACK_UART_FLOWCONTROL_ON,
    .device_name = NULL,
    .parity = BTSTACK_UART_PARITY_OFF
};

__attribute__((noinline, used))
int main(void)
{
    /* Initialize the board */
    system_init();

    GPIO_PinWrite(BOARD_BT_SHDN_GPIO, BOARD_BT_SHDN_GPIO_PIN, 0);
    system_delay_ms(200);
    GPIO_PinWrite(BOARD_BT_SHDN_GPIO, BOARD_BT_SHDN_GPIO_PIN, 1);
    system_delay_ms(200);

    printf("Siema!\n");

    btstack_memory_init();
    btstack_run_loop_init(btstack_run_loop_embedded_get_instance());
    hci_dump_init(hci_dump_embedded_stdout_get_instance());
    hci_init(hci_transport_h4_instance(btstack_uart_block_embedded_instance()), &hci_cfg);
    hci_set_chipset(btstack_chipset_cc256x_instance());

    btstack_main(0, NULL);

    btstack_run_loop_execute();

    while (1);
}
