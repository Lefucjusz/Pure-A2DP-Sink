#pragma once

#include <fsl_mmc.h>

status_t board_emmc_init(void);
mmc_card_t *board_emmc_get_handle(void);
