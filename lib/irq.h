#pragma once

#include "egold.h"

#define IRQ_CONTROL_NAME(irq) ITC_IC ## irq
#define IRQ_CONTROL_EXPAND(irq) IRQ_CONTROL_NAME(irq)
#define IRQ_CONTROL(irq) IRQ_CONTROL_EXPAND(irq)

#define IRQ_REQUEST_BIT(irq) SFR_BIT(IRQ_CONTROL(irq), 7)

#ifndef __ASSEMBLER__
typedef void (*irq_handler_t)(void);

// The handler is a function with the attribute interrupt(irq). The number is also the trap number.
void irq_set_handler(uint16_t irq, irq_handler_t handler);
#endif
