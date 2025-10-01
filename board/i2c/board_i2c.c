#include "board_i2c.h"
#include <fsl_lpi2c.h>

#define RETURN_ON_FSL_ERR(expr)     \
{                                   \
    const status_t ret = (expr);    \
    if (ret != kStatus_Success) {   \
        return ret;                 \
    }                               \
}

status_t board_i2c_init(LPI2C_Type *base, uint32_t baudrate_hz)
{
    const uint32_t i2c_periph_clock = CLOCK_GetFreq(kCLOCK_OscClk) / (CLOCK_GetDiv(kCLOCK_Lpi2cDiv) + 1);

    lpi2c_master_config_t i2c_config;
    LPI2C_MasterGetDefaultConfig(&i2c_config);
    i2c_config.baudRate_Hz = baudrate_hz;

    LPI2C_MasterInit(base, &i2c_config, i2c_periph_clock);

    return kStatus_Success;
}

status_t board_i2c_send(LPI2C_Type *base, uint8_t dev_addr, uint32_t subaddr, uint8_t subaddr_size, const uint8_t *buf, uint8_t size)
{
    RETURN_ON_FSL_ERR(LPI2C_MasterStart(base, dev_addr, kLPI2C_Write));

    while (LPI2C_MasterGetStatusFlags(base) & kLPI2C_MasterNackDetectFlag);

    RETURN_ON_FSL_ERR(LPI2C_MasterSend(base, &subaddr, subaddr_size));
    RETURN_ON_FSL_ERR(LPI2C_MasterSend(base, (void *)buf, size));
    RETURN_ON_FSL_ERR(LPI2C_MasterStop(base));

    return kStatus_Success;
}

status_t board_i2c_receive(LPI2C_Type *base, uint8_t dev_addr, uint32_t subaddr, uint8_t subaddr_size, uint8_t *buf, uint8_t size)
{
    RETURN_ON_FSL_ERR(LPI2C_MasterStart(base, dev_addr, kLPI2C_Write));

    while (LPI2C_MasterGetStatusFlags(base) & kLPI2C_MasterNackDetectFlag);

    RETURN_ON_FSL_ERR(LPI2C_MasterSend(base, &subaddr, subaddr_size));
    RETURN_ON_FSL_ERR(LPI2C_MasterRepeatedStart(base, dev_addr, kLPI2C_Read));
    RETURN_ON_FSL_ERR(LPI2C_MasterReceive(base, buf, size));
    RETURN_ON_FSL_ERR(LPI2C_MasterStop(base));

    return kStatus_Success;
}
