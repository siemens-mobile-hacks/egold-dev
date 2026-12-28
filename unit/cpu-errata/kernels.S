#include "irq.h"
#include "isa/layout.h"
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

// uint16_t lock_NAME(void): returns the number of the instructions
// between the end of a sequence of two and the interrupt.
	.macro lock name, extension, first:vararg
	.globl _lock_\name
_lock_\name:
	mov r1, #1
	mov r4, #0
	mov r5, #0xFF
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	nop
	nop
	\extension #2
	\first
	.endm

	.macro end_lock
	.rept 8
	add r4, #1
	.endr
	mov r4, r5
	rets
	.endm

	.macro jump_to_next
	jb r1.0, 1f
1:
	.endm

	lock no_jump, atomic, nop
	nop
	end_lock
	lock first_jump, atomic, jump_to_next
	nop
	end_lock
	lock last_jump, atomic, nop
	jump_to_next
	end_lock
	lock both_jumps, atomic, jump_to_next
	jump_to_next
	end_lock
	lock last_jump_extr, extr, nop
	jump_to_next
	end_lock

// uint16_t lock_JUMP_POSITION(void): like lock_NAME for the other jumps that CR107092 names.
	.macro lock_jump name, leading, trailing, pushed, jump:vararg
	.globl _lock_\name
_lock_\name:
	mov r1, #1
	mov r3, #sof(.Ljumped_\name)
	mov r4, #0
	mov r5, #0xFF
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	nop
	nop
	atomic #2
	.rept \leading
	nop
	.endr
	\jump
.Ljumped_\name:
	.rept \trailing
	nop
	.endr
	.rept 8
	add r4, #1
	.endr
	.rept \pushed
	pop r3
	.endr
	mov r4, r5
	rets
	.endm

	lock_jump jbc_first, 0, 1, 0, jbc r1.0, .Ljumped_jbc_first
	lock_jump jbc_last, 1, 0, 0, jbc r1.0, .Ljumped_jbc_last
	lock_jump jnbs_first, 0, 1, 0, jnbs r1.1, .Ljumped_jnbs_first
	lock_jump jnbs_last, 1, 0, 0, jnbs r1.1, .Ljumped_jnbs_last
	lock_jump calla_first, 0, 1, 1, calla cc_uc, cof(.Ljumped_calla_first)
	lock_jump calla_last, 1, 0, 1, calla cc_uc, cof(.Ljumped_calla_last)
	lock_jump calli_first, 0, 1, 1, calli cc_uc, [r3]
	lock_jump calli_last, 1, 0, 1, calli cc_uc, [r3]

	.globl _lock_many_jumps
_lock_many_jumps:
	mov r1, #1
	mov r4, #0
	mov r5, #0xFF
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	nop
	nop
	atomic #2
	.rept 100
	jump_to_next
	.endr
	nop
	end_lock

	.globl _handle_lock
_handle_lock:
	mov r5, r4
	reti

// uint32_t boundary_SERVICE_EXTENSION(void): a service comes between a taken jump at the end of a sequence and
// its target. The low word is what the target reads, the high word is R4 at the service: BEFORE_TARGET, or 0 without
// a service.
	.macro request_nothing
	.endm

	.macro request_interrupt
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	nop
	nop
	.endm

	.macro request_trap
	bset SFR_BIT(CORE_TFR, 14)
	nop
	.endm

	.macro read_memory
	mov r4, SCRATCH
	nop
	.endm

	.macro read_special
	.byte 0xEC, SFR_REG(ITC_IC34)
	pop r4
	.endm

	.macro boundary service, name, read, extension:vararg
	.globl _boundary_\service\()_\name
_boundary_\service\()_\name:
	mov r1, #1
	mov r4, #BEFORE_TARGET
	mov r5, #0
	request_\service
	\extension
	nop
	jb r1.0, .Lboundary_\service\()_\name
.Lboundary_\service\()_\name:
	\read
	nop
	nop
	rets
	.endm

	.irp service, nothing, interrupt, trap
	boundary \service, extp, read_memory, extp #OTHER_PAGE, #2
	boundary \service, exts, read_memory, exts #OTHER_SEGMENT, #2
	boundary \service, extr, read_special, extr #2
	.endr

	.globl _handle_overflow_request
_handle_overflow_request:
	mov r5, r4
	bclr SFR_BIT(CORE_TFR, 14)
	reti

// uint16_t extend_interrupted(void): an interrupt comes between a taken jump at the end of EXTP and its target.
// Returns SCRATCH read by the first instruction of the handler.
	.globl _extend_interrupted
_extend_interrupted:
	mov r1, #1
	mov r5, #0
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	nop
	nop
	extp #OTHER_PAGE, #2
	nop
	jb r1.0, .Ltarget_interrupted
.Ltarget_interrupted:
	nop
	nop
	mov r4, r5
	rets

	.globl _handle_with_read
_handle_with_read:
	mov r5, SCRATCH
	reti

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
