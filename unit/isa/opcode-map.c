#include "egold.h"
#include "isa/layout.h"
#include "printf.h"
#include "test.h"

#define CODE_ADDRESS ((uint32_t) ISA_CODE_SEGMENT << 16)
#define WORD_OFFSET 0x100
#define EXIT_OFFSET (WORD_OFFSET + 12)
#define NOP_WORD 0x00CC
#define JMPS_OPCODE 0xFA
// The second word is MOV R15, #5 when the core runs it.
#define SECOND_WORD_RESULT 5

enum opcode_class {
	CLASS_NOT_RUN,
	CLASS_ONE_WORD,
	CLASS_TWO_WORDS,
	CLASS_JUMP,
	CLASS_UNDEFINED,
	CLASS_PROTECTION_FAULT,
	CLASS_ILLEGAL_OPERAND,
	CLASS_ILLEGAL_INSTRUCTION,
	CLASS_TRAP,
	CLASS_OTHER,
};

struct trap_class {
	uint16_t flag;
	enum opcode_class class;
};

static const struct trap_class TRAP_CLASSES[] = {
	{ CORE_TFR_UNDOPC, CLASS_UNDEFINED },
	{ CORE_TFR_PRTFLT, CLASS_PROTECTION_FAULT },
	{ CORE_TFR_ILLOPA, CLASS_ILLEGAL_OPERAND },
	{ CORE_TFR_ILLINA, CLASS_ILLEGAL_INSTRUCTION },
};

static const struct isa_window STATE_WINDOWS[] = {
	{ 0, 0xFA00 },
	{ ISA_BIT_INDEX, 0xFD00 },
	{ ISA_STACK_INDEX, ISA_STACK_ADDRESS },
	{ ISA_EXTERNAL_INDEX, 0x1DFFF0 },
	{ ISA_BANK_INDEX, 0x1E1FD0 },
};

extern const uint16_t __huge isa_opcode_allowed[];
extern const uint16_t __huge isa_opcode_second_words[];

void isa_exit(void);
void isa_exit_taken(void);
void isa_copy_window(uint32_t destination, uint32_t source);
uint32_t isa_hash_state(uint32_t seed);

// The classes of the 256 words of an opcode.
static uint8_t classes[256];

static void write_jump(uint16_t offset, uint32_t target) {
	volatile uint16_t __huge *code = (volatile uint16_t __huge *) (CODE_ADDRESS + offset);
	code[0] = JMPS_OPCODE | (uint16_t) (target >> 16 << 8);
	code[1] = (uint16_t) target;
}

static void write_nops(uint16_t start, uint16_t end) {
	for (uint16_t offset = start; offset < end; offset += 2)
		*(volatile uint16_t __huge *) (CODE_ADDRESS + offset) = NOP_WORD;
}

static void write_landing(uint16_t start, uint16_t end) {
	write_nops(start, end);
	write_jump(end, (uint32_t) isa_exit_taken);
}

// Every jump of the map ends in a row of NOPs before a jump to the second exit.
// The NOPs after the tested words let the longest EXTR sequence end before the exit reads the registers.
static void write_code(void) {
	write_jump(0, CODE_ADDRESS + WORD_OFFSET);
	write_landing(0x0004, WORD_OFFSET - 4);
	write_nops(WORD_OFFSET + 4, EXIT_OFFSET);
	write_jump(EXIT_OFFSET, (uint32_t) isa_exit);
	write_landing(EXIT_OFFSET + 4, 0x0220);
	write_landing(0x3FE0, 0x4020);
	write_landing(0x5FC0, 0x6000);
}

static uint32_t get_window_address(const struct isa_window *window, uint16_t high) {
	if (window->index == ISA_BIT_INDEX && high < 0x80)
		return window->address + 2 * (high & ~(ISA_WINDOW_WORDS - 1));
	return window->address;
}

static enum opcode_class get_class(void) {
	switch (isa_state[ISA_PATH_INDEX]) {
		case ISA_PATH_END:
			return isa_state[15] == SECOND_WORD_RESULT ? CLASS_ONE_WORD : CLASS_TWO_WORDS;
		case ISA_PATH_TAKEN:
			return CLASS_JUMP;
		case ISA_PATH_TRAP:
			return CLASS_TRAP;
		case ISA_PATH_CLASS_B:
			break;
		default:
			return CLASS_OTHER;
	}
	for (uint16_t trap = 0; trap < ARRAY_SIZE(TRAP_CLASSES); trap++) {
		if (isa_state[ISA_TFR_INDEX] == TRAP_CLASSES[trap].flag)
			return TRAP_CLASSES[trap].class;
	}
	return CLASS_OTHER;
}

static void run_word(uint16_t word) {
	uint16_t high = word >> 8;
	for (uint16_t offset = 0; offset < ISA_STATE_WORDS; offset++)
		isa_state[offset] = isa_base[offset];
	for (uint16_t index = 0; index < ARRAY_SIZE(STATE_WINDOWS); index++) {
		const struct isa_window *window = &STATE_WINDOWS[index];
		isa_copy_window(get_window_address(window, high), ISA_STATE_ADDRESS + 2 * window->index);
	}

	volatile uint16_t __huge *code = (volatile uint16_t __huge *) (CODE_ADDRESS + WORD_OFFSET);
	code[0] = word;
	code[1] = isa_opcode_second_words[word & 0xFF];
	isa_execute();

	isa_state[ISA_MDC_INDEX] &= CORE_MDC_MDRIU;
	for (uint16_t index = 0; index < ARRAY_SIZE(STATE_WINDOWS); index++) {
		const struct isa_window *window = &STATE_WINDOWS[index];
		isa_copy_window(ISA_STATE_ADDRESS + 2 * window->index, get_window_address(window, high));
	}
}

static uint32_t run_opcode(uint16_t opcode) {
	uint32_t hash = 0;
	for (uint16_t high = 0; high < 256; high++) {
		classes[high] = CLASS_NOT_RUN;
		if ((isa_opcode_allowed[opcode * 16 + high / 16] & (1U << (high % 16))) == 0)
			continue;
		run_word(opcode | (high << 8));
		classes[high] = get_class();
		hash = isa_hash_state(hash);
		test_watchdog_reset();
	}
	return hash;
}

// The hash and the runs of equal classes: the length minus 1 in the high byte and the class in the low byte.
static void print_capture(uint16_t opcode, uint32_t hash) {
	printf("# ISACASE %u 0=%04X 1=%04X", opcode, (uint16_t) hash, (uint16_t) (hash >> 16));
	uint16_t index = 2;
	uint16_t start = 0;
	for (uint16_t high = 1; high <= 256; high++) {
		if (high < 256 && classes[high] == classes[start])
			continue;
		printf(" %u=%04X", index++, ((high - start - 1) << 8) | classes[start]);
		start = high;
	}
	printf("\n");
}

static bool check_golden(uint16_t opcode, uint32_t hash, const uint16_t __huge *golden) {
	uint32_t expected_hash = golden[2] | ((uint32_t) golden[4] << 16);
	bool is_equal = hash == expected_hash;
	if (!is_equal)
		printf("# opcode %02X: hash %08lX, expected %08lX\n", opcode, hash, expected_hash);

	uint16_t high = 0;
	for (uint16_t index = 2; index < golden[0]; index++) {
		uint16_t run = golden[2 + 2 * index];
		for (uint16_t left = (run >> 8) + 1; left != 0; left--) {
			if (classes[high] != (run & 0xFF)) {
				printf("#   word %04X: class %u, expected %u\n", opcode | (high << 8), classes[high], run & 0xFF);
				is_equal = false;
			}
			high++;
		}
	}
	return is_equal;
}

int main(void) {
	test_start(ISA_CORPUS_TITLE);
	isa_install_handlers();
	write_code();
	if (!isa_has_golden)
		printf("# ISACORPUS %08lX\n", isa_corpus_hash);

	const uint16_t __huge *golden = isa_golden;
	uint16_t failures = 0;
	for (uint16_t opcode = 0; opcode < 256; opcode++) {
		uint32_t hash = run_opcode(opcode);
		if (!isa_has_golden) {
			print_capture(opcode, hash);
			continue;
		}
		if (!check_golden(opcode, hash, golden))
			failures++;
		if ((opcode & 0x0F) == 0x0F) {
			char name[sizeof("opcodes 00 to 0F")];
			sprintf(name, "opcodes %02X to %02X", opcode & 0xF0, opcode);
			test_check(name, failures == 0);
			failures = 0;
		}
		golden += 1 + 2 * golden[0];
	}
	if (!isa_has_golden)
		test_skip("opcode map", "no golden results of the hardware");
	return test_finish();
}
