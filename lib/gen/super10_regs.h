#pragma once
// IWYU pragma: private, include <egold.h>
#include <egold.h>

// GPIO numbers


// IRQ numbers
#define	GPT_T3_IRQ	IRQ_ITC(35)
#define	ASC0_TX_IRQ	IRQ_ITC(42)


// ASC0
// Asynchronous/synchronous serial interface ASC with FIFOs, autobaud detection and flow control (see ip/ifx/USART)
/* Transmit buffer */
#define	ASC0_TXB				MMIO16(0xFEB0)
#define	ASC0_TXB_TD_VALUE		GENMASK(8, 0)	 // Transmit data
#define	ASC0_TXB_TD_VALUE_SHIFT	0


// GPT
// General purpose timer unit: block GPT1 with T2-T4, block GPT2 with T5, T6 and CAPREL (see GPT12 in AURIX TC27x datasheet)
/* Core timer T3 */
#define	GPT_T3							MMIO16(0xFE42)

/* Core timer T3 control */
#define	GPT_T3CON						MMIO16(0xFF42)
#define	GPT_T3CON_T3I					GENMASK(2, 0)	 // Input selection: prescaler in timer mode
#define	GPT_T3CON_T3I_SHIFT				0
#define	GPT_T3CON_T3M					GENMASK(5, 3)	 // Mode
#define	GPT_T3CON_T3M_SHIFT				3
#define	GPT_T3CON_T3M_TIMER				0x0
#define	GPT_T3CON_T3M_COUNTER			0x8
#define	GPT_T3CON_T3M_GATED_LOW			0x10
#define	GPT_T3CON_T3M_GATED_HIGH		0x18
#define	GPT_T3CON_T3M_INCREMENTAL		0x30
#define	GPT_T3CON_T3M_INCREMENTAL_EDGE	0x38
#define	GPT_T3CON_T3R					BIT(6)			 // Run
#define	GPT_T3CON_T3UD					BIT(7)			 // Count down
#define	GPT_T3CON_T3UDE					BIT(8)			 // External direction control
#define	GPT_T3CON_T3OE					BIT(9)			 // Output enable
#define	GPT_T3CON_T3OTL					BIT(10)			 // Output toggle latch
#define	GPT_T3CON_BPS1					GENMASK(12, 11)	 // Prescaler of the timer block GPT1
#define	GPT_T3CON_BPS1_SHIFT			11
#define	GPT_T3CON_BPS1_DIV8				0x0
#define	GPT_T3CON_BPS1_DIV4				0x800
#define	GPT_T3CON_BPS1_DIV32			0x1000
#define	GPT_T3CON_BPS1_DIV16			0x1800
#define	GPT_T3CON_T3EDGE				BIT(13)			 // Edge detected
#define	GPT_T3CON_T3CHDIR				BIT(14)			 // Direction changed
#define	GPT_T3CON_T3RDIR				BIT(15)			 // Direction


// ITC
// C166 interrupt controller
#define	ITC_BNKSEL_BASE		0xEC20
#define	ITC_BNKSEL_SIZE		0x8
#define	ITC_BNKSEL(n)		MMIO16(ITC_BNKSEL_BASE + ((n) * 0x2))

/* Interrupt control of one source */
#define	ITC_IC35			MMIO16(0xFF62)
#define	ITC_IC42			MMIO16(0xFF6C)
#define	ITC_IC_GLVL			GENMASK(1, 0)							 // Group level
#define	ITC_IC_GLVL_SHIFT	0
#define	ITC_IC_ILVL			GENMASK(5, 2)							 // Interrupt priority level
#define	ITC_IC_ILVL_SHIFT	2
#define	ITC_IC_IE			BIT(6)									 // Interrupt enable
#define	ITC_IC_IR			BIT(7)									 // Interrupt request
#define	ITC_IC_GPX			BIT(8)									 // Group priority extension


// WDT
// Watchdog timer of the C166 family (XC167-16 System Units, C167CR)
/* Counter */
#define	WDT_WDT					MMIO16(0xFEAE)

/* Control */
#define	WDT_WDTCON				MMIO16(0xFFAE)
#define	WDT_WDTCON_WDTIN		BIT(0)			 // Input clock selection
#define	WDT_WDTCON_WDTR			BIT(1)			 // Reset by the watchdog
#define	WDT_WDTCON_SWR			BIT(2)			 // Reset by software
#define	WDT_WDTCON_SHWR			BIT(3)			 // Short hardware reset
#define	WDT_WDTCON_LHWR			BIT(4)			 // Long hardware reset
#define	WDT_WDTCON_PONR			BIT(5)			 // Power-on reset
#define	WDT_WDTCON_WDTPRE		BIT(7)			 // Input prescaler
#define	WDT_WDTCON_WDTREL		GENMASK(15, 8)	 // Reload value of the high byte
#define	WDT_WDTCON_WDTREL_SHIFT	8


// PEC
// Peripheral event controller of the C166 and C167
/* Channel control */
#define	PEC_PECC(n)				MMIO16(0xFEC0 + ((n) * 0x2))
#define	PEC_PECC0				MMIO16(0xFEC0)
#define	PEC_PECC1				MMIO16(0xFEC2)
#define	PEC_PECC2				MMIO16(0xFEC4)
#define	PEC_PECC3				MMIO16(0xFEC6)
#define	PEC_PECC4				MMIO16(0xFEC8)
#define	PEC_PECC5				MMIO16(0xFECA)
#define	PEC_PECC6				MMIO16(0xFECC)
#define	PEC_PECC7				MMIO16(0xFECE)
#define	PEC_PECC_COUNT			GENMASK(7, 0)					 // Transfer count
#define	PEC_PECC_COUNT_SHIFT	0
#define	PEC_PECC_BWT			BIT(8)							 // Byte transfer
#define	PEC_PECC_INC			GENMASK(10, 9)					 // Pointer increment
#define	PEC_PECC_INC_SHIFT		9
#define	PEC_PECC_INC_NONE		0x0
#define	PEC_PECC_INC_DST		0x200
#define	PEC_PECC_INC_SRC		0x400
