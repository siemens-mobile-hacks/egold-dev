#include "access.h"
#include "egold.h"

	.text

// uint16_t mdl_*(uint8_t operand): executes a byte instruction on MDL = 0x1234 and returns the word.
	.macro mdl_case name, instruction:vararg
	.globl _mdl_\name
_mdl_\name:
	mov r4, r12
	mov mdl, #0x1234
	\instruction
	mov r4, CORE_MDL
	rets
	.endm

	mdl_case movb_register, movb CORE_MDL, rl4
	mdl_case movb_immediate, movb mdl, #0x56
	mdl_case orb_immediate, orb mdl, #0x03

// uint16_t read_odd_*(void): reads a word from the odd address of a direct operand.
	.macro read_odd_case name, address
	.globl _read_odd_\name
_read_odd_\name:
	mov r5, #0
	exts r5, #1
	mov r4, \address
	nop
	rets
	.endm

	read_odd_case timer, GPT_T2 + 1
	read_odd_case internal_ram, INTERNAL_RAM + 1
