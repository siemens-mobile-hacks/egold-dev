#pragma once
// IWYU pragma: private, include <egold.h>
#include <egold.h>

// GPIO numbers


// IRQ numbers
#define	GPT_T3_IRQ	IRQ_ITC(35)
#define	ASC0_TX_IRQ	IRQ_ITC(42)
#define	PEC_EOP_IRQ	IRQ_ITC(95)


// ASC0
// Asynchronous/synchronous serial interface ASC with FIFOs, autobaud detection and flow control (see ip/ifx/USART)
/* Transmit buffer */
#define	ASC0_TXB				MMIO16(0xF03E)
#define	ASC0_TXB_TD_VALUE		GENMASK(8, 0)	 // Transmit data
#define	ASC0_TXB_TD_VALUE_SHIFT	0


// GPT
// General purpose timer unit: block GPT1 with T2-T4, block GPT2 with T5, T6 and CAPREL (see GPT12 in AURIX TC27x datasheet)
/* Core timer T3 */
#define	GPT_T3							MMIO16(0xF0C8)

/* Core timer T3 control */
#define	GPT_T3CON						MMIO16(0xFFB2)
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
/* Interrupt control of one source */
#define	ITC_IC95			MMIO16(0xF15E)
#define	ITC_IC42			MMIO16(0xF166)
#define	ITC_IC35			MMIO16(0xFF62)
#define	ITC_IC_GLVL			GENMASK(1, 0)	 // Group level
#define	ITC_IC_GLVL_SHIFT	0
#define	ITC_IC_ILVL			GENMASK(5, 2)	 // Interrupt priority level
#define	ITC_IC_ILVL_SHIFT	2
#define	ITC_IC_IE			BIT(6)			 // Interrupt enable
#define	ITC_IC_IR			BIT(7)			 // Interrupt request
#define	ITC_IC_GPX			BIT(8)			 // Group priority extension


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
// Peripheral event controller of the C166S V1
/* Extended transfer count of the even channels 8-14 */
#define	PEC_PECXC8_(n)			MMIO16(0xFEB0 + ((n) * 0x2))
#define	PEC_PECXC8_0			MMIO16(0xFEB0)
#define	PEC_PECXC8_1			MMIO16(0xFEB2)
#define	PEC_PECXC8_2			MMIO16(0xFEB4)
#define	PEC_PECXC8_3			MMIO16(0xFEB6)

/* Segment pointers of the channels 12-15 */
#define	PEC_PECSN12_(n)			MMIO16(0xFEB8 + ((n) * 0x2))
#define	PEC_PECSN12_0			MMIO16(0xFEB8)
#define	PEC_PECSN12_1			MMIO16(0xFEBA)
#define	PEC_PECSN12_2			MMIO16(0xFEBC)
#define	PEC_PECSN12_3			MMIO16(0xFEBE)
#define	PEC_PECSN12__SRC		GENMASK(7, 0)					 // Source segment
#define	PEC_PECSN12__SRC_SHIFT	0
#define	PEC_PECSN12__DST		GENMASK(15, 8)					 // Destination segment
#define	PEC_PECSN12__DST_SHIFT	8

/* Control of the channels 0-7 */
#define	PEC_PECC0_(n)			MMIO16(0xFEC0 + ((n) * 0x2))
#define	PEC_PECC0_0				MMIO16(0xFEC0)
#define	PEC_PECC0_1				MMIO16(0xFEC2)
#define	PEC_PECC0_2				MMIO16(0xFEC4)
#define	PEC_PECC0_3				MMIO16(0xFEC6)
#define	PEC_PECC0_4				MMIO16(0xFEC8)
#define	PEC_PECC0_5				MMIO16(0xFECA)
#define	PEC_PECC0_6				MMIO16(0xFECC)
#define	PEC_PECC0_7				MMIO16(0xFECE)
#define	PEC_PECC0__COUNT		GENMASK(7, 0)					 // Transfer count
#define	PEC_PECC0__COUNT_SHIFT	0
#define	PEC_PECC0__BWT			BIT(8)							 // Byte transfer
#define	PEC_PECC0__INC			GENMASK(10, 9)					 // Pointer increment
#define	PEC_PECC0__INC_SHIFT	9
#define	PEC_PECC0__INC_NONE		0x0
#define	PEC_PECC0__INC_DST		0x200
#define	PEC_PECC0__INC_SRC		0x400
#define	PEC_PECC0__CL			BIT(11)							 // Channel link
#define	PEC_PECC0__PLEV			GENMASK(13, 12)					 // Priority level group
#define	PEC_PECC0__PLEV_SHIFT	12
#define	PEC_PECC0__EOPINT		BIT(14)							 // End of PEC interrupt through EOPIC
#define	PEC_PECC0__PT			BIT(15)							 // Long transfer count, only on the channels 0, 2, 4 and 6

/* Segment pointers of the channels 0-7 */
#define	PEC_PECSN0_(n)			MMIO16(0xFED0 + ((n) * 0x2))
#define	PEC_PECSN0_0			MMIO16(0xFED0)
#define	PEC_PECSN0_1			MMIO16(0xFED2)
#define	PEC_PECSN0_2			MMIO16(0xFED4)
#define	PEC_PECSN0_3			MMIO16(0xFED6)
#define	PEC_PECSN0_4			MMIO16(0xFED8)
#define	PEC_PECSN0_5			MMIO16(0xFEDA)
#define	PEC_PECSN0_6			MMIO16(0xFEDC)
#define	PEC_PECSN0_7			MMIO16(0xFEDE)
#define	PEC_PECSN0__SRC			GENMASK(7, 0)					 // Source segment
#define	PEC_PECSN0__SRC_SHIFT	0
#define	PEC_PECSN0__DST			GENMASK(15, 8)					 // Destination segment
#define	PEC_PECSN0__DST_SHIFT	8

/* Segment pointers of the channels 8-11 */
#define	PEC_PECSN8_(n)			MMIO16(0xFEE0 + ((n) * 0x2))
#define	PEC_PECSN8_0			MMIO16(0xFEE0)
#define	PEC_PECSN8_1			MMIO16(0xFEE2)
#define	PEC_PECSN8_2			MMIO16(0xFEE4)
#define	PEC_PECSN8_3			MMIO16(0xFEE6)
#define	PEC_PECSN8__SRC			GENMASK(7, 0)					 // Source segment
#define	PEC_PECSN8__SRC_SHIFT	0
#define	PEC_PECSN8__DST			GENMASK(15, 8)					 // Destination segment
#define	PEC_PECSN8__DST_SHIFT	8

/* Control of the channels 8-11 */
#define	PEC_PECC8_(n)			MMIO16(0xFEE8 + ((n) * 0x2))
#define	PEC_PECC8_0				MMIO16(0xFEE8)
#define	PEC_PECC8_1				MMIO16(0xFEEA)
#define	PEC_PECC8_2				MMIO16(0xFEEC)
#define	PEC_PECC8_3				MMIO16(0xFEEE)
#define	PEC_PECC8__COUNT		GENMASK(7, 0)					 // Transfer count
#define	PEC_PECC8__COUNT_SHIFT	0
#define	PEC_PECC8__BWT			BIT(8)							 // Byte transfer
#define	PEC_PECC8__INC			GENMASK(10, 9)					 // Pointer increment
#define	PEC_PECC8__INC_SHIFT	9
#define	PEC_PECC8__INC_NONE		0x0
#define	PEC_PECC8__INC_DST		0x200
#define	PEC_PECC8__INC_SRC		0x400
#define	PEC_PECC8__CL			BIT(11)							 // Channel link
#define	PEC_PECC8__PLEV			GENMASK(13, 12)					 // Priority level group
#define	PEC_PECC8__PLEV_SHIFT	12
#define	PEC_PECC8__EOPINT		BIT(14)							 // End of PEC interrupt through EOPIC

/* Extended transfer count of the even channels 0-6 */
#define	PEC_PECXC0_(n)			MMIO16(0xFEF0 + ((n) * 0x2))
#define	PEC_PECXC0_0			MMIO16(0xFEF0)
#define	PEC_PECXC0_1			MMIO16(0xFEF2)
#define	PEC_PECXC0_2			MMIO16(0xFEF4)
#define	PEC_PECXC0_3			MMIO16(0xFEF6)

/* Control of the channels 12-15 */
#define	PEC_PECC12_(n)			MMIO16(0xFEF8 + ((n) * 0x2))
#define	PEC_PECC12_0			MMIO16(0xFEF8)
#define	PEC_PECC12_1			MMIO16(0xFEFA)
#define	PEC_PECC12_2			MMIO16(0xFEFC)
#define	PEC_PECC12_3			MMIO16(0xFEFE)
#define	PEC_PECC12__COUNT		GENMASK(7, 0)					 // Transfer count
#define	PEC_PECC12__COUNT_SHIFT	0
#define	PEC_PECC12__BWT			BIT(8)							 // Byte transfer
#define	PEC_PECC12__INC			GENMASK(10, 9)					 // Pointer increment
#define	PEC_PECC12__INC_SHIFT	9
#define	PEC_PECC12__INC_NONE	0x0
#define	PEC_PECC12__INC_DST		0x200
#define	PEC_PECC12__INC_SRC		0x400
#define	PEC_PECC12__CL			BIT(11)							 // Channel link
#define	PEC_PECC12__PLEV		GENMASK(13, 12)					 // Priority level group
#define	PEC_PECC12__PLEV_SHIFT	12
#define	PEC_PECC12__EOPINT		BIT(14)							 // End of PEC interrupt through EOPIC

/* End of PEC interrupts of the channels 0-7 */
#define	PEC_PECISNC				MMIO16(0xFFA8)
#define	PEC_PECISNC_C0IE		BIT(0)							 // Channel 0 interrupt enable
#define	PEC_PECISNC_C0IR		BIT(1)							 // Channel 0 interrupt request
#define	PEC_PECISNC_C1IE		BIT(2)							 // Channel 1 interrupt enable
#define	PEC_PECISNC_C1IR		BIT(3)							 // Channel 1 interrupt request
#define	PEC_PECISNC_C2IE		BIT(4)							 // Channel 2 interrupt enable
#define	PEC_PECISNC_C2IR		BIT(5)							 // Channel 2 interrupt request
#define	PEC_PECISNC_C3IE		BIT(6)							 // Channel 3 interrupt enable
#define	PEC_PECISNC_C3IR		BIT(7)							 // Channel 3 interrupt request
#define	PEC_PECISNC_C4IE		BIT(8)							 // Channel 4 interrupt enable
#define	PEC_PECISNC_C4IR		BIT(9)							 // Channel 4 interrupt request
#define	PEC_PECISNC_C5IE		BIT(10)							 // Channel 5 interrupt enable
#define	PEC_PECISNC_C5IR		BIT(11)							 // Channel 5 interrupt request
#define	PEC_PECISNC_C6IE		BIT(12)							 // Channel 6 interrupt enable
#define	PEC_PECISNC_C6IR		BIT(13)							 // Channel 6 interrupt request
#define	PEC_PECISNC_C7IE		BIT(14)							 // Channel 7 interrupt enable
#define	PEC_PECISNC_C7IR		BIT(15)							 // Channel 7 interrupt request

/* End of PEC interrupts of the channels 8-15 */
#define	PEC_PECXISNC			MMIO16(0xFFBA)
#define	PEC_PECXISNC_C8IE		BIT(0)							 // Channel 8 interrupt enable
#define	PEC_PECXISNC_C8IR		BIT(1)							 // Channel 8 interrupt request
#define	PEC_PECXISNC_C9IE		BIT(2)							 // Channel 9 interrupt enable
#define	PEC_PECXISNC_C9IR		BIT(3)							 // Channel 9 interrupt request
#define	PEC_PECXISNC_C10IE		BIT(4)							 // Channel 10 interrupt enable
#define	PEC_PECXISNC_C10IR		BIT(5)							 // Channel 10 interrupt request
#define	PEC_PECXISNC_C11IE		BIT(6)							 // Channel 11 interrupt enable
#define	PEC_PECXISNC_C11IR		BIT(7)							 // Channel 11 interrupt request
#define	PEC_PECXISNC_C12IE		BIT(8)							 // Channel 12 interrupt enable
#define	PEC_PECXISNC_C12IR		BIT(9)							 // Channel 12 interrupt request
#define	PEC_PECXISNC_C13IE		BIT(10)							 // Channel 13 interrupt enable
#define	PEC_PECXISNC_C13IR		BIT(11)							 // Channel 13 interrupt request
#define	PEC_PECXISNC_C14IE		BIT(12)							 // Channel 14 interrupt enable
#define	PEC_PECXISNC_C14IR		BIT(13)							 // Channel 14 interrupt request
#define	PEC_PECXISNC_C15IE		BIT(14)							 // Channel 15 interrupt enable
#define	PEC_PECXISNC_C15IR		BIT(15)							 // Channel 15 interrupt request
