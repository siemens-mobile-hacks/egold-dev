#include "irq.h"
#include "kernels.h"

	.text

// uint16_t delay_NAME(void): returns the number of the instructions between the action and the interrupt.
	.macro begin_case name
	.globl _delay_\name
_delay_\name:
	mov r4, #0
	mov r5, #0
	.endm

	.macro end_case
	.rept 16
	add r4, #1
	.endr
	mov r4, r5
	rets
	.endm

	.macro delay_case name, action:vararg
	begin_case \name
	\action
	end_case
	.endm

	.macro return_case name
	begin_case \name
	mov r1, #PSW_ENABLED
	mov r2, #seg(.Lreturn_\name)
	mov r3, #sof(.Lreturn_\name)
	push r1
	push r2
	push r3
	reti
.Lreturn_\name:
	end_case
	.endm

	delay_case request, bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	delay_case node, bset SFR_BIT(IRQ_CONTROL(GPT_T4_IRQ), 6)
	delay_case enable, bset SFR_BIT(CORE_PSW, 11)
	delay_case enable_by_move, mov psw, #PSW_ENABLED
	delay_case level, bfldh psw, #0xF0, #0
	delay_case level_by_move, mov psw, #PSW_ENABLED
	return_case return

// uint16_t cancel_ACTION_GAP(void): cancels the request GAP instructions after it.
// Returns 1 when the interrupt comes anyway.
	.macro cancel_case name, gap, action:vararg
	.globl _cancel_\name\()_\gap
_cancel_\name\()_\gap:
	mov r5, #0
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	.rept \gap
	nop
	.endr
	\action
	.rept 8
	nop
	.endr
	mov r4, r5
	rets
	.endm

	.macro cancel_in_atomic
	atomic #2
	bclr SFR_BIT(CORE_PSW, 11)
	nop
	.endm

	.irp gap, 0, 1, 2, 3, 4
	cancel_case ien, \gap, bclr SFR_BIT(CORE_PSW, 11)
	cancel_case ie, \gap, bclr SFR_BIT(IRQ_CONTROL(GPT_T4_IRQ), 6)
	cancel_case ir, \gap, bclr IRQ_REQUEST_BIT(GPT_T4_IRQ)
	cancel_case level, \gap, bfldh psw, #0xF0, #0xF0
	cancel_case atomic, \gap, cancel_in_atomic
	.endr

	.globl _handle_cancelled
_handle_cancelled:
	mov r5, #1
	reti

	.globl _handle_request
_handle_request:
	mov r5, r4
	reti

// uint16_t NAME(void): waits for a stack overflow trap in a jump to itself.
// Returns the distance between the jump and the address on the stack.
	.globl _wait_after_request
_wait_after_request:
	mov r5, #CORE_TFR_STKOF
	mov CORE_TFR, r5
.Lwait_after_request:
	jmpr cc_uc, .Lwait_after_request
	sub r4, #sof(.Lwait_after_request)
	rets

	.globl _wait_after_sp_change
_wait_after_sp_change:
	mov r12, sp
	mov r5, sp
	mov stkov, r5
	nop
	nop
	mov r5, #2
	sub CORE_SP, r5
.Lwait_after_sp_change:
	jmpr cc_uc, .Lwait_after_sp_change
	mov sp, r12
	nop
	nop
	sub r4, #sof(.Lwait_after_sp_change)
	rets

// Returns behind the jump with its address in R4.
	.globl _handle_overflow
_handle_overflow:
	mov stkov, #LOWEST_STKOV
	bclr SFR_BIT(CORE_TFR, 14)
	pop r4
	mov r5, r4
	add r5, #2
	push r5
	reti
