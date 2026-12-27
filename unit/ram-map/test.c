#include "irq.h"
#include "pec.h"
#include "test.h"

#define RAM_SIZE 0x200000UL
#define RGSZ_4M 10
#define RGSZ_8M 11
#define FREE_RAM 0x60000UL
#define KERNELS_ADDRESS 0x68000UL
#define CODE_ADDRESS 0x69000UL
#define CODE_WORDS 4
#define SRAM_BLOCK 0x800UL
#define SRAM_BLOCKS_START 0x28000UL
#define SRAM_END 0x50000UL
#define SRAM_BLOCKS ((SRAM_END - SRAM_BLOCKS_START) / SRAM_BLOCK)
#define BLOCK_MARK 0x5000
#define WORD(address) (*(volatile uint16_t __huge *) (uint32_t) (address))
#define BYTE(address) (*(volatile uint8_t __huge *) (uint32_t) (address))

struct switch_case {
	const char *name;
	uint32_t address;
	bool is_external;
	bool is_external_without_roms1;
};

struct overlay_case {
	const char *name;
	uint32_t address;
	bool is_external;
};

uint16_t read_word(uint16_t syscon, uint16_t offset, uint16_t segment);
void write_word(uint16_t syscon, uint16_t offset, uint16_t segment, uint16_t value);
void kernels_end(void);
uint16_t return_one(void);
uint16_t return_two(void);

typedef uint16_t (*code_t)(void);
typedef uint16_t (*read_word_t)(uint16_t syscon, uint16_t offset, uint16_t segment);
typedef void (*write_word_t)(uint16_t syscon, uint16_t offset, uint16_t segment, uint16_t value);

static const struct switch_case SWITCH_CASES[] = {
	{ "000200", 0x000200, true, false },
	{ "007F00", 0x007F00, true, false },
	{ "008200", 0x008200, true, true },
	{ "00C000", 0x00C000, true, true },
	{ "010800", 0x010800, false, true },
	{ "017F00", 0x017F00, false, true },
	{ "018000", 0x018000, false, false },
	{ "030000", 0x030000, false, false },
	{ "04FFFE", 0x04FFFE, false, false },
	{ "050000", 0x050000, true, true },
};

// Only registers that keep their value are read.
static const struct overlay_case OVERLAY_CASES[] = {
	{ "EEFE is external", 0xEEFE, true },
	{ "the X-Bus modules cover EFC8", 0xEFC8, false },
	{ "the ESFRs cover F07C", 0xF07C, false },
	{ "the internal RAM covers F200", 0xF200, false },
	{ "the internal RAM covers FA00", 0xFA00, false },
	{ "the internal RAM covers FDFE", 0xFDFE, false },
	{ "the SFRs cover FE0E", 0xFE0E, false },
	{ "the SFRs cover FFF6", 0xFFF6, false },
	{ "the next segment is internal", 0x10800, false },
	{ "the first word after the SRAM is external", 0x50000, true },
};

static uint16_t set_window(uint16_t size_code) {
	volatile uint16_t __sfr *window = (EBU_BUSCON1_1 & EBU_BUSCON1__BUSACT) ? &EBU_ADDRSEL1_1 : &EBU_ADDRSEL1_0;
	uint16_t saved = *window & EBU_ADDRSEL1__RGSZ;
	*window = (*window & ~EBU_ADDRSEL1__RGSZ) | size_code;
	return saved;
}

static void copy_code(uint32_t address, uint32_t from, uint16_t words) {
	for (uint32_t offset = 0; offset < 2UL * words; offset += 2)
		WORD(address + offset) = WORD(from + offset);
}

// SYSCON switches the SRAM with the test off, so the code that writes it is in the external RAM.
static void copy_kernels(void) {
	copy_code(KERNELS_ADDRESS, (uint32_t) read_word, ((uint32_t) kernels_end - (uint32_t) read_word) / 2);
}

static uint16_t read_with_syscon(uint16_t syscon, uint32_t address) {
	return ((read_word_t) KERNELS_ADDRESS)(syscon, address, address >> 16);
}

static void write_with_syscon(uint16_t syscon, uint32_t address, uint16_t value) {
	uint32_t offset = (uint32_t) write_word - (uint32_t) read_word;
	((write_word_t) (KERNELS_ADDRESS + offset))(syscon, address, address >> 16, value);
}

static void test_size(void) {
	test_category("Size of the external RAM");
	WORD(FREE_RAM) = 0;
	for (uint32_t line = 2; line < RAM_SIZE; line <<= 1) {
		uint32_t address = FREE_RAM ^ line;
		if (address >= SRAM_END)
			WORD(address) = 0x1111;
	}
	bool is_independent = WORD(FREE_RAM) == 0;
	uint16_t saved = set_window(RGSZ_8M);
	for (uint16_t copy = 0; copy < 4; copy++)
		WORD(FREE_RAM + copy * RAM_SIZE) = copy + 1;
	uint16_t last = WORD(FREE_RAM);
	set_window(saved);
	test_check("each address line below 2 MiB selects another word", is_independent);
	test_eq_u32("the RAM repeats 4 times in 8 MiB", 4, last);
}

static void test_mirror(void) {
	test_category("Mirror of the external RAM");
	uint16_t saved = set_window(RGSZ_4M);
	WORD(FREE_RAM) = 0x1234;
	uint16_t first_word = WORD(FREE_RAM + RAM_SIZE);
	WORD(FREE_RAM + RAM_SIZE) = 0x5678;
	uint16_t written_word = WORD(FREE_RAM);
	BYTE(FREE_RAM + RAM_SIZE) = 0xAA;
	uint16_t low_byte = WORD(FREE_RAM);
	BYTE(FREE_RAM + RAM_SIZE + 1) = 0xBB;
	uint16_t high_byte = WORD(FREE_RAM);

	WORD(FREE_RAM + 2) = 0;
	PEC_POINTERS[0].source = (uint16_t) FREE_RAM;
	PEC_POINTERS[0].destination = (uint16_t) FREE_RAM + 2;
	uint16_t segment = FREE_RAM >> 16;
	PEC_PECSN0_0 = (segment << PEC_PECSN0__SRC_SHIFT) | ((segment | (RAM_SIZE >> 16)) << PEC_PECSN0__DST_SHIFT);
	PEC_PECC0_0 = 2 << PEC_PECC0__COUNT_SHIFT;
	IRQ_CONTROL(GPT_CAPREL_IRQ) = ITC_IC_IR | ITC_IC_IE | (14 << ITC_IC_ILVL_SHIFT);
	CORE_PSW |= CORE_PSW_IEN;
	test_settle();
	CORE_PSW &= ~CORE_PSW_IEN;
	IRQ_CONTROL(GPT_CAPREL_IRQ) = 0;
	PEC_PECSN0_0 = 0;
	uint16_t transferred = WORD(FREE_RAM + 2);
	set_window(saved);

	test_eq_u32("a word is read through the mirror", 0x1234, first_word);
	test_eq_u32("a word is written through the mirror", 0x5678, written_word);
	test_eq_u32("a low byte is written through the mirror", 0x56AA, low_byte);
	test_eq_u32("a high byte is written through the mirror", 0xBBAA, high_byte);
	test_eq_u32("the PEC writes through the mirror", 0xBBAA, transferred);
}

static void test_mirrored_code(void) {
	test_category("Code in the mirror");
	uint16_t saved = set_window(RGSZ_4M);
	copy_code(CODE_ADDRESS, (uint32_t) return_one, CODE_WORDS);
	uint16_t first = ((code_t) (CODE_ADDRESS + RAM_SIZE))();
	copy_code(CODE_ADDRESS + RAM_SIZE, (uint32_t) return_two, CODE_WORDS);
	uint16_t second = ((code_t) CODE_ADDRESS)();
	uint16_t third = ((code_t) (CODE_ADDRESS + RAM_SIZE))();
	set_window(saved);
	test_eq_u32("code runs through the mirror", 1, first);
	test_eq_u32("code written through the mirror runs", 2, second);
	test_eq_u32("the mirror runs the new code too", 2, third);
}

// The external RAM is always visible 2 MiB higher, so its word is the same under the internal memory.
static void test_switches(void) {
	uint16_t syscon = CORE_SYSCON;
	uint16_t saved = set_window(RGSZ_4M);
	for (unsigned int index = 0; index < ARRAY_SIZE(SWITCH_CASES); index++) {
		const struct switch_case *location = &SWITCH_CASES[index];
		WORD(location->address) = 0x1111;
		WORD(location->address + RAM_SIZE) = 0x2222;
		uint16_t on = WORD(location->address);
		uint16_t without_romen = read_with_syscon(syscon & ~CORE_SYSCON_ROMEN, location->address);
		uint16_t without_roms1 = read_with_syscon(syscon & ~CORE_SYSCON_ROMS1, location->address);
		uint16_t without_both = read_with_syscon(syscon & ~(CORE_SYSCON_ROMEN | CORE_SYSCON_ROMS1), location->address);
		test_category(location->name);
		test_check(location->is_external ? "is external" : "is internal", (on == 0x2222) == location->is_external);
		test_eq_u32("ROMEN=0 shows the external RAM", 0x2222, without_romen);
		test_check(location->is_external_without_roms1 ? "is external with ROMS1=0" : "is internal with ROMS1=0",
			(without_roms1 == 0x2222) == location->is_external_without_roms1);
		test_eq_u32("ROMEN=0 with ROMS1=0 shows the external RAM", 0x2222, without_both);
	}

	test_category("Writes with other settings");
	WORD(0x030000) = 0x1111;
	write_with_syscon(syscon & ~CORE_SYSCON_ROMEN, 0x030000, 0x3333);
	test_eq_u32("ROMEN=0 writes the external RAM", 0x3333, WORD(0x030000 + RAM_SIZE));
	test_eq_u32("the SRAM keeps its word", 0x1111, WORD(0x030000));
	WORD(0x003000) = 0x2222;
	write_with_syscon(syscon & ~CORE_SYSCON_ROMS1, 0x003000, 0x4444);
	test_eq_u32("ROMS1=0 writes the SRAM in the segment 0", 0x4444, WORD(0x013000));
	test_eq_u32("the external RAM keeps its word", 0x2222, WORD(0x003000));
	set_window(saved);
}

static void test_rom(void) {
	test_category("Boot ROM");
	uint16_t syscon = CORE_SYSCON;
	uint16_t mismatches = 0;
	uint16_t changes = 0;
	for (uint16_t offset = 0; offset < SRAM_BLOCK; offset += 2) {
		uint16_t value = WORD(0x010000UL + offset);
		if (read_with_syscon(syscon & ~CORE_SYSCON_ROMS1, offset) != value)
			mismatches++;
		WORD(0x010000UL + offset) = ~value;
		if (WORD(0x010000UL + offset) != value)
			changes++;
	}
	test_eq_u32("ROMS1=0 shows the same words in the segment 0", 0, mismatches);
	test_eq_u32("writes do not change it", 0, changes);
}

static void test_sram_blocks(void) {
	test_category("SRAM");
	uint16_t mismatches = 0;
	for (uint16_t block = 0; block < SRAM_BLOCKS; block++)
		WORD(SRAM_BLOCKS_START + block * SRAM_BLOCK) = BLOCK_MARK + block;
	for (uint16_t block = 0; block < SRAM_BLOCKS; block++) {
		if (WORD(SRAM_BLOCKS_START + block * SRAM_BLOCK) != BLOCK_MARK + block)
			mismatches++;
	}
	test_eq_u32("the blocks of 2 KiB do not repeat", 0, mismatches);
}

static void test_overlays(void) {
	test_category("Internal memory over the external RAM");
	uint16_t saved = set_window(RGSZ_4M);
	for (unsigned int index = 0; index < ARRAY_SIZE(OVERLAY_CASES); index++) {
		const struct overlay_case *overlay = &OVERLAY_CASES[index];
		uint16_t value = WORD(overlay->address);
		WORD(overlay->address + RAM_SIZE) = ~value;
		uint16_t expected = overlay->is_external ? ~value : value;
		test_eq_u32(overlay->name, expected, WORD(overlay->address));
		test_eq_u32("the external RAM keeps its word", (uint16_t) ~value, WORD(overlay->address + RAM_SIZE));
	}
	set_window(saved);
}

int main(void) {
	test_start("Memory map");
	test_size();
	test_mirror();
	test_mirrored_code();
	copy_kernels();
	test_switches();
	test_rom();
	test_sram_blocks();
	test_overlays();
	return test_finish();
}
