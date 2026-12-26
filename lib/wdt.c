#include "egold.h"
#include "wdt.h"

#define WDT_MIN_MS 500
#define WDT_MAX_MS 2000

static uint16_t interval_ticks;
static uint64_t deadline_ticks;

static uint64_t ms_to_ticks(uint32_t ms) {
	return ((uint64_t) ms * T3_CLOCK_KHZ + T3_DIVIDER - 1) / T3_DIVIDER;
}

void wdt_set_interval(uint32_t interval_ms) {
	if (interval_ms < WDT_MIN_MS)
		interval_ms = WDT_MIN_MS;
	if (interval_ms > WDT_MAX_MS)
		interval_ms = WDT_MAX_MS;
	interval_ticks = ms_to_ticks(interval_ms);
}

void wdt_init_custom(uint32_t interval_ms) {
	T3CON = T3_RUN_DIV1024;
	wdt_set_interval(interval_ms);
	deadline_ticks = 0;
}

void wdt_init(void) {
	wdt_init_custom(550);
}

uint32_t wdt_get_elapsed_us(void) {
	return (uint32_t) T3 * T3_DIVIDER / (T3_CLOCK_KHZ / 1000);
}

void wdt_set_max_execution_time(uint32_t ms) {
	deadline_ticks = ms ? T3 + ms_to_ticks(ms) : 0;
}

void wdt_serve(void) {
	uint16_t ticks = T3;
	if (!interval_ticks || ticks < interval_ticks)
		return;

	if (deadline_ticks) {
		if (ticks >= deadline_ticks)
			return;
		deadline_ticks -= ticks;
	}

	__asm__ volatile("bmovn %0, %0" :: "i"(WA_DOG_BIT) : "memory");
	T3 = 0;
}
