#include "irq.h"
#include "nested.h"

	.text

// void handle_nested(void): serves the nodes IC16-IC28, every level raises the next one.
// A C handler saves too many registers for a stack of 256 words.
	.globl _handle_nested
_handle_nested:
	mov [-r0], r4
	mov [-r0], r5
	extp #pag(_nesting_depth), #3
	mov r4, pof(_nesting_depth)
	add r4, #1
	mov pof(_nesting_depth), r4
	cmp r4, #NESTED_LEVELS
	jmpr cc_uge, .Llast
	mov r5, r4
	shl r5, #1
	add r5, #ITC_IC16
	mov r4, [r5]
	bset r4.7
	mov [r5], r4
	.rept 8
	nop
	.endr
	jmpr cc_uc, .Lleave
.Llast:
	extp #pag(_deepest_nesting), #1
	mov pof(_deepest_nesting), r4
.Lleave:
	extp #pag(_nesting_depth), #3
	mov r4, pof(_nesting_depth)
	sub r4, #1
	mov pof(_nesting_depth), r4
	mov r5, [r0+]
	mov r4, [r0+]
	reti
