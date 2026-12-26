#include <stdint.h>
#include "test.h"

extern _Noreturn void restart(void) __asm__("_start");

static volatile uint16_t initialized = 0x5aa5;
static volatile uint16_t cleared;

int main(void) {
	if (initialized == 0x5aa5) {
		initialized = 0xa55a;
		cleared = 0xffff;
		restart();
	}

	test_start("RAM startup");
	test_eq_u32("initialized data survives restart", 0xa55a, initialized);
	test_eq_u32("startup clears BSS", 0, cleared);
	return test_finish();
}
