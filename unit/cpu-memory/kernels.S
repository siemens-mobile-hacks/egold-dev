#include "egold.h"
#include "kernels.h"

	.text

// uint16_t read_after_cp_COUNT(void): R1 that is used COUNT instructions after the write of CP.
	.macro read_after_cp count
	.globl _read_after_cp_\count
_read_after_cp_\count:
	push cp
	mov r1, #OLD_VALUE
	mov cp, #OTHER_BANK
	.rept \count
	nop
	.endr
	mov SCRATCH_WORD, r1
	nop
	pop cp
	nop
	nop
	mov r4, SCRATCH_WORD
	rets
	.endm

// uint16_t read_after_dpp_COUNT(void): the first word of the page in use COUNT instructions after the write of DPP2.
	.macro read_after_dpp count
	.globl _read_after_dpp_\count
_read_after_dpp_\count:
	push dpp2
	mov dpp2, #OLD_PAGE
	nop
	nop
	mov dpp2, #NEW_PAGE
	.rept \count
	nop
	.endr
	mov r4, 0x8000
	pop dpp2
	nop
	nop
	rets
	.endm

// uint16_t read_odd_after_cp(void): the high byte of the first word of the old page.
// The pointer comes from the old bank.
	.globl _read_odd_after_cp
_read_odd_after_cp:
	push dpp2
	push cp
	mov dpp2, #OLD_PAGE
	mov r1, #0x8001
	mov r4, #0
	mov cp, #OTHER_BANK
	mov r4, [r1]
	nop
	nop
	pop cp
	pop dpp2
	nop
	nop
	rets

// uint16_t read_odd_after_dpp(void): the high byte of the first word of the old page of DPP2.
	.globl _read_odd_after_dpp
_read_odd_after_dpp:
	push dpp2
	mov r1, #0x8001
	mov dpp2, #OLD_PAGE
	nop
	nop
	mov dpp2, #NEW_PAGE
	mov r4, [r1]
	nop
	nop
	pop dpp2
	nop
	nop
	rets

// uint16_t change_code(uint16_t offset, uint16_t segment, uint16_t opcode):
// changes the instruction 9 words after the store.
	.globl _change_code
_change_code:
	mov r4, #0
	exts r13, #1
	mov [r12], r14
	.rept 8
	nop
	.endr
	.globl _changed_instruction
_changed_instruction:
	add r4, #1
	rets
	.globl _change_code_end
_change_code_end:

// uint16_t add_carry_to_code(uint16_t segment): adds only the carry to the immediate of the instruction.
	.globl _add_carry_to_code
_add_carry_to_code:
	mov r4, #0
	mov r5, #0
	mov r1, #0xFFFF
	add r1, #1
	exts r12, #1
	addcb sof(.Lincremented_instruction + 1), rl5
	.rept 8
	nop
	.endr
.Lincremented_instruction:
	add r4, #1
	rets

// uint16_t copy_to_register(void), copy_to_code(uint16_t pointer, uint16_t page, uint16_t opcode):
// copy a word with a post-increment of the destination and return the pointer.
	.globl _copy_to_register
_copy_to_register:
	mov r4, #CORE_MDL
	mov r5, #SCRATCH_WORD
	mov [r4+], [r5]
	nop
	nop
	rets

	.globl _copy_to_code
_copy_to_code:
	mov r5, #SCRATCH_WORD
	mov SCRATCH_WORD, r14
	mov r4, r12
	push dpp2
	mov dpp2, r13
	nop
	nop
	mov [r4+], [r5]
	.rept 8
	nop
	.endr
	.globl _copied_instruction
_copied_instruction:
	nop
	pop dpp2
	nop
	nop
	rets

// void after_cp_NAME(void): runs one instruction COUNT instructions after CP changes from FIRST_BANK to OTHER_BANK.
	.macro after_cp name, count, instruction:vararg
	.globl _after_cp_\name
_after_cp_\name:
	push cp
	mov cp, #FIRST_BANK
	nop
	nop
	mov cp, #OTHER_BANK
	.rept \count
	nop
	.endr
	\instruction
	nop
	nop
	pop cp
	nop
	nop
	rets
	.endm

	after_cp add, 1, add r4, r5
	after_cp add_immediate, 1, add r4, #0x1234
	after_cp cmpi, 1, cmpi1 r4, #5
	after_cp bmov, 1, bmov r4.1, r5.2
	after_cp store, 1, mov [r6], r4
	after_cp copy, 1, mov [r6+], [r7]
	after_cp load_displaced, 0, mov r4, [r6+#2]
	after_cp mulu_first, 0, mulu r4, r5
	after_cp mulu_second, 1, mulu r4, r5
	after_cp mul_first, 0, mul r4, r5
	after_cp divu, 0, divu r5

	read_after_cp 0
	read_after_cp 1
	read_after_cp 2
	read_after_dpp 0
	read_after_dpp 1

// uint16_t pop_after_sp(void): the value that POP takes right after the write of SP.
	.globl _pop_after_sp
_pop_after_sp:
	mov r5, sp
	mov r4, #NEW_VALUE
	push r4
	mov r4, #OLD_VALUE
	push r4
	nop
	nop
	mov r3, sp
	add r3, #2
	mov sp, r3
	pop r4
	nop
	nop
	mov sp, r5
	nop
	nop
	rets

// uint16_t switch_with_scxt(void): SCXT saves CP on the stack and loads the new bank; returns R1 of the new bank.
	.globl _switch_with_scxt
_switch_with_scxt:
	mov r1, #OLD_VALUE
	scxt cp, #OTHER_BANK
	nop
	nop
	mov SCRATCH_WORD, r1
	pop cp
	nop
	nop
	mov r4, #0
	cmp r1, #OLD_VALUE
	jmpr cc_nz, .Lbank_lost
	mov r4, SCRATCH_WORD
.Lbank_lost:
	rets

// uint16_t load_sp_with_scxt(void): SCXT pushes R2 and loads SP into it; returns how much lower than the old SP the value is.
	.globl _load_sp_with_scxt
_load_sp_with_scxt:
	mov r3, sp
	scxt r2, CORE_SP
	pop r5
	mov r4, r3
	sub r4, r2
	rets

// uint16_t load_pushed_word_with_scxt(void): SCXT pushes R2 to the word that it also loads; returns the loaded value.
	.globl _load_pushed_word_with_scxt
_load_pushed_word_with_scxt:
	mov r5, sp
	mov r4, CORE_STKOV
	mov r3, #0xf600
	mov CORE_STKOV, r3
	mov r1, #OLD_VALUE
	mov SCRATCH_WORD, r1
	mov r2, #NEW_VALUE
	mov r3, #SCRATCH_WORD + 2
	mov sp, r3
	nop
	nop
	scxt r2, SCRATCH_WORD
	mov sp, r5
	nop
	nop
	mov CORE_STKOV, r4
	mov r4, r2
	rets

// uint16_t push_sp(void): returns how much lower than the old SP the pushed SP is.
	.globl _push_sp
_push_sp:
	mov r3, sp
	push sp
	pop r5
	mov r4, r3
	sub r4, r5
	rets

// uint16_t push_marks(uint16_t stack_size, uint16_t sp): pushes 3 marks with another STKSZ and returns the new SP.
// The physical stack of 128 words ends in R0 and R1 of the bank at FB00, so the kernel keeps a copy of both.
	.globl _push_marks
_push_marks:
	mov r15, r0
	mov r14, CORE_SYSCON
	mov r2, r14
	and r2, #0xffff - CORE_SYSCON_STKSZ
	or r2, r12
	mov r3, sp
	mov r5, CORE_STKOV
	mov r11, #0xf600
	mov CORE_STKOV, r11
	mov CORE_SYSCON, r2
	nop
	nop
	mov sp, r13
	nop
	nop
	mov r10, #STACK_MARK + 1
	push r10
	mov r10, #STACK_MARK + 2
	push r10
	mov r10, #STACK_MARK + 3
	push r10
	nop
	mov r4, sp
	mov CORE_SYSCON, r14
	nop
	nop
	mov sp, r3
	nop
	nop
	mov CORE_STKOV, r5
	mov PUSHED_R0, r0
	mov PUSHED_R1, r1
	mov r0, r15
	rets

// uint16_t read_over_64k(void): reads the word at FFFE + 1104.
	.globl _read_over_64k
_read_over_64k:
	mov r1, #0xfffe
	mov r4, [r1+#0x1104]
	rets

// uint16_t read_second_with_exts(void): the second word of a read with increment from 05'FFFE.
	.globl _read_second_with_exts
_read_second_with_exts:
	mov r1, #0xfffe
	exts #5, #2
	mov r4, [r1+]
	mov r4, [r1+]
	rets

// void set_lowest_bit(void): BSET of the bit 0 of the word at FD00, the bit address 0.
	.globl _set_lowest_bit
_set_lowest_bit:
	bset 0
	rets
