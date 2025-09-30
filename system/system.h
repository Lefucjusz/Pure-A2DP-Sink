#pragma once

#include <fsl_common.h>

void system_init(void);
void system_deinit(void);

void __attribute__((noreturn)) system_stop(void);
void __attribute__((noreturn)) system_reset(void);
void __attribute__((noreturn)) system_power_down(void);

uint32_t system_get_ticks(void);
void system_delay_ms(uint32_t ms);
