#pragma once

#define MAX_GAP 8

// The kernels and the handlers use the internal RAM.
#define RESULTS 0xFA40
#define RESULT_PSW RESULTS
#define RESULT_MDC (RESULTS + 2)
#define RESULT_HANDLER_PSW (RESULTS + 4)
#define RESULT_NESTED_PSW (RESULTS + 6)
#define RESULT_NESTED_LOW (RESULTS + 8)
#define RESULT_NESTED_HIGH (RESULTS + 10)
#define NESTED_ENTRY (RESULTS + 12)

#define HANDLER_FACTOR 0x1234
#define NESTED_FACTOR 0xFEDC
