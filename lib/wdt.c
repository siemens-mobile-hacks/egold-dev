#include "wdt.h"
#include "gpio.h"

#define WDT_MIN_MS 500
#define WDT_MAX_MS 2000
#define WDT_CLOCK_KHZ (CPU_OSC_FREQ / 1000)

static uint16_t interval_ticks;
static uint64_t deadline_ticks;

static uint64_t ms_to_ticks(uint32_t ms) {
	return ((uint64_t) ms * WDT_CLOCK_KHZ + WDT_TIMER_DIVIDER - 1) / WDT_TIMER_DIVIDER;
}

void wdt_set_interval(uint32_t interval_ms) {
	if (interval_ms < WDT_MIN_MS)
		interval_ms = WDT_MIN_MS;
	if (interval_ms > WDT_MAX_MS)
		interval_ms = WDT_MAX_MS;
	interval_ticks = ms_to_ticks(interval_ms);
}

void wdt_init_custom(uint32_t interval_ms) {
	GPT_T3CON = WDT_TIMER_CONTROL;
	wdt_set_interval(interval_ms);
	deadline_ticks = 0;
}

void wdt_init(void) {
	wdt_init_custom(550);
}

uint32_t wdt_get_elapsed_us(void) {
	return (uint32_t) GPT_T3 * WDT_TIMER_DIVIDER / (WDT_CLOCK_KHZ / 1000);
}

void wdt_set_max_execution_time(uint32_t ms) {
	deadline_ticks = ms ? GPT_T3 + ms_to_ticks(ms) : 0;
}

void wdt_serve(void) {
	uint16_t ticks = GPT_T3;
	if (!interval_ticks || ticks < interval_ticks)
		return;

	if (deadline_ticks) {
		if (ticks >= deadline_ticks)
			return;
		deadline_ticks -= ticks;
	}

	gpio_toggle(GPIO_PM_WADOG);
	GPT_T3 = 0;
}
