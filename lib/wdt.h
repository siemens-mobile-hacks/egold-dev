#pragma once

#include <stdint.h>

void wdt_init(void);
void wdt_init_custom(uint32_t interval_ms);
void wdt_set_interval(uint32_t interval_ms);
void wdt_serve(void);
uint32_t wdt_get_elapsed_us(void);
void wdt_set_max_execution_time(uint32_t ms);
