#include "egold.h"
#include "kernels.h"

	.text

// void run_instruction(uint16_t first_word, uint16_t second_word): writes the instruction and runs it.
	.globl _run_instruction, _instruction_ip
_run_instruction:
	mov r1, #sof(_instruction_ip)
	mov r3, #sof(.Lresume)
	exts #seg(_instruction_ip), #2
	mov [r1], r12
	mov [r1 + #2], r13
// The core reads ahead, so the jump and the NOPs make it read the new words.
	jmps seg(.Lwritten), sof(.Lwritten)
	.rept 8
	nop
	.endr
.Lwritten:
	nop
	nop
_instruction_ip:
	nop
	nop
.Lresume:
	nop
	nop
	rets

// Returns to R3.
	.globl _handle_class_b
_handle_class_b:
	mov r2, CORE_TFR
	mov RESULT_FLAGS, r2
	mov r2, #0
	mov CORE_TFR, r2
	pop r2
	mov RESULT_IP, r2
	push r3
	reti
