#include "egold.h"

	.text

// The limits of start.S.
	.equ STACK_BOTTOM, 0xfc00
	.equ STACK_TOP, 0xfdfe

// void trap_capture(void): saves the trap state, restores the stack limits and returns to _trap_resume.
	.globl _trap_capture
_trap_capture:
	mov [-r0], r1
	mov [-r0], r2
	mov r1, CORE_TFR
	extp #pag(_trap_flags), #1
	mov pof(_trap_flags), r1
	mov r1, CORE_PSW
	extp #pag(_trap_psw), #1
	mov pof(_trap_psw), r1
	pop r1
	pop r2
	extp #pag(_trap_ip), #1
	mov pof(_trap_ip), r1
	extp #pag(_trap_csp), #1
	mov pof(_trap_csp), r2
	extp #pag(_trap_resume), #2
	mov r1, pof(_trap_resume)
	mov r2, pof(_trap_resume + 2)
	push r2
	push r1
	mov r1, #STACK_BOTTOM
	mov CORE_STKOV, r1
	mov r1, #STACK_TOP
	mov CORE_STKUN, r1
	mov r1, #0
	mov CORE_TFR, r1
	mov r2, [r0+]
	mov r1, [r0+]
	reti

	.macro trap_case name
	.globl _trap_\name
_trap_\name:
	mov r4, #sof(.Lresume_\name)
	mov r5, #seg(.Lresume_\name)
	extp #pag(_trap_resume), #2
	mov pof(_trap_resume), r4
	mov pof(_trap_resume + 2), r5
	.endm

	.macro trap_expected name
	.globl _trap_\name\()_ip
_trap_\name\()_ip:
	.endm

	trap_case software
	trap #0x7f
	trap_expected software
.Lresume_software:
	rets

	trap_case undefined_opcode
	trap_expected undefined_opcode
	.byte 0x8b, 0x00
	nop
	nop
.Lresume_undefined_opcode:
	rets

	trap_case protection_fault
	trap_expected protection_fault
	.byte 0xb5, 0x4a, 0xb5, 0xb4 // EINIT ends with 0xb5
	nop
	nop
.Lresume_protection_fault:
	rets

	trap_case illegal_operand
	mov r4, #0x0201
	extp #0, #1
	mov r5, [r4]
	trap_expected illegal_operand
	nop
	nop
.Lresume_illegal_operand:
	rets

	trap_case illegal_instruction
	mov r4, #sof(.Lodd)
	add r4, #1
	jmpi cc_uc, [r4]
	trap_expected illegal_instruction
.Lodd:
	nop
	nop
.Lresume_illegal_instruction:
	rets

	trap_case stack_overflow
	mov r4, CORE_SP
	mov CORE_STKOV, r4
	nop
	nop
	push r4
	trap_expected stack_overflow
	nop
	nop
.Lresume_stack_overflow:
	pop r4
	rets

	trap_case stack_underflow
	mov r4, CORE_SP
	mov CORE_STKUN, r4
	nop
	nop
	push r4
	pop r4
	pop r5
	trap_expected stack_underflow
	nop
	nop
.Lresume_stack_underflow:
	push r5
	rets

// uint16_t cpu_bank_switch(uint16_t bank): writes R1 of another bank and returns the unchanged own R1.
	.globl _cpu_bank_switch
_cpu_bank_switch:
	push r1
	mov r1, #0x1234
	mov r4, r12
	push cp
	mov cp, r4
	nop
	mov r1, #0x5678
	pop cp
	nop
	nop
	mov r4, r1
	pop r1
	rets

// uint16_t cpu_read_through_dpp2(uint16_t page, uint16_t address): the address is in the range 8000-BFFF.
	.globl _cpu_read_through_dpp2
_cpu_read_through_dpp2:
	push dpp2
	mov CORE_DPP2, r12
	nop
	mov r4, [r13]
	pop dpp2
	nop
	rets
