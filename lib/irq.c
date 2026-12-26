#include "irq.h"

#define JMPS_OPCODE 0xFA

struct trap_vector {
	uint16_t opcode_segment;
	uint16_t offset;
};

void irq_set_handler(uint16_t irq, irq_handler_t handler) {
	volatile struct trap_vector __huge *vectors = (volatile struct trap_vector __huge *) 0;
	uint32_t address = (uint32_t) handler;
	vectors[irq].opcode_segment = JMPS_OPCODE | (uint16_t) (address >> 16) << 8;
	vectors[irq].offset = address;
}
