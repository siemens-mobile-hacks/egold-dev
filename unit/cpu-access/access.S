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
