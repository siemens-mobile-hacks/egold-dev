#include "dsp/dsp-hw.h"
#include "test.h"

#define RESET_VECTOR_WORDS 2
#define CIPHER_RAM_WINDOW 0x100

struct word_case {
	const char *name;
	enum dsp_command write;
	enum dsp_command read;
	uint16_t address;
};

static const struct word_case WORD_CASES[] = {
	{ "word after the reset vector", DSP_COMMAND_PLOAD, DSP_COMMAND_PREAD, RESET_VECTOR_WORDS },
	{ "last word of the program RAM", DSP_COMMAND_PLOAD, DSP_COMMAND_PREAD, TEAK_PRAM_BASE + TEAK_PRAM_SIZE - 1 },
	{ "first word of the X RAM", DSP_COMMAND_DLOAD, DSP_COMMAND_DREAD, TEAK_XRAM_BASE },
	{ "last word of the X RAM", DSP_COMMAND_DLOAD, DSP_COMMAND_DREAD, TEAK_XRAM_BASE + TEAK_XRAM_SIZE - 1 },
	{ "first word of the Y RAM", DSP_COMMAND_DLOAD, DSP_COMMAND_DREAD, TEAK_YRAM_BASE },
	{ "last word of the Y RAM", DSP_COMMAND_DLOAD, DSP_COMMAND_DREAD, TEAK_YRAM_BASE + TEAK_YRAM_SIZE - 1 },
};

static void test_ram(void) {
	test_category("RAM");
	for (uint16_t i = 0; i < ARRAY_SIZE(WORD_CASES); i++) {
		uint16_t value = 0x5A00 + i;
		dsp_hw_write(WORD_CASES[i].write, WORD_CASES[i].address, &value, 1);
	}
	for (uint16_t i = 0; i < ARRAY_SIZE(WORD_CASES); i++) {
		uint16_t value = 0;
		dsp_hw_read(WORD_CASES[i].read, WORD_CASES[i].address, &value, 1);
		test_eq_u32(WORD_CASES[i].name, 0x5A00 + i, value);
	}
}

static void test_repeated_ram(void) {
	test_category("The cipher RAM repeats in its window");
	for (uint16_t offset = TEAK_CIPHER_RAM_SIZE; offset < CIPHER_RAM_WINDOW; offset += TEAK_CIPHER_RAM_SIZE) {
		uint16_t address = TEAK_CIPHER_RAM_BASE + offset;
		dsp_hw_write_data(TEAK_CIPHER_RAM_BASE, 0x5);
		test_eq_u32("a repeated word is readable", 0x5, dsp_hw_read_data(address));
		dsp_hw_write_data(address, 0xA);
		test_eq_u32("a repeated word is writable", 0xA, dsp_hw_read_data(TEAK_CIPHER_RAM_BASE));
	}
}

static void test_reset_vector(void) {
	test_category("Reset vector");
	static const uint16_t BRANCH_TO_ROM[RESET_VECTOR_WORDS] = { 0x4180, 0x1002 };
	static const uint16_t ZEROS[RESET_VECTOR_WORDS];
	uint16_t vector[RESET_VECTOR_WORDS] = { 0 };
	dsp_hw_write(DSP_COMMAND_PLOAD, 0, ZEROS, RESET_VECTOR_WORDS);
	dsp_hw_read(DSP_COMMAND_PREAD, 0, vector, RESET_VECTOR_WORDS);
	test_eq_u32("a write does not change the opcode", BRANCH_TO_ROM[0], vector[0]);
	test_eq_u32("a write does not change the address", BRANCH_TO_ROM[1], vector[1]);
}

static void test_shared_ram(void) {
	test_category("Shared RAM");
	uint16_t last = TEAK_SHARED_RAM_SIZE - 1;
	DSP_HW_SHARED[last] = 0x1234;
	test_eq_u32("the DSP reads a word of the MCU", 0x1234, dsp_hw_read_data(TEAK_SHARED_RAM_BASE + last));
	dsp_hw_write_data(TEAK_SHARED_RAM_BASE + last, 0x5678);
	test_eq_u32("the MCU reads a word of the DSP", 0x5678, DSP_HW_SHARED[last]);
}

static void test_transfers(void) {
	test_category("Boot commands");
	uint16_t words[DSP_HW_TRANSFER_WORDS];
	for (uint16_t i = 0; i < DSP_HW_TRANSFER_WORDS; i++)
		words[i] = i * 0x1235;
	dsp_hw_write(DSP_COMMAND_DLOAD, TEAK_XRAM_BASE, words, DSP_HW_TRANSFER_WORDS);
	for (uint16_t i = 0; i < DSP_HW_TRANSFER_WORDS; i++)
		DSP_HW_SHARED[DSP_HW_DATA_INDEX + i] = 0;
	dsp_hw_read(DSP_COMMAND_DREAD, TEAK_XRAM_BASE, words, DSP_HW_TRANSFER_WORDS);
	uint16_t matches = 0;
	for (uint16_t i = 0; i < DSP_HW_TRANSFER_WORDS; i++)
		matches += words[i] == (uint16_t) (i * 0x1235);
	test_eq_u32("a transfer fills the shared RAM", DSP_HW_TRANSFER_WORDS, matches);
}

static void test_reset_values(void) {
	test_category("Registers after a reset");
	test_eq_u32("INT_EINT0", 0, dsp_hw_read_data(TEAK_INT_EINT0));
	test_eq_u32("INT_EINT1", 0, dsp_hw_read_data(TEAK_INT_EINT1));
	test_eq_u32("INT_EINT2", 0, dsp_hw_read_data(TEAK_INT_EINT2));
	test_eq_u32("CIPH_CSTAT", 0, dsp_hw_read_data(TEAK_CIPH_CSTAT));
	test_eq_u32("TMR1_CTRL", 0, dsp_hw_read_data(TEAK_TMR1_CTRL));
	test_eq_u32("TMR1_CNT", 0, dsp_hw_read_data(TEAK_TMR1_CNT));
	test_eq_u32("TMR1_INT0", 0x0FFF, dsp_hw_read_data(TEAK_TMR1_INT0));
	test_eq_u32("TMR1_INT1", 0x0FFF, dsp_hw_read_data(TEAK_TMR1_INT1));
	test_eq_u32("TMR2_CTRL", 0, dsp_hw_read_data(TEAK_TMR2_CTRL));
	test_eq_u32("TMR2_CNT", 0, dsp_hw_read_data(TEAK_TMR2_CNT));
	test_eq_u32("TMR2_MAX", 0xFFFF, dsp_hw_read_data(TEAK_TMR2_MAX));
	test_eq_u32("ACS_CTRL", 0, dsp_hw_read_data(TEAK_ACS_CTRL));
	test_eq_u32("MOD_CTRL", 0, dsp_hw_read_data(TEAK_MOD_CTRL));
	test_eq_u32("MOD_ACI", 0x007F, dsp_hw_read_data(TEAK_MOD_ACI));
	test_eq_u32("MOD_ACQ", 0x007F, dsp_hw_read_data(TEAK_MOD_ACQ));
	test_eq_u32("I2S_CTRL", 0x0800, dsp_hw_read_data(TEAK_I2S_CTRL));
	test_eq_u32("XBIU_CTRL", 0, dsp_hw_read_data(TEAK_XBIU_CTRL));
	test_eq_u32("DSP_ID", DSP_HW_HARDWARE_VERSION, dsp_hw_read_data(TEAK_DSP_ID));
}

int main(void) {
	test_start("DSP memory and boot loop");
	if (!dsp_hw_reset())
		return test_finish();
	test_reset_values();
	test_reset_vector();
	test_ram();
	test_repeated_ram();
	test_shared_ram();
	test_transfers();
	return test_finish();
}
