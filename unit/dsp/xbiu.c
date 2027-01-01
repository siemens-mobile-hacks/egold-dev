#include "dsp/dsp-hw.h"
#include "dsp/xbiu.inc"
#include "printf.h"
#include "test.h"

#define INTERNAL_RAM_ADDRESS 0xF600
#define INTERNAL_RAM MMIO16(INTERNAL_RAM_ADDRESS)
#define TRANSFER_TIMEOUT_US 1000

#define ADDRESS_LOW_INDEX 0x1F0
#define ADDRESS_HIGH_INDEX 0x1F1
#define CONTROL_INDEX 0x1F2
#define DONE_INDEX 0x1F3
#define SAMPLE_COUNT 0x80
#define PLL_LOCK_US 1000

static void run_transfer(uint16_t address, uint16_t instruction) {
	dsp_hw_write_data(TEAK_XBIU_SD_ADDRL, address);
	dsp_hw_write_data(TEAK_XBIU_SD_ADDRH, 0);
	dsp_hw_write_data(TEAK_XBIU_CTRL, instruction | TEAK_XBIU_CTRL_RQACK);
	stopwatch_t start = stopwatch_get();
	while (dsp_hw_read_data(TEAK_XBIU_CTRL) & TEAK_XBIU_CTRL_RQACK) {
		if (stopwatch_elapsed_us(start) >= TRANSFER_TIMEOUT_US) {
			test_check("the transfer ends", false);
			return;
		}
	}
}

static uint16_t read_word(uint16_t address) {
	run_transfer(address, TEAK_XBIU_CTRL_INSTR_WORD_READ);
	return dsp_hw_read_data(TEAK_XBIU_DATA_R);
}

static void write_data(uint16_t address, uint16_t instruction, uint16_t value) {
	dsp_hw_write_data(TEAK_XBIU_DATA_W, value);
	run_transfer(address, instruction);
}

// The word n of the shared RAM holds the control register n + 4 clocks of the core after the start of a read.
static uint16_t measure_read_clocks(void) {
	if (!dsp_hw_reset())
		return 0;
	DSP_HW_SHARED[ADDRESS_LOW_INDEX] = INTERNAL_RAM_ADDRESS;
	DSP_HW_SHARED[ADDRESS_HIGH_INDEX] = 0;
	DSP_HW_SHARED[CONTROL_INDEX] = TEAK_XBIU_CTRL_INSTR_WORD_READ | TEAK_XBIU_CTRL_RQACK;
	if (dsp_hw_execute_image(DSP_XBIU_IMAGE, DONE_INDEX) == NULL)
		return 0;
	uint16_t clocks = 0;
	while (clocks < SAMPLE_COUNT && (DSP_HW_SHARED[clocks] & TEAK_XBIU_CTRL_RQACK))
		clocks++;
	return clocks;
}

static void test_duration(void) {
	test_category("Duration");
	uint16_t oscillator_clocks = measure_read_clocks();

	uint16_t saved_core_clk = CGU_CORE_CLK;
	uint16_t saved_dsp_ctrl = CGU_DSP_CTRL;
	CGU_CORE_CLK = (saved_core_clk & ~CGU_CORE_CLK_MODULE_CLK) | CGU_CORE_CLK_PLL_ENABLE;
	CGU_DSP_CTRL = saved_dsp_ctrl | CGU_DSP_CTRL_DIV2;
	test_delay_us(PLL_LOCK_US);
	CGU_CORE_CLK |= CGU_CORE_CLK_DSP_PLL;
	uint16_t pll_clocks = measure_read_clocks();
	CGU_CORE_CLK &= ~CGU_CORE_CLK_DSP_PLL;
	CGU_CORE_CLK = saved_core_clk;
	CGU_DSP_CTRL = saved_dsp_ctrl;
	test_delay_us(PLL_LOCK_US);

	printf("# the request is set for %u clocks at 26 MHz, %u clocks at 78 MHz\n", oscillator_clocks, pll_clocks);
	test_check("the request stays set for 0.6 us", test_in_range(oscillator_clocks, 8, 20));
	test_check("a faster DSP waits for more clocks", test_in_range(pll_clocks, 32, 56));
}

int main(void) {
	test_start("DSP access to the MCU memory");
	if (!dsp_hw_reset())
		return test_finish();
	uint16_t saved_word = INTERNAL_RAM;

	test_category("Read");
	INTERNAL_RAM = 0x55AA;
	test_eq_u32("a word of the internal RAM", 0x55AA, read_word(INTERNAL_RAM_ADDRESS));
	DSP_HW_SHARED[TEAK_SHARED_RAM_SIZE - 1] = 0x7788;
	test_eq_u32("a word of the shared RAM", 0x7788,
		read_word(DSP_HW_SHARED_ADDRESS + (TEAK_SHARED_RAM_SIZE - 1) * 2));
	test_eq_u32("a core register", SCU_IDCHIP, read_word((uint16_t) &SCU_IDCHIP));
	test_eq_u32("a register on the X-Bus", MCS_MCU_CFID, read_word((uint16_t) &MCS_MCU_CFID));

	test_category("Write");
	write_data(INTERNAL_RAM_ADDRESS, TEAK_XBIU_CTRL_INSTR_WORD_WRITE, 0x1234);
	test_eq_u32("a word of the internal RAM", 0x1234, INTERNAL_RAM);
	INTERNAL_RAM = 0x55AA;
	write_data(INTERNAL_RAM_ADDRESS, TEAK_XBIU_CTRL_INSTR_BYTE_WRITE, 0x1234);
	test_eq_u32("the byte instruction writes a whole word", 0x1234, INTERNAL_RAM);
	uint16_t saved_reload = GPT_CAPREL;
	write_data((uint16_t) &GPT_CAPREL, TEAK_XBIU_CTRL_INSTR_WORD_WRITE, 0xBEEF);
	test_eq_u32("a register", 0xBEEF, GPT_CAPREL);
	GPT_CAPREL = saved_reload;

	test_duration();

	INTERNAL_RAM = saved_word;
	return test_finish();
}
