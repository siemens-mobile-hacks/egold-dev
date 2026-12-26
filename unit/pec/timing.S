#include "irq.h"
#include "timing.h"

	.text

// uint16_t time_requests(void): raises TIMED_REQUESTS requests of T4 and returns the ticks of T6.
	.globl _time_requests
_time_requests:
	mov r5, GPT_T6
	.rept TIMED_REQUESTS
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	.rept 12
	nop
	.endr
	.endr
	mov r4, GPT_T6
	sub r4, r5
	rets
