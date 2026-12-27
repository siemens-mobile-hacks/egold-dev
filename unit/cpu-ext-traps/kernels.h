#pragma once

// Three words with the same offset: DPP3, EXTP and EXTS select different ones.
#define SHARED_WORD 0xFA40
#define OTHER_PAGE 0x14
#define OTHER_SEGMENT 5
#define OTHER_PAGE_WORD 0x053A40
#define OTHER_SEGMENT_WORD 0x05FA40

// The results of the handlers in the internal RAM.
#define RESULTS 0xFA50
#define RESULT_FLAGS RESULTS
#define RESULT_PAGE (RESULTS + 2)
#define RESULT_SEGMENT (RESULTS + 4)
#define RESULT_SPECIAL (RESULTS + 6)
#define RESULT_RUNS (RESULTS + 8)
#define RESULT_WORDS 5

#define TEST_TRAP 78
#define LOWEST_STKOV 0xF600
#define SAVED_VALUE 0x7654
