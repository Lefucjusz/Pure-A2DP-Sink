#include "peripherals.h"
#include <board.h>
#include <board_i2c.h>

void BOARD_InitBootPeripherals(void)
{
    BOARD_ConfigMPU();
    BOARD_ConfigPins();
    BOARD_ConfigDMA();
    BOARD_PowerSwitchEnable(true);
    board_i2c_init(BOARD_LPI2C_BASE, BOARD_LPI2C_SPEED_HZ);
}
