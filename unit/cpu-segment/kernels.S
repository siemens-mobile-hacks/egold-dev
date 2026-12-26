#include "egold.h"
#include "irq.h"
#include "kernels.h"

	.text

	.macro store address, value
	mov r1, #\value
	mov \address, r1
	.endm

// Each kernel exists 2 times and is copied to the start of the segments on both sides of the boundary.
// The marks tell which copy runs.
	.macro kernel_start name, mark
	.globl _\name
_\name:
	store RESULT_START, \mark
	mov r1, csp
	mov RESULT_CSP, r1
	.endm

	.macro kernel_jmpr name, mark
	kernel_start \name, \mark
	jmpr cc_uc, .Ltarget_\name
	nop
	nop
.Ltarget_\name:
	store RESULT_TARGET, \mark
	rets
	.endm

	.macro kernel_jmpa name, mark
	kernel_start \name, \mark
	jmpa cc_uc, .Ltarget_\name - _\name
	nop
	nop
.Ltarget_\name:
	store RESULT_TARGET, \mark
	rets
	.endm

	.macro kernel_callr name, mark
	kernel_start \name, \mark
	callr .Ltarget_\name
	store RESULT_RETURN, \mark
	rets
.Ltarget_\name:
	store RESULT_TARGET, \mark
	ret
	.endm

	.macro kernel_calla name, mark
	kernel_start \name, \mark
	calla cc_uc, .Ltarget_\name - _\name
	store RESULT_RETURN, \mark
	rets
.Ltarget_\name:
	store RESULT_TARGET, \mark
	ret
	.endm

	.macro kernel_calls name, mark
	kernel_start \name, \mark
	store RESULT_EXPECTED_IP, .Lreturn_\name - _\name
	calls seg(_check_calls), sof(_check_calls)
.Lreturn_\name:
	store RESULT_RETURN, \mark
	rets
	.endm

	.macro kernel_trap name, mark
	kernel_start \name, \mark
	store RESULT_EXPECTED_IP, .Lreturn_\name - _\name
	trap #TEST_TRAP
.Lreturn_\name:
	store RESULT_RETURN, \mark
	rets
	.endm

	.macro kernel_interrupt name, mark
	kernel_start \name, \mark
	bset IRQ_REQUEST_BIT(GPT_CAPREL_IRQ)
	.rept 4
	nop
	.endr
	store RESULT_RETURN, \mark
	rets
	.endm

	.macro kernel_pair kind
	kernel_\kind \kind\()_old, MARK_OLD_SEGMENT
	kernel_\kind \kind\()_new, MARK_NEW_SEGMENT
	.endm

	kernel_pair jmpr
	kernel_pair jmpa
	kernel_pair callr
	kernel_pair calla
	kernel_pair calls
	kernel_pair trap
	kernel_pair interrupt
	.globl _kernels_end
_kernels_end:

// The return address may be wrong, so the kernel returns to the expected one.
	.globl _check_calls
_check_calls:
	pop r1
	pop r2
	mov RESULT_PUSHED_IP, r1
	mov RESULT_PUSHED_CSP, r2
	push r2
	mov r1, RESULT_EXPECTED_IP
	push r1
	rets

	.globl _handle_trap
_handle_trap:
	mov SAVED_R1, r1
	mov SAVED_R2, r2
	pop r1
	pop r2
	mov RESULT_PUSHED_IP, r1
	mov RESULT_PUSHED_CSP, r2
	push r2
	push r1
	mov r1, SAVED_R1
	mov r2, SAVED_R2
	reti
