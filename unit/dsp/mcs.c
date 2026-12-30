#include "dsp/dsp-hw.h"
#include "irq.h"
#include "test.h"

// The boot loop uses the flag 0.
#define FLAG_A MCS_MCU_CFS_CFS4
#define FLAG_B MCS_MCU_CFS_CFS15
#define SEMAPHORE MCS_MCU_SEMS_SEMS3

static void test_flags(void) {
	test_category("Communication flags");
	MCS_MCU_CFS = FLAG_A;
	test_eq_u32("the DSP sees a flag of the MCU", FLAG_A, dsp_hw_read_data(TEAK_MCS_CFSTA) & (FLAG_A | FLAG_B));
	dsp_hw_write_data(TEAK_MCS_CFSET, FLAG_B);
	test_eq_u32("both sides set the same flags", FLAG_A | FLAG_B, MCS_MCU_CFSTA);
	dsp_hw_write_data(TEAK_MCS_CFR, FLAG_A);
	test_eq_u32("the DSP resets a flag of the MCU", FLAG_B, MCS_MCU_CFSTA);
	MCS_MCU_CFR = FLAG_B;
	test_eq_u32("the MCU resets a flag of the DSP", 0, MCS_MCU_CFSTA);
}

// The status bit of a side is 0 while this side has the semaphore.
static void test_semaphores(void) {
	test_category("Semaphores");
	MCS_MCU_SEMS = SEMAPHORE;
	test_eq_u32("the MCU takes a free semaphore", 0, MCS_MCU_SEM & SEMAPHORE);
	dsp_hw_write_data(TEAK_MCS_MCU_SEMS, SEMAPHORE);
	test_eq_u32("the DSP waits for the semaphore", SEMAPHORE, dsp_hw_read_data(TEAK_MCS_MCU_SEM) & SEMAPHORE);
	test_eq_u32("the MCU keeps the semaphore", 0, MCS_MCU_SEM & SEMAPHORE);
	MCS_MCU_SEMR = SEMAPHORE;
	test_eq_u32("the DSP gets the released semaphore", 0, dsp_hw_read_data(TEAK_MCS_MCU_SEM) & SEMAPHORE);
	MCS_MCU_SEMS = SEMAPHORE;
	test_eq_u32("the MCU waits for the semaphore", SEMAPHORE, MCS_MCU_SEM & SEMAPHORE);
	dsp_hw_write_data(TEAK_MCS_MCU_SEMR, SEMAPHORE);
	test_eq_u32("the MCU gets the released semaphore", 0, MCS_MCU_SEM & SEMAPHORE);
	MCS_MCU_SEMR = SEMAPHORE;
}

static void clear_mcu_requests(void) {
	IRQ_CONTROL(INTR_EXT_DSP0_IRQ) = 0;
	IRQ_CONTROL(INTR_EXT_DSP1_IRQ) = 0;
	IRQ_CONTROL(INTR_EXT_DSP2_IRQ) = 0;
}

static uint16_t get_mcu_requests(void) {
	uint16_t requests = IRQ_CONTROL(INTR_EXT_DSP0_IRQ) ? 1 : 0;
	requests |= IRQ_CONTROL(INTR_EXT_DSP1_IRQ) ? 2 : 0;
	requests |= IRQ_CONTROL(INTR_EXT_DSP2_IRQ) ? 4 : 0;
	return requests;
}

static void test_dsp_to_mcu(void) {
	test_category("DSP to MCU interrupts");
	static const uint16_t LINES[] = { TEAK_INT_TOMCU_TOMCU0, TEAK_INT_TOMCU_TOMCU1, TEAK_INT_TOMCU_TOMCU2 };
	clear_mcu_requests();
	MCS_MCU_CFS = FLAG_A;
	dsp_hw_write_data(TEAK_MCS_CFSET, FLAG_B);
	MCS_MCU_CFR = FLAG_A | FLAG_B;
	test_eq_u32("a flag does not raise a request", 0, get_mcu_requests());
	for (uint16_t i = 0; i < 6; i++) {
		uint16_t line = i % 3;
		clear_mcu_requests();
		dsp_hw_write_data(TEAK_INT_TOMCU, LINES[line]);
		test_eq_u32(i < 3 ? "the first write raises the request" : "the second write raises the request",
			1 << line, get_mcu_requests());
	}
	clear_mcu_requests();
}

static void test_mcu_to_dsp(void) {
	test_category("MCU to DSP interrupts");
	static const uint16_t FLAGS[] = { TEAK_INT_FINT0, TEAK_INT_FINT0, TEAK_INT_FINT1 };
	static const uint16_t RESETS[] = { TEAK_INT_RINT0, TEAK_INT_RINT0, TEAK_INT_RINT1 };
	static const uint16_t MASKS[] = { TEAK_INT_FINT0_MCU1, TEAK_INT_FINT0_MCU2, TEAK_INT_FINT1_MCU3 };
	for (uint16_t i = 0; i < 3; i++) {
		uint16_t line = 1 << (INTR_EXT_MCU_DSP_INT_ACK_MCU_TO_DSP_IRQ_SHIFT + 1 + i);
		dsp_hw_write_data(RESETS[i], MASKS[i]);
		INTR_EXT_MCU_DSP_INT_ACK = line;
		INTR_EXT_MCU_DSP_INT_ACK = 0;
		test_eq_u32("a pulse sets the flag", MASKS[i], dsp_hw_read_data(FLAGS[i]) & MASKS[i]);
		dsp_hw_write_data(RESETS[i], MASKS[i]);
		test_eq_u32("the DSP resets the flag", 0, dsp_hw_read_data(FLAGS[i]) & MASKS[i]);
	}
}

int main(void) {
	test_start("DSP communication");
	if (!dsp_hw_reset())
		return test_finish();
	test_flags();
	test_semaphores();
	test_dsp_to_mcu();
	test_mcu_to_dsp();
	return test_finish();
}
