#include "irq.h"
#include "kernels.h"
#include "printf.h"
#include "test.h"

#define REQUEST_LEVEL 5
#define GAPS 5
#define NODE (REQUEST_LEVEL << ITC_IC_ILVL_SHIFT)

struct delay_case {
	const char *name;
	uint16_t (*kernel)(void);
	uint16_t control;
	uint16_t psw;
	uint16_t fewest;
	uint16_t most;
};

struct cancel_case {
	const char *name;
	uint16_t (*kernels[GAPS])(void);
	uint16_t late_gaps;
};

uint16_t delay_request(void);
uint16_t delay_node(void);
uint16_t delay_enable(void);
uint16_t delay_enable_by_move(void);
uint16_t delay_level(void);
uint16_t delay_level_by_move(void);
uint16_t delay_return(void);
void handle_request(void);
uint16_t cancel_ien_0(void);
uint16_t cancel_ien_1(void);
uint16_t cancel_ien_2(void);
uint16_t cancel_ien_3(void);
uint16_t cancel_ien_4(void);
uint16_t cancel_ie_0(void);
uint16_t cancel_ie_1(void);
uint16_t cancel_ie_2(void);
uint16_t cancel_ie_3(void);
uint16_t cancel_ie_4(void);
uint16_t cancel_ir_0(void);
uint16_t cancel_ir_1(void);
uint16_t cancel_ir_2(void);
uint16_t cancel_ir_3(void);
uint16_t cancel_ir_4(void);
uint16_t cancel_level_0(void);
uint16_t cancel_level_1(void);
uint16_t cancel_level_2(void);
uint16_t cancel_level_3(void);
uint16_t cancel_level_4(void);
uint16_t cancel_atomic_0(void);
uint16_t cancel_atomic_1(void);
uint16_t cancel_atomic_2(void);
uint16_t cancel_atomic_3(void);
uint16_t cancel_atomic_4(void);
void handle_cancelled(void);
uint16_t wait_after_request(void);
uint16_t wait_after_sp_change(void);
void handle_overflow(void);

// The delays are clocks of the core, so the numbers hold only for simple instructions in the on-chip SRAM.
// After a lower ILVL they also depend on the phase of the arbitration, which repeats every 8 clocks.
static const struct delay_case DELAY_CASES[] = {
	{ "BSET IR", delay_request, NODE | ITC_IC_IE, PSW_ENABLED, 4, 4 },
	{ "BSET IE", delay_node, NODE | ITC_IC_IR, PSW_ENABLED, 4, 4 },
	{ "BSET IEN", delay_enable, NODE | ITC_IC_IE | ITC_IC_IR, 0, 4, 4 },
	{ "MOV PSW sets IEN", delay_enable_by_move, NODE | ITC_IC_IE | ITC_IC_IR, 0, 4, 4 },
	{ "BFLDH lowers ILVL", delay_level, NODE | ITC_IC_IE | ITC_IC_IR, PSW_MASKED, 2, 4 },
	{ "MOV PSW lowers ILVL", delay_level_by_move, NODE | ITC_IC_IE | ITC_IC_IR, PSW_MASKED, 2, 4 },
	{ "RETI lowers ILVL", delay_return, NODE | ITC_IC_IE | ITC_IC_IR, PSW_MASKED, 1, 2 },
	{ "RETI sets IEN", delay_return, NODE | ITC_IC_IE | ITC_IC_IR, 0, 3, 3 },
};

// The bit GAP of late_gaps is set when the interrupt comes in spite of an action GAP instructions after the request.
static const struct cancel_case CANCEL_CASES[] = {
	{ "BCLR IEN", { cancel_ien_0, cancel_ien_1, cancel_ien_2, cancel_ien_3, cancel_ien_4 }, 0x1C },
	{ "BCLR IE", { cancel_ie_0, cancel_ie_1, cancel_ie_2, cancel_ie_3, cancel_ie_4 }, 0x1C },
	{ "BCLR IR", { cancel_ir_0, cancel_ir_1, cancel_ir_2, cancel_ir_3, cancel_ir_4 }, 0x1C },
	{ "BFLDH raises ILVL", { cancel_level_0, cancel_level_1, cancel_level_2, cancel_level_3, cancel_level_4 }, 0x1C },
	{ "BCLR IEN in ATOMIC", { cancel_atomic_0, cancel_atomic_1, cancel_atomic_2, cancel_atomic_3, cancel_atomic_4 }, 0x1E },
};

static void test_interrupts(void) {
	test_category("Instructions before the interrupt");
	irq_set_handler(GPT_T4_IRQ, handle_request);
	for (unsigned int index = 0; index < ARRAY_SIZE(DELAY_CASES); index++) {
		const struct delay_case *delay = &DELAY_CASES[index];
		CORE_PSW = delay->psw;
		test_settle();
		IRQ_CONTROL(GPT_T4_IRQ) = delay->control;
		test_settle();
		uint16_t instructions = delay->kernel();
		CORE_PSW = 0;
		test_settle();
		IRQ_CONTROL(GPT_T4_IRQ) = 0;
		if (!test_check(delay->name, test_in_range(instructions, delay->fewest, delay->most)))
			printf("# %u instructions, expected %u-%u\n", instructions, delay->fewest, delay->most);
	}
}

static void test_cancelled_requests(void) {
	test_category("Interrupts that come in spite of a cancelled request");
	irq_set_handler(GPT_T4_IRQ, handle_cancelled);
	for (unsigned int index = 0; index < ARRAY_SIZE(CANCEL_CASES); index++) {
		const struct cancel_case *cancel = &CANCEL_CASES[index];
		uint16_t late_gaps = 0;
		for (uint16_t gap = 0; gap < GAPS; gap++) {
			IRQ_CONTROL(GPT_T4_IRQ) = NODE | ITC_IC_IE;
			CORE_PSW = PSW_ENABLED;
			test_settle();
			late_gaps |= cancel->kernels[gap]() << gap;
			IRQ_CONTROL(GPT_T4_IRQ) = 0;
			CORE_PSW = 0;
			test_settle();
		}
		test_eq_u32(cancel->name, cancel->late_gaps, late_gaps);
	}
}

static void test_waiting_jumps(void) {
	test_category("A trap ends a jump to itself");
	irq_set_handler(TRAP_STACK_OVERFLOW, handle_overflow);
	test_eq_u32("the jump right after a write of TFR", 0, wait_after_request());
	test_eq_u32("the jump right after SP passes STKOV", 0, wait_after_sp_change());
}

int main(void) {
	test_start("Delays of interrupts and traps");
	GPT_T4CON = 0;
	test_interrupts();
	test_cancelled_requests();
	test_waiting_jumps();
	return test_finish();
}
