#include "test.h"
#include "egold.h"

int main(void) {
	test_start("External watchdog");
	uint16_t level = P4 & WA_DOG;
	unsigned int edges = 0;
	while (edges < 10 && wdt_get_elapsed_us() < 1500000) {
		wdt_serve();
		if ((P4 & WA_DOG) != level) {
			level ^= WA_DOG;
			edges++;
			test_watchdog_reset();
		}
	}
	test_eq_u32("alternating edges keep the phone powered", 10, edges);

	wdt_set_interval(500);
	wdt_set_max_execution_time(1001);
	uint32_t start_us = wdt_get_elapsed_us();
	while (wdt_get_elapsed_us() - start_us < 500800)
		;
	wdt_serve();
	uint16_t first = P4 & WA_DOG;
	while (wdt_get_elapsed_us() < 500800)
		;
	wdt_serve();
	uint16_t second = P4 & WA_DOG;

	test_check("serve before the deadline", first != level);
	test_eq_u32("two 500.8 ms intervals exceed 1001 ms", first, second);
	return test_finish();
}
