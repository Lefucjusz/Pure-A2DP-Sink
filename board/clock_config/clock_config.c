#include "clock_config.h"
#include <fsl_common.h>

static const clock_sys_pll_config_t sysPllConfig =
{
        .loopDivider = 1,
        .numerator = 0,
        .denominator = 1,
        .src = 0
};

static const clock_audio_pll_config_t audioPllConfig =
{
        .loopDivider = 32,
        .postDivider = 4,
        .numerator = 77,
        .denominator = 100,
        .src = 0
};

static void BOARD_BootClockGate(void)
{
    CCM->CCGR0 = 0xFFFFFFFFU;
    CCM->CCGR1 = 0xFFFFFFFFU;
    CCM->CCGR2 = 0xFFFFFFFFU;
    CCM->CCGR3 = 0xFFFFFFFFU;
    CCM->CCGR4 = 0xFFFFFFFFU;
    CCM->CCGR5 = 0xFFFFFFFFU;
    CCM->CCGR6 = 0xFFFFFFFFU;
}

void BOARD_BootClockRUN(void)
{
    /* Boot ROM already initialized the XTAL, here we only set external XTALs frequency values */
    CLOCK_SetXtalFreq(BOARD_XTAL0_CLK_HZ);
    CLOCK_SetRtcXtalFreq(BOARD_RTC_XTAL_CLK_HZ);

    /* Run core from 24MHz OSC before PLLs are configured:
      * - 24MHz core clock
      * - 6MHZ XBAR
      * - 6MHz PIT/GPT */
    CLOCK_SetMux(kCLOCK_PeriphClk2Mux, 1); /* Set PERIPH_CLK2 MUX to OSC */
    CLOCK_SetMux(kCLOCK_PeriphMux, 1);     /* Set PERIPH_CLK_MUX to PERIPH_CLK2 */
    CLOCK_SetDiv(kCLOCK_PeriphClk2Div, 0); /* Set PERIPH_CLK2_PODF to 1 */
    CLOCK_SetDiv(kCLOCK_AhbDiv, 0);        /* Set AHB_PODF to 1 */
    CLOCK_SetDiv(kCLOCK_IpgDiv, 0);        /* Set IPG_PODF to 1 */

    /* Switch PERCLK_CLK_ROOT to undivided 24MHz from OSC */
    CLOCK_SetMux(kCLOCK_PerclkMux, 1);  /* Set PERCLK_CLK_SEL to OSC_CLK */
    CLOCK_SetDiv(kCLOCK_PerclkDiv, 0);  /* Set PERCLK_PODF to 1 */

    /* Switch SEMC to PERIPH_CLK / 2 = 12MHz */
    CLOCK_SetMux(kCLOCK_SemcMux, 0);    /* Set SEMC_CLK_SEL to PERIPH_CLK */
    CLOCK_SetDiv(kCLOCK_SemcDiv, 1);    /* Set SEMC_PODF to 2 */

    const uint16_t voltage_mv = 1150;   /* Set VDD_SOC to 1.15V */
    const uint8_t trg_val = (voltage_mv - 800) / 25;
    DCDC->REG3 = (DCDC->REG3 & (~DCDC_REG3_TRG_MASK)) | DCDC_REG3_TRG(trg_val);

    /* Initialize SYS PLL */
    CLOCK_InitSysPll(&sysPllConfig); /* Configure SYS PLL to 528M */

    /* Set dividers before switching to SYS PLL */
    CLOCK_SetDiv(kCLOCK_AhbDiv, 0); /* Set AHB_PODF to 1 -> after PERIPH_CLK switching will give 528MHz @ AHB_CLK_ROOT */
    CLOCK_SetDiv(kCLOCK_IpgDiv, 3); /* Set IPG_PODF to 4 -> after PERIPH_CLK switching will give 132MHz @ IPG_CLK_ROOT */

    /* Switch PERIPH_CLK to SYS PLL */
    CLOCK_SetMux(kCLOCK_PrePeriphMux, 0); /* Set PRE_PERIPH_CLK to SYS PLL main output -> 528MHz */
    CLOCK_SetMux(kCLOCK_PeriphMux, 0);    /* Set PERIPH_CLK_MUX to PRE_PERIPH_CLK */

    /* Init SYS PLL PFD2 to 528MHz * (18 / 29) = ~327.724MHz */
    CLOCK_InitSysPfd(kCLOCK_Pfd2, 29);

    /* Deinit system PFD0, PFD1, PFD3 */
    CLOCK_DeinitSysPfd(kCLOCK_Pfd0);
    CLOCK_DeinitSysPfd(kCLOCK_Pfd1);
    CLOCK_DeinitSysPfd(kCLOCK_Pfd3);

    /* Switch SEMC to PLL2_PFD2_CLK / 2 = 163.862MHz */
    CLOCK_SetMux(kCLOCK_SemcAltMux, 0); /* Set SEMC_ALT_CLK_SEL to PLL2_PFD2_CLK */
    CLOCK_SetMux(kCLOCK_SemcMux, 1);    /* Set SEMC_CLK_SEL to SEMC_ALT_CLK */

    CLOCK_GetClockRootFreq(kCLOCK_Usdhc1ClkRoot);

    /* Switch USDHCx to PLL2_PFD2_CLK / 2 = 163.862MHz */
    CLOCK_SetDiv(kCLOCK_Usdhc1Div, 1);  /* Set USDHC1_PODF to 2 */
    CLOCK_SetDiv(kCLOCK_Usdhc2Div, 1);  /* Set USDHC1_PODF to 2 */
    CLOCK_SetMux(kCLOCK_Usdhc1Mux, 0);  /* Set USDHC1_CLK_SEL to PLL2_PFD2_CLK */
    CLOCK_SetMux(kCLOCK_Usdhc2Mux, 0);  /* Set USDHC2_CLK_SEL to PLL2_PFD2_CLK */

    /* Configure AUDIO PLL to 196.62MHz */
    CLOCK_InitAudioPll(&audioPllConfig);

    /* Configure SAI2_CLK to 12.288MHz */
    CLOCK_SetDiv(kCLOCK_Sai2PreDiv, 0); /* Set SAI2_CLK_PRED to 1 */
    CLOCK_SetDiv(kCLOCK_Sai2Div, 15);   /* Set SAI2_CLK_PODF to 16 */
    CLOCK_SetMux(kCLOCK_Sai2Mux, 2);    /* Set SAI2_CLK_SEL to AUDIO PLL output */

    /* Disable unused clock */
    BOARD_BootClockGate();

    /* Power down all unused PLL */
    CLOCK_DeinitArmPll();
    CLOCK_DeinitUsb1Pll();
    CLOCK_DeinitVideoPll();
    CLOCK_DeinitEnetPll();
    CLOCK_DeinitUsb2Pll();

    /* Configure UART clock to undivided 24MHz from OSC */
    CLOCK_SetMux(kCLOCK_UartMux, 1); /* Set UART source to OSC */
    CLOCK_SetDiv(kCLOCK_UartDiv, 0); /* Set UART divider to 1 */

    /* Set LPSPI_CLK_ROOT to 40.96MHz */
    CLOCK_SetDiv(kCLOCK_LpspiDiv, 7); /* Set LPSPI_PODF divider to 8 */
    CLOCK_SetMux(kCLOCK_LpspiMux, 3); /* Set LPSPI_CLK_SEL to SYS PLL PFD2 */

    /* Set LPI2C_CLK_ROOT to 12MHz */
    CLOCK_SetDiv(kCLOCK_Lpi2cDiv, 1); /* Set LPI2C_CLK_PODF divider to 2 */
    CLOCK_SetMux(kCLOCK_Lpi2cMux, 1); /* Set LPI2C_CLK_SEL to OSC */

    /* Update core clock */
    SystemCoreClockUpdate();
}

void BOARD_InitBootClocks(void)
{
    BOARD_BootClockRUN();
}
