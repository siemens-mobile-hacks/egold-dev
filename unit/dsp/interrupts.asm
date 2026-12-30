// Each step writes its number and the handlers write their records to the log at r3.
// A record of a handler: the handler number, a1h, r5, the flags before and after the acknowledgement.
segment p 0006
br 0x0000$0400 always

segment p 000E
br 0x0000$0440 always

segment p 0016
br 0x0000$0480 always

segment p 0100
dint
mov 0x$0001 a0l
mov a0l [0x$TEAK_MCS_CFR]
load 0x0000u8 page
mov 0x$TEAK_SHARED_RAM_BASE r3
mov 0x$1FF0 sp
mov 0x$0000 r5
mov 0x0002 icr // the line 0 switches the context.
mov 0x$0000 st1
mov 0x$0000 st2
mov 0x$000C st0 // im0 and im1, ie is clear.
mov 0x$0040 st2 // im2.
mov 0x$FFFF a0l
mov a0l [0x$TEAK_INT_RINT0]
mov a0l [0x$TEAK_INT_RINT1]
mov a0l [0x$TEAK_INT_RINT2]
clr a0 always
mov a0l [0x$TEAK_INT_EINT0]
mov a0l [0x$TEAK_INT_EINT1]
mov a0l [0x$TEAK_INT_EINT2]
clr a1 always
mov 0x$1111 r0
addh r0 a1
mov 0x$2222 b1h

// Step 1: a request without the enable bit in the interrupt unit.
mov 0x$F001 r2
mov r2 [r3++]
mov 0x$8000 a0l
mov a0l [0x$TEAK_INT_SINT2]
eint
rep 0x0020u8
nop
nop
nop

// Step 2: the enable bit delivers the pending request.
mov 0x$F002 r2
mov r2 [r3++]
mov 0x$8000 a0l
mov a0l [0x$TEAK_INT_EINT2]
rep 0x0020u8
nop
nop
nop

// Step 3: the order of three pending requests.
dint
mov 0x$F003 r2
mov r2 [r3++]
mov 0x$0001 a0l
mov a0l [0x$TEAK_INT_EINT0]
mov a0l [0x$TEAK_INT_EINT1]
mov 0x$8000 a0l
mov a0l [0x$TEAK_INT_SINT2]
mov 0x$0001 a0l
mov a0l [0x$TEAK_INT_SINT1]
mov a0l [0x$TEAK_INT_SINT0]
rep 0x0020u8
nop
nop
nop
eint
rep 0x0020u8
nop
nop
nop

// Step 4: a masked line in the core.
mov 0x$F004 r2
mov r2 [r3++]
rst 0x$0004 st0
mov 0x$0001 a0l
mov a0l [0x$TEAK_INT_SINT0]
rep 0x0020u8
nop
nop
nop
mov 0x$F104 r2
mov r2 [r3++]
set 0x$0004 st0
rep 0x0020u8
nop
nop
nop

// Step 5: a request before a repeated instruction.
mov 0x$F005 r2
mov r2 [r3++]
mov 0x$0000 r5
mov 0x$0001 a0l
mov a0l [0x$TEAK_INT_SINT0]
nop
nop
nop
rep 0x007fu8
modr [r5++]
nop
nop

br 0x0000$0200 always

// Step 6: a request inside a block repeat.
segment p 0200
mov 0x$F006 r2
mov r2 [r3++]
mov 0x$0000 r5
mov 0x$0001 r1
mov 0x$TEAK_INT_SINT0 r4
bkrep 0x0003u8 0x0000$020F
modr [r5++]
mov r1 [r4]
rep 0x0010u8
nop
nop
nop
mov r5 r2
mov r2 [r3++]
br 0x0000$0300 always

// The end of the log.
segment p 0300
dint
mov 0x$FFFF r2
mov r2 [r3++]
mov 0x$A55A a0l
mov a0l [0x$TEAK_ADDR(TEAK_SHARED_RAM_BASE, 0x01FF)]
br 0x0000$0308 always

segment p 0400
mov 0x$E000 r2
mov r2 [r3++]
mov a1h r2
mov r2 [r3++]
mov r5 r2
mov r2 [r3++]
mov [0x$TEAK_INT_FINT0] a0
mov a0l [r3++]
mov a0l [0x$TEAK_INT_RINT0]
nop
nop
mov [0x$TEAK_INT_FINT0] a0
mov a0l [r3++]
retic true

segment p 0440
mov 0x$E001 r2
mov r2 [r3++]
mov a1h r2
mov r2 [r3++]
mov r5 r2
mov r2 [r3++]
mov [0x$TEAK_INT_FINT1] a0
mov a0l [r3++]
mov a0l [0x$TEAK_INT_RINT1]
nop
nop
mov [0x$TEAK_INT_FINT1] a0
mov a0l [r3++]
reti true

segment p 0480
mov 0x$E002 r2
mov r2 [r3++]
mov a1h r2
mov r2 [r3++]
mov r5 r2
mov r2 [r3++]
mov [0x$TEAK_INT_FINT2] a0
mov a0l [r3++]
mov a0l [0x$TEAK_INT_RINT2]
nop
nop
mov [0x$TEAK_INT_FINT2] a0
mov a0l [r3++]
reti true
