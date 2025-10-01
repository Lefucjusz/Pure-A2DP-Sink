#include "board_max98090.h"
#include <board_i2c.h>

status_t board_max98090_init(void)
{
    uint8_t reg_val;
    status_t status;

    /* Turn off the chip */
    reg_val = 0x00;
    status = board_i2c_send(LPI2C2, BOARD_MAX98090_I2C_ADDR, BOARD_MAX98090_SHDN_REG_ADDR, BOARD_MAX98090_REG_ADDR_SIZE, &reg_val, sizeof(reg_val));
    if (status != kStatus_Success) {
        return status;
    }

    /* Configure master clock */
    reg_val = 0x10; // 12.288M
    status = board_i2c_send(LPI2C2, BOARD_MAX98090_I2C_ADDR, BOARD_MAX98090_MASTER_CLK_REG_ADDR, BOARD_MAX98090_REG_ADDR_SIZE, &reg_val, sizeof(reg_val));
    if (status != kStatus_Success) {
        return status;
    }

    /* Set default sample rate */
    status = board_max98090_set_sample_rate(BOARD_MAX98090_SAMPLE_RATE_44K1);
    if (status != kStatus_Success) {
        return status;
    }

    /* Configure DAI for I2S */
    reg_val = 0x02; // I2S master
    status = board_i2c_send(LPI2C2, BOARD_MAX98090_I2C_ADDR, BOARD_MAX98090_DAI_CONFIG_REG_ADDR, BOARD_MAX98090_REG_ADDR_SIZE, &reg_val, sizeof(reg_val));
    if (status != kStatus_Success) {
        return status;
    }

    /* Set BCLK to Fs ratio to 32 (16 data bits per channel) */
    reg_val = 0x81;
    status = board_i2c_send(LPI2C2, BOARD_MAX98090_I2C_ADDR, BOARD_MAX98090_MASTER_MODE_REG_ADDR, BOARD_MAX98090_REG_ADDR_SIZE, &reg_val, sizeof(reg_val));
    if (status != kStatus_Success) {
        return status;
    }

    /* Set DAC and headphones performance */
    reg_val = 0x01; // DAC high performance mode, headphone low power mode
    status = board_i2c_send(LPI2C2, BOARD_MAX98090_I2C_ADDR, BOARD_MAX98090_DAC_CTRL_REG_ADDR, BOARD_MAX98090_REG_ADDR_SIZE, &reg_val, sizeof(reg_val));
    if (status != kStatus_Success) {
        return status;
    }

    /* Configure output to headphones */
    reg_val = 0x80; // Digital output to headphones
    status = board_i2c_send(LPI2C2, BOARD_MAX98090_I2C_ADDR, BOARD_MAX98090_DAC_PATH_REG_ADDR, BOARD_MAX98090_REG_ADDR_SIZE, &reg_val, sizeof(reg_val));
    if (status != kStatus_Success) {
        return status;
    }

    /* Enable ADC and DAC DC blocking filters, enable music mode of DSP filters */
    reg_val = 0xE0;
    status = board_i2c_send(LPI2C2, BOARD_MAX98090_I2C_ADDR, BOARD_MAX98090_FILTER_CONF_REG_ADDR, BOARD_MAX98090_REG_ADDR_SIZE, &reg_val, sizeof(reg_val));
    if (status != kStatus_Success) {
        return status;
    }

    /* Turn on the chip */
    reg_val = 0x80;
    status = board_i2c_send(LPI2C2, BOARD_MAX98090_I2C_ADDR, BOARD_MAX98090_SHDN_REG_ADDR, BOARD_MAX98090_REG_ADDR_SIZE, &reg_val, sizeof(reg_val));
    if (status != kStatus_Success) {
        return status;
    }

    /* Set default volume */
    status = board_max98090_set_volume(BOARD_MAX98090_VOLUME_LEVEL_DEFAULT);
    if (status != kStatus_Success) {
        return status;
    }

    return kStatus_Success;
}

status_t board_max98090_set_sample_rate(board_max98090_sample_rate_t sample_rate)
{
    const uint8_t reg_val = sample_rate;

    return board_i2c_send(LPI2C2, BOARD_MAX98090_I2C_ADDR, BOARD_MAX98090_SAMPLE_RATE_REG_ADDR, BOARD_MAX98090_REG_ADDR_SIZE, &reg_val, sizeof(reg_val));
}

status_t board_max98090_set_volume(uint8_t volume)
{
    if (volume > BOARD_MAX98090_VOLUME_LEVEL_MAX) {
        return kStatus_InvalidArgument;
    }

    uint8_t reg_val;

    if (volume == 0) {
        reg_val = 0x80; // Set mute bit
    }
    else {
        reg_val = volume - 1; // Subtract 1 as level zero is mute
    }

    status_t status = board_i2c_send(LPI2C2, BOARD_MAX98090_I2C_ADDR, BOARD_MAX98090_LEFT_HP_VOL_REG_ADDR, BOARD_MAX98090_REG_ADDR_SIZE, &reg_val, sizeof(reg_val));
    if (status != kStatus_Success) {
        return status;
    }
    status = board_i2c_send(LPI2C2, BOARD_MAX98090_I2C_ADDR, BOARD_MAX98090_RIGHT_HP_VOL_REG_ADDR, BOARD_MAX98090_REG_ADDR_SIZE, &reg_val, sizeof(reg_val));
    if (status != kStatus_Success) {
        return status;
    }

    return kStatus_Success;
}
