#include "irq.h"

	.text

	.macro count_instructions
	.rept 20
	add r4, #1
	.endr
	.endm

// The first NOPs hide the usual delay of a request: without a lock it interrupts after the first ADD.
	.macro sequence name, lock:vararg
	.globl _sequence_\name
_sequence_\name:
	mov r4, #0
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	nop
	nop
	\lock
	count_instructions
	rets
	.endm

	sequence unlocked, nop
	sequence atomic_1, atomic #1
	sequence atomic_2, atomic #2
	sequence atomic_3, atomic #3
	sequence atomic_4, atomic #4
	sequence extr, extr #4
	sequence extp, extp #0, #4
	sequence exts, exts #0, #4
	sequence extpr, extpr #0, #4
	sequence extsr, extsr #0, #4
// ATOMIC #4 is 30D1 and EXTR #4 is B0D1. The codes 01 and 11 in the bits 15-14 are reserved and run as a NOP.
	sequence reserved_01, .word 0x70D1
	sequence reserved_11, .word 0xF0D1

	.globl _sequence_nested
_sequence_nested:
	mov r4, #0
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	nop
	nop
	atomic #4
	add r4, #1
	add r4, #1
	add r4, #1
	atomic #4
	count_instructions
	rets

// The PUSH crosses the stack limit.
	.macro stack_sequence name, lock:vararg
	.globl _stack_sequence_\name
_stack_sequence_\name:
	mov r4, #0
	mov r5, CORE_SP
	mov CORE_STKOV, r5
	nop
	nop
	\lock
	push r5
	count_instructions
	pop r5
	rets
	.endm

	stack_sequence unlocked, nop
	stack_sequence atomic_4, atomic #4
	stack_sequence extr, extr #4
	stack_sequence extp, extp #0, #4
	stack_sequence exts, exts #0, #4

// The timer wakes the core up.
	.macro idle_sequence name, lock:vararg
	.globl _idle_sequence_\name
_idle_sequence_\name:
	mov r4, #0
	nop
	\lock
	idle
	count_instructions
	rets
	.endm

	idle_sequence unlocked, nop
	idle_sequence atomic_4, atomic #4

// The interrupted sequence keeps its count in R4.
	.globl _count_at_interrupt
_count_at_interrupt:
	extp #pag(_interrupted_count), #1
	mov pof(_interrupted_count), r4
	reti

	.globl _count_at_stack_overflow
_count_at_stack_overflow:
	extp #pag(_interrupted_count), #1
	mov pof(_interrupted_count), r4
	mov stkov, #0xfc00
	bclr SFR_BIT(CORE_TFR, 14)
	reti
