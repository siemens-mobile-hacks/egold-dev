#include "irq.h"
#include "isa/layout.h"
#include "kernels.h"

	.text

// Every kernel keeps the address where the class B handler returns in R3.

	.macro undefined_opcode
	.byte 0x8b, 0x00
	.endm

// SRVWDT with a wrong last byte.
	.macro protection_fault
	.byte 0xa7, 0x58, 0xa7, 0xa6
	.endm

	.macro illegal_operand
	mov r2, [r1]
	.endm

	.macro no_trap
	nop
	.endm

	.macro read_memory
	mov r4, SHARED_WORD
	mov r5, SHARED_WORD
	.endm

// PUSH with the short number of XADRS4. It is an address register of the EBU without EXTR.
	.macro read_special
	.byte 0xec, SFR_REG(XBUS_XADRS1_3)
	.byte 0xec, SFR_REG(XBUS_XADRS1_3)
	pop r5
	pop r4
	.endm

// uint32_t NAME_FAULT_POSITION(void): the fault is the first or the second instruction of a sequence of 4.
// Returns two reads after the fault.
	.macro fault_case name, fault, read, sequence:vararg
	.globl _\name\()_\fault\()_1, _\name\()_\fault\()_2
_\name\()_\fault\()_1:
	mov r1, #SHARED_WORD + 1
	mov r3, #sof(.Lresume_\name\()_\fault\()_1)
	\sequence
	\fault
.Lresume_\name\()_\fault\()_1:
	\read
	rets
_\name\()_\fault\()_2:
	mov r1, #SHARED_WORD + 1
	mov r3, #sof(.Lresume_\name\()_\fault\()_2)
	\sequence
	nop
	\fault
.Lresume_\name\()_\fault\()_2:
	\read
	rets
	.endm

	.irp fault, no_trap, undefined_opcode, protection_fault, illegal_operand
	fault_case extp, \fault, read_memory, extp #OTHER_PAGE, #4
	fault_case exts, \fault, read_memory, exts #OTHER_SEGMENT, #4
	fault_case extr, \fault, read_special, extr #4
	.endr

// uint16_t locked_FAULT(void): the request waits for the end of the sequence. Returns the number of the instructions
// that run after the fault before the interrupt.
	.macro locked_case fault
	.globl _locked_\fault
_locked_\fault:
	mov r1, #SHARED_WORD + 1
	mov r3, #sof(.Lresume_locked_\fault)
	mov r4, #0
	bset IRQ_REQUEST_BIT(GPT_T4_IRQ)
	nop
	nop
	atomic #4
	\fault
.Lresume_locked_\fault:
	.rept 20
	add r4, #1
	.endr
	mov r4, r5
	rets
	.endm

	.irp fault, no_trap, undefined_opcode, protection_fault, illegal_operand
	locked_case \fault
	.endr

	.globl _handle_request
_handle_request:
	mov r5, r4
	reti

// The reads of a handler do not change the registers of the kernel.
	.macro read_with_extensions
	push r4
	mov r4, CORE_TFR
	mov RESULT_FLAGS, r4
	extp #OTHER_PAGE, #1
	mov r4, SHARED_WORD
	mov RESULT_PAGE, r4
	exts #OTHER_SEGMENT, #1
	mov r4, SHARED_WORD
	mov RESULT_SEGMENT, r4
	extr #1
	.byte 0xec, SFR_REG(XBUS_XADRS1_3)
	pop r4
	mov RESULT_SPECIAL, r4
	pop r4
	.endm

	.macro count_run
	push r4
	mov r4, RESULT_RUNS
	add r4, #1
	mov RESULT_RUNS, r4
	pop r4
	.endm

// Reads before it clears the flag.
	.globl _handle_class_b
_handle_class_b:
	read_with_extensions
// Keeps the reads of another handler.
	.globl _handle_class_b_without_reads
_handle_class_b_without_reads:
	count_run
	mov r2, #0
	mov CORE_TFR, r2
	pop r2
	push r3
	reti

// Reads while the flag of class B is still set.
	.globl _handle_stack_overflow
_handle_stack_overflow:
	read_with_extensions
	bclr SFR_BIT(CORE_TFR, 14)
	reti

// Goes on at R3 without RETI.
	.globl _handle_without_return
_handle_without_return:
	count_run
	mov r2, #0
	mov CORE_TFR, r2
	pop r1
	pop r2
	pop psw
	push r2
	push r3
	rets

// void raise_undefined_opcode(void)
	.globl _raise_undefined_opcode
_raise_undefined_opcode:
	mov r3, #sof(.Lraised_opcode)
	undefined_opcode
.Lraised_opcode:
	nop
	nop
	rets

// void finish_handler(void): RETI to the next instruction. A waiting trap returns to R3.
	.globl _finish_handler
_finish_handler:
	mov r3, #sof(.Lfinished)
	mov r2, #seg(.Lfinished)
	push psw
	push r2
	push r3
	reti
.Lfinished:
	nop
	nop
	rets

// void raise_two_traps(void)
	.globl _raise_two_traps
_raise_two_traps:
	mov r3, #sof(.Lraised)
	mov r4, #CORE_TFR_STKOF | CORE_TFR_UNDOPC
	mov CORE_TFR, r4
	nop
	nop
	nop
.Lraised:
	rets

// uint32_t scxt_with_two_traps(void): SCXT reads an odd address and pushes below STKOV.
// Returns the loaded and the pushed word.
	.globl _scxt_with_two_traps
_scxt_with_two_traps:
	mov r5, CORE_STKOV
	mov r3, #sof(.Lafter_scxt)
	mov r4, #SAVED_VALUE
	mov r11, sp
	mov CORE_STKOV, r11
	nop
	nop
	scxt r4, SHARED_WORD + 1
.Lafter_scxt:
	nop
	nop
	nop
	mov CORE_STKOV, r5
	pop r5
	mov sp, r11
	nop
	nop
	rets

// The class B handler after it needs the stack.
	.globl _handle_scxt_overflow
_handle_scxt_overflow:
	mov r2, CORE_TFR
	mov RESULT_FLAGS, r2
	mov r2, #LOWEST_STKOV
	mov CORE_STKOV, r2
	bclr SFR_BIT(CORE_TFR, 14)
	reti

// uint32_t trap_NAME(void): the first two instructions of the trap handler are the reads.
	.macro trap_case name, sequence:vararg
	.globl _trap_\name
_trap_\name:
	mov r4, #0
	mov r5, #0
	\sequence
	trap #TEST_TRAP
	rets
	.endm

	trap_case extp, extp #OTHER_PAGE, #4
	trap_case exts, exts #OTHER_SEGMENT, #4
	trap_case extr, extr #4

	.globl _handle_trap_with_memory, _handle_trap_with_special
_handle_trap_with_memory:
	read_memory
	reti
_handle_trap_with_special:
	read_special
	reti
