#include "dsp/dsp-hw.h"
#include "test.h"

#define KEYSTREAM_WORDS 16
#define NIBBLES_PER_WORD 4

// The GSM test vector: the key 0123456789ABCDEF and the frame 123456. The bit 0 of the word 0 is the first bit of the
// keystream. The words 0-7 are the downlink block, the words 8-15 are the uplink block.
static const uint16_t A51_KEYSTREAM[KEYSTREAM_WORDS] = {
	0x45D3, 0x6EAA, 0xBAE8, 0x38DC, 0xF4DE, 0x1594, 0x6D83, 0x0000,
	0xC09B, 0xF07A, 0x3754, 0x59C8, 0x2BA0, 0xDE15, 0x268D, 0x0001,
};
static const uint16_t A52_KEYSTREAM[KEYSTREAM_WORDS] = {
	0x39A2, 0xC311, 0xED41, 0xCDFF, 0x4B19, 0x769F, 0x28F0, 0x0001,
	0x5C0F, 0x7B35, 0xDAC7, 0xA67A, 0x5D01, 0x03D5, 0x649A, 0x0002,
};

// The unit does not write the unused words at the end of a block.
static void clear_keystream(void) {
	static const uint16_t ZEROS[TEAK_CIPHER_RAM_SIZE];
	dsp_hw_write(DSP_COMMAND_DLOAD, TEAK_CIPHER_RAM_BASE, ZEROS, TEAK_CIPHER_RAM_SIZE);
}

// Each word of the cipher RAM holds four bits, the first bit of the keystream is the bit 0.
static void read_keystream(uint16_t *words) {
	uint16_t nibbles[KEYSTREAM_WORDS * NIBBLES_PER_WORD];
	dsp_hw_read(DSP_COMMAND_DREAD, TEAK_CIPHER_RAM_BASE, nibbles, TEAK_CIPHER_RAM_SIZE);
	for (uint16_t i = 0; i < KEYSTREAM_WORDS; i++) {
		words[i] = 0;
		for (uint16_t j = 0; j < NIBBLES_PER_WORD; j++)
			words[i] |= nibbles[i * NIBBLES_PER_WORD + j] << (j * 4);
	}
}

static void test_algorithm(const char *name, uint16_t algorithm, const uint16_t *expected) {
	test_category(name);
	uint16_t keystream[KEYSTREAM_WORDS];
	clear_keystream();
	dsp_hw_write_data(TEAK_INT_RINT1, TEAK_INT_RINT1_CIPH);
	dsp_hw_write_data(TEAK_CIPH_CSTAT, algorithm);
	dsp_hw_write_data(TEAK_CIPH_CSTAT, algorithm | TEAK_CIPH_CSTAT_CACT);
	test_delay_us(1000);
	test_eq_u32("the unit stops", algorithm, dsp_hw_read_data(TEAK_CIPH_CSTAT));
	test_eq_u32("the end raises the interrupt", TEAK_INT_FINT1_CIPH,
		dsp_hw_read_data(TEAK_INT_FINT1) & TEAK_INT_FINT1_CIPH);
	read_keystream(keystream);
	test_eq_memory("the keystream", expected, keystream, sizeof(keystream));
}

int main(void) {
	test_start("DSP cipher unit");
	if (!dsp_hw_reset())
		return test_finish();
	dsp_hw_write_data(TEAK_CIPH_KEY0, 0xCDEF);
	dsp_hw_write_data(TEAK_CIPH_KEY1, 0x89AB);
	dsp_hw_write_data(TEAK_CIPH_KEY2, 0x4567);
	dsp_hw_write_data(TEAK_CIPH_KEY3, 0x0123);
	dsp_hw_write_data(TEAK_CIPH_TMOD26, 8);
	dsp_hw_write_data(TEAK_CIPH_TMOD51, 36);
	dsp_hw_write_data(TEAK_CIPH_SFNUM, 93);
	test_algorithm("A5/1", 0, A51_KEYSTREAM);
	test_algorithm("A5/2", TEAK_CIPH_CSTAT_A52, A52_KEYSTREAM);
	test_algorithm("A5/1 again", 0, A51_KEYSTREAM);
	return test_finish();
}
