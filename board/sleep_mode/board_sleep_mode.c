#include "board_sleep_mode.h"
#include <fsl_gpc.h>
#include <fsl_dcdc.h>

/*
 * NOTE: The RT1050 series MCUs support a wide range of low-power modes.
 * This implementation is very minimal and simplified, and NOT a fully correct
 * or production-ready approach.
 *
 * Do not use this as a reference for low-power design. Instead, consult official
 * NXP examples and application notes (e.g. AN12085) for proper usage and best practices.
 */

static void board_sleep_mode_set_wait_mode_config(void)
{
    uint32_t clpcr;

    GPC_EnableIRQ(GPC, GPR_IRQ_IRQn);
    clpcr = CCM->CLPCR;
    clpcr &= ~(CCM_CLPCR_LPM_MASK | CCM_CLPCR_ARM_CLK_DIS_ON_LPM_MASK);
    CCM->CLPCR = clpcr | CCM_CLPCR_LPM(kCLOCK_ModeWait) | CCM_CLPCR_MASK_SCU_IDLE_MASK | CCM_CLPCR_MASK_L2CC_IDLE_MASK |
                 CCM_CLPCR_STBY_COUNT_MASK | CCM_CLPCR_BYPASS_LPM_HS0_MASK | CCM_CLPCR_BYPASS_LPM_HS1_MASK;
    GPC_DisableIRQ(GPC, GPR_IRQ_IRQn);
}

static void board_sleep_mode_set_run_mode_config(void)
{
    CCM->CLPCR &= ~CCM_CLPCR_LPM_MASK;
}

void board_sleep_mode_init(void)
{
    /* Keep ARM memories clocked if interrupt is pending when entering wait mode */
    CCM->CGPR |= CCM_CGPR_INT_MEM_CLK_LPM_MASK;

    /* Workaround for ERR050143 */
    IOMUXC_GPR->GPR1 |= IOMUXC_GPR_GPR1_GINT_MASK;

    /* Initialize GPC to mask all IRQs */
    for (size_t i = 0; i < ARRAY_SIZE(GPC->IMR); i++)
    {
        GPC->IMR[i] = 0xFFFFFFFFU;
    }
    GPC->IMR5 = 0xFFFFFFFFU;

    /* Switch DCDC to DCM mode */
    DCDC_BootIntoDCM(DCDC);

    /* Disconnect internal load resistor */
    DCDC->REG1 &= ~DCDC_REG1_REG_RLOAD_SW_MASK;
}

void board_sleep_mode_enter(void)
{
    board_sleep_mode_set_wait_mode_config();

    __DSB();
    __WFI();
    __ISB();

    board_sleep_mode_set_run_mode_config();
}
