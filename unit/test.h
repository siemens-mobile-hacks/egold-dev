#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "stopwatch.h"
#include "wdt.h"

void test_prepare(void);
void test_start(const char *name);
void test_category(const char *name);
int test_finish(void);
// The last check of a test: the host passes it unless the test reports a failure within a second.
void test_expect_reset(const char *name);
// Keeps the counters in the RAM and tells the host to upload the test again. Works only with a reset by the internal
// watchdog before EINIT, any other reset turns the phone off.
void test_expect_restart(void);
// True in the second run, after the restart.
bool test_is_after_restart(void);
bool test_is_qemu(void);
void test_skip(const char *name, const char *reason);
bool test_check(const char *name, bool condition);
bool test_check_invariant(const char *name, bool condition);
bool test_eq_u32(const char *name, uint32_t expected, uint32_t actual);
bool test_eq_memory(const char *name, const void *expected, const volatile void *actual, size_t size);
void test_watchdog_reset(void);
// The handlers fail the test. A test that replaces them installs them again.
void test_install_trap_handlers(void);
// Lets a raised request reach the core.
void test_settle(void);
// Both serve the external watchdog and wait at most STOPWATCH_MAX_MS.
bool test_wait_for_flag(const volatile uint16_t __sfr *reg, uint16_t flag, uint16_t timeout_ms);
void test_delay_us(uint32_t us);
bool test_in_range(uint32_t value, uint32_t first, uint32_t last);
