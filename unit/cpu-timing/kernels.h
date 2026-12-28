#pragma once

#define KERNEL_REPEATS 32
#define KERNEL_LOOPS 8
// The external RAM above the vectors and the state that test.c keeps over a reset.
#define KERNEL_EXTERNAL_WORD 0x1800
#define KERNEL_INTERNAL_WORD 0xFB40
#define TEST_TRAP 78
#define ENTRY_NOPS 12
