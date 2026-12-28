#include "irq.h"
#include "kernels.h"
#include "printf.h"
#include "test.h"

#define REQUEST_LEVEL 5
#define NODE (REQUEST_LEVEL << ITC_IC_ILVL_SHIFT)

struct delay_case {
	const char *name;
	uint16_t (*kernel)(void);
	uint16_t control;
	uint16_t psw;
	uint16_t fewest;
	uint16_t most;
};

uint16_t delay_request(void);
uint16_t delay_node(void);
uint16_t delay_enable(void);
uint16_t delay_enable_by_move(void);
uint16_t delay_level(void);
uint16_t delay_level_by_move(void);
uint16_t delay_return(void);
void handle_request(void);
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
	test_waiting_jumps();
	return test_finish();
}
