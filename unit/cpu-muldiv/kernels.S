#include "irq.h"
#include "kernels.h"

	.text

// uint32_t run_NAME(uint32_t operand, uint16_t second, uint16_t gap): requests an interrupt, runs GAP NOPs and
// the instruction. Returns MD.
	.macro kernel name, instruction:vararg
	.globl _run_\name
_run_\name:
	mov mdl, r12
	mov mdh, r13
	mov r3, #sof(.Lentry_\name)
	shl r15, #1
	sub r3, r15
	mov r1, #0
	mov mdc, r1
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	jmpi cc_uc, [r3]
	.rept MAX_GAP
	nop
	.endr
.Lentry_\name:
	\instruction
	nop
	mov r1, psw
	mov RESULT_PSW, r1
	mov r1, mdc
	mov RESULT_MDC, r1
	mov r4, mdl
	mov r5, mdh
	rets
	.endm

	kernel mul, mul r12, r14
	kernel mulu, mulu r12, r14
	kernel div, div r14
	kernel divu, divu r14
	kernel divl, divl r14
	kernel divlu, divlu r14

// MDC keeps the state of the interrupted instruction. A write of MDL or MDH changes it, so MDC is the last one.
	.macro save_multiplier
	push r1
	push mdc
	push mdh
	push mdl
	mov r1, #0
	mov mdc, r1
	.endm

	.macro restore_multiplier
	pop mdl
	pop mdh
	pop mdc
	pop r1
	.endm

	.globl _handle_request
_handle_request:
	push r1
	mov r1, psw
	mov RESULT_HANDLER_PSW, r1
	pop r1
	save_multiplier
	mov r1, #HANDLER_FACTOR
	mulu r1, r1
	restore_multiplier
	reti

// The second request arrives around the multiplication of this handler.
	.globl _handle_request_and_nest, _nested_entry
_handle_request_and_nest:
	push r1
	mov r1, psw
	mov RESULT_HANDLER_PSW, r1
	pop r1
	save_multiplier
	push r2
	mov r2, #HANDLER_FACTOR
	mov r1, NESTED_ENTRY
	bset IRQ_REQUEST_BIT(GPT_T3_IRQ)
	jmpi cc_uc, [r1]
	.rept MAX_GAP
	nop
	.endr
_nested_entry:
	mulu r2, r2
	nop
	mov r1, mdl
	mov RESULT_NESTED_LOW, r1
	mov r1, mdh
	mov RESULT_NESTED_HIGH, r1
	pop r2
	restore_multiplier
	reti

	.globl _handle_nested_request
_handle_nested_request:
	push r1
	mov r1, psw
	mov RESULT_NESTED_PSW, r1
	pop r1
	save_multiplier
	mov r1, #NESTED_FACTOR
	mul r1, r1
	restore_multiplier
	reti

// uint16_t return_to_NAME(uint16_t destination, uint16_t source, uint16_t current_psw, uint16_t saved_psw):
// RETI to an instruction that is not a multiplication. Returns the destination.
	.macro return_case name, instruction:vararg
	.globl _return_to_\name
_return_to_\name:
	mov r4, r12
	mov r1, #seg(.Ltarget_\name)
	mov r2, #sof(.Ltarget_\name)
	push r15
	push r1
	push r2
	mov r3, psw
	mov psw, r14
	nop
	reti
.Ltarget_\name:
	\instruction
	nop
	mov psw, r3
	rets
	.endm

	return_case add, add r4, r13
	return_case mov, mov r4, r13
	return_case immediate, add r4, #0x1111
