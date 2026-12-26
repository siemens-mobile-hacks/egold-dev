#include "irq.h"
#include "printf.h"
#include "test.h"
#include "vectors.h"

#define NODE(number) { &ITC_IC ## number, number }

struct node {
	volatile uint16_t __sfr *control;
	uint16_t vector;
};

static const struct node NODES[] = {
	NODE(16), NODE(17), NODE(18), NODE(19), NODE(20), NODE(21), NODE(22), NODE(23),
	NODE(24), NODE(25), NODE(26), NODE(27), NODE(28), NODE(29), NODE(30), NODE(31),
	NODE(32), NODE(33), NODE(34), NODE(35), NODE(36), NODE(37), NODE(38), NODE(39),
	NODE(40), NODE(41), NODE(42), NODE(43), NODE(44), NODE(45), NODE(46), NODE(47),
	NODE(48), NODE(49), NODE(50), NODE(51), NODE(52), NODE(53), NODE(54), NODE(55),
	NODE(56), NODE(57), NODE(58), NODE(59), NODE(60), NODE(61), NODE(62), NODE(63),
	NODE(64), NODE(65), NODE(66), NODE(67), NODE(68), NODE(69), NODE(70), NODE(71),
	NODE(72), NODE(73), NODE(74), NODE(75), NODE(76), NODE(77), NODE(78), NODE(79),
	NODE(80), NODE(81), NODE(82), NODE(83), NODE(84), NODE(85), NODE(86), NODE(87),
	NODE(88), NODE(89), NODE(90), NODE(91), NODE(92), NODE(93), NODE(94), NODE(95),
};

volatile uint16_t last_vector;

void vector_stubs(void);

static uint16_t raise_request(volatile uint16_t __sfr *control) {
	last_vector = 0;
	*control = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	CORE_PSW |= CORE_PSW_IEN;
	*control |= ITC_IC_IR;
	test_settle();
	CORE_PSW &= ~CORE_PSW_IEN;
	*control = 0;
	return last_vector;
}

int main(void) {
	test_start("Interrupt nodes");
	for (uint16_t index = 0; index < VECTOR_COUNT; index++)
		irq_set_handler(FIRST_VECTOR + index, (irq_handler_t) ((uint32_t) vector_stubs + index * VECTOR_STUB_SIZE));
	for (unsigned int index = 0; index < ARRAY_SIZE(NODES); index++) {
		char name[32];
		snprintf(name, sizeof(name), "%04X", (uint16_t) NODES[index].control);
		test_eq_u32(name, NODES[index].vector, raise_request(NODES[index].control));
	}
	return test_finish();
}
