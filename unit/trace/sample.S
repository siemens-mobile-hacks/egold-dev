#include "egold.h"
#include "trace.h"

	.text

// void trace_sample(void): interrupt handler of T4, records the interrupted state once.
	.globl _trace_sample
_trace_sample:
	mov [-r0], r4
	mov [-r0], r5
	mov r5, #0
	mov GPT_T4CON, r5
	pop r4
	pop r5
	mov TRACE_IP, r4
	mov TRACE_CSP, r5
	pop r4
	mov TRACE_PSW, r4
	mov r4, CORE_SP
	mov TRACE_SP, r4
	mov r4, TRACE_PSW
	push r4
	push r5
	mov r4, TRACE_IP
	push r4
	mov r5, [r0+]
	mov r4, [r0+]
	reti

// void trace_hang(void): stops at the step 2 in an endless loop.
	.globl _trace_hang, _trace_hang_loop
_trace_hang:
	mov r4, #1
	mov TRACE_STEP, r4
	mov r4, #2
	mov TRACE_STEP, r4
_trace_hang_loop:
	jmpr cc_uc, _trace_hang_loop
	mov r4, #3
	mov TRACE_STEP, r4
	rets
