#pragma once

#define T3_ADDR 0xfe42
#define T3CON_ADDR 0xff42
#define T3_RUN_DIV1024 0x47
#define T3_CLOCK_KHZ 26000
#define T3_DIVIDER 1024

#define P4_BIT_ADDR 0xe4
#define DP4_BIT_ADDR 0xe5
#define WA_DOG_PIN 1
#define WA_DOG_BIT ((P4_BIT_ADDR << 4) | WA_DOG_PIN)
#define WA_DOG_DIR_BIT ((DP4_BIT_ADDR << 4) | WA_DOG_PIN)

#ifdef __ASSEMBLER__
#define T3_TICKS_PER_SECOND ((T3_CLOCK_KHZ * 1000 + T3_DIVIDER - 1) / T3_DIVIDER)
#else
#include <stdint.h>

#define T3 (*(volatile uint16_t __sfr *) T3_ADDR)
#define T3CON (*(volatile uint16_t __sfr *) T3CON_ADDR)
#define P4 (*(volatile uint16_t __sfr *) 0xffc8)
#define WA_DOG (1u << WA_DOG_PIN)
#endif
