#include "irq.h"
#include "printf.h"
#include "test.h"

#define WINDOW_US 2000
#define RELOAD 0x40
// 10 ms of T4 with the divider 8.
#define IDLE_T4_TICKS 32500
#define RESET_TIMEOUT_US 150000
#define MEMORY_PATTERN 0xA55A
#define T6_FASTEST (GPT_T6CON_BPS2_DIV2 | GPT_T6CON_T6R)
#define T6_TICKS_IN_SHORT_TICK 64
#define T6_TICKS_IN_LONG_TICK 128
#define PHASE_TOLERANCE 8
#define SERVICES 8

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

struct register_case {
	const char *name;
	volatile uint16_t __sfr *address;
	uint16_t value;
};

static const struct register_case REGISTER_CASES[] = {
	{ "T4", &GPT_T4, 0x5A5A },
	{ "T4CON", &GPT_T4CON, 0x0007 },
	{ "T5", &GPT_T5, 0x5A5A },
	{ "CAPREL", &GPT_CAPREL, 0x5A5A },
	{ "PECC5", &PEC_PECC0_(5), 0x0205 },
	{ "PECSN5", &PEC_PECSN0_(5), 0x0102 },
	{ "IC20", &ITC_IC20, 0x0014 },
	{ "XADRS4", &XBUS_XADRS1_3, 0x0E82 },
	{ "ADDRSEL4", &EBU_ADDRSEL1_3, 0x4000 },
};

static volatile uint16_t __huge *const internal_ram = (volatile uint16_t __huge *) 0xF700;
static volatile uint16_t __huge *const on_chip_sram = (volatile uint16_t __huge *) 0x40000;
static uint16_t register_values[ARRAY_SIZE(REGISTER_CASES)];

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

static uint16_t wait_tick(void) {
	uint16_t count = WDT_WDT;
	while (WDT_WDT == count)
		;
	return GPT_T6;
}

static void wait_t6_ticks(uint16_t ticks) {
	uint16_t start = GPT_T6;
	while ((uint16_t) (GPT_T6 - start) < ticks)
		;
}

static void test_prescaler_phase(void) {
	test_category("Phase of the prescaler");
	GPT_T6CON = T6_FASTEST;
	WDT_WDTCON = WDT_WDTCON_WDTIN;
	uint16_t wrong_ticks = 0;
	for (uint16_t index = 0; index < SERVICES; index++) {
		wait_tick();
		wait_t6_ticks(5 + index * 7);
		service();
		uint16_t start = GPT_T6;
		uint16_t ticks = wait_tick() - start;
		if (!test_in_range(ticks, T6_TICKS_IN_SHORT_TICK - PHASE_TOLERANCE, T6_TICKS_IN_SHORT_TICK + PHASE_TOLERANCE))
			wrong_ticks++;
	}

	WDT_WDTCON = WDT_WDTCON_WDTIN | WDT_WDTCON_WDTPRE;
	uint16_t tick = wait_tick();
	wait_t6_ticks(20);
	WDT_WDTCON = WDT_WDTCON_WDTIN;
	wait_t6_ticks(20);
	WDT_WDTCON = WDT_WDTCON_WDTIN | WDT_WDTCON_WDTPRE;
	uint16_t next_tick = wait_tick() - tick;
	stopwatch_init();
	select_slow_clock();

	test_eq_u32("SRVWDT restarts the prescaler", 0, wrong_ticks);
	service();
	printf("# %u ticks of T6 between the ticks, expected %u\n", next_tick, T6_TICKS_IN_LONG_TICK);
	service();
	test_check("WDTPRE does not restart the prescaler", test_in_range(next_tick,
		T6_TICKS_IN_LONG_TICK - PHASE_TOLERANCE, T6_TICKS_IN_LONG_TICK + PHASE_TOLERANCE));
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

static void test_idle(void) {
	test_category("Idle mode");
	WDT_WDTCON = WDT_WDTCON_WDTIN;
	service();
	IRQ_CONTROL(GPT_T4_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	GPT_T4 = -IDLE_T4_TICKS;
	uint16_t before = WDT_WDT;
	GPT_T4CON = GPT_T4CON_T4R;
	__asm__ volatile("idle" ::: "memory");
	uint16_t count = WDT_WDT - before;
	GPT_T4CON = 0;
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
	select_slow_clock();
	uint16_t expected = IDLE_T4_TICKS * 8UL / 128;
	printf("# %u in IDLE, expected %u\n", count, expected);
	test_check("the counter runs in IDLE", test_in_range(count, expected * 98UL / 100, expected * 102UL / 100));
	service();
}

static void test_reset(void) {
	test_category("Reset");
	printf("# WDTCON before the reset: %04X\n", WDT_WDTCON);
	for (unsigned int index = 0; index < ARRAY_SIZE(REGISTER_CASES); index++)
		*REGISTER_CASES[index].address = REGISTER_CASES[index].value;
	*internal_ram = MEMORY_PATTERN;
	*on_chip_sram = MEMORY_PATTERN;
	test_expect_restart();
	test_delay_us(1000);
	WDT_WDTCON = WDT_WDTCON_WDTIN;
	service();
	for (uint16_t index = 0; index < 4; index++)
		test_delay_us(RESET_TIMEOUT_US);
	test_check("the overflow resets the chip", false);
}

static void test_state_after_reset(void) {
	test_category("State after the reset");
	for (unsigned int index = 0; index < ARRAY_SIZE(REGISTER_CASES); index++)
		test_eq_u32(REGISTER_CASES[index].name, 0, register_values[index]);
	test_eq_u32("the internal RAM keeps its data", MEMORY_PATTERN, *internal_ram);
	test_eq_u32("the on-chip SRAM keeps its data", MEMORY_PATTERN, *on_chip_sram);
}

int main(void) {
	uint16_t control = WDT_WDTCON;
	uint16_t counter = WDT_WDT;
	for (unsigned int index = 0; index < ARRAY_SIZE(REGISTER_CASES); index++)
		register_values[index] = *REGISTER_CASES[index].address;
	test_start("Internal watchdog");
	printf("# WDTCON=%04X WDT=%04X\n", control, counter);
	if (!test_is_after_restart()) {
		test_check("the watchdog runs after the boot ROM", counter != 0);
		service();
		test_prescalers();
		test_reload();
		test_prescaler_phase();
		test_late_disable();
		test_idle();
		test_reset();
		return test_finish();
	}

	// This time the loader has executed DISWDT and has not executed SRVWDT, which clears WDTR.
	test_check("the overflow resets the chip", true);
	test_check("the reset sets WDTR", (control & WDT_WDTCON_WDTR) != 0);
	test_check("the flag of the power-on reset stays until EINIT", (control & WDT_WDTCON_PONR) != 0);
	test_eq_u32("DISWDT before SRVWDT stops the counter", counter, WDT_WDT);
	test_state_after_reset();
	return test_finish();
}
