#include "irq.h"
#include "kernels.h"

	.text

// uint32_t divide_GAP(uint32_t dividend, uint16_t divisor): requests an interrupt GAP instructions before the division.
	.macro divide gap
	.globl _divide_\gap
_divide_\gap:
	mov mdl, r12
	mov mdh, r13
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	.rept \gap
	nop
	.endr
	divl r14
	nop
	mov r4, mdl
	mov r5, mdh
	rets
	.endm

	.irp gap, 0, 1, 2, 3, 4, 5
	divide \gap
	.endr

// Divides FFFFFFFF by 3: other signs and other flags than the interrupted division.
	.globl _handle_with_division
_handle_with_division:
	push r1
	mov r1, mdc
	push mdc
	push mdl
	push mdh
	mov SAVED_MDC, r1
	mov r1, #0
	mov mdc, r1
	mov r1, #0xFFFF
	mov mdl, r1
	mov mdh, r1
	mov r1, #3
	divl r1
	nop
	pop mdh
	pop mdl
	pop mdc
	pop r1
	reti

// uint16_t flags_GAP(uint32_t dividend, uint16_t divisor): PSW after a MOV from MDL, which keeps V.
	.macro flags gap
	.globl _flags_\gap
_flags_\gap:
	mov mdl, r12
	mov mdh, r13
	divl r14
	.rept \gap
	nop
	.endr
	mov SCRATCH, mdl
	mov r4, psw
	rets
	.endm

	flags 0
	flags 1

// uint16_t bit_NAME(void): 1 when the jump is taken. The bit is FD00.5.
	.macro bit_jump name, jump:vararg
	.globl _bit_\name
_bit_\name:
	\jump, .Ltaken_\name
	mov r4, #0
	rets
.Ltaken_\name:
	mov r4, #1
	rets
	.endm

	bit_jump jbc, jbc 5
	bit_jump jnbs, jnbs 5

// uint16_t extend_NAME(void): reads SCRATCH in the first instruction after a sequence with a jump.
	.macro extend name, condition, jump:vararg
	.globl _extend_\name
_extend_\name:
	mov r5, #\condition
	cmp r5, #1
	extp #OTHER_PAGE, #1
	\jump, .Ltarget_\name
	mov r4, SCRATCH
	rets
	nop
.Ltarget_\name:
	mov r4, SCRATCH
	rets
	.endm

	extend jb_taken, 1, jb r5.0
	extend jb_not_taken, 0, jb r5.0
	extend jnb_taken, 0, jnb r5.0
	extend jmpr_taken, 1, jmpr cc_eq
	extend jmpr_always, 1, jmpr cc_uc

// uint16_t trap_NAME_GAP(void): a software trap right after a change of PSW or SP, together with a request.
// Returns the number of the instructions that run after the trap.
	.macro trap_case name, gap, before:vararg
	.globl _trap_\name\()_\gap
_trap_\name\()_\gap:
	mov r5, sp
	mov r4, #0
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	.rept \gap
	nop
	.endr
	\before
	trap #TEST_TRAP
	add r4, #1
	add r4, #1
	add r4, #1
	add r4, #1
	rets
	.endm

	.irp gap, 0, 1, 2, 3, 4, 5
	trap_case psw, \gap, add r5, #1
	trap_case sp, \gap, mov sp, r5
	.endr

// uint16_t count_after_request(void): returns the number of the instructions that run after the request.
	.globl _count_after_request
_count_after_request:
	mov r4, #0
	bset IRQ_REQUEST_BIT(GPT_CAPREL_IRQ)
	.rept COUNTED_INSTRUCTIONS
	add r4, #1
	.endr
	rets

// uint16_t loop_NAME(void): returns the number of the passes.
// The instruction after a jump that is not taken is also the target of another jump.
	.macro jump_loop name, first, second
	.globl _loop_\name
_loop_\name:
	mov r4, #0
	mov r3, #0
	mov r5, #LOOPS
.Lloop_\name:
	mov r2, r3
	and r2, #1
	\first
	\second
.Ltarget_\name:
	add r4, #0x0100
	add r3, #1
	sub r4, #0x00FF
	sub r5, #1
	jmpr cc_nz, .Lloop_\name
	rets
.Lwrong_\name:
	mov r4, #0xFFFF
	rets
	.endm

	jump_loop jmpr, "jmpr cc_nz, .Ltarget_jmpr", "jmpr cc_n, .Lwrong_jmpr"
	jump_loop jb, "jb r2.0, .Ltarget_jb", "jmpr cc_n, .Lwrong_jb"
	jump_loop jmpa, "jmpa cc_nz, cof(.Ltarget_jmpa)", "jmpa cc_n, cof(.Lwrong_jmpa)"

// uint16_t loop_call(void): the jump that is not taken runs in a subroutine.
	.globl _loop_call
_loop_call:
	mov r4, #0
	mov r5, #LOOPS
.Lnext_call:
	callr .Lcalled
	sub r5, #1
	jmpr cc_nz, .Lnext_call
	rets
.Lcalled:
	cmp r5, #0
	jmpr cc_z, .Lwrong_call
	add r4, #0x0001
	cmp r5, #0
	jmpr cc_n, .Lwrong_call
	ret
.Lwrong_call:
	mov r4, #0xFFFF
	ret
