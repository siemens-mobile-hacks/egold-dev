#pragma once

// The kernels use the internal RAM.
#define SCRATCH 0xFA40
#define SAVED_MDC 0xFA42
#define OTHER_PAGE 0x14
#define OTHER_SEGMENT 0x05
#define BEFORE_TARGET 0x7777

#define TEST_TRAP 78
#define LOOPS 200
#define COUNTED_INSTRUCTIONS 20
