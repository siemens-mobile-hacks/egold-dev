#include "egold.h"
#include "layout.h"

#define C_CP 0xFB00
#define C_DPP0 0
#define C_DPP1 2
#define C_DPP2 1
#define C_DPP3 3
#define C_STKOV 0xFC00
#define C_STKUN 0xFDFE

// The addresses in the page 3, the internal RAM.
#define STATE (ISA_STATE_ADDRESS - 0xC000)
#define SAVED_SP (STATE + 2 * ISA_STATE_WORDS)

	.text

	.macro load register, index
	mov \register, STATE + 2 * (\index)
	.endm

	.macro save index, register
	mov STATE + 2 * (\index), \register
	.endm

	.macro state_access count
	extp #3, #\count
	.endm

// void isa_execute(void): the write of PSW is the last one, a jump keeps the flags.
	.globl _isa_execute
_isa_execute:
	state_access 4
	mov SAVED_SP, sp
	load mdl, ISA_MDL_INDEX
	load mdh, ISA_MDH_INDEX
	load mdc, ISA_MDC_INDEX
	state_access 4
	load dpp0, ISA_DPP0_INDEX
	load dpp1, ISA_DPP0_INDEX + 1
	load dpp2, ISA_DPP0_INDEX + 2
	load dpp3, ISA_DPP0_INDEX + 3
	state_access 3
	load sp, ISA_SP_INDEX
	load cp, ISA_CP_INDEX
	load psw, ISA_PSW_INDEX
	nop
	nop
	jmps ISA_CODE_SEGMENT, 0

// The registers of the case are in the internal RAM, so only the special registers need a copy.
// No instruction before the restore of CP may use a register. The path is a value of enum isa_path.
	.macro leave name, path, is_trap
	.globl \name
\name:
	state_access 4
	save ISA_PSW_INDEX, psw
	save ISA_MDC_INDEX, mdc
	save ISA_MDL_INDEX, mdl
	save ISA_MDH_INDEX, mdh
	state_access 4
	save ISA_DPP0_INDEX, dpp0
	save ISA_DPP0_INDEX + 1, dpp1
	save ISA_DPP0_INDEX + 2, dpp2
	save ISA_DPP0_INDEX + 3, dpp3
	state_access 2
	save ISA_SP_INDEX, sp
	save ISA_CP_INDEX, cp
	mov cp, #C_CP
	mov dpp0, #C_DPP0
	mov dpp1, #C_DPP1
	mov dpp2, #C_DPP2
	mov dpp3, #C_DPP3
	mov stkov, #C_STKOV
	mov stkun, #C_STKUN
	nop
	mov r4, CORE_TFR
	mov r5, #\path
	state_access 3
	save ISA_TFR_INDEX, r4
	save ISA_PATH_INDEX, r5
	mov sp, SAVED_SP
	mov r4, #0
	mov CORE_TFR, r4
	mov psw, #0
	nop
	nop
	.if \is_trap
	push r4
	mov r4, #seg(.Lreturn_\name)
	push r4
	mov r4, #sof(.Lreturn_\name)
	push r4
	reti
.Lreturn_\name:
	.endif
	rets
	.endm

	leave _isa_exit, 0, 0
	leave _isa_exit_taken, 1, 0
	leave _isa_handle_class_b, 2, 1
	leave _isa_handle_stack_overflow, 3, 1
	leave _isa_handle_stack_underflow, 4, 1
	leave _isa_handle_trap, 5, 1
