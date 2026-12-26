#include "printf.h"
#include "test.h"

#define WINDOW_US 2000
#define RELOAD 0x40
#define RESET_TIMEOUT_US 150000

struct prescaler_case {
	const char *name;
	uint16_t control;
	uint16_t divider;
};

static const struct prescaler_case PRESCALER_CASES[] = {
	{ "divider 2", 0, 2 },
	{ "divider 4", WDT_WDTCON_WDTPRE, 4 },
	{ "divider 128", WDT_WDTCON_WDTIN, 128 },
	{ "divider 256", WDT_WDTCON_WDTIN | WDT_WDTCON_WDTPRE, 256 },
};

static void service(void) {
	__asm__ volatile("srvwdt");
}

// The longest period is 645 ms.
static void select_slow_clock(void) {
	WDT_WDTCON = WDT_WDTCON_WDTIN | WDT_WDTCON_WDTPRE;
	service();
}

static void test_prescalers(void) {
	test_category("Counter");
	for (unsigned int index = 0; index < ARRAY_SIZE(PRESCALER_CASES); index++) {
		const struct prescaler_case *prescaler = &PRESCALER_CASES[index];
		WDT_WDTCON = prescaler->control;
		service();
		stopwatch_t start = stopwatch_get();
		uint16_t first = WDT_WDT;
		while (stopwatch_elapsed_us(start) < WINDOW_US)
			;
		uint16_t count = WDT_WDT - first;
		select_slow_clock();

		uint32_t expected = (uint32_t) WINDOW_US * (CPU_OSC_FREQ / 1000000) / prescaler->divider;
		printf("# %s: %u, expected %lu\n", prescaler->name, count, expected);
		service();
		test_check(prescaler->name, test_in_range(count, expected * 98 / 100 - 2, expected * 102 / 100 + 2));
		service();
	}
}

static void test_reload(void) {
	test_category("Service");
	service();
	test_delay_us(1000);
	uint16_t before = WDT_WDT;
	service();
	uint16_t cleared = WDT_WDT;
	WDT_WDTCON |= RELOAD << WDT_WDTCON_WDTREL_SHIFT;
	service();
	uint16_t reloaded = WDT_WDT;
	select_slow_clock();
	test_check("the counter runs", before > 50);
	service();
	test_check("SRVWDT restarts the counter", cleared < 2);
	service();
	test_eq_u32("WDTREL is the high byte of the start value", RELOAD, reloaded >> 8);
	service();
}

static void test_late_disable(void) {
	test_category("DISWDT");
	__asm__ volatile("diswdt");
	uint16_t before = WDT_WDT;
	test_delay_us(1000);
	test_check("DISWDT after SRVWDT is ignored", WDT_WDT != before);
	service();
}

static void test_reset(void) {
	test_category("Reset");
	printf("# WDTCON before the reset: %04X\n", WDT_WDTCON);
	test_expect_reset();
	test_delay_us(1000);
	WDT_WDTCON = WDT_WDTCON_WDTIN;
	service();
	for (uint16_t index = 0; index < 4; index++)
		test_delay_us(RESET_TIMEOUT_US);
	test_check("the overflow resets the chip", false);
}

int main(void) {
	uint16_t control = WDT_WDTCON;
	uint16_t counter = WDT_WDT;
	test_start("Internal watchdog");
	printf("# WDTCON=%04X WDT=%04X\n", control, counter);
	if (!test_is_after_reset()) {
		test_check("the watchdog runs after the boot ROM", counter != 0);
		service();
		test_prescalers();
		test_reload();
		test_late_disable();
		test_reset();
		return test_finish();
	}

	// This time the loader has executed DISWDT and has not executed SRVWDT, which clears WDTR.
	test_check("the overflow resets the chip", true);
	test_check("the reset sets WDTR", (control & WDT_WDTCON_WDTR) != 0);
	test_check("the flag of the power-on reset stays until EINIT", (control & WDT_WDTCON_PONR) != 0);
	test_eq_u32("DISWDT before SRVWDT stops the counter", counter, WDT_WDT);
	return test_finish();
}
