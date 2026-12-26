#include "test.h"
#include "irq.h"
#include "printf.h"
#include "sio.h"

#define TEST_TIMEOUT_MS 3000
#define SETTLE_NOPS 8

static struct test_state {
	unsigned int assertions;
	unsigned int failures;
	volatile bool prepared;
} state;

// Without the watchdog service the phone turns off soon after a trap.
static _Noreturn void report_unexpected_trap(const char *name) {
	printf("\nBail out! unexpected %s trap, TFR=%04X\n", name, CORE_TFR);
	sio_putc(0);
	while (true)
		;
}

__attribute__((interrupt(TRAP_NMI))) static void handle_nmi(void) {
	report_unexpected_trap("NMI");
}

__attribute__((interrupt(TRAP_STACK_OVERFLOW))) static void handle_stack_overflow(void) {
	report_unexpected_trap("stack overflow");
}

__attribute__((interrupt(TRAP_STACK_UNDERFLOW))) static void handle_stack_underflow(void) {
	report_unexpected_trap("stack underflow");
}

__attribute__((interrupt(TRAP_CLASS_B))) static void handle_class_b(void) {
	report_unexpected_trap("class B");
}

void test_install_trap_handlers(void) {
	irq_set_handler(TRAP_NMI, handle_nmi);
	irq_set_handler(TRAP_STACK_OVERFLOW, handle_stack_overflow);
	irq_set_handler(TRAP_STACK_UNDERFLOW, handle_stack_underflow);
	irq_set_handler(TRAP_CLASS_B, handle_class_b);
}

void test_watchdog_reset(void) {
	wdt_set_max_execution_time(TEST_TIMEOUT_MS);
	wdt_serve();
}

void test_prepare(void) {
	if (state.prepared)
		return;
	wdt_init();
	stopwatch_init();
	test_install_trap_handlers();
	printf("TAP version 13\n");
	state.prepared = true;
}

void test_start(const char *name) {
	test_prepare();
	state.assertions = 0;
	state.failures = 0;
	test_watchdog_reset();
	printf("# %s\n", name);
}

void test_category(const char *name) {
	printf("# --- %s ---\n", name);
	test_watchdog_reset();
}

void test_skip(const char *name, const char *reason) {
	state.assertions++;
	printf("ok %u - %s # SKIP %s\n", state.assertions, name, reason);
	test_watchdog_reset();
}

bool test_check(const char *name, bool condition) {
	state.assertions++;
	if (!condition)
		state.failures++;
	printf("%s %u - %s\n", condition ? "ok" : "not ok", state.assertions, name);
	test_watchdog_reset();
	return condition;
}

bool test_check_invariant(const char *name, bool condition) {
	if (!condition)
		return test_check(name, false);
	test_watchdog_reset();
	return true;
}

bool test_eq_u32(const char *name, uint32_t expected, uint32_t actual) {
	bool passed = test_check(name, expected == actual);
	if (!passed)
		printf("# expected: %08lX\n# actual:   %08lX\n", expected, actual);
	return passed;
}

bool test_eq_memory(const char *name, const void *expected, const volatile void *actual, size_t size) {
	const uint8_t *want = expected;
	const volatile uint8_t *data = actual;
	for (size_t i = 0; i < size; i++) {
		uint8_t value = data[i];
		if (want[i] != value) {
			test_check(name, false);
			printf("# offset:   %u\n# expected: %02X\n# actual:   %02X\n", i, want[i], value);
			return false;
		}
	}
	return test_check(name, true);
}

int test_finish(void) {
	printf("1..%u\n", state.assertions);
	printf("# result: %s (%u failed)\n", state.failures ? "FAIL" : "PASS", state.failures);
	sio_putc(0);
	return state.failures != 0;
}

bool test_wait_for_flag(const volatile uint16_t __sfr *reg, uint16_t flag, uint16_t timeout_ms) {
	stopwatch_t start = stopwatch_get();
	uint32_t timeout_us = (uint32_t) timeout_ms * 1000;
	while (!(*reg & flag) && stopwatch_elapsed_us(start) < timeout_us)
		wdt_serve();
	return (*reg & flag) != 0;
}

void test_settle(void) {
	for (uint16_t index = 0; index < SETTLE_NOPS; index++)
		__asm__ volatile("nop");
}

void test_delay_us(uint32_t us) {
	stopwatch_t start = stopwatch_get();
	while (stopwatch_elapsed_us(start) < us)
		wdt_serve();
}

bool test_in_range(uint32_t value, uint32_t first, uint32_t last) {
	return value >= first && value <= last;
}
