#include "peripherals.h"
#include <board.h>

void BOARD_InitBootPeripherals(void)
{
    BOARD_ConfigMPU();
    BOARD_ConfigPins();
//    BOARD_ConfigDMA();
    BOARD_PowerSwitchEnable(true);
}
