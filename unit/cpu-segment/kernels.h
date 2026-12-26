#pragma once

#define MARK_OLD_SEGMENT 0x1111
#define MARK_NEW_SEGMENT 0x2222

// The kernels store their results in the internal RAM.
#define RESULTS 0xFA10
#define RESULT_START RESULTS
#define RESULT_CSP (RESULTS + 2)
#define RESULT_TARGET (RESULTS + 4)
#define RESULT_RETURN (RESULTS + 6)
#define RESULT_PUSHED_IP (RESULTS + 8)
#define RESULT_PUSHED_CSP (RESULTS + 10)
#define RESULT_EXPECTED_IP (RESULTS + 12)
#define SAVED_R1 (RESULTS + 14)
#define SAVED_R2 (RESULTS + 16)
#define RESULT_WORDS 9

#define TEST_TRAP 78
