#include "loopback.h"
#include "irq.h"
#include "test.h"

#define MODULE_ID 0x4503
#define FAST_RELOAD 3
#define SLOW_RELOAD 999
#define SLOW_BIT_US 154
#define WORD_BITS 16

static void test_reset_values(void) {
	test_category("Reset values");
	test_eq_u32("ID", MODULE_ID, SSC_ID);
	test_eq_u32("CON", 0, SSC_CON);
	test_eq_u32("BR", 0, SSC_BR);
	test_eq_u32("TB", 0, SSC_TB);
	test_eq_u32("RB", 0, SSC_RB);
}

static void test_widths(void) {
	test_category("Word widths");
	for (uint16_t width = 2; width <= WORD_BITS; width++) {
		uint16_t mask = UINT16_MAX >> (WORD_BITS - width);
		uint16_t received = 0;
		ssc_loopback_start(width - 1, FAST_RELOAD);
		test_check("the word is received", ssc_loopback_transfer(0xA55A, &received));
		test_eq_u32("RB has the bits of the word", 0xA55A & mask, received);
	}
}

static void test_formats(void) {
	static const uint16_t formats[] = {
		SSC_CON_HB_MSB,
		SSC_CON_PH_1,
		SSC_CON_PO_1,
		SSC_CON_HB_MSB | SSC_CON_PH_1 | SSC_CON_PO_1,
	};

	test_category("Serial formats");
	for (uint16_t index = 0; index < ARRAY_SIZE(formats); index++) {
		uint16_t received = 0;
		ssc_loopback_start(SSC_CON_BM_12 | formats[index], FAST_RELOAD);
		test_check("the word is received", ssc_loopback_transfer(0x0A5C, &received));
		test_eq_u32("the format keeps the value", 0x0A5C, received);
	}
}

static void test_control_while_enabled(void) {
	uint16_t received = 0;
	ssc_loopback_start(SSC_CON_BM_16, FAST_RELOAD);
	SSC_CON = SSC_CON_EN | SSC_CON_MS_MASTER;
	bool is_received = ssc_loopback_transfer(0xA55A, &received);
	SSC_CON = 0;
	uint16_t format = SSC_CON;

	test_category("CON written while the SSC is enabled");
	test_check("the loop-back stays on", is_received);
	test_eq_u32("the word width stays", 0xA55A, received);
	test_eq_u32("the disabled SSC shows the format again", SSC_CON_LB | SSC_CON_BM_16, format);
}

static void test_busy(void) {
	uint16_t received;
	ssc_loopback_start(SSC_CON_BM_16, SLOW_RELOAD);
	bool is_busy_before = (SSC_CON & SSC_CON_BSY) != 0;
	SSC_TB = 0x1111;
	bool is_busy_after_write = (SSC_CON & SSC_CON_BSY) != 0;
	ssc_wait_received(&received);
	test_settle();
	bool is_busy_after_word = (SSC_CON & SSC_CON_BSY) != 0;

	test_category("Busy flag");
	test_check("BSY is clear before the write", !is_busy_before);
	test_check("BSY is set right after the write", is_busy_after_write);
	test_check("BSY is clear after the word", !is_busy_after_word);
}

static void test_overwrite(void) {
	uint16_t words[3] = { 0 };
	ssc_loopback_start(SSC_CON_BM_16, SLOW_RELOAD);
	SSC_TB = 0x1111;
	test_delay_us(2 * SLOW_BIT_US);
	SSC_TB = 0x2222;
	SSC_TB = 0x3333;
	bool is_first_received = ssc_wait_received(&words[0]);
	bool is_second_received = ssc_wait_received(&words[1]);
	bool is_third_received = ssc_wait_received(&words[2]);

	test_category("TB written twice during a word");
	test_check("two words are sent", is_first_received && is_second_received && !is_third_received);
	test_eq_u32("the running word is not changed", 0x1111, words[0]);
	test_eq_u32("the last written word follows", 0x3333, words[1]);
}

static void test_disabled_write(void) {
	uint16_t received = 0;
	ssc_loopback_start(SSC_CON_BM_16, FAST_RELOAD);
	SSC_CON &= ~SSC_CON_EN;
	SSC_TB = 0x1111;
	SSC_CON |= SSC_CON_EN;
	bool is_sent = ssc_wait_received(&received);
	bool is_next_sent = ssc_loopback_transfer(0x2222, &received);

	test_category("TB written while the SSC is disabled");
	test_check("the word is not sent", !is_sent);
	test_check("the next word is sent", is_next_sent);
	test_eq_u32("RB has the next word", 0x2222, received);
}

static void test_disable_during_word(void) {
	uint16_t received = 0;
	ssc_loopback_start(SSC_CON_BM_16, SLOW_RELOAD);
	SSC_TB = 0x1111;
	test_delay_us(2 * SLOW_BIT_US);
	SSC_TB = 0x2222;
	SSC_CON &= ~SSC_CON_EN;
	test_delay_us(2 * WORD_BITS * SLOW_BIT_US);
	SSC_CON |= SSC_CON_EN;
	bool is_received = ssc_wait_received(&received);
	bool is_next_received = ssc_loopback_transfer(0x3333, &received);

	test_category("SSC disabled during a word");
	test_check("neither word is received", !is_received);
	test_check("the next word is received", is_next_received);
	test_eq_u32("RB has the next word", 0x3333, received);
}

static void test_repeated_read(void) {
	uint16_t received = 0;
	ssc_loopback_start(SSC_CON_BM_16, FAST_RELOAD);
	ssc_loopback_transfer(0x1234, &received);

	test_category("Second read of RB");
	test_eq_u32("RB has the word", 0x1234, received);
	test_eq_u32("RB keeps the word", 0x1234, SSC_RB);
}

int main(void) {
	test_start("Synchronous serial interface");
	test_reset_values();
	test_widths();
	test_formats();
	test_control_while_enabled();
	test_busy();
	test_overwrite();
	test_disabled_write();
	test_disable_during_word();
	test_repeated_read();
	ssc_loopback_stop();
	return test_finish();
}
