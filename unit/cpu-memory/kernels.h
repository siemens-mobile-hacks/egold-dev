#pragma once

// The internal RAM above the bank of start.S.
#define OTHER_BANK 0xFB40
#define FIRST_BANK 0xFB80
#define SCRATCH_WORD 0xFB70
#define PUSHED_R0 0xFB72
#define PUSHED_R1 0xFB74
#define STACK_MARK 0x7000
#define OLD_VALUE 0xAAAA
#define NEW_VALUE 0xBBBB
#define OLD_PAGE 0x14
#define NEW_PAGE 0x18
