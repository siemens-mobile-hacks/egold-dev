#include <stdint.h>
#include "sio.h"

extern _Noreturn void restart(void) __asm__("_start");

static volatile uint16_t initialized = 0x5aa5;
static volatile uint16_t cleared;

int test_main(void) {
	if (initialized == 0x5aa5) {
		initialized = 0xa55a;
		cleared = 0xffff;
		restart();
	}

	sio_puts("TAP version 13\n1..1\n");
	if (initialized != 0xa55a || cleared != 0) {
		sio_puts("not ok 1 - RAM startup\n");
		return 1;
	}
	sio_puts("ok 1 - RAM startup\n");
	return 0;
}
