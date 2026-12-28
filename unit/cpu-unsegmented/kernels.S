#include "egold.h"
#include "irq.h"
#include "kernels.h"

	.text

	.macro set_syscon register
	mov CORE_SYSCON, \register
	nop
	nop
	nop
	.endm

	.macro store_sp address
	mov r1, sp
	mov \address, r1
	.endm

// uint16_t fetch_segment_N(uint16_t syscon): the mark of the copy that runs after a jump without segmentation.
// JMPR only empties the pipeline, all copies have the same code.
	.macro fetch name, mark
	.globl _\name
_\name:
	mov r2, CORE_SYSCON
	set_syscon r12
	jmpr cc_uc, .Ltarget_\name
	nop
	nop
.Ltarget_\name:
	mov r4, #\mark
	set_syscon r2
	rets
	.endm

	fetch fetch_segment_0, MARK_SEGMENT_0
	fetch fetch_segment_1, MARK_SEGMENT_1

// uint16_t fetch_source(uint16_t syscon): like fetch_segment_N, but every copy gets its own mark at fetched_mark.
	.globl _fetch_source, _fetched_mark, _fetch_source_end
_fetch_source:
	mov r2, CORE_SYSCON
	set_syscon r12
	jmpr cc_uc, .Ltarget_source
	nop
	nop
.Ltarget_source:
	.byte 0xE6, 0xF4
_fetched_mark:
	.word 0
	set_syscon r2
	rets
_fetch_source_end:

// void run_sequence(uint16_t syscon): the instructions that change the segment, without segmentation.
	.globl _run_sequence
_run_sequence:
	mov r2, CORE_SYSCON
	mov r5, #0
	store_sp RESULT_START_SP
	set_syscon r12
	mov r1, csp
	mov RESULT_CSP, r1

	jmpa cc_uc, .Lafter_jmpa - _run_sequence + SEQUENCE_OFFSET
	nop
.Lafter_jmpa:
	callr .Lcallr

	mov r1, #.Lafter_calls - _run_sequence + SEQUENCE_OFFSET
	mov RESULT_CALLS_EXPECTED_IP, r1
	calls OTHER_SEGMENT, .Lcalls - _run_sequence + SEQUENCE_OFFSET
.Lafter_calls:
	jmps OTHER_SEGMENT, .Lafter_jmps - _run_sequence + SEQUENCE_OFFSET
	nop
.Lafter_jmps:
	mov r1, #.Lafter_trap - _run_sequence + SEQUENCE_OFFSET
	mov RESULT_TRAP_EXPECTED_IP, r1
	bset SFR_BIT(CORE_PSW, 6)
	trap #TEST_TRAP
.Lafter_trap:
	bclr SFR_BIT(CORE_PSW, 6)
	bset SFR_BIT(CORE_PSW, 11)
	bset IRQ_REQUEST_BIT(GPT_CAPREL_IRQ)
	nop
	nop
	nop
	nop
	bclr SFR_BIT(CORE_PSW, 11)
	nop
	nop
	mov RESULT_HANDLER_RUNS, r5
	mov r1, csp
	mov RESULT_END_CSP, r1
	store_sp RESULT_END_SP
	set_syscon r2
	rets

.Lcallr:
	store_sp RESULT_CALLR_SP
	ret

.Lcalls:
	store_sp RESULT_CALLS_SP
	pop r1
	pop r3
	push r3
	push r1
	mov RESULT_CALLS_IP, r1
	mov RESULT_CALLS_CSP, r3
	rets

// The first run handles the trap, the second one the interrupt.
	.globl _handle_trap
_handle_trap:
	add r5, #1
	cmp r5, #1
	jmpr cc_ne, .Lhandled
	store_sp RESULT_TRAP_SP
	pop r1
	pop r3
	push r3
	push r1
	mov RESULT_TRAP_IP, r1
	mov RESULT_TRAP_PSW, r3
.Lhandled:
	reti
	.globl _kernels_end
_kernels_end:
