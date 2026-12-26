#include "trace.h"
#include "irq.h"
#include "printf.h"
#include "test.h"

#define SAMPLE_PRESCALER 1
#define SAMPLE_TICKS 16250
#define RESET_TIMEOUT_US 150000

void trace_sample(void);

void trace_start(void) {
	volatile uint16_t __huge *words = (volatile uint16_t __huge *) TRACE_ADDRESS;
	for (uint16_t index = 0; index < sizeof(struct trace_record) / 2; index++)
		words[index] = 0;
	test_expect_restart();
	test_delay_us(1000);
	irq_set_handler(GPT_T4_IRQ, trace_sample);
	GPT_T4CON = 0;
	GPT_T4 = -SAMPLE_TICKS;
	IRQ_CONTROL(GPT_T4_IRQ) = ITC_IC_IE | (13 << ITC_IC_ILVL_SHIFT);
	WDT_WDTCON = WDT_WDTCON_WDTIN;
	__asm__ volatile("srvwdt");
	CORE_PSW |= CORE_PSW_IEN;
	GPT_T4CON = GPT_T4CON_T4R | SAMPLE_PRESCALER;
}

void trace_wait_for_reset(void) {
	for (uint16_t index = 0; index < 4; index++)
		test_delay_us(RESET_TIMEOUT_US);
	test_check("the internal watchdog resets the chip", false);
}

void trace_print(void) {
	printf("# step %u, IP=%04X CSP=%04X PSW=%04X SP=%04X\n# values:", TRACE_RECORD->step, TRACE_RECORD->ip,
		TRACE_RECORD->csp, TRACE_RECORD->psw, TRACE_RECORD->sp);
	for (uint16_t index = 0; index < TRACE_VALUES_MAX; index++)
		printf(" %04X", TRACE_RECORD->values[index]);
	printf("\n");
}
