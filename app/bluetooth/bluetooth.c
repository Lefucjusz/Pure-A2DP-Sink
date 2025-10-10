#include "bluetooth.h"
#include "a2dp.h"
#include "avrcp.h"
#include "sdp.h"
#include <fsl_gpio.h>
#include <board.h>
#include <system.h>
#include <hci_transport_h4.h>
#include <btstack.h>
#include <btstack_run_loop_embedded.h>
#include <btstack_chipset_cc256x.h>
#include <btstack_tlv_flash_bank.h>
#include <btstack_link_key_db_tlv.h>
#include <hal_flash_bank_impl.h>
#include <errno.h>

typedef struct
{
    btstack_packet_callback_registration_t hci_registration;
    bd_addr_t local_addr;
    const char *pin;
    btstack_tlv_flash_bank_t flash_bank_ctx;
} bluetooth_ctx_t;

static bluetooth_ctx_t ctx;

static const hci_transport_config_uart_t hci_cfg =
{
    .type = HCI_TRANSPORT_CONFIG_UART,
    .baudrate_init = 115200,
    .baudrate_main = 576000,
    .flowcontrol = BTSTACK_UART_FLOWCONTROL_ON,
    .device_name = NULL,
    .parity = BTSTACK_UART_PARITY_OFF
};

static void bluetooth_reset_chip(void)
{
    GPIO_PinWrite(BOARD_BT_SHDN_GPIO, BOARD_BT_SHDN_GPIO_PIN, 0);
    system_delay_ms(10); /* From BL871E2-HI Hardware User Guide: "nSHUTD must be low for a minimum of 5 ms." */
    GPIO_PinWrite(BOARD_BT_SHDN_GPIO, BOARD_BT_SHDN_GPIO_PIN, 1);
}

static void bluetooth_packet_handler(uint8_t packet_type, uint16_t channel, uint8_t *packet, uint16_t size)
{
    if (packet_type != HCI_EVENT_PACKET) {
        return;
    }

    const uint8_t type = hci_event_packet_get_type(packet);
    bd_addr_t addr;

    switch (type) {
        case BTSTACK_EVENT_STATE:
            if (btstack_event_state_get_state(packet) != HCI_STATE_WORKING) {
                break;
            }
            gap_local_bd_addr(ctx.local_addr);
            break;

        case HCI_EVENT_PIN_CODE_REQUEST:
            hci_event_pin_code_request_get_bd_addr(packet, addr);
            gap_pin_code_response(addr, ctx.pin);
            break;

        default:
            break;
    }
}

static void bluetooth_init_core(void)
{
    bluetooth_reset_chip();

    btstack_memory_init();

    const btstack_run_loop_t *run_loop = btstack_run_loop_embedded_get_instance();
    btstack_run_loop_init(run_loop);

    const btstack_uart_block_t *uart_block = btstack_uart_block_embedded_instance();
    const hci_transport_t *h4 = hci_transport_h4_instance(uart_block);
    hci_init(h4, &hci_cfg);

    const btstack_chipset_t *chipset = btstack_chipset_cc256x_instance();
    hci_set_chipset(chipset);

    const hal_flash_bank_t *hal_flash_bank_impl = hal_flash_bank_impl_get_instance();
    const btstack_tlv_t *tlv_impl = btstack_tlv_flash_bank_init_instance(&ctx.flash_bank_ctx, hal_flash_bank_impl, NULL);
    btstack_tlv_set_instance(tlv_impl, &ctx.flash_bank_ctx);

    const btstack_link_key_db_t *link_key_db = btstack_link_key_db_tlv_get_instance(tlv_impl, &ctx.flash_bank_ctx);
    hci_set_link_key_db(link_key_db);
}

static void bluetooth_init_a2dp_sink(const char *name)
{
    l2cap_init();

    bluetooth_sdp_init();
    bluetooth_a2dp_init();
    bluetooth_avrcp_init();

    gap_set_local_name(name);
    gap_discoverable_control(1); // Allow to show up in Bluetooth inquiry
    gap_set_class_of_device(0x200414); // Service Class: Audio, Major Device Class: Audio, Minor: Loudspeaker
    gap_set_default_link_policy_settings(LM_LINK_POLICY_ENABLE_ROLE_SWITCH | LM_LINK_POLICY_ENABLE_SNIFF_MODE); // Allow for role switch in general and sniff mode
    gap_set_allow_role_switch(true); // Allow for role switch on outgoing connections

    ctx.hci_registration.callback = bluetooth_packet_handler;
    hci_add_event_handler(&ctx.hci_registration);
}

int bluetooth_init(const char *name, const char *pin)
{
    if ((name == NULL) || (pin == NULL)) {
        return -EINVAL;
    }

    ctx.pin = pin;

    bluetooth_init_core();
    bluetooth_init_a2dp_sink(name);

    return 0;
}

void bluetooth_run(void)
{
    hci_power_control(HCI_POWER_ON);
    btstack_run_loop_execute();
}
