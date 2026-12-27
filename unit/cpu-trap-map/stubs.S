#include "egold.h"
#include "stubs.h"

	.text

// One stub of STUB_SIZE bytes for every vector.
	.globl _vector_stubs
_vector_stubs:
	.set number, FIRST_TRAP
	.rept TRAP_COUNT
	mov [-r0], r4
	mov r4, #number + TRAP_MARK
	jmpa cc_uc, .Lrecord
	.set number, number + 1
	.endr

.Lrecord:
	mov RESULT_TRAP, r4
	mov r4, psw
	mov RESULT_PSW, r4
	mov r4, CORE_TFR
	mov RESULT_FLAGS, r4
	mov r4, [r0+]
	reti

// One function of TRAP_CALL_SIZE bytes for every trap.
	.globl _trap_calls
_trap_calls:
	.set number, FIRST_TRAP
	.rept TRAP_COUNT
	trap #number
	rets
	.set number, number + 1
	.endr
