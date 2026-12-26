#include "test.h"
#include "printf.h"
#include "sio.h"

#define TEST_TIMEOUT_MS 3000

static struct test_state {
	unsigned int assertions;
	unsigned int failures;
	volatile bool prepared;
} state;

void test_watchdog_reset(void) {
	wdt_set_max_execution_time(TEST_TIMEOUT_MS);
	wdt_serve();
}

void test_prepare(void) {
	if (state.prepared)
		return;
	wdt_init();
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
