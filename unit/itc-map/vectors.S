#include "vectors.h"

	.text

// One stub of VECTOR_STUB_SIZE bytes for every vector.
	.globl _vector_stubs
_vector_stubs:
	.set number, FIRST_VECTOR
	.rept VECTOR_COUNT
	mov [-r0], r4
	mov r4, #number
	jmpa cc_uc, .Lrecord
	.set number, number + 1
	.endr

.Lrecord:
	extp #pag(_last_vector), #1
	mov pof(_last_vector), r4
	mov r4, [r0+]
	reti
