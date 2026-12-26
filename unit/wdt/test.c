#include "test.h"
#include "gpio.h"

int main(void) {
	test_start("External watchdog");
	bool level = gpio_get(GPIO_PM_WADOG);
	unsigned int edges = 0;
	while (edges < 10 && wdt_get_elapsed_us() < 1500000) {
		wdt_serve();
		if (gpio_get(GPIO_PM_WADOG) != level) {
			level = !level;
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
	bool first = gpio_get(GPIO_PM_WADOG);
	while (wdt_get_elapsed_us() < 500800)
		;
	wdt_serve();
	bool second = gpio_get(GPIO_PM_WADOG);

	test_check("serve before the deadline", first != level);
	test_eq_u32("two 500.8 ms intervals exceed 1001 ms", first, second);
	return test_finish();
}
