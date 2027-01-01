#include "asc0/loopback.h"
#include "irq.h"
#include "printf.h"
#include "test.h"

#define LOOPS 5000
#define CHARACTERS 8
#define LOOP_CONTROL (ASC0_CON_M_ASYNC_8BIT | ASC0_CON_REN)
#define LOOP_RELOAD 27
#define CHARACTERS_US (CHARACTERS * 10UL * 16 * (LOOP_RELOAD + 1) * 2 / (CPU_OSC_FREQ / 1000000))
#define TOLERANCE_PERCENT 4
#define SETTLE_US 1000

struct rates {
	uint16_t loop_ticks;
	uint32_t characters_us;
	uint16_t watchdog_ticks;
};

static void run_loop(void) {
	uint16_t count = LOOPS;
	__asm__ volatile("1:\n\tnop\n\tnop\n\tsub %0, #1\n\tjmpr cc_nz, 1b" : "+r"(count));
}

// The clock of the GPT is the reference: the ticks and microseconds of T6 assume that it is 26 MHz.
static struct rates measure_rates(void) {
	struct rates rates;
	uint16_t watchdog_start = GPT_T3;
	stopwatch_t start = stopwatch_get();
	run_loop();
	rates.loop_ticks = stopwatch_get() - start;
	rates.watchdog_ticks = GPT_T3 - watchdog_start;
	rates.characters_us = loopback_measure_us(CHARACTERS);
	return rates;
}

// Without a pause after the change of the core divider the core crashes on some builds of this test.
static struct rates measure_with(volatile uint16_t __sfr *control, uint16_t mask, uint16_t value) {
	loopback_start(LOOP_CONTROL, LOOP_RELOAD, 0);
	uint16_t saved = *control;
	*control = (saved & ~mask) | value;
	test_delay_us(SETTLE_US);
	struct rates rates = measure_rates();
	*control = saved;
	test_delay_us(SETTLE_US);
	loopback_stop();
	return rates;
}

static void print_rates(const char *name, const struct rates *rates) {
	printf("# %s: loop %u ticks of T6, %u ticks of T3, %u characters %lu us\n", name, rates->loop_ticks,
		rates->watchdog_ticks, CHARACTERS, rates->characters_us);
}

static bool has_ratio(uint32_t value, uint32_t base, uint32_t numerator, uint32_t denominator) {
	uint32_t expected = base * numerator / denominator;
	uint32_t tolerance = expected * TOLERANCE_PERCENT / 100 + 2;
	return test_in_range(value, expected - tolerance, expected + tolerance);
}

int main(void) {
	test_start("Clock generation");
	struct rates base = measure_with(&CGU_CORE_CLK, 0, 0);
	print_rates("boot ROM clocks", &base);
	test_check("the ASC0 and the GPT run from 26 MHz", has_ratio(base.characters_us, CHARACTERS_US, 1, 1));
	test_check("T3 and T6 have the same clock", has_ratio(base.watchdog_ticks, base.loop_ticks,
		STOPWATCH_DIVIDER, WDT_TIMER_DIVIDER));

	struct rates core = measure_with(&CGU_CORE_CLK, CGU_CORE_CLK_DIV, CGU_CORE_CLK_DIV_DIV2);
	print_rates("core clock / 2", &core);
	test_check("the core divider slows the core down 2 times", has_ratio(core.loop_ticks, base.loop_ticks, 2, 1));
	test_check("the core divider does not change the ASC0", has_ratio(core.characters_us, base.characters_us, 1, 1));

	struct rates modules = measure_with(&CGU_CORE_CLK, CGU_CORE_CLK_MODULE_CLK, CGU_CORE_CLK_MODULE_CLK_DIV2);
	print_rates("module clock / 2", &modules);
	test_check("the module clock slows T6 down 2 times", has_ratio(modules.loop_ticks, base.loop_ticks, 1, 2));
	test_check("the module clock slows T3 down too", has_ratio(modules.watchdog_ticks, modules.loop_ticks,
		STOPWATCH_DIVIDER, WDT_TIMER_DIVIDER));
	test_check("the module clock slows the ASC0 down too", has_ratio(modules.characters_us, base.characters_us, 1, 1));

	struct rates serial = measure_with(&CGU_MOD_CLK, CGU_MOD_CLK_ASC0, CGU_MOD_CLK_ASC0_DIV2);
	print_rates("ASC0 clock / 2", &serial);
	test_check("the ASC0 divider slows the ASC0 down 2 times", has_ratio(serial.characters_us, base.characters_us, 2, 1));
	test_check("the ASC0 divider does not change the core", has_ratio(serial.loop_ticks, base.loop_ticks, 1, 1));

	struct rates bus = measure_with(&SCU_SYSCON1, SCU_SYSCON1_PDCLKDIV, SCU_SYSCON1_PDCLKDIV_DIV4);
	print_rates("PDCLKDIV / 4", &bus);
	test_check("PDCLKDIV does not change the core", has_ratio(bus.loop_ticks, base.loop_ticks, 1, 1));
	test_check("PDCLKDIV does not change the ASC0", has_ratio(bus.characters_us, base.characters_us, 1, 1));

	struct rates timers = measure_with(&CGU_MOD_CLK, CGU_MOD_CLK_GPT, CGU_MOD_CLK_GPT_DIV4);
	print_rates("GPT clock / 4", &timers);
	test_check("the GPT divider slows T6 down 4 times", has_ratio(timers.loop_ticks, base.loop_ticks, 1, 4));
	test_check("the GPT divider slows T3 down too", has_ratio(timers.watchdog_ticks, timers.loop_ticks,
		STOPWATCH_DIVIDER, WDT_TIMER_DIVIDER));
	test_check("the GPT divider does not change the ASC0", has_ratio(timers.characters_us, base.characters_us, 1, 4));
	return test_finish();
}
