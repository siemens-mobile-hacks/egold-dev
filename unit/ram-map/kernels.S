#include "egold.h"

	.text

	.macro set_syscon register
	mov CORE_SYSCON, \register
	nop
	nop
	nop
	.endm

// uint16_t read_word(uint16_t syscon, uint16_t offset, uint16_t segment)
	.globl _read_word
_read_word:
	mov r1, CORE_SYSCON
	set_syscon r12
	exts r14, #1
	mov r4, [r13]
	set_syscon r1
	rets

// void write_word(uint16_t syscon, uint16_t offset, uint16_t segment, uint16_t value)
	.globl _write_word
_write_word:
	mov r1, CORE_SYSCON
	set_syscon r12
	exts r14, #1
	mov [r13], r15
	set_syscon r1
	rets

	.globl _kernels_end
_kernels_end:

// uint16_t return_one(void) and return_two(void): two codes for the same place.
	.globl _return_one
_return_one:
	mov r4, #1
	rets
	.globl _return_two
_return_two:
	mov r4, #2
	rets
