#include "irq.h"
#include "isa/layout.h"

void isa_handle_class_b(void);
void isa_handle_stack_overflow(void);
void isa_handle_stack_underflow(void);
void isa_handle_trap(void);

void isa_install_handlers(void) {
	irq_set_handler(TRAP_CLASS_B, isa_handle_class_b);
	irq_set_handler(TRAP_STACK_OVERFLOW, isa_handle_stack_overflow);
	irq_set_handler(TRAP_STACK_UNDERFLOW, isa_handle_stack_underflow);
	irq_set_handler(ISA_TRAP_NUMBER, isa_handle_trap);
}
