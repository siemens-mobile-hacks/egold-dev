#include "egold.h"
#include "isa/layout.h"
#include "printf.h"
#include "test.h"

#define BANK_ADDRESS 0xFA00
#define NAME_MAX 160
#define JMPS_OPCODE 0xFA

static const struct isa_window MEMORY_WINDOWS[] = {
	{ 0, BANK_ADDRESS },
	{ ISA_BIT_INDEX, 0xFD00 },
	{ ISA_STACK_INDEX, ISA_STACK_ADDRESS },
	{ ISA_EXTERNAL_INDEX, 0x1DFFF0 },
	{ ISA_BANK_INDEX, 0xFA20 },
};

static const char *const REGISTER_NAMES[] = {
	"PSW", "MDL", "MDH", "MDC", "DPP0", "DPP1", "DPP2", "DPP3", "CP", "SP", "path", "TFR",
};

static uint16_t input[ISA_STATE_WORDS];

static void copy_to_memory(void) {
	for (unsigned int window = 0; window < ARRAY_SIZE(MEMORY_WINDOWS); window++) {
		volatile uint16_t __huge *memory = (volatile uint16_t __huge *) MEMORY_WINDOWS[window].address;
		for (uint16_t word = 0; word < ISA_WINDOW_WORDS; word++)
			memory[word] = isa_state[MEMORY_WINDOWS[window].index + word];
	}
}

static void copy_from_memory(void) {
	for (unsigned int window = 0; window < ARRAY_SIZE(MEMORY_WINDOWS); window++) {
		const volatile uint16_t __huge *memory = (const volatile uint16_t __huge *) MEMORY_WINDOWS[window].address;
		for (uint16_t word = 0; word < ISA_WINDOW_WORDS; word++)
			isa_state[MEMORY_WINDOWS[window].index + word] = memory[word];
	}
}

static void load_code(const struct isa_code __huge *code) {
	volatile uint16_t __huge *area = (volatile uint16_t __huge *) ((uint32_t) ISA_CODE_SEGMENT << 16);
	area[0] = JMPS_OPCODE | (ISA_CODE_SEGMENT << 8);
	area[1] = code->offset;
	for (uint16_t word = 0; word < code->size / 2; word++)
		area[code->offset / 2 + word] = code->words[word];
}

static const char *copy_name(const char __huge *name) {
	static char text[NAME_MAX];
	uint16_t length = 0;
	while (length < NAME_MAX - 1 && name[length] != 0) {
		text[length] = name[length];
		length++;
	}
	text[length] = 0;
	return text;
}

static void print_word(uint16_t index, uint16_t value) {
	if (index < ISA_PSW_INDEX) {
		printf(" R%u=%04X", index, value);
		return;
	}
	if (index < ISA_PSW_INDEX + ARRAY_SIZE(REGISTER_NAMES)) {
		printf(" %s=%04X", REGISTER_NAMES[index - ISA_PSW_INDEX], value);
		return;
	}
	const struct isa_window *window = &MEMORY_WINDOWS[(index - MEMORY_WINDOWS[1].index) / ISA_WINDOW_WORDS + 1];
	printf(" [%06lX]=%04X", window->address + 2 * (index - window->index), value);
}

static void print_changes(const char *title, const uint16_t __huge *changes) {
	uint16_t count = *changes++;
	printf("#   %s:", title);
	for (uint16_t change = 0; change < count; change++)
		print_word(changes[2 * change], changes[2 * change + 1]);
	printf("\n");
}

static bool is_golden(const uint16_t __huge *golden) {
	uint16_t count = *golden++;
	for (uint16_t index = 0; index < ISA_STATE_WORDS; index++) {
		uint16_t expected = input[index];
		if (count != 0 && golden[0] == index) {
			expected = golden[1];
			golden += 2;
			count--;
		}
		if (isa_state[index] != expected)
			return false;
	}
	return true;
}

static void print_failure(
	uint16_t number,
	const char __huge *name,
	const uint16_t __huge *changes,
	const uint16_t __huge *golden
) {
	printf("# case %u: %s\n", number, copy_name(name));
	print_changes("input", changes);
	print_changes("expected", golden);
	printf("#   actual:");
	for (uint16_t index = 0; index < ISA_STATE_WORDS; index++) {
		if (isa_state[index] != input[index])
			print_word(index, isa_state[index]);
	}
	printf("\n");
}

static void print_capture(uint16_t number) {
	printf("# ISACASE %u", number);
	for (uint16_t index = 0; index < ISA_STATE_WORDS; index++) {
		if (isa_state[index] != input[index])
			printf(" %u=%04X", index, isa_state[index]);
	}
	printf("\n");
}

static void run_case(const uint16_t __huge *changes, const struct isa_code __huge *code) {
	uint16_t count = *changes++;
	for (uint16_t index = 0; index < ISA_STATE_WORDS; index++)
		isa_state[index] = isa_base[index];
	for (uint16_t change = 0; change < count; change++)
		isa_state[changes[2 * change]] = changes[2 * change + 1];
	for (uint16_t index = 0; index < ISA_STATE_WORDS; index++)
		input[index] = isa_state[index];
	copy_to_memory();
	load_code(code);
	isa_execute();
	isa_state[ISA_MDC_INDEX] &= CORE_MDC_MDRIU;
	copy_from_memory();
	test_watchdog_reset();
}

int main(void) {
	test_start(ISA_CORPUS_TITLE);
	isa_install_handlers();
	if (!isa_has_golden)
		printf("# ISACORPUS %08lX\n", isa_corpus_hash);

	const uint16_t __huge *inputs = isa_inputs;
	const uint16_t __huge *golden = isa_golden;
	uint16_t number = 0;
	for (uint16_t group = 0; group < isa_group_count; group++) {
		uint16_t failures = 0;
		for (uint16_t left = isa_groups[group].cases; left != 0; left--) {
			const struct isa_code __huge *code = &isa_codes[*inputs++];
			run_case(inputs, code);
			if (!isa_has_golden) {
				print_capture(number);
			} else if (!is_golden(golden)) {
				failures++;
				print_failure(number, code->name, inputs, golden);
			}
			inputs += 1 + 2 * inputs[0];
			if (isa_has_golden)
				golden += 1 + 2 * golden[0];
			number++;
		}
		const char *name = copy_name(isa_groups[group].name);
		if (isa_has_golden)
			test_check(name, failures == 0);
		else
			test_skip(name, "no golden results of the hardware");
	}
	return test_finish();
}
