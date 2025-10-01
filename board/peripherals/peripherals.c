#include "peripherals.h"
#include <board.h>
#include <board_i2c.h>
#include <assert.h>

void BOARD_InitBootPeripherals(void)
{
    BOARD_ConfigMPU();
    BOARD_ConfigPins();
    BOARD_ConfigDMA();
    BOARD_PowerSwitchEnable(true);

    assert(board_i2c_init(BOARD_LPI2C_BASE, BOARD_LPI2C_SPEED_HZ) == kStatus_Success);
}
