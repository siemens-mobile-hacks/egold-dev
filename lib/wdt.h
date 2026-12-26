#pragma once

#include "egold.h"

#define WDT_TIMER_PRESCALER 7
#define WDT_TIMER_DIVIDER (8 << WDT_TIMER_PRESCALER)
#define WDT_TIMER_CONTROL (GPT_T3CON_T3R | (WDT_TIMER_PRESCALER << GPT_T3CON_T3I_SHIFT))
#define WDT_TIMER_TICKS_PER_SECOND ((CPU_OSC_FREQ + WDT_TIMER_DIVIDER - 1) / WDT_TIMER_DIVIDER)

#ifndef __ASSEMBLER__
void wdt_init(void);
void wdt_init_custom(uint32_t interval_ms);
void wdt_set_interval(uint32_t interval_ms);
void wdt_serve(void);
uint32_t wdt_get_elapsed_us(void);
void wdt_set_max_execution_time(uint32_t ms);
#endif
