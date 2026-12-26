#include "test.h"

#define SEGMENT_SIZE 0x10000UL

extern _Noreturn void restart(void) __asm__("_start");
extern volatile uint16_t image_start;
extern volatile uint16_t image_tail;
extern volatile uint16_t __huge bss_first;
extern volatile uint16_t __huge bss_last;

int main(void) {
	uint32_t first = (uint32_t) &bss_first;
	uint32_t last = (uint32_t) &bss_last;
	if (image_start == 0x5aa5) {
		image_start = 0xa55a;
		for (uint32_t addr = first; addr <= last; addr += SEGMENT_SIZE)
			*(volatile uint16_t __huge *) addr = 0xffff;
		restart();
	}

	test_start("Segmented RAM");
	test_eq_u32("initialized data survives restart", 0xa55a, image_start);
	test_eq_u32("image across 64 KiB", 0x1234, image_tail);
	unsigned int cleared = 0;
	for (uint32_t addr = first; addr <= last; addr += SEGMENT_SIZE) {
		if (*(volatile uint16_t __huge *) addr == 0)
			cleared++;
	}
	test_eq_u32("cleared BSS segments", 29, cleared);
	return test_finish();
}
