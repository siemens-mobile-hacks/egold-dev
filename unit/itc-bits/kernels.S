#include "irq.h"
#include "kernels.h"
#include "isa/layout.h"

#define T4_CONTROL IRQ_CONTROL(GPT_T4_IRQ)
#define T4_ENABLE_BIT SFR_BIT(T4_CONTROL, 6)
#define T4_GROUP_BIT SFR_BIT(T4_CONTROL, 0)
#define PRIORITY_MASK (ITC_IC_ILVL | ITC_IC_GLVL)

	.text

	.macro change_with_bset
	bset T4_ENABLE_BIT
	bclr T4_ENABLE_BIT
	.endm

	.macro change_with_bfldl
	bfldl SFR_REG(T4_CONTROL), #PRIORITY_MASK, #ITC_IC_ILVL
	bfldl SFR_REG(T4_CONTROL), #PRIORITY_MASK, #ITC_IC_GLVL
	.endm

	.macro change_with_bmov
	bmov T4_GROUP_BIT, T4_ENABLE_BIT
	bmovn T4_GROUP_BIT, T4_ENABLE_BIT
	.endm

	.macro change_with_or
	or T4_CONTROL, r2
	nop
	.endm

// void write_NAME(uint16_t gap): starts T4 and changes its interrupt control register again and again, until long after
// the overflow.
	.macro kernel name
	.globl _write_\name
_write_\name:
	mov r3, #sof(.Lentry_\name)
	shl r12, #1
	sub r3, r12
	mov r1, #-TIMER_TICKS
	mov GPT_T4, r1
	mov r1, #ITC_IC_IE
	mov T4_CONTROL, r1
	mov r2, #ITC_IC_IE
	mov r1, #GPT_T4CON_T4R
	mov GPT_T4CON, r1
	jmpi cc_uc, [r3]
	.rept MAX_GAP
	nop
	.endr
.Lentry_\name:
	.rept REPEATS
	change_with_\name
	.endr
	rets
	.endm

	kernel bset
	kernel bfldl
	kernel bmov
	kernel or
