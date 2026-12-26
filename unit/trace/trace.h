#pragma once

// The record is in the internal RAM, which keeps its data over a watchdog reset.
#define TRACE_ADDRESS 0xF700
#define TRACE_STEP TRACE_ADDRESS
#define TRACE_IP (TRACE_ADDRESS + 2)
#define TRACE_CSP (TRACE_ADDRESS + 4)
#define TRACE_PSW (TRACE_ADDRESS + 6)
#define TRACE_SP (TRACE_ADDRESS + 8)
#define TRACE_VALUES (TRACE_ADDRESS + 10)
#define TRACE_VALUES_MAX 16

#ifndef __ASSEMBLER__
#include <stdint.h>

struct trace_record {
	uint16_t step;
	uint16_t ip;
	uint16_t csp;
	uint16_t psw;
	uint16_t sp;
	uint16_t values[TRACE_VALUES_MAX];
};

#define TRACE_RECORD ((volatile struct trace_record __huge *) TRACE_ADDRESS)

// Clears the record and starts the internal watchdog. T4 records the state of the core after 10 ms.
// The code after it may hang: the chip resets in any case and the second run reads the record.
void trace_start(void);
void trace_wait_for_reset(void);
void trace_print(void);
#endif
