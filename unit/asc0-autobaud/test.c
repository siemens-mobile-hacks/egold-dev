#include "irq.h"
#include "printf.h"
#include "sio.h"
#include "test.h"

#define CASE_TIMEOUT_MS 2000
#define LINE_SETUP_MS 250
#define SEND_DELAY_MS 350
#define HOST_RESTORE_MS 350
#define DETECTION_PARTS 6
#define DETECTION_PART_US 50000
#define CHARACTER_TIMEOUT_MS 40
#define NOT_RECEIVED 0xFFFF
#define FIXED_BAUD_RATE "QEMU models autobaud at fixed 115200 baud with 8N1 frames"

// 26 MHz * 218 / 512 is 0.1% above the 11.0592 MHz of the standard rates.
#define STANDARD_DIVIDER 218

#define ASYNC_8BIT ASC0_CON_M_ASYNC_8BIT
#define EVEN_7BIT ASC0_CON_M_ASYNC_PARITY_7BIT
#define ODD_7BIT (ASC0_CON_M_ASYNC_PARITY_7BIT | ASC0_CON_ODD)
#define EVEN_8BIT ASC0_CON_M_ASYNC_PARITY_8BIT
#define ODD_8BIT (ASC0_CON_M_ASYNC_PARITY_8BIT | ASC0_CON_ODD)
#define SMALL ASC0_ABSTAT_SCSDET
#define CAPITAL ASC0_ABSTAT_SCCDET
#define BOTH_INTERRUPTS (ASC0_ABCON_ABSTEN | ASC0_ABCON_ABDETEN)

// The host sends the characters and then "Zi" at the same rate and in the same format.
struct autobaud_case {
	const char *name;
	const char *format;
	uint32_t baud_rate;
	const char *characters;
	const char *next_characters;
	uint16_t control;
	uint16_t status;
	uint16_t next_values[2];
};

struct autobaud_result {
	uint16_t start_status;
	uint16_t start_control;
	uint16_t status;
	uint16_t control;
	uint16_t start_requests;
	uint16_t detect_requests;
	uint16_t next_values[2];
	bool is_detected;
};

// A 7-bit character with its parity bit is sent as 8 bits. The detector may lose the first character after a detection,
// so a character 0 comes first.
static const struct autobaud_case CASES[] = {
	{ "230400 baud", "8N1", 230400, "004154", "5A69", ASYNC_8BIT, CAPITAL, { 0x5A, 0x69 } },
	{ "115200 baud", "8N1", 115200, "006174", "5A69", ASYNC_8BIT, SMALL, { 0x5A, 0x69 } },
	{ "57600 baud", "8N1", 57600, "004154", "5A69", ASYNC_8BIT, CAPITAL, { 0x5A, 0x69 } },
	{ "38400 baud", "8N1", 38400, "006174", "5A69", ASYNC_8BIT, SMALL, { 0x5A, 0x69 } },
	{ "19200 baud", "8N1", 19200, "004154", "5A69", ASYNC_8BIT, CAPITAL, { 0x5A, 0x69 } },
	{ "9600 baud", "8N1", 9600, "006174", "5A69", ASYNC_8BIT, SMALL, { 0x5A, 0x69 } },
	{ "4800 baud", "8N1", 4800, "004154", "5A69", ASYNC_8BIT, CAPITAL, { 0x5A, 0x69 } },
	{ "2400 baud", "8N1", 2400, "006174", "5A69", ASYNC_8BIT, SMALL, { 0x5A, 0x69 } },
	{ "1200 baud", "8N1", 1200, "004154", "5A69", ASYNC_8BIT, CAPITAL, { 0x5A, 0x69 } },
	{ "7 bits, even parity, at", "8N1", 9600, "00E174", "5A69", EVEN_7BIT, SMALL, { 0x5A, 0x69 } },
	{ "7 bits, even parity, AT", "8N1", 9600, "0041D4", "5A69", EVEN_7BIT, CAPITAL, { 0x5A, 0x69 } },
	{ "7 bits, odd parity, at", "8N1", 9600, "0061F4", "DAE9", ODD_7BIT, SMALL, { 0xDA, 0xE9 } },
	{ "7 bits, odd parity, AT", "8N1", 9600, "00C154", "DAE9", ODD_7BIT, CAPITAL, { 0xDA, 0xE9 } },
	{ "8 bits, even parity, at", "8E1", 9600, "006174", "5A69", EVEN_8BIT, SMALL, { 0x5A, 0x69 } },
	{ "8 bits, even parity, AT", "8E1", 9600, "004154", "5A69", EVEN_8BIT, CAPITAL, { 0x5A, 0x69 } },
	{ "8 bits, odd parity, at", "8O1", 9600, "006174", "5A69", ODD_8BIT, SMALL, { 0x15A, 0x169 } },
	{ "8 bits, odd parity, AT", "8O1", 9600, "004154", "5A69", ODD_8BIT, CAPITAL, { 0x15A, 0x169 } },
};

static const struct autobaud_case AT_CASE = {
	"at", "8N1", 9600, "006174", "5A69", ASYNC_8BIT, SMALL, { 0x5A, 0x69 },
};
static const struct autobaud_case MIXED_CASE = { "aT", "8N1", 9600, "006154", "5A69", 0, 0, { 0, 0 } };
static const struct autobaud_case EVEN_CASE = { "at", "8E1", 9600, "006174", "5A69", 0, 0, { 0, 0 } };
static const struct autobaud_case SINGLE_CASE = { "at", "8E1", 9600, "6174", "5A69", 0, 0, { 0, 0 } };
static const struct autobaud_case DOUBLE_CASE = { "atat", "8E1", 9600, "61746174", "5A69", 0, 0, { 0, 0 } };

static volatile uint16_t start_requests;
static volatile uint16_t detect_requests;

__attribute__((interrupt(ASC0_ABSTART_IRQ))) static void handle_start(void) {
	start_requests++;
}

__attribute__((interrupt(ASC0_ABDET_IRQ))) static void handle_detection(void) {
	detect_requests++;
}

static void delay_ms(uint16_t ms) {
	while (ms--)
		test_delay_us(1000);
}

static void detector_start(uint16_t options, uint16_t divider) {
	ASC0_CON = 0;
	ASC0_BG = 0;
	ASC0_FDV = divider;
	(void) ASC0_RXB;
	ASC0_CON = ASC0_CON_M_ASYNC_8BIT | ASC0_CON_REN | ASC0_CON_FDE | ASC0_CON_CON_R;
	ASC0_ABCON = options | ASC0_ABCON_ABEN;
}

static bool wait_for_detection(void) {
	for (uint16_t part = 0; part < DETECTION_PARTS; part++) {
		stopwatch_t start = stopwatch_get();
		while (stopwatch_elapsed_us(start) < DETECTION_PART_US) {
			if (!(ASC0_ABCON & ASC0_ABCON_ABEN))
				return true;
		}
		wdt_serve();
	}
	return false;
}

static uint16_t receive_next(void) {
	if (!test_wait_for_flag(&IRQ_CONTROL(ASC0_RX_IRQ), ITC_IC_IR, CHARACTER_TIMEOUT_MS))
		return NOT_RECEIVED;
	IRQ_CONTROL(ASC0_RX_IRQ) = 0;
	return ASC0_RXB;
}

// The host changes the settings of its port at once and sends later, when the detector runs: the change makes noise.
static void detect(
	const struct autobaud_case *autobaud,
	uint16_t options,
	uint16_t divider,
	const char *host_command,
	struct autobaud_result *result
) {
	wdt_set_max_execution_time(CASE_TIMEOUT_MS);
	printf("# HOST-CMD: WAIT 20; FORMAT %s; BAUDRATE %lu; WAIT %u; SEND %s; %sWAIT 20; SEND %s; WAIT 30; BAUDRATE 115200; "
		"FORMAT 8N1\n", autobaud->format, autobaud->baud_rate, SEND_DELAY_MS, autobaud->characters, host_command,
		autobaud->next_characters);
	delay_ms(LINE_SETUP_MS);

	detector_start(options, divider);
	start_requests = 0;
	detect_requests = 0;
	IRQ_CONTROL(ASC0_ABSTART_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	IRQ_CONTROL(ASC0_ABDET_IRQ) = ITC_IC_IE | (6 << ITC_IC_ILVL_SHIFT);
	CORE_PSW |= CORE_PSW_IEN;
	result->start_status = ASC0_ABSTAT;
	result->start_control = ASC0_CON;
	result->is_detected = wait_for_detection();
	test_delay_us(1000);
	(void) ASC0_RXB;
	IRQ_CONTROL(ASC0_RX_IRQ) = 0;
	result->status = ASC0_ABSTAT;
	result->control = ASC0_CON;
	result->next_values[0] = result->is_detected ? receive_next() : NOT_RECEIVED;
	result->next_values[1] = result->is_detected ? receive_next() : NOT_RECEIVED;
	CORE_PSW &= ~CORE_PSW_IEN;
	IRQ_CONTROL(ASC0_ABSTART_IRQ) = 0;
	IRQ_CONTROL(ASC0_ABDET_IRQ) = 0;
	result->start_requests = start_requests;
	result->detect_requests = detect_requests;

	ASC0_ABCON = 0;
	sio_init();
	delay_ms(HOST_RESTORE_MS);
}

static void check_detection(const struct autobaud_case *autobaud, const struct autobaud_result *result) {
	test_check("the characters are detected", result->is_detected);
	test_eq_u32("the case of the letters", autobaud->status, result->status);
	test_eq_u32("the frame format", autobaud->control, result->control & (ASC0_CON_M | ASC0_CON_ODD));
	test_eq_u32("the first character after the detection", autobaud->next_values[0], result->next_values[0]);
	test_eq_u32("the second character after the detection", autobaud->next_values[1], result->next_values[1]);
}

static void test_cases(void) {
	for (unsigned int index = 0; index < ARRAY_SIZE(CASES); index++) {
		// The serial line of QEMU has no settings of its own.
		if (test_is_qemu() && CASES[index].baud_rate != 115200) {
			test_skip(CASES[index].name, FIXED_BAUD_RATE);
			continue;
		}
		struct autobaud_result result;
		detect(&CASES[index], 0, STANDARD_DIVIDER, "", &result);
		test_category(CASES[index].name);
		check_detection(&CASES[index], &result);
	}
}

static void test_divider(void) {
	// QEMU sends at 115200 baud, not at the 9600 baud of this case.
	if (test_is_qemu()) {
		test_skip("9600 baud with a divider clock 2 times higher", FIXED_BAUD_RATE);
		return;
	}
	struct autobaud_result result;
	detect(&AT_CASE, 0, 2 * STANDARD_DIVIDER, "", &result);
	test_category("9600 baud with a divider clock 2 times higher");
	check_detection(&AT_CASE, &result);
}

static void test_controls(void) {
	struct autobaud_result plain;
	struct autobaud_result automatic;
	struct autobaud_result mixed;
	detect(&AT_CASE, 0, STANDARD_DIVIDER, "", &plain);
	detect(&AT_CASE, ASC0_ABCON_AUREN, STANDARD_DIVIDER, "", &automatic);
	detect(&MIXED_CASE, 0, STANDARD_DIVIDER, "", &mixed);

	test_category("Detection control");
	test_eq_u32("ABEN sets DETWAIT", ASC0_ABSTAT_DETWAIT, plain.start_status);
	test_check("the receiver runs without AUREN", (plain.start_control & ASC0_CON_REN) != 0);
	test_check("AUREN stops the receiver", !(automatic.start_control & ASC0_CON_REN));
	test_check("the detection starts it again", automatic.is_detected && (automatic.control & ASC0_CON_REN));
	test_check("letters of different cases are not detected", !mixed.is_detected);
}

static void test_interrupts(void) {
	struct autobaud_result both;
	struct autobaud_result start_only;
	struct autobaud_result detect_only;
	detect(&AT_CASE, BOTH_INTERRUPTS, STANDARD_DIVIDER, "", &both);
	detect(&AT_CASE, ASC0_ABCON_ABSTEN, STANDARD_DIVIDER, "", &start_only);
	detect(&AT_CASE, ASC0_ABCON_ABDETEN, STANDARD_DIVIDER, "", &detect_only);

	test_category("Interrupts");
	printf("# requests: %u with both enables, %u with ABSTEN, %u with ABDETEN\n", both.start_requests,
		start_only.start_requests, detect_only.start_requests);
	test_check("ABSTEN and ABDETEN enable the start interrupt", both.start_requests != 0);
	test_eq_u32("ABSTEN alone does not", 0, start_only.start_requests);
	test_eq_u32("ABDETEN alone does not", 0, detect_only.start_requests);
	test_eq_u32("ABDETEN enables the detection interrupt", 1, detect_only.detect_requests);
	test_eq_u32("it does not depend on ABSTEN", 1, both.detect_requests);
	test_eq_u32("ABSTEN alone does not enable it", 0, start_only.detect_requests);
}

// The loss comes only after a second character with the parity bit 0.
static void test_lost_character(void) {
	// The serial line of QEMU has no parity bit.
	if (test_is_qemu()) {
		test_skip("First character after a detection", FIXED_BAUD_RATE);
		return;
	}
	struct autobaud_result first;
	struct autobaud_result single;
	struct autobaud_result again;
	struct autobaud_result repeated;
	detect(&EVEN_CASE, 0, STANDARD_DIVIDER, "", &first);
	detect(&SINGLE_CASE, 0, STANDARD_DIVIDER, "", &single);
	detect(&EVEN_CASE, 0, STANDARD_DIVIDER, "", &again);
	detect(&DOUBLE_CASE, 0, STANDARD_DIVIDER, "", &repeated);

	test_category("First character after a detection");
	test_check("the detections before it succeed", first.is_detected && again.is_detected);
	test_check("the next detection loses its first character", !single.is_detected);
	test_check("the next detection finds repeated letters", repeated.is_detected);
}

// The host compares the echo and stops the test if it is wrong.
static void test_echo(void) {
	struct autobaud_result during_detection;
	struct autobaud_result always;
	detect(&AT_CASE, ASC0_ABCON_ABEM_ECHO_DET, STANDARD_DIVIDER, "EXPECT 006174; ", &during_detection);
	detect(&AT_CASE, ASC0_ABCON_ABEM_ECHO_ALWAYS, STANDARD_DIVIDER, "EXPECT 006174; ", &always);

	test_category("Echo");
	test_check("the detection works with the echo during the detection", during_detection.is_detected);
	test_check("the detection works with the permanent echo", always.is_detected);
}

int main(void) {
	test_start("Serial interface ASC0, autobaud detection");
	irq_set_handler(ASC0_ABSTART_IRQ, handle_start);
	irq_set_handler(ASC0_ABDET_IRQ, handle_detection);
	test_cases();
	test_divider();
	test_controls();
	test_interrupts();
	test_lost_character();
	test_echo();
	return test_finish();
}
