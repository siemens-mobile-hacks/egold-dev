#include "irq.h"
#include "nested.h"

	.text

// void count_between_requests(void): R4 counts instructions, the pending requests store it in turn.
	.globl _count_between_requests
_count_between_requests:
	mov r4, #0
	bset SFR_BIT(CORE_PSW, 11)
	.rept 32
	add r4, #1
	.endr
	bclr SFR_BIT(CORE_PSW, 11)
	nop
	nop
	rets

// void store_count(void): interrupt handler of count_between_requests().
	.globl _store_count
_store_count:
	mov [-r0], r5
	extp #pag(_entry_count), #1
	mov r5, pof(_entry_count)
	shl r5, #1
	add r5, #pof(_entry_values)
	extp #pag(_entry_values), #1
	mov [r5], r4
	extp #pag(_entry_count), #1
	mov r5, pof(_entry_count)
	add r5, #1
	extp #pag(_entry_count), #1
	mov pof(_entry_count), r5
	mov r5, [r0+]
	reti

// uint16_t raise_and_stamp(void): raises the request and returns T6 from before it.
	.globl _raise_and_stamp
_raise_and_stamp:
	mov r4, GPT_T6
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	.rept 12
	nop
	.endr
	rets

// void store_stamp(void): interrupt handler of raise_and_stamp().
	.globl _store_stamp
_store_stamp:
	mov [-r0], r5
	mov r5, GPT_T6
	extp #pag(_entry_stamp), #1
	mov pof(_entry_stamp), r5
	mov r5, [r0+]
	reti

// uint16_t raise_and_disable(void): clears IEN right after the request.
	.globl _raise_and_disable
_raise_and_disable:
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	bclr SFR_BIT(CORE_PSW, 11)
	.rept 8
	nop
	.endr
	rets
