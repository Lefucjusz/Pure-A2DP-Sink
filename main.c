#include <system.h>
#include <bluetooth.h>
#include <board_i2c.h>

#define MAX98090_I2C_ADDR 0x10

#define MAX98090_MASTER_CLK_REG_ADDR 0x04
#define MAX98090_SAMPLE_RATE_REG_ADDR 0x05
#define MAX98090_DAI_CONFIG_REG_ADDR 0x06
#define MAX98090_DAC_PATH_REG_ADDR 0x07
#define MAX98090_LINE_TO_ADC_REG_ADDR 0x09
#define MAX98090_MASTER_MODE_REG_ADDR 0x21
#define MAX98090_FILTER_CONF_REG_ADDR 0x26
#define MAX98090_LEFT_HP_VOL_REG_ADDR 0x2C
#define MAX98090_RIGHT_HP_VOL_REG_ADDR 0x2D
#define MAX98090_DAC_CTRL_REG_ADDR 0x43
#define MAX98090_SHDN_REG_ADDR 0x45

// TODO slow down CPU clock
// TODO cleanup MAX98090 + add SR setting
// TODO remove logger

static status_t max98090_init(void) // TODO this should be moved to board
{
    uint8_t reg_val;
    status_t status;

    /* Turn off the chip */
    reg_val = 0x00;
    status = board_i2c_send(LPI2C2, MAX98090_I2C_ADDR, MAX98090_SHDN_REG_ADDR, 1, &reg_val, 1);
    if (status != kStatus_Success) {
        return status;
    }

    /* Configure master clock */
    reg_val = 0x10; // 12.288M
    status = board_i2c_send(LPI2C2, MAX98090_I2C_ADDR, MAX98090_MASTER_CLK_REG_ADDR, 1, &reg_val, 1);
    if (status != kStatus_Success) {
        return status;
    }

    /* Configure sample rate */
    reg_val = 0x04; // 44.1kHz
//    reg_val = 0x08; // 48kHz
//    reg_val = 0x20; // 96kHz
    status = board_i2c_send(LPI2C2, MAX98090_I2C_ADDR, MAX98090_SAMPLE_RATE_REG_ADDR, 1, &reg_val, 1);
    if (status != kStatus_Success) {
        return status;
    }

    /* Configure DAI for I2S */
    reg_val = 0x02; // I2S master
    status = board_i2c_send(LPI2C2, MAX98090_I2C_ADDR, MAX98090_DAI_CONFIG_REG_ADDR, 1, &reg_val, 1);
    if (status != kStatus_Success) {
        return status;
    }

    /* Set BCLK to Fs ratio to 32 (16 data bits per channel) */
    reg_val = 0x81;
    status = board_i2c_send(LPI2C2, MAX98090_I2C_ADDR, MAX98090_MASTER_MODE_REG_ADDR, 1, &reg_val, 1);
    if (status != kStatus_Success) {
        return status;
    }

    /* Set DAC and headphones performance */
    reg_val = 0x01; // DAC high performance mode, headphone low power mode
    status = board_i2c_send(LPI2C2, MAX98090_I2C_ADDR, MAX98090_DAC_CTRL_REG_ADDR, 1, &reg_val, 1);
    if (status != kStatus_Success) {
        return status;
    }

    /* Configure output to headphones */
    reg_val = 0x80; // Digital output to headphones
    status = board_i2c_send(LPI2C2, MAX98090_I2C_ADDR, MAX98090_DAC_PATH_REG_ADDR, 1, &reg_val, 1);
    if (status != kStatus_Success) {
        return status;
    }

    /* Configure input to differential IN34 */
    reg_val = 0x10;
    status = board_i2c_send(LPI2C2, MAX98090_I2C_ADDR, MAX98090_LINE_TO_ADC_REG_ADDR, 1, &reg_val, 1);
    if (status != kStatus_Success) {
        return status;
    }

    /* Enable ADC and DAC DC blocking filters, enable music mode of DSP filters */
    reg_val = 0xE0;
    status = board_i2c_send(LPI2C2, MAX98090_I2C_ADDR, MAX98090_FILTER_CONF_REG_ADDR, 1, &reg_val, 1);
    if (status != kStatus_Success) {
        return status;
    }

    /* Turn on the chip */
    reg_val = 0x80;
    status = board_i2c_send(LPI2C2, MAX98090_I2C_ADDR, MAX98090_SHDN_REG_ADDR, 1, &reg_val, 1);
    if (status != kStatus_Success) {
        return status;
    }

    /* Set volume */
    reg_val = 0x14; // -3dB
    status = board_i2c_send(LPI2C2, MAX98090_I2C_ADDR, MAX98090_LEFT_HP_VOL_REG_ADDR, 1, &reg_val, 1);
    if (status != kStatus_Success) {
        return status;
    }
    status = board_i2c_send(LPI2C2, MAX98090_I2C_ADDR, MAX98090_RIGHT_HP_VOL_REG_ADDR, 1, &reg_val, 1);
    if (status != kStatus_Success) {
        return status;
    }

    return kStatus_Success;
}

__attribute__((noinline, used))
int main(void)
{
    /* Initialize the board */
    system_init();

    max98090_init();

    bluetooth_init("*testxd", "0000");
    bluetooth_run();

    while (1) {}
}
