#pragma once

#define FIRST_TRAP 1
#define TRAP_COUNT 127
#define STUB_SIZE 10
// The number and this mark do not fit into the short form of MOV, so every stub has the same size.
#define TRAP_MARK 0x100
#define TRAP_CALL_SIZE 4

// The results of the handler in the internal RAM.
#define RESULTS 0xFA40
#define RESULT_TRAP RESULTS
#define RESULT_PSW (RESULTS + 2)
#define RESULT_FLAGS (RESULTS + 4)
