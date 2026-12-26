#include "../lib/egold.h"

	.equ PCL_10, 0xf134
	.equ PCL_11, 0xf136
	.equ FLASHIN, 0xf13e
	.equ BUSCON0, 0xff0c
	.equ BUSCON1, 0xff14
	.equ BUSCON2, 0xff16
	.equ ADDRSEL1, 0xfe18
	.equ ADDRSEL2, 0xfe1a
	.equ SYSCON, 0xff12
	.equ S0TIC, 0xb6
	.equ S0RIC, 0xb7
	.equ S0TBUF, 0xfeb0
	.equ S0RBUF, 0xfeb2

	.text
	.globl _start
_start:
	diswdt
	mov psw, #0
	mov dpp3, #3
	mov cp, #0xfb00
	mov dpp0, #0
	mov dpp1, #1
	mov dpp2, #2
	mov r1, #0x05ae
	mov BUSCON0, r1
	mov r2, #7
	mov r1, #0x9802
	mov PCL_10, r1
	mov r1, #0x0802
	mov PCL_11, r1
	mov r1, #0x9446
	mov SYSCON, r1
	mov r1, #0x66
	mov FLASHIN, r1
	bset WA_DOG_BIT
	bset WA_DOG_DIR_BIT

	mov r1, #0x04bd
	mov r7, #0
	mov BUSCON2, r7
	mov ADDRSEL2, r7
	mov BUSCON1, r1
	mov ADDRSEL1, r2
	mov r0, #0x0200
	mov r4, #0x5aa5
	callr .Lprobe
	jmpr cc_z, .Lready
	mov BUSCON1, r7
	mov ADDRSEL1, r7
	mov BUSCON2, r1
	mov ADDRSEL2, r2
	callr .Lprobe
	jmpr cc_nz, .Lerror

.Lready:
	mov T3_ADDR, r7
	mov r1, #T3_RUN_DIV1024
	mov T3CON_ADDR, r1
	mov r6, #T3_TICKS_PER_SECOND
	mov r3, #0xa6
	callr .Lsend
	callr .Lrecv
	movb rl2, rl3
	callr .Lrecv
	movb rh2, rl3
	cmp r2, #0
	jmpr cc_z, .Lerror
	cmp r2, #0xae00
	jmpr cc_ugt, .Lerror
	movb rl5, #0
.Lcopy:
	callr .Lrecv
	movb [r0], rl3
	xorb rl5, [r0+]
	sub r2, #1
	jmpr cc_nz, .Lcopy
	callr .Lrecv
	cmpb rl3, rl5
	jmpr cc_nz, .Lerror
	mov r3, #0xa5
	callr .Lsend
	jmps 0, 0x0200

.Lerror:
	mov r3, #0x5a
	callr .Lsend
	srst
.Lsend:
	bclr S0TIC.7
	mov S0TBUF, r3
.Lwait:
	jnb S0TIC.7, .Lwait
	ret
.Lrecv:
	cmp r6, T3_ADDR
	jmpr cc_ugt, .Lpoll
	bmovn WA_DOG_BIT, WA_DOG_BIT
	mov T3_ADDR, r7
.Lpoll:
	jnb S0RIC.7, .Lrecv
	bclr S0RIC.7
	movbz r3, S0RBUF
	ret
.Lprobe:
	mov [r0], r4
	mov 0x0210, r7
	cmp r4, [r0]
	ret
