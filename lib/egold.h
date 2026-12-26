#pragma once

#include "bitops.h"

#define CPU_OSC_FREQ 26000000

#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))

#ifdef __ASSEMBLER__
#define MMIO16(address) (address)
#else
#include <stdint.h>
#define MMIO16(address) (*(volatile uint16_t __sfr *) (address))
#endif

// The line number stays a plain token: irq.h builds the names of the control registers from it.
#define IRQ_ITC(line) line

// Bit address of a bit in the bit-addressable part of the SFR (FF00-FFDE) or ESFR (F100-F1DE) area.
#define SFR_BIT(address, bit) (((0x80 | (((address) >> 1) & 0x7F)) << 4) | (bit))

#include "gen/board.h"
#include "gen/cpu.h"
