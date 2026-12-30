// Stops the clock of the core and writes a marker after it runs again.
segment p 0006
br 0x0000$0400 always

segment p 0100
dint
mov 0x$0001 a0l
mov a0l [0x$TEAK_MCS_CFR]
load 0x0000u8 page
mov 0x$1FF0 sp
mov 0x0000 icr
mov 0x$0000 st1
mov 0x$0000 st2
mov 0x$0004 st0
mov 0x$FFFF a0l
mov a0l [0x$TEAK_INT_RINT0]
mov 0x$TEAK_INT_EINT0_MCU1 a0l
mov a0l [0x$TEAK_INT_EINT0]
mov 0x$0001 r1
mov 0x$TEAK_ADDR(TEAK_SHARED_RAM_BASE, 0x01F0) r3
mov r1 [r3++]
mov 0x$TEAK_DSP_CTRL_DSPDIS a0l
mov a0l [0x$TEAK_DSP_CTRL]
nop
nop
mov r1 [r3++]
eint
br 0x0000$0124 always

// The handler of the line 0.
segment p 0400
mov 0x$TEAK_ADDR(TEAK_SHARED_RAM_BASE, 0x01F2) r3
mov r1 [r3]
br 0x0000$0403 always
