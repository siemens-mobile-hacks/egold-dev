#pragma once

// Offsets of the kernels in their segment.
#define SEQUENCE_OFFSET 0xA000
#define FETCH_HIGH_OFFSET 0xA800
#define FETCH_LOW_OFFSET 0x2000

// CALLS and JMPS name a segment without code.
#define OTHER_SEGMENT 5

#define MARK_SEGMENT_0 0x1111
#define MARK_SEGMENT_1 0x2222

// The kernels store their results in the internal RAM.
#define RESULTS 0xFA10
#define RESULT_CSP RESULTS
#define RESULT_START_SP (RESULTS + 2)
#define RESULT_CALLR_SP (RESULTS + 4)
#define RESULT_CALLS_SP (RESULTS + 6)
#define RESULT_CALLS_IP (RESULTS + 8)
#define RESULT_CALLS_CSP (RESULTS + 10)
#define RESULT_CALLS_EXPECTED_IP (RESULTS + 12)
#define RESULT_TRAP_SP (RESULTS + 14)
#define RESULT_TRAP_IP (RESULTS + 16)
#define RESULT_TRAP_PSW (RESULTS + 18)
#define RESULT_TRAP_EXPECTED_IP (RESULTS + 20)
#define RESULT_END_SP (RESULTS + 22)
#define RESULT_HANDLER_RUNS (RESULTS + 24)
#define RESULT_END_CSP (RESULTS + 26)

#define TEST_TRAP 78
