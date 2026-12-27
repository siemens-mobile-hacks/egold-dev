#include "irq.h"
#include "kernels.h"

	.text

// void interrupt_at_limit(uint16_t depth): an interrupt while SP is DEPTH bytes above STKOV.
	.globl _interrupt_at_limit, _interrupt_at_limit_end
_interrupt_at_limit:
	mov r5, CORE_STKOV
	mov r1, #ENTRY_LOG
	mov r4, sp
	sub r4, r12
	mov CORE_STKOV, r4
	nop
	nop
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	.rept 8
	nop
	.endr
	mov CORE_STKOV, r5
	nop
_interrupt_at_limit_end:
	rets

// The handler lowers STKOV first, so its own stack accesses call no trap.
	.macro log_entry number
	mov r2, #LOWEST_STKOV
	mov CORE_STKOV, r2
	nop
	nop
	mov r2, #\number
	mov [r1], r2
	add r1, #2
	pop r2
	push r2
	mov [r1], r2
	add r1, #2
	.endm

	.globl _handle_interrupt_entry, _handle_overflow_entry
_handle_interrupt_entry:
	log_entry ENTRY_INTERRUPT
	reti
_handle_overflow_entry:
	log_entry ENTRY_OVERFLOW
	bclr SFR_BIT(CORE_TFR, 14)
	reti
