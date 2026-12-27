#pragma once

// The state of a case: the words before and after its code. IsaCorpus.pm has the same order.
#define ISA_PSW_INDEX 16
#define ISA_MDL_INDEX 17
#define ISA_MDH_INDEX 18
#define ISA_MDC_INDEX 19
#define ISA_DPP0_INDEX 20
#define ISA_CP_INDEX 24
#define ISA_SP_INDEX 25
#define ISA_PATH_INDEX 26
#define ISA_TFR_INDEX 27
#define ISA_BIT_INDEX 28
#define ISA_STACK_INDEX 44
#define ISA_EXTERNAL_INDEX 60
#define ISA_BANK_INDEX 76
#define ISA_STATE_WORDS 92
#define ISA_STATE_ADDRESS 0xF600
#define ISA_WINDOW_WORDS 16
// SYSCON.STKSZ selects 512 words, so the stack pointer FD60 is the address F960.
#define ISA_STACK_ADDRESS 0xF950

// Every case runs at the same address, so the addresses that it saves do not depend on the image.
#define ISA_CODE_SEGMENT 0x1C
#define ISA_TRAP_NUMBER 0x20

// The operand "reg" of an instruction.
#define SFR_REG(address) (((address) >> 1) & 0xFF)

#ifndef __ASSEMBLER__
#include <stdint.h>

enum isa_path {
	ISA_PATH_END,
	ISA_PATH_TAKEN,
	ISA_PATH_CLASS_B,
	ISA_PATH_STACK_OVERFLOW,
	ISA_PATH_STACK_UNDERFLOW,
	ISA_PATH_TRAP,
};

// A part of the state that is in the memory.
struct isa_window {
	uint16_t index;
	uint32_t address;
};

struct isa_code {
	const uint16_t __huge *words;
	const char __huge *name;
	uint16_t size;
	uint16_t offset;
};

struct isa_group {
	const char __huge *name;
	uint16_t cases;
};

extern const uint16_t isa_group_count;
extern const uint16_t isa_has_golden;
extern const uint32_t isa_corpus_hash;
extern const uint16_t __huge isa_base[ISA_STATE_WORDS];
extern const struct isa_group __huge isa_groups[];
extern const struct isa_code __huge isa_codes[];
// A case is the number of its code, the number of the changes and the changes of the base state.
extern const uint16_t __huge isa_inputs[];
// The number of the changes that the code makes and the changes.
extern const uint16_t __huge isa_golden[];

#define isa_state ((volatile uint16_t __huge *) ISA_STATE_ADDRESS)

void isa_execute(void);
void isa_install_handlers(void);
#endif
