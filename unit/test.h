#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "wdt.h"

void test_prepare(void);
void test_start(const char *name);
void test_category(const char *name);
int test_finish(void);
void test_skip(const char *name, const char *reason);
bool test_check(const char *name, bool condition);
bool test_check_invariant(const char *name, bool condition);
bool test_eq_u32(const char *name, uint32_t expected, uint32_t actual);
bool test_eq_memory(const char *name, const void *expected, const volatile void *actual, size_t size);
void test_watchdog_reset(void);
