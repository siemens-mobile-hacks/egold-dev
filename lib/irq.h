#pragma once

#include "egold.h"

#define IRQ_CONTROL_NAME(irq) ITC_IC ## irq
#define IRQ_CONTROL_EXPAND(irq) IRQ_CONTROL_NAME(irq)
#define IRQ_CONTROL(irq) IRQ_CONTROL_EXPAND(irq)

#define IRQ_REQUEST_BIT(irq) SFR_BIT(IRQ_CONTROL(irq), 7)
