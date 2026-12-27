#include "irq.h"
#include "kernels.h"
#include "printf.h"
#include "test.h"

// Much longer than TIMER_TICKS and much shorter than a whole period of T4.
#define OVERFLOW_US 100

struct write_case {
	const char *name;
	void (*run)(uint16_t gap);
};

void write_bset(uint16_t gap);
void write_bfldl(uint16_t gap);
void write_bmov(uint16_t gap);
void write_or(uint16_t gap);

static const struct write_case WRITE_CASES[] = {
	{ "BSET and BCLR", write_bset },
	{ "BFLDL", write_bfldl },
	{ "BMOV and BMOVN", write_bmov },
};

static uint16_t count_lost_requests(void (*run)(uint16_t gap)) {
	uint16_t lost = 0;
	for (uint16_t gap = 0; gap <= MAX_GAP; gap++) {
		run(gap);
		test_delay_us(OVERFLOW_US);
		lost += (IRQ_CONTROL(GPT_T4_IRQ) & ITC_IC_IR) == 0;
		GPT_T4CON = 0;
	}
	return lost;
}

int main(void) {
	test_start("Bits that the hardware sets during a write");
	for (unsigned int index = 0; index < ARRAY_SIZE(WRITE_CASES); index++)
		test_eq_u32(WRITE_CASES[index].name, 0, count_lost_requests(WRITE_CASES[index].run));
	printf("# OR of the whole register loses %u of %u requests\n", count_lost_requests(write_or), MAX_GAP + 1);
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
	return test_finish();
}
