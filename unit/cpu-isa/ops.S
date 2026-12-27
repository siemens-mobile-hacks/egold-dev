#include "irq.h"

	.text

// uint32_t isa_*(uint16_t destination, uint16_t source, uint16_t flags): the result and PSW in the high word.
	.macro isa_begin name
	.globl _isa_\name
_isa_\name:
	mov r4, r12
	mov r5, r13
	mov CORE_PSW, r14
	nop
	.endm

	.macro isa_end
	mov r5, CORE_PSW
	rets
	.endm

	.macro isa_case name, instruction:vararg
	isa_begin \name
	\instruction
	isa_end
	.endm

	isa_case add, add r4, r5
	isa_case addc, addc r4, r5
	isa_case sub, sub r4, r5
	isa_case subc, subc r4, r5
	isa_case cmp, cmp r4, r5
	isa_case addb, addb rl4, rl5
	isa_case addcb, addcb rl4, rl5
	isa_case subb, subb rl4, rl5
	isa_case subcb, subcb rl4, rl5
	isa_case cmpb, cmpb rl4, rl5
	isa_case and, and r4, r5
	isa_case andb, andb rl4, rl5
	isa_case or, or r4, r5
	isa_case orb, orb rl4, rl5
	isa_case xor, xor r4, r5
	isa_case xorb, xorb rl4, rl5
	isa_case neg, neg r4
	isa_case negb, negb rl4
	isa_case cpl, cpl r4
	isa_case cplb, cplb rl4
	isa_case shl, shl r4, r5
	isa_case shr, shr r4, r5
	isa_case ashr, ashr r4, r5
	isa_case rol, rol r4, r5
	isa_case ror, ror r4, r5
	isa_case prior, prior r4, r5
	isa_case cmpi1, cmpi1 r4, #5
	isa_case cmpi2, cmpi2 r4, #5
	isa_case cmpd1, cmpd1 r4, #5
	isa_case cmpd2, cmpd2 r4, #5
	isa_case mov, mov r4, r5
	isa_case movb, movb rl4, rl5
	isa_case movbs, movbs r4, rl5
	isa_case movbz, movbz r4, rl5
	isa_case band, band r4.4, r5.9
	isa_case bor, bor r4.4, r5.9
	isa_case bxor, bxor r4.4, r5.9
	isa_case bcmp, bcmp r4.4, r5.9
	isa_case bset, bset r4.4
	isa_case bclr, bclr r4.4
	isa_case bmov, bmov r4.4, r5.9
	isa_case bmovn, bmovn r4.4, r5.9
	isa_case bfldl, bfldl r4, #0x3c, #0x14
	isa_case bfldh, bfldh r4, #0x3c, #0x14
	isa_case bfldh_zero, bfldh r4, #0x3c, #0
	isa_case nop, nop

	isa_begin push_pop
	push r5
	mov CORE_PSW, r14
	pop r4
	isa_end

// uint32_t isa_*(uint32_t dividend, uint16_t operand, uint16_t flags): MD, _isa_flags is PSW.
	.macro isa_divide name
	.globl _isa_\name
_isa_\name:
	mov CORE_MDL, r12
	mov CORE_MDH, r13
	mov CORE_PSW, r15
	nop
	\name r14
	callr .Lsave_md
	rets
	.endm

	.macro isa_multiply name
	.globl _isa_\name
_isa_\name:
	mov CORE_PSW, r15
	nop
	\name r12, r14
	callr .Lsave_md
	rets
	.endm

	isa_multiply mul
	isa_multiply mulu
	isa_divide div
	isa_divide divu
	isa_divide divl
	isa_divide divlu

.Lsave_md:
	mov r4, CORE_PSW
	extp #pag(_isa_flags), #1
	mov pof(_isa_flags), r4
	mov r4, CORE_MDL
	mov r5, CORE_MDH
	ret

// uint16_t isa_cc_*(uint16_t flags): 1 when the jump is taken.
	.macro isa_condition name
	.globl _isa_cc_\name
_isa_cc_\name:
	mov r4, #1
	mov CORE_PSW, r12
	nop
	jmpr cc_\name, .Ltaken_\name
	mov r4, #0
.Ltaken_\name:
	rets
	.endm

	isa_condition uc
	isa_condition z
	isa_condition nz
	isa_condition v
	isa_condition nv
	isa_condition n
	isa_condition nn
	isa_condition c
	isa_condition nc
	isa_condition sgt
	isa_condition sle
	isa_condition slt
	isa_condition sge
	isa_condition ugt
	isa_condition ule
	isa_condition net

// uint32_t isa_interrupted_*(uint32_t dividend, uint16_t divisor): a request arrives around DIVLU.
	.macro interrupted_division delay
	.globl _isa_interrupted_\delay
_isa_interrupted_\delay:
	mov mdl, r12
	mov mdh, r13
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	.rept \delay
	nop
	.endr
	divlu r14
	mov r4, CORE_MDL
	mov r5, CORE_MDH
	rets
	.endm

	interrupted_division 0
	interrupted_division 1
	interrupted_division 2
	interrupted_division 3
	interrupted_division 4

// The handler uses the multiplier itself. A write of MDL or MDH changes MDC, so MDC is the last one.
	.globl _isa_divide_interrupt
_isa_divide_interrupt:
	mov [-r0], r4
	mov r4, CORE_PSW
	extp #pag(_isa_interrupt_psw), #1
	mov pof(_isa_interrupt_psw), r4
	push mdc
	push mdh
	push mdl
	mov mdc, #0
	mov r4, #0x1234
	mulu r4, r4
	pop mdl
	pop mdh
	pop mdc
	mov r4, [r0+]
	reti
