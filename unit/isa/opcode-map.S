#include "layout.h"

	.text

// void isa_copy_window(uint32_t destination, uint32_t source): copies 16 words.
	.globl _isa_copy_window
_isa_copy_window:
	mov r1, #16
.Lcopy:
	exts r15, #1
	mov r2, [r14+]
	exts r13, #1
	mov [r12], r2
	add r12, #2
	cmpd1 r1, #1
	jmpr cc_ne, .Lcopy
	rets

// uint32_t isa_hash_state(uint32_t seed)
	.globl _isa_hash_state
_isa_hash_state:
	mov r4, r12
	mov r5, r13
	mov r1, #ISA_STATE_ADDRESS
	mov r3, #ISA_STATE_WORDS
.Lhash:
	mov r2, [r1+]
	rol r4, #5
	add r4, r2
	add r5, r4
	rol r5, #7
	xor r4, r5
	cmpd1 r3, #1
	jmpr cc_ne, .Lhash
	rets
