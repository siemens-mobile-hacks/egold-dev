#pragma once

#include "egold.h"

// The number of a GPIO is the bit address of its data bit.
#define GPIO_DIR_BIT(gpio) ((gpio) + 0x10)

#ifndef __ASSEMBLER__
#include <stdbool.h>

static inline bool gpio_get(uint16_t gpio) {
	return (MMIO16(0xFF00 | ((gpio >> 3) & 0xFE)) & BIT(gpio & 0xF)) != 0;
}

#define gpio_toggle(gpio) __asm__ volatile("bmovn %0, %0" :: "i"(gpio) : "memory")
#endif
