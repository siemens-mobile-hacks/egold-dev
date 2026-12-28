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

// uint16_t odd_INSTRUCTION_MEMORY(void): executes an instruction on the word at an odd address.
// CMPI1 returns the flags, the others return R4.
	.macro odd_case memory, address
	.globl _odd_add_\memory, _odd_cmpi_\memory, _odd_scxt_\memory, _odd_movbz_\memory, _odd_movbs_\memory
_odd_add_\memory:
	mov r5, r12
	exts #seg(\address), #1
	add sof(\address + 1), r5
	nop
	nop
	rets
_odd_cmpi_\memory:
	mov r4, #0x1234
	exts #seg(\address), #1
	cmpi1 r4, sof(\address + 1)
	mov r4, psw
	and r4, #0x1F
	rets
_odd_scxt_\memory:
	exts #seg(\address), #1
	scxt r4, sof(\address + 1)
	nop
	nop
	pop r5
	rets
_odd_movbz_\memory:
	mov r5, #0x80
	exts #seg(\address), #1
	movbz sof(\address + 1), rl5
	nop
	nop
	rets
_odd_movbs_\memory:
	mov r5, #0x80
	exts #seg(\address), #1
	movbs sof(\address + 1), rl5
	nop
	nop
	rets
	.endm

	odd_case external_ram, EXTERNAL_RAM
	odd_case sram, SRAM
	odd_case internal_ram, INTERNAL_RAM
	odd_case xbus_ram, XBUS_RAM
	odd_case mdl, CORE_MDL
	odd_case xadrs4, XBUS_XADRS1_3

// uint16_t rmw_INSTRUCTION_REGISTER_BYTE(void): executes a byte instruction on the memory address of a register.
// Returns the flags.
	.macro rmw_case instruction, name, register
	.globl _rmw_\instruction\()_\name\()_low, _rmw_\instruction\()_\name\()_high
_rmw_\instruction\()_\name\()_low:
	mov r5, #0x0056
	\instruction \register, rl5
	mov r4, psw
	and r4, #0x1F
	rets
_rmw_\instruction\()_\name\()_high:
	mov r5, #0x0056
	\instruction \register + 1, rl5
	mov r4, psw
	and r4, #0x1F
	rets
	.endm

	.irp instruction, addb, orb, xorb
	rmw_case \instruction, mdl, CORE_MDL
	rmw_case \instruction, capture, GPT_CAPREL
	rmw_case \instruction, xadrs4, XBUS_XADRS1_3
	.endr

// uint16_t copy_word(uint16_t from, uint16_t to, uint16_t page): MOV [Rn], [Rm+], DPP2 selects the page.
// Returns the source pointer after the instruction.
	.globl _copy_word
_copy_word:
	mov r5, dpp2
	mov r4, r12
	mov dpp2, r14
	nop
	nop
	mov [r13], [r4+]
	nop
	nop
	mov dpp2, r5
	nop
	nop
	rets

// The handler of the copies works with any DPP2.
	.globl _handle_copy_trap
_handle_copy_trap:
	push r4
	mov r4, CORE_TFR
	mov COPY_FLAGS, r4
	mov r4, #0
	mov CORE_TFR, r4
	pop r4
	reti
