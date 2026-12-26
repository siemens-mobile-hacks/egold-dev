#pragma once
// IWYU pragma: private, include <egold.h>
#include <egold.h>

// GPIO numbers
#define	GPIO_P4_1	3649
#define	GPIO_P7_3	3715
#define	GPIO_P7_4	3716


// IRQ numbers
#define	SCU_FEX0_IRQ		IRQ_ITC(24)
#define	GPT_T2_IRQ			IRQ_ITC(34)
#define	GPT_T3_IRQ			IRQ_ITC(35)
#define	GPT_T4_IRQ			IRQ_ITC(36)
#define	GPT_T5_IRQ			IRQ_ITC(37)
#define	GPT_T6_IRQ			IRQ_ITC(38)
#define	GPT_CAPREL_IRQ		IRQ_ITC(39)
#define	ASC0_TX_IRQ			IRQ_ITC(42)
#define	ASC0_RX_IRQ			IRQ_ITC(43)
#define	ASC0_ERR_IRQ		IRQ_ITC(44)
#define	ASC1_TX_IRQ			IRQ_ITC(56)
#define	ASC1_RX_IRQ			IRQ_ITC(57)
#define	ASC1_ERR_IRQ		IRQ_ITC(58)
#define	ASC1_TB_IRQ			IRQ_ITC(59)
#define	ASC0_TB_IRQ			IRQ_ITC(71)
#define	ASC0_ABSTART_IRQ	IRQ_ITC(72)
#define	PEC_EOP_IRQ			IRQ_ITC(76)
#define	ASC0_ABDET_IRQ		IRQ_ITC(82)


// ASC0
// Asynchronous/synchronous serial interface with FIFOs, autobaud detection and flow control
/* Autobaud status */
#define	ASC0_ABSTAT						MMIO16(0xF0B8)
#define	ASC0_ABSTAT_FCSDET				BIT(0)			 // First character is a small letter
#define	ASC0_ABSTAT_FCCDET				BIT(1)			 // First character is a capital letter
#define	ASC0_ABSTAT_SCSDET				BIT(2)			 // Second character is a small letter
#define	ASC0_ABSTAT_SCCDET				BIT(3)			 // Second character is a capital letter
#define	ASC0_ABSTAT_DETWAIT				BIT(4)			 // Autobaud detection waits for the first character

/* FIFO status */
#define	ASC0_FSTAT						MMIO16(0xF0BA)
#define	ASC0_FSTAT_RXFFL				GENMASK(5, 0)	 // Receive FIFO filling level
#define	ASC0_FSTAT_RXFFL_SHIFT			0
#define	ASC0_FSTAT_TXFFL				GENMASK(13, 8)	 // Transmit FIFO filling level
#define	ASC0_FSTAT_TXFFL_SHIFT			8

/* Transmit FIFO control */
#define	ASC0_TXFCON						MMIO16(0xF0C4)
#define	ASC0_TXFCON_TXFEN				BIT(0)			 // FIFO enable
#define	ASC0_TXFCON_TXFFLU				BIT(1)			 // FIFO flush
#define	ASC0_TXFCON_TXTMEN				BIT(2)			 // Transparent mode enable
#define	ASC0_TXFCON_TXFITL				GENMASK(13, 8)	 // Interrupt trigger level
#define	ASC0_TXFCON_TXFITL_SHIFT		8

/* Receive FIFO control */
#define	ASC0_RXFCON						MMIO16(0xF0C6)
#define	ASC0_RXFCON_RXFEN				BIT(0)			 // FIFO enable
#define	ASC0_RXFCON_RXFFLU				BIT(1)			 // FIFO flush
#define	ASC0_RXFCON_RXTMEN				BIT(2)			 // Transparent mode enable
#define	ASC0_RXFCON_RXFITL				GENMASK(13, 8)	 // Interrupt trigger level
#define	ASC0_RXFCON_RXFITL_SHIFT		8

/* Autobaud control */
#define	ASC0_ABCON						MMIO16(0xF1B8)
#define	ASC0_ABCON_ABEN					BIT(0)			 // Autobaud detection enable
#define	ASC0_ABCON_AUREN				BIT(1)			 // Automatic control of the receiver enable
#define	ASC0_ABCON_ABSTEN				BIT(2)			 // Start of autobaud detection interrupt enable
#define	ASC0_ABCON_ABDETEN				BIT(3)			 // Autobaud detected interrupt enable
#define	ASC0_ABCON_FCDETEN				BIT(4)			 // Autobaud detected interrupt already after the first character
#define	ASC0_ABCON_ABEM					GENMASK(9, 8)	 // Echo mode
#define	ASC0_ABCON_ABEM_SHIFT			8
#define	ASC0_ABCON_ABEM_OFF				0x0
#define	ASC0_ABCON_ABEM_DETECTION		0x100
#define	ASC0_ABCON_ABEM_ALWAYS			0x200
#define	ASC0_ABCON_TXINV				BIT(10)			 // Transmitter inversion
#define	ASC0_ABCON_RXINV				BIT(11)			 // Receiver inversion

/* IrDA pulse mode and width */
#define	ASC0_PWM						MMIO16(0xFEAA)
#define	ASC0_PWM_PW_VALUE				GENMASK(7, 0)	 // Pulse width
#define	ASC0_PWM_PW_VALUE_SHIFT			0
#define	ASC0_PWM_IRPW					BIT(8)			 // Pulse width selection
#define	ASC0_PWM_IRPW_BIT_TIME_3_16		0x0
#define	ASC0_PWM_IRPW_PW_VALUE			0x100

/* Transmit buffer */
#define	ASC0_TBUF						MMIO16(0xFEB0)
#define	ASC0_TBUF_TD_VALUE				GENMASK(8, 0)	 // Transmit data
#define	ASC0_TBUF_TD_VALUE_SHIFT		0

/* Receive buffer */
#define	ASC0_RBUF						MMIO16(0xFEB2)
#define	ASC0_RBUF_RD_VALUE				GENMASK(8, 0)	 // Receive data
#define	ASC0_RBUF_RD_VALUE_SHIFT		0

/* Baud rate timer reload */
#define	ASC0_BG							MMIO16(0xFEB4)
#define	ASC0_BG_BR_VALUE				GENMASK(12, 0)	 // Reload value
#define	ASC0_BG_BR_VALUE_SHIFT			0

/* Fractional divider */
#define	ASC0_FDV						MMIO16(0xFEB6)
#define	ASC0_FDV_FD_VALUE				GENMASK(8, 0)	 // Divider value
#define	ASC0_FDV_FD_VALUE_SHIFT			0

/* Control */
#define	ASC0_CON						MMIO16(0xFFB0)
#define	ASC0_CON_M						GENMASK(2, 0)	 // Mode
#define	ASC0_CON_M_SHIFT				0
#define	ASC0_CON_M_SYNC_8BIT			0x0
#define	ASC0_CON_M_ASYNC_8BIT			0x1
#define	ASC0_CON_M_ASYNC_IRDA_8BIT		0x2
#define	ASC0_CON_M_ASYNC_PARITY_7BIT	0x3
#define	ASC0_CON_M_ASYNC_9BIT			0x4
#define	ASC0_CON_M_ASYNC_WAKE_UP_8BIT	0x5
#define	ASC0_CON_M_ASYNC_PARITY_8BIT	0x7
#define	ASC0_CON_STP					BIT(3)			 // Number of stop bits
#define	ASC0_CON_STP_ONE				0x0
#define	ASC0_CON_STP_TWO				0x8
#define	ASC0_CON_REN					BIT(4)			 // Receiver enable
#define	ASC0_CON_PEN					BIT(5)			 // Parity check enable, inverts the received data in the IrDA mode
#define	ASC0_CON_FEN					BIT(6)			 // Framing check enable
#define	ASC0_CON_OEN					BIT(7)			 // Overrun check enable
#define	ASC0_CON_PE						BIT(8)			 // Parity error flag
#define	ASC0_CON_FE						BIT(9)			 // Framing error flag
#define	ASC0_CON_OE						BIT(10)			 // Overrun error flag
#define	ASC0_CON_FDE					BIT(11)			 // Fractional divider enable
#define	ASC0_CON_ODD					BIT(12)			 // Odd parity
#define	ASC0_CON_BRS					BIT(13)			 // Prescaler selection
#define	ASC0_CON_BRS_DIV2				0x0
#define	ASC0_CON_BRS_DIV3				0x2000
#define	ASC0_CON_LB						BIT(14)			 // Loop-back mode
#define	ASC0_CON_CON_R					BIT(15)			 // Baud rate generator run

/* Module identification */
#define	ASC0_ID							MMIO16(0xFFF6)
#define	ASC0_ID_REV						GENMASK(4, 0)	 // Module revision
#define	ASC0_ID_REV_SHIFT				0
#define	ASC0_ID_CFG						GENMASK(7, 5)	 // Module configuration
#define	ASC0_ID_CFG_SHIFT				5
#define	ASC0_ID_NUMBER					GENMASK(15, 8)	 // Module number
#define	ASC0_ID_NUMBER_SHIFT			8


// ASC1
// Asynchronous/synchronous serial interface with FIFOs, autobaud detection and flow control
/* Transmit FIFO control */
#define	ASC1_TXFCON						MMIO16(0xF0A4)
#define	ASC1_TXFCON_TXFEN				BIT(0)			 // FIFO enable
#define	ASC1_TXFCON_TXFFLU				BIT(1)			 // FIFO flush
#define	ASC1_TXFCON_TXTMEN				BIT(2)			 // Transparent mode enable
#define	ASC1_TXFCON_TXFITL				GENMASK(13, 8)	 // Interrupt trigger level
#define	ASC1_TXFCON_TXFITL_SHIFT		8

/* Receive FIFO control */
#define	ASC1_RXFCON						MMIO16(0xF0A6)
#define	ASC1_RXFCON_RXFEN				BIT(0)			 // FIFO enable
#define	ASC1_RXFCON_RXFFLU				BIT(1)			 // FIFO flush
#define	ASC1_RXFCON_RXTMEN				BIT(2)			 // Transparent mode enable
#define	ASC1_RXFCON_RXFITL				GENMASK(13, 8)	 // Interrupt trigger level
#define	ASC1_RXFCON_RXFITL_SHIFT		8

/* FIFO status */
#define	ASC1_FSTAT						MMIO16(0xF0BE)
#define	ASC1_FSTAT_RXFFL				GENMASK(5, 0)	 // Receive FIFO filling level
#define	ASC1_FSTAT_RXFFL_SHIFT			0
#define	ASC1_FSTAT_TXFFL				GENMASK(13, 8)	 // Transmit FIFO filling level
#define	ASC1_FSTAT_TXFFL_SHIFT			8

/* Transmit buffer */
#define	ASC1_TBUF						MMIO16(0xFE70)
#define	ASC1_TBUF_TD_VALUE				GENMASK(8, 0)	 // Transmit data
#define	ASC1_TBUF_TD_VALUE_SHIFT		0

/* Receive buffer */
#define	ASC1_RBUF						MMIO16(0xFE72)
#define	ASC1_RBUF_RD_VALUE				GENMASK(8, 0)	 // Receive data
#define	ASC1_RBUF_RD_VALUE_SHIFT		0

/* Baud rate timer reload */
#define	ASC1_BG							MMIO16(0xFE74)
#define	ASC1_BG_BR_VALUE				GENMASK(12, 0)	 // Reload value
#define	ASC1_BG_BR_VALUE_SHIFT			0

/* Fractional divider */
#define	ASC1_FDV						MMIO16(0xFE76)
#define	ASC1_FDV_FD_VALUE				GENMASK(8, 0)	 // Divider value
#define	ASC1_FDV_FD_VALUE_SHIFT			0

/* IrDA pulse mode and width */
#define	ASC1_PWM						MMIO16(0xFEAC)
#define	ASC1_PWM_PW_VALUE				GENMASK(7, 0)	 // Pulse width
#define	ASC1_PWM_PW_VALUE_SHIFT			0
#define	ASC1_PWM_IRPW					BIT(8)			 // Pulse width selection
#define	ASC1_PWM_IRPW_BIT_TIME_3_16		0x0
#define	ASC1_PWM_IRPW_PW_VALUE			0x100

/* Control */
#define	ASC1_CON						MMIO16(0xFFB8)
#define	ASC1_CON_M						GENMASK(2, 0)	 // Mode
#define	ASC1_CON_M_SHIFT				0
#define	ASC1_CON_M_SYNC_8BIT			0x0
#define	ASC1_CON_M_ASYNC_8BIT			0x1
#define	ASC1_CON_M_ASYNC_IRDA_8BIT		0x2
#define	ASC1_CON_M_ASYNC_PARITY_7BIT	0x3
#define	ASC1_CON_M_ASYNC_9BIT			0x4
#define	ASC1_CON_M_ASYNC_WAKE_UP_8BIT	0x5
#define	ASC1_CON_M_ASYNC_PARITY_8BIT	0x7
#define	ASC1_CON_STP					BIT(3)			 // Number of stop bits
#define	ASC1_CON_STP_ONE				0x0
#define	ASC1_CON_STP_TWO				0x8
#define	ASC1_CON_REN					BIT(4)			 // Receiver enable
#define	ASC1_CON_PEN					BIT(5)			 // Parity check enable, inverts the received data in the IrDA mode
#define	ASC1_CON_FEN					BIT(6)			 // Framing check enable
#define	ASC1_CON_OEN					BIT(7)			 // Overrun check enable
#define	ASC1_CON_PE						BIT(8)			 // Parity error flag
#define	ASC1_CON_FE						BIT(9)			 // Framing error flag
#define	ASC1_CON_OE						BIT(10)			 // Overrun error flag
#define	ASC1_CON_FDE					BIT(11)			 // Fractional divider enable
#define	ASC1_CON_ODD					BIT(12)			 // Odd parity
#define	ASC1_CON_BRS					BIT(13)			 // Prescaler selection
#define	ASC1_CON_BRS_DIV2				0x0
#define	ASC1_CON_BRS_DIV3				0x2000
#define	ASC1_CON_LB						BIT(14)			 // Loop-back mode
#define	ASC1_CON_CON_R					BIT(15)			 // Baud rate generator run

/* Module identification */
#define	ASC1_ID							MMIO16(0xFFF4)
#define	ASC1_ID_REV						GENMASK(4, 0)	 // Module revision
#define	ASC1_ID_REV_SHIFT				0
#define	ASC1_ID_CFG						GENMASK(7, 5)	 // Module configuration
#define	ASC1_ID_CFG_SHIFT				5
#define	ASC1_ID_NUMBER					GENMASK(15, 8)	 // Module number
#define	ASC1_ID_NUMBER_SHIFT			8


// CAPCOM1
// Capture/compare unit 1: channels 0-7, timers T0 and T1
/* Capture/compare values of the channels 0-7 */
#define	CAPCOM1_CC0_7							MMIO16(0xFE8E)

/* Timer control */
#define	CAPCOM1_T01CON							MMIO16(0xFF50)
#define	CAPCOM1_T01CON_T0I						GENMASK(2, 0)	 // Timer T0 input selection: the prescaler in timer mode, the edge in counter mode
#define	CAPCOM1_T01CON_T0I_SHIFT				0
#define	CAPCOM1_T01CON_T0I_OVERFLOW_UNDERFLOW	0x0
#define	CAPCOM1_T01CON_T0I_RISING_EDGE			0x1
#define	CAPCOM1_T01CON_T0I_FALLING_EDGE			0x2
#define	CAPCOM1_T01CON_T0I_BOTH_EDGES			0x3
#define	CAPCOM1_T01CON_T0M						BIT(3)			 // Timer T0 mode
#define	CAPCOM1_T01CON_T0M_TIMER				0x0
#define	CAPCOM1_T01CON_T0M_COUNTER				0x8
#define	CAPCOM1_T01CON_T0R						BIT(6)			 // Timer T0 run
#define	CAPCOM1_T01CON_T1I						GENMASK(10, 8)	 // Timer T1 input selection: the prescaler in timer mode, the edge in counter mode
#define	CAPCOM1_T01CON_T1I_SHIFT				8
#define	CAPCOM1_T01CON_T1I_OVERFLOW_UNDERFLOW	0x0
#define	CAPCOM1_T01CON_T1I_RISING_EDGE			0x100
#define	CAPCOM1_T01CON_T1I_FALLING_EDGE			0x200
#define	CAPCOM1_T01CON_T1I_BOTH_EDGES			0x300
#define	CAPCOM1_T01CON_T1M						BIT(11)			 // Timer T1 mode
#define	CAPCOM1_T01CON_T1M_TIMER				0x0
#define	CAPCOM1_T01CON_T1M_COUNTER				0x800
#define	CAPCOM1_T01CON_T1R						BIT(14)			 // Timer T1 run

/* Module identification */
#define	CAPCOM1_ID								MMIO16(0xFFEC)
#define	CAPCOM1_ID_REV							GENMASK(7, 0)	 // Module revision
#define	CAPCOM1_ID_REV_SHIFT					0
#define	CAPCOM1_ID_NUMBER						GENMASK(15, 8)	 // Module number
#define	CAPCOM1_ID_NUMBER_SHIFT					8


// CAPCOM2
// Capture/compare unit 2: channels 16-23, timers T7 and T8
/* Timer control */
#define	CAPCOM2_T78CON							MMIO16(0xFF20)
#define	CAPCOM2_T78CON_T7I						GENMASK(2, 0)	 // Timer T7 input selection: the prescaler in timer mode, the edge in counter mode
#define	CAPCOM2_T78CON_T7I_SHIFT				0
#define	CAPCOM2_T78CON_T7I_OVERFLOW_UNDERFLOW	0x0
#define	CAPCOM2_T78CON_T7I_RISING_EDGE			0x1
#define	CAPCOM2_T78CON_T7I_FALLING_EDGE			0x2
#define	CAPCOM2_T78CON_T7I_BOTH_EDGES			0x3
#define	CAPCOM2_T78CON_T7M						BIT(3)			 // Timer T7 mode
#define	CAPCOM2_T78CON_T7M_TIMER				0x0
#define	CAPCOM2_T78CON_T7M_COUNTER				0x8
#define	CAPCOM2_T78CON_T7R						BIT(6)			 // Timer T7 run
#define	CAPCOM2_T78CON_T8I						GENMASK(10, 8)	 // Timer T8 input selection: the prescaler in timer mode, the edge in counter mode
#define	CAPCOM2_T78CON_T8I_SHIFT				8
#define	CAPCOM2_T78CON_T8I_OVERFLOW_UNDERFLOW	0x0
#define	CAPCOM2_T78CON_T8I_RISING_EDGE			0x100
#define	CAPCOM2_T78CON_T8I_FALLING_EDGE			0x200
#define	CAPCOM2_T78CON_T8I_BOTH_EDGES			0x300
#define	CAPCOM2_T78CON_T8M						BIT(11)			 // Timer T8 mode
#define	CAPCOM2_T78CON_T8M_TIMER				0x0
#define	CAPCOM2_T78CON_T8M_COUNTER				0x800
#define	CAPCOM2_T78CON_T8R						BIT(14)			 // Timer T8 run

/* Module identification */
#define	CAPCOM2_ID								MMIO16(0xFFEE)
#define	CAPCOM2_ID_REV							GENMASK(7, 0)	 // Module revision
#define	CAPCOM2_ID_REV_SHIFT					0
#define	CAPCOM2_ID_NUMBER						GENMASK(15, 8)	 // Module number
#define	CAPCOM2_ID_NUMBER_SHIFT					8


// CORE
// C166 core special function registers (C166S V1, XC167-16 System Units)
/* Core identification */
#define	CORE_CPUID					MMIO16(0xF00C)
#define	CORE_CPUID_REV				GENMASK(7, 0)					 // Core revision
#define	CORE_CPUID_REV_SHIFT		0
#define	CORE_CPUID_NUMBER			GENMASK(15, 8)					 // Module number
#define	CORE_CPUID_NUMBER_SHIFT		8

/* Data page pointer */
#define	CORE_DPP(n)					MMIO16(0xFE00 + ((n) * 0x2))
#define	CORE_DPP0					MMIO16(0xFE00)
#define	CORE_DPP1					MMIO16(0xFE02)
#define	CORE_DPP2					MMIO16(0xFE04)
#define	CORE_DPP3					MMIO16(0xFE06)
#define	CORE_DPP_PN					GENMASK(9, 0)					 // Data page number
#define	CORE_DPP_PN_SHIFT			0

/* Code segment pointer */
#define	CORE_CSP					MMIO16(0xFE08)
#define	CORE_CSP_SEGNR				GENMASK(7, 0)					 // Code segment number
#define	CORE_CSP_SEGNR_SHIFT		0

/* Multiply/divide high word */
#define	CORE_MDH					MMIO16(0xFE0C)

/* Multiply/divide low word */
#define	CORE_MDL					MMIO16(0xFE0E)

/* Context pointer */
#define	CORE_CP						MMIO16(0xFE10)

/* Stack pointer */
#define	CORE_SP						MMIO16(0xFE12)

/* Stack overflow limit */
#define	CORE_STKOV					MMIO16(0xFE14)

/* Stack underflow limit */
#define	CORE_STKUN					MMIO16(0xFE16)

/* Multiply/divide control */
#define	CORE_MDC					MMIO16(0xFF0E)
#define	CORE_MDC_STEPS				GENMASK(3, 0)					 // Steps left of an interrupted operation
#define	CORE_MDC_STEPS_SHIFT		0
#define	CORE_MDC_MDRIU				BIT(4)							 // Multiply/divide registers in use
#define	CORE_MDC_FLAGS				GENMASK(7, 5)					 // Result flags of an interrupted operation
#define	CORE_MDC_FLAGS_SHIFT		5

/* Program status word */
#define	CORE_PSW					MMIO16(0xFF10)
#define	CORE_PSW_N					BIT(0)							 // Negative
#define	CORE_PSW_C					BIT(1)							 // Carry
#define	CORE_PSW_V					BIT(2)							 // Overflow
#define	CORE_PSW_Z					BIT(3)							 // Zero
#define	CORE_PSW_E					BIT(4)							 // End of table
#define	CORE_PSW_MULIP				BIT(5)							 // Multiply/divide in progress
#define	CORE_PSW_USR0				BIT(6)							 // User flag 0
#define	CORE_PSW_USR1				BIT(7)							 // User flag 1
#define	CORE_PSW_BANK				GENMASK(9, 8)					 // Register bank
#define	CORE_PSW_BANK_SHIFT			8
#define	CORE_PSW_BANK_GLOBAL		0x0
#define	CORE_PSW_BANK_LOCAL1		0x200
#define	CORE_PSW_BANK_LOCAL2		0x300
#define	CORE_PSW_HLDEN				BIT(10)							 // Hold enable
#define	CORE_PSW_IEN				BIT(11)							 // Interrupt enable
#define	CORE_PSW_ILVL				GENMASK(15, 12)					 // Core priority level
#define	CORE_PSW_ILVL_SHIFT			12

/* System configuration */
#define	CORE_SYSCON					MMIO16(0xFF12)
#define	CORE_SYSCON_VISIBLE			BIT(1)							 // Accesses of the internal bus visible on the external bus
#define	CORE_SYSCON_XPEN			BIT(2)							 // X-Bus peripherals enable
#define	CORE_SYSCON_CSCFG			BIT(6)							 // Chip select configuration
#define	CORE_SYSCON_WRCFG			BIT(7)							 // Write configuration
#define	CORE_SYSCON_BYTDIS			BIT(9)							 // Byte high enable disable
#define	CORE_SYSCON_ROMEN			BIT(10)							 // Internal ROM enable
#define	CORE_SYSCON_SGTDIS			BIT(11)							 // Segmentation disable
#define	CORE_SYSCON_ROMS1			BIT(12)							 // Internal ROM in the segment 1
#define	CORE_SYSCON_STKSZ			GENMASK(15, 13)					 // System stack size
#define	CORE_SYSCON_STKSZ_SHIFT		13
#define	CORE_SYSCON_STKSZ_WORDS256	0x0
#define	CORE_SYSCON_STKSZ_WORDS128	0x2000
#define	CORE_SYSCON_STKSZ_WORDS64	0x4000
#define	CORE_SYSCON_STKSZ_WORDS32	0x6000
#define	CORE_SYSCON_STKSZ_WORDS512	0x8000
#define	CORE_SYSCON_STKSZ_LINEAR	0xE000

/* Constant zeros */
#define	CORE_ZEROS					MMIO16(0xFF1C)

/* Constant ones */
#define	CORE_ONES					MMIO16(0xFF1E)

/* Trap flags */
#define	CORE_TFR					MMIO16(0xFFAC)
#define	CORE_TFR_ILLBUS				BIT(0)							 // Illegal external bus access
#define	CORE_TFR_ILLINA				BIT(1)							 // Illegal instruction access
#define	CORE_TFR_ILLOPA				BIT(2)							 // Illegal word operand access
#define	CORE_TFR_PRTFLT				BIT(3)							 // Protection fault
#define	CORE_TFR_UNDOPC				BIT(7)							 // Undefined opcode
#define	CORE_TFR_DEBTRAP			BIT(12)							 // Debug trap
#define	CORE_TFR_STKUF				BIT(13)							 // Stack underflow
#define	CORE_TFR_STKOF				BIT(14)							 // Stack overflow
#define	CORE_TFR_NMI				BIT(15)							 // Non-maskable interrupt


// EBU
// External bus controller
/* Address windows 1-4 */
#define	EBU_ADDRSEL1_(n)				MMIO16(0xFE18 + ((n) * 0x2))
#define	EBU_ADDRSEL1_0					MMIO16(0xFE18)
#define	EBU_ADDRSEL1_1					MMIO16(0xFE1A)
#define	EBU_ADDRSEL1_2					MMIO16(0xFE1C)
#define	EBU_ADDRSEL1_3					MMIO16(0xFE1E)
#define	EBU_ADDRSEL1__RGSZ				GENMASK(3, 0)					 // Size of the window
#define	EBU_ADDRSEL1__RGSZ_SHIFT		0
#define	EBU_ADDRSEL1__RGSAD				GENMASK(15, 4)					 // Start address of the window
#define	EBU_ADDRSEL1__RGSAD_SHIFT		4

/* Bus control outside of the windows */
#define	EBU_BUSCON0						MMIO16(0xFF0C)
#define	EBU_BUSCON0_MCTC				GENMASK(3, 0)					 // Memory cycle time: 15 minus the number of the wait states
#define	EBU_BUSCON0_MCTC_SHIFT			0
#define	EBU_BUSCON0_RWDC				BIT(4)							 // No read/write delay
#define	EBU_BUSCON0_MTTC				BIT(5)							 // No tristate wait state
#define	EBU_BUSCON0_BTYP				GENMASK(7, 6)					 // Bus type
#define	EBU_BUSCON0_BTYP_SHIFT			6
#define	EBU_BUSCON0_BTYP_DEMUX_8BIT		0x0
#define	EBU_BUSCON0_BTYP_DEMUX_16BIT	0x80
#define	EBU_BUSCON0_EWEN				BIT(8)							 // Early write
#define	EBU_BUSCON0_ALECTL				BIT(9)							 // Lengthened ALE
#define	EBU_BUSCON0_BUSACT				BIT(10)							 // Bus active
#define	EBU_BUSCON0_BSWC				BIT(11)							 // Tristate wait state between two windows
#define	EBU_BUSCON0_RDYEN				BIT(12)							 // READY input enable
#define	EBU_BUSCON0_CSREN				BIT(14)							 // Read chip select enable
#define	EBU_BUSCON0_CSWEN				BIT(15)							 // Write chip select enable

/* Bus control of the windows 1-4 */
#define	EBU_BUSCON1_(n)					MMIO16(0xFF14 + ((n) * 0x2))
#define	EBU_BUSCON1_0					MMIO16(0xFF14)
#define	EBU_BUSCON1_1					MMIO16(0xFF16)
#define	EBU_BUSCON1_2					MMIO16(0xFF18)
#define	EBU_BUSCON1_3					MMIO16(0xFF1A)
#define	EBU_BUSCON1__MCTC				GENMASK(3, 0)					 // Memory cycle time: 15 minus the number of the wait states
#define	EBU_BUSCON1__MCTC_SHIFT			0
#define	EBU_BUSCON1__RWDC				BIT(4)							 // No read/write delay
#define	EBU_BUSCON1__MTTC				BIT(5)							 // No tristate wait state
#define	EBU_BUSCON1__BTYP				GENMASK(7, 6)					 // Bus type
#define	EBU_BUSCON1__BTYP_SHIFT			6
#define	EBU_BUSCON1__BTYP_DEMUX_8BIT	0x0
#define	EBU_BUSCON1__BTYP_DEMUX_16BIT	0x80
#define	EBU_BUSCON1__EWEN				BIT(8)							 // Early write
#define	EBU_BUSCON1__ALECTL				BIT(9)							 // Lengthened ALE
#define	EBU_BUSCON1__BUSACT				BIT(10)							 // Bus active
#define	EBU_BUSCON1__BSWC				BIT(11)							 // Tristate wait state between two windows
#define	EBU_BUSCON1__RDYEN				BIT(12)							 // READY input enable
#define	EBU_BUSCON1__CSREN				BIT(14)							 // Read chip select enable
#define	EBU_BUSCON1__CSWEN				BIT(15)							 // Write chip select enable


// GPT
// General purpose timer unit GPT12E: block GPT1 with T2-T4, block GPT2 with T5, T6 and CAPREL
/* Auxiliary timer T2 */
#define	GPT_T2							MMIO16(0xFE40)

/* Core timer T3 */
#define	GPT_T3							MMIO16(0xFE42)

/* Auxiliary timer T4 */
#define	GPT_T4							MMIO16(0xFE44)

/* Auxiliary timer T5 */
#define	GPT_T5							MMIO16(0xFE46)

/* Core timer T6 */
#define	GPT_T6							MMIO16(0xFE48)

/* Capture/reload value of the block GPT2 */
#define	GPT_CAPREL						MMIO16(0xFE4A)

/* Auxiliary timer T2 control */
#define	GPT_T2CON						MMIO16(0xFF40)
#define	GPT_T2CON_T2I					GENMASK(2, 0)	 // Input selection: prescaler in timer mode
#define	GPT_T2CON_T2I_SHIFT				0
#define	GPT_T2CON_T2M					GENMASK(5, 3)	 // Mode
#define	GPT_T2CON_T2M_SHIFT				3
#define	GPT_T2CON_T2M_TIMER				0x0
#define	GPT_T2CON_T2M_COUNTER			0x8
#define	GPT_T2CON_T2M_GATED_LOW			0x10
#define	GPT_T2CON_T2M_GATED_HIGH		0x18
#define	GPT_T2CON_T2M_RELOAD			0x20
#define	GPT_T2CON_T2M_CAPTURE			0x28
#define	GPT_T2CON_T2M_INCREMENTAL		0x30
#define	GPT_T2CON_T2M_INCREMENTAL_EDGE	0x38
#define	GPT_T2CON_T2R					BIT(6)			 // Run
#define	GPT_T2CON_T2UD					BIT(7)			 // Count down
#define	GPT_T2CON_T2UDE					BIT(8)			 // External direction control
#define	GPT_T2CON_T2RC					BIT(9)			 // Remote control by T3R
#define	GPT_T2CON_T2IRDIS				BIT(12)			 // Interrupt disable in the incremental interface mode
#define	GPT_T2CON_T2EDGE				BIT(13)			 // Edge detected
#define	GPT_T2CON_T2CHDIR				BIT(14)			 // Direction changed
#define	GPT_T2CON_T2RDIR				BIT(15)			 // Direction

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

/* Auxiliary timer T4 control */
#define	GPT_T4CON						MMIO16(0xFF44)
#define	GPT_T4CON_T4I					GENMASK(2, 0)	 // Input selection: prescaler in timer mode
#define	GPT_T4CON_T4I_SHIFT				0
#define	GPT_T4CON_T4M					GENMASK(5, 3)	 // Mode
#define	GPT_T4CON_T4M_SHIFT				3
#define	GPT_T4CON_T4M_TIMER				0x0
#define	GPT_T4CON_T4M_COUNTER			0x8
#define	GPT_T4CON_T4M_GATED_LOW			0x10
#define	GPT_T4CON_T4M_GATED_HIGH		0x18
#define	GPT_T4CON_T4M_RELOAD			0x20
#define	GPT_T4CON_T4M_CAPTURE			0x28
#define	GPT_T4CON_T4M_INCREMENTAL		0x30
#define	GPT_T4CON_T4M_INCREMENTAL_EDGE	0x38
#define	GPT_T4CON_T4R					BIT(6)			 // Run
#define	GPT_T4CON_T4UD					BIT(7)			 // Count down
#define	GPT_T4CON_T4UDE					BIT(8)			 // External direction control
#define	GPT_T4CON_T4RC					BIT(9)			 // Remote control by T3R
#define	GPT_T4CON_T4IRDIS				BIT(12)			 // Interrupt disable in the incremental interface mode
#define	GPT_T4CON_T4EDGE				BIT(13)			 // Edge detected
#define	GPT_T4CON_T4CHDIR				BIT(14)			 // Direction changed
#define	GPT_T4CON_T4RDIR				BIT(15)			 // Direction

/* Auxiliary timer T5 control */
#define	GPT_T5CON						MMIO16(0xFF46)
#define	GPT_T5CON_T5I					GENMASK(2, 0)	 // Input selection: prescaler in timer mode
#define	GPT_T5CON_T5I_SHIFT				0
#define	GPT_T5CON_T5M					GENMASK(5, 3)	 // Mode
#define	GPT_T5CON_T5M_SHIFT				3
#define	GPT_T5CON_T5M_TIMER				0x0
#define	GPT_T5CON_T5M_COUNTER			0x8
#define	GPT_T5CON_T5M_GATED_LOW			0x10
#define	GPT_T5CON_T5M_GATED_HIGH		0x18
#define	GPT_T5CON_T5R					BIT(6)			 // Run
#define	GPT_T5CON_T5UD					BIT(7)			 // Count down
#define	GPT_T5CON_T5UDE					BIT(8)			 // External direction control
#define	GPT_T5CON_T5RC					BIT(9)			 // Remote control by T6R
#define	GPT_T5CON_CT3					BIT(10)			 // Capture trigger from the T3 inputs instead of CAPIN
#define	GPT_T5CON_T5CC					BIT(11)			 // Capture correction
#define	GPT_T5CON_CI					GENMASK(13, 12)	 // Capture input edge
#define	GPT_T5CON_CI_SHIFT				12
#define	GPT_T5CON_CI_DISABLED			0x0
#define	GPT_T5CON_CI_RISING_EDGE		0x1000
#define	GPT_T5CON_CI_FALLING_EDGE		0x2000
#define	GPT_T5CON_CI_BOTH_EDGES			0x3000
#define	GPT_T5CON_T5CLR					BIT(14)			 // Clear T5 on a capture
#define	GPT_T5CON_T5SC					BIT(15)			 // Capture into CAPREL enable

/* Core timer T6 control */
#define	GPT_T6CON						MMIO16(0xFF48)
#define	GPT_T6CON_T6I					GENMASK(2, 0)	 // Input selection: prescaler in timer mode
#define	GPT_T6CON_T6I_SHIFT				0
#define	GPT_T6CON_T6M					GENMASK(5, 3)	 // Mode
#define	GPT_T6CON_T6M_SHIFT				3
#define	GPT_T6CON_T6M_TIMER				0x0
#define	GPT_T6CON_T6M_COUNTER			0x8
#define	GPT_T6CON_T6M_GATED_LOW			0x10
#define	GPT_T6CON_T6M_GATED_HIGH		0x18
#define	GPT_T6CON_T6R					BIT(6)			 // Run
#define	GPT_T6CON_T6UD					BIT(7)			 // Count down
#define	GPT_T6CON_T6UDE					BIT(8)			 // External direction control
#define	GPT_T6CON_T6OE					BIT(9)			 // Output enable
#define	GPT_T6CON_T6OTL					BIT(10)			 // Output toggle latch
#define	GPT_T6CON_BPS2					GENMASK(12, 11)	 // Prescaler of the timer block GPT2
#define	GPT_T6CON_BPS2_SHIFT			11
#define	GPT_T6CON_BPS2_DIV4				0x0
#define	GPT_T6CON_BPS2_DIV2				0x800
#define	GPT_T6CON_BPS2_DIV16			0x1000
#define	GPT_T6CON_BPS2_DIV8				0x1800
#define	GPT_T6CON_T6CLR					BIT(14)			 // Clear T6 on a capture
#define	GPT_T6CON_T6SR					BIT(15)			 // Reload from CAPREL enable


// ITC
// C166 interrupt controller
/* Interrupt control of one source */
#define	ITC_IC80			MMIO16(0xF140)
#define	ITC_IC81			MMIO16(0xF142)
#define	ITC_IC82			MMIO16(0xF144)
#define	ITC_IC83			MMIO16(0xF146)
#define	ITC_IC84			MMIO16(0xF148)
#define	ITC_IC85			MMIO16(0xF14A)
#define	ITC_IC86			MMIO16(0xF14C)
#define	ITC_IC87			MMIO16(0xF14E)
#define	ITC_IC88			MMIO16(0xF150)
#define	ITC_IC89			MMIO16(0xF152)
#define	ITC_IC90			MMIO16(0xF154)
#define	ITC_IC91			MMIO16(0xF156)
#define	ITC_IC92			MMIO16(0xF158)
#define	ITC_IC93			MMIO16(0xF15A)
#define	ITC_IC94			MMIO16(0xF15C)
#define	ITC_IC95			MMIO16(0xF15E)
#define	ITC_IC48			MMIO16(0xF160)
#define	ITC_IC49			MMIO16(0xF162)
#define	ITC_IC50			MMIO16(0xF164)
#define	ITC_IC51			MMIO16(0xF166)
#define	ITC_IC52			MMIO16(0xF168)
#define	ITC_IC53			MMIO16(0xF16A)
#define	ITC_IC54			MMIO16(0xF16C)
#define	ITC_IC55			MMIO16(0xF16E)
#define	ITC_IC56			MMIO16(0xF170)
#define	ITC_IC57			MMIO16(0xF172)
#define	ITC_IC58			MMIO16(0xF174)
#define	ITC_IC59			MMIO16(0xF176)
#define	ITC_IC60			MMIO16(0xF178)
#define	ITC_IC61			MMIO16(0xF17A)
#define	ITC_IC62			MMIO16(0xF17C)
#define	ITC_IC63			MMIO16(0xF17E)
#define	ITC_IC76			MMIO16(0xF180)
#define	ITC_IC72			MMIO16(0xF182)
#define	ITC_IC68			MMIO16(0xF184)
#define	ITC_IC64			MMIO16(0xF186)
#define	ITC_IC79			MMIO16(0xF188)
#define	ITC_IC73			MMIO16(0xF18A)
#define	ITC_IC69			MMIO16(0xF18C)
#define	ITC_IC65			MMIO16(0xF18E)
#define	ITC_IC77			MMIO16(0xF190)
#define	ITC_IC74			MMIO16(0xF192)
#define	ITC_IC70			MMIO16(0xF194)
#define	ITC_IC66			MMIO16(0xF196)
#define	ITC_IC78			MMIO16(0xF198)
#define	ITC_IC75			MMIO16(0xF19A)
#define	ITC_IC71			MMIO16(0xF19C)
#define	ITC_IC67			MMIO16(0xF19E)
#define	ITC_IC34			MMIO16(0xFF60)
#define	ITC_IC35			MMIO16(0xFF62)
#define	ITC_IC36			MMIO16(0xFF64)
#define	ITC_IC37			MMIO16(0xFF66)
#define	ITC_IC38			MMIO16(0xFF68)
#define	ITC_IC39			MMIO16(0xFF6A)
#define	ITC_IC42			MMIO16(0xFF6C)
#define	ITC_IC43			MMIO16(0xFF6E)
#define	ITC_IC44			MMIO16(0xFF70)
#define	ITC_IC45			MMIO16(0xFF72)
#define	ITC_IC46			MMIO16(0xFF74)
#define	ITC_IC47			MMIO16(0xFF76)
#define	ITC_IC16			MMIO16(0xFF78)
#define	ITC_IC17			MMIO16(0xFF7A)
#define	ITC_IC18			MMIO16(0xFF7C)
#define	ITC_IC19			MMIO16(0xFF7E)
#define	ITC_IC20			MMIO16(0xFF80)
#define	ITC_IC21			MMIO16(0xFF82)
#define	ITC_IC22			MMIO16(0xFF84)
#define	ITC_IC23			MMIO16(0xFF86)
#define	ITC_IC24			MMIO16(0xFF88)
#define	ITC_IC25			MMIO16(0xFF8A)
#define	ITC_IC26			MMIO16(0xFF8C)
#define	ITC_IC27			MMIO16(0xFF8E)
#define	ITC_IC28			MMIO16(0xFF90)
#define	ITC_IC29			MMIO16(0xFF92)
#define	ITC_IC30			MMIO16(0xFF94)
#define	ITC_IC31			MMIO16(0xFF96)
#define	ITC_IC40			MMIO16(0xFF98)
#define	ITC_IC41			MMIO16(0xFF9A)
#define	ITC_IC32			MMIO16(0xFF9C)
#define	ITC_IC33			MMIO16(0xFF9E)
#define	ITC_IC_GLVL			GENMASK(1, 0)	 // Group level
#define	ITC_IC_GLVL_SHIFT	0
#define	ITC_IC_ILVL			GENMASK(5, 2)	 // Interrupt priority level
#define	ITC_IC_ILVL_SHIFT	2
#define	ITC_IC_IE			BIT(6)			 // Interrupt enable
#define	ITC_IC_IR			BIT(7)			 // Interrupt request
#define	ITC_IC_GPX			BIT(8)			 // Group priority extension


// KEYPAD
// Keypad interface
/* Module identification */
#define	KEYPAD_ID					MMIO16(0xEF18)
#define	KEYPAD_ID_REV				GENMASK(7, 0)	 // Module revision
#define	KEYPAD_ID_REV_SHIFT			0
#define	KEYPAD_ID_NUMBER			GENMASK(15, 8)	 // Module number
#define	KEYPAD_ID_NUMBER_SHIFT		8

/* Keypad input */
#define	KEYPAD_KBDINP				MMIO16(0xEF1A)
#define	KEYPAD_KBDINP_KYIN			GENMASK(4, 0)	 // Input lines; line 4 exists only in the 5x5 mode
#define	KEYPAD_KBDINP_KYIN_SHIFT	0

/* Keypad output */
#define	KEYPAD_KBDOUT				MMIO16(0xEF1C)
#define	KEYPAD_KBDOUT_KYOUT			GENMASK(5, 0)	 // Output lines
#define	KEYPAD_KBDOUT_KYOUT_SHIFT	0


// PCL
// Port control logic: pins, serial number and monitor pins
/* Flash write enable */
#define	PCL_FLASHIN								MMIO16(0xF13E)
#define	PCL_FLASHIN_WRITE_ENABLE_CS0			GENMASK(3, 0)	 // Writes to the chip select 0
#define	PCL_FLASHIN_WRITE_ENABLE_CS0_SHIFT		0
#define	PCL_FLASHIN_WRITE_ENABLE_CS0_ENABLED	0x6
#define	PCL_FLASHIN_WRITE_ENABLE_CS1			GENMASK(7, 4)	 // Writes to the chip select 1
#define	PCL_FLASHIN_WRITE_ENABLE_CS1_SHIFT		4
#define	PCL_FLASHIN_WRITE_ENABLE_CS1_ENABLED	0x60


// PEC
// Peripheral event controller of the C166S V1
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


// PORT
// Ports P0-P8 of the C167 (C167CR User's Manual) with the function selection of the E-GOLD
/* Port P3 function selection, bit 0 */
#define	PORT_P3ALT0	MMIO16(0xF124)

/* Port P3 function selection, bit 1 */
#define	PORT_P3ALT1	MMIO16(0xF126)

/* Port P7 function selection, bit 0 */
#define	PORT_P7ALT0	MMIO16(0xF130)

/* Port P7 function selection, bit 1 */
#define	PORT_P7ALT1	MMIO16(0xF132)

/* Port P8 function selection, bit 0 */
#define	PORT_P8ALT0	MMIO16(0xF134)

/* Port P8 function selection, bit 1 */
#define	PORT_P8ALT1	MMIO16(0xF136)

/* Port P3 data */
#define	PORT_P3		MMIO16(0xFFC4)

/* Port P3 direction */
#define	PORT_DP3	MMIO16(0xFFC6)

/* Port P4 data */
#define	PORT_P4		MMIO16(0xFFC8)

/* Port P4 direction */
#define	PORT_DP4	MMIO16(0xFFCA)

/* Port P7 data */
#define	PORT_P7		MMIO16(0xFFD0)

/* Port P7 direction */
#define	PORT_DP7	MMIO16(0xFFD2)

/* Port P8 data */
#define	PORT_P8		MMIO16(0xFFD4)

/* Port P8 direction */
#define	PORT_DP8	MMIO16(0xFFD6)


// SCCU
// Standby clock control unit
/* Module identification */
#define	SCCU_ID					MMIO16(0xEF88)
#define	SCCU_ID_REV				GENMASK(7, 0)	 // Module revision
#define	SCCU_ID_REV_SHIFT		0
#define	SCCU_ID_NUMBER			GENMASK(15, 8)	 // Module number
#define	SCCU_ID_NUMBER_SHIFT	8

/* Reference value written by the MCU */
#define	SCCU_REFINL				MMIO16(0xEF90)
#define	SCCU_REFINL_REFIN		GENMASK(12, 0)	 // Reference value, 1 LSB = 1.043 ppm
#define	SCCU_REFINL_REFIN_SHIFT	0

/* Result of the reference measurement, fine part */
#define	SCCU_REFL				MMIO16(0xEFA4)
#define	SCCU_REFL_REFOUT		GENMASK(12, 0)	 // Reference frequency, 1 LSB = 1.043 ppm
#define	SCCU_REFL_REFOUT_SHIFT	0


// SCU
// System control unit: reset, protection, external interrupts, clocks and identification
/* Module identification */
#define	SCU_ID							MMIO16(0xF00E)
#define	SCU_ID_REV						GENMASK(7, 0)	 // Module revision
#define	SCU_ID_REV_SHIFT				0
#define	SCU_ID_NUMBER					GENMASK(15, 8)	 // Module number
#define	SCU_ID_NUMBER_SHIFT				8

/* Identification of the memory 2 */
#define	SCU_IDMEM2						MMIO16(0xF076)
#define	SCU_IDMEM2_SIZE					GENMASK(11, 0)	 // Size
#define	SCU_IDMEM2_SIZE_SHIFT			0
#define	SCU_IDMEM2_TYPE					GENMASK(15, 12)	 // Type
#define	SCU_IDMEM2_TYPE_SHIFT			12
#define	SCU_IDMEM2_TYPE_ROMLESS			0x0
#define	SCU_IDMEM2_TYPE_MASK_ROM		0x1000
#define	SCU_IDMEM2_TYPE_EPROM			0x2000
#define	SCU_IDMEM2_TYPE_FLASH			0x3000
#define	SCU_IDMEM2_TYPE_OTP				0x4000

/* Identification of the programming voltages */
#define	SCU_IDPROG						MMIO16(0xF078)

/* Identification of the memory 1 */
#define	SCU_IDMEM						MMIO16(0xF07A)
#define	SCU_IDMEM_SIZE					GENMASK(11, 0)	 // Size
#define	SCU_IDMEM_SIZE_SHIFT			0
#define	SCU_IDMEM_TYPE					GENMASK(15, 12)	 // Type
#define	SCU_IDMEM_TYPE_SHIFT			12
#define	SCU_IDMEM_TYPE_ROMLESS			0x0
#define	SCU_IDMEM_TYPE_MASK_ROM			0x1000
#define	SCU_IDMEM_TYPE_EPROM			0x2000
#define	SCU_IDMEM_TYPE_FLASH			0x3000
#define	SCU_IDMEM_TYPE_OTP				0x4000

/* Identification of the device */
#define	SCU_IDCHIP						MMIO16(0xF07C)
#define	SCU_IDCHIP_REVISION				GENMASK(7, 0)	 // Device revision
#define	SCU_IDCHIP_REVISION_SHIFT		0
#define	SCU_IDCHIP_CHIPID				GENMASK(15, 8)	 // Device number
#define	SCU_IDCHIP_CHIPID_SHIFT			8

/* Identification of the manufacturer */
#define	SCU_IDMANUF						MMIO16(0xF07E)
#define	SCU_IDMANUF_DEPT				GENMASK(3, 0)	 // Department
#define	SCU_IDMANUF_DEPT_SHIFT			0
#define	SCU_IDMANUF_MANUF				GENMASK(15, 4)	 // Manufacturer
#define	SCU_IDMANUF_MANUF_SHIFT			4

/* Security level command */
#define	SCU_SCUSLC						MMIO16(0xF0C0)
#define	SCU_SCUSLC_COMMAND				GENMASK(15, 0)	 // Command
#define	SCU_SCUSLC_COMMAND_SHIFT		0

/* Security level status */
#define	SCU_SCUSLS						MMIO16(0xF0C2)
#define	SCU_SCUSLS_PASSWORD				GENMASK(7, 0)	 // Current password
#define	SCU_SCUSLS_PASSWORD_SHIFT		0
#define	SCU_SCUSLS_SL					GENMASK(12, 11)	 // Security level
#define	SCU_SCUSLS_SL_SHIFT				11
#define	SCU_SCUSLS_SL_UNPROTECTED		0x0
#define	SCU_SCUSLS_SL_LOW_PROTECTED		0x800
#define	SCU_SCUSLS_SL_WRITE_PROTECTED	0x1800
#define	SCU_SCUSLS_STATE				GENMASK(15, 13)	 // State of the command sequence
#define	SCU_SCUSLS_STATE_SHIFT			13
#define	SCU_SCUSLS_STATE_WAIT_COMMAND0	0x0
#define	SCU_SCUSLS_STATE_WAIT_COMMAND1	0x2000
#define	SCU_SCUSLS_STATE_WAIT_COMMAND2	0x4000
#define	SCU_SCUSLS_STATE_WAIT_COMMAND3	0x6000
#define	SCU_SCUSLS_STATE_UNLOCKED		0x8000

/* External interrupt edges */
#define	SCU_EXICON						MMIO16(0xF1C0)
#define	SCU_EXICON_EXI0ES				GENMASK(1, 0)	 // Edge of the interrupt 0
#define	SCU_EXICON_EXI0ES_SHIFT			0
#define	SCU_EXICON_EXI0ES_DISABLED		0x0
#define	SCU_EXICON_EXI0ES_RISING_EDGE	0x1
#define	SCU_EXICON_EXI1ES				GENMASK(3, 2)	 // Edge of the interrupt 1
#define	SCU_EXICON_EXI1ES_SHIFT			2
#define	SCU_EXICON_EXI1ES_DISABLED		0x0
#define	SCU_EXICON_EXI1ES_RISING_EDGE	0x4
#define	SCU_EXICON_EXI2ES				GENMASK(5, 4)	 // Edge of the interrupt 2
#define	SCU_EXICON_EXI2ES_SHIFT			4
#define	SCU_EXICON_EXI2ES_DISABLED		0x0
#define	SCU_EXICON_EXI2ES_RISING_EDGE	0x10
#define	SCU_EXICON_EXI3ES				GENMASK(7, 6)	 // Edge of the interrupt 3
#define	SCU_EXICON_EXI3ES_SHIFT			6
#define	SCU_EXICON_EXI3ES_DISABLED		0x0
#define	SCU_EXICON_EXI3ES_RISING_EDGE	0x40
#define	SCU_EXICON_EXI4ES				GENMASK(9, 8)	 // Edge of the interrupt 4
#define	SCU_EXICON_EXI4ES_SHIFT			8
#define	SCU_EXICON_EXI4ES_DISABLED		0x0
#define	SCU_EXICON_EXI4ES_RISING_EDGE	0x100
#define	SCU_EXICON_EXI4ES_FALLING_EDGE	0x200
#define	SCU_EXICON_EXI4ES_BOTH_EDGES	0x300
#define	SCU_EXICON_EXI5ES				GENMASK(11, 10)	 // Edge of the interrupt 5
#define	SCU_EXICON_EXI5ES_SHIFT			10
#define	SCU_EXICON_EXI5ES_DISABLED		0x0
#define	SCU_EXICON_EXI5ES_RISING_EDGE	0x400
#define	SCU_EXICON_EXI5ES_FALLING_EDGE	0x800
#define	SCU_EXICON_EXI5ES_BOTH_EDGES	0xC00
#define	SCU_EXICON_EXI6ES				GENMASK(13, 12)	 // Edge of the interrupt 6
#define	SCU_EXICON_EXI6ES_SHIFT			12
#define	SCU_EXICON_EXI6ES_DISABLED		0x0
#define	SCU_EXICON_EXI6ES_RISING_EDGE	0x1000
#define	SCU_EXICON_EXI6ES_FALLING_EDGE	0x2000
#define	SCU_EXICON_EXI6ES_BOTH_EDGES	0x3000
#define	SCU_EXICON_EXI7ES				GENMASK(15, 14)	 // Edge of the interrupt 7
#define	SCU_EXICON_EXI7ES_SHIFT			14
#define	SCU_EXICON_EXI7ES_DISABLED		0x0
#define	SCU_EXICON_EXI7ES_RISING_EDGE	0x4000
#define	SCU_EXICON_EXI7ES_FALLING_EDGE	0x8000
#define	SCU_EXICON_EXI7ES_BOTH_EDGES	0xC000

/* External interrupt sources */
#define	SCU_EXISEL						MMIO16(0xF1DA)
#define	SCU_EXISEL_EXI0SS				GENMASK(1, 0)	 // Source of the interrupt 0, B is the receiver of ASC0
#define	SCU_EXISEL_EXI0SS_SHIFT			0
#define	SCU_EXISEL_EXI0SS_A				0x0
#define	SCU_EXISEL_EXI0SS_B				0x1
#define	SCU_EXISEL_EXI0SS_A_OR_B		0x2
#define	SCU_EXISEL_EXI0SS_A_AND_B		0x3
#define	SCU_EXISEL_EXI1SS				GENMASK(3, 2)	 // Source of the interrupt 1, B is the SIM presence
#define	SCU_EXISEL_EXI1SS_SHIFT			2
#define	SCU_EXISEL_EXI1SS_A				0x0
#define	SCU_EXISEL_EXI1SS_B				0x4
#define	SCU_EXISEL_EXI1SS_A_OR_B		0x8
#define	SCU_EXISEL_EXI1SS_A_AND_B		0xC
#define	SCU_EXISEL_EXI2SS				GENMASK(5, 4)	 // Source of the interrupt 2, B is the keypad interrupt
#define	SCU_EXISEL_EXI2SS_SHIFT			4
#define	SCU_EXISEL_EXI2SS_A				0x0
#define	SCU_EXISEL_EXI2SS_B				0x10
#define	SCU_EXISEL_EXI2SS_A_OR_B		0x20
#define	SCU_EXISEL_EXI2SS_A_AND_B		0x30
#define	SCU_EXISEL_EXI3SS				GENMASK(7, 6)	 // Source of the interrupt 3, B is the RTC interrupt
#define	SCU_EXISEL_EXI3SS_SHIFT			6
#define	SCU_EXISEL_EXI3SS_A				0x0
#define	SCU_EXISEL_EXI3SS_B				0x40
#define	SCU_EXISEL_EXI3SS_A_OR_B		0x80
#define	SCU_EXISEL_EXI3SS_A_AND_B		0xC0
#define	SCU_EXISEL_EXI4SS				GENMASK(9, 8)	 // Source of the interrupt 4, B is the pin EX4BIN
#define	SCU_EXISEL_EXI4SS_SHIFT			8
#define	SCU_EXISEL_EXI4SS_A				0x0
#define	SCU_EXISEL_EXI4SS_B				0x100
#define	SCU_EXISEL_EXI4SS_A_OR_B		0x200
#define	SCU_EXISEL_EXI4SS_A_AND_B		0x300
#define	SCU_EXISEL_EXI5SS				GENMASK(11, 10)	 // Source of the interrupt 5, B is the pin EX5BIN
#define	SCU_EXISEL_EXI5SS_SHIFT			10
#define	SCU_EXISEL_EXI5SS_A				0x0
#define	SCU_EXISEL_EXI5SS_B				0x400
#define	SCU_EXISEL_EXI5SS_A_OR_B		0x800
#define	SCU_EXISEL_EXI5SS_A_AND_B		0xC00
#define	SCU_EXISEL_EXI6SS				GENMASK(13, 12)	 // Source of the interrupt 6, B is the INT_GP2 of the TPU
#define	SCU_EXISEL_EXI6SS_SHIFT			12
#define	SCU_EXISEL_EXI6SS_A				0x0
#define	SCU_EXISEL_EXI6SS_B				0x1000
#define	SCU_EXISEL_EXI6SS_A_OR_B		0x2000
#define	SCU_EXISEL_EXI6SS_A_AND_B		0x3000
#define	SCU_EXISEL_EXI7SS				GENMASK(15, 14)	 // Source of the interrupt 7, B is the T3 interrupt of the GPT
#define	SCU_EXISEL_EXI7SS_SHIFT			14
#define	SCU_EXISEL_EXI7SS_A				0x0
#define	SCU_EXISEL_EXI7SS_B				0x4000
#define	SCU_EXISEL_EXI7SS_A_OR_B		0x8000
#define	SCU_EXISEL_EXI7SS_A_AND_B		0xC000

/* System control 1 */
#define	SCU_SYSCON1						MMIO16(0xF1DC)
#define	SCU_SYSCON1_SLEEPCON			GENMASK(1, 0)	 // Mode of the IDLE instruction
#define	SCU_SYSCON1_SLEEPCON_SHIFT		0
#define	SCU_SYSCON1_SLEEPCON_IDLE		0x0
#define	SCU_SYSCON1_SLEEPCON_SLEEP		0x1
#define	SCU_SYSCON1_ALEDIS				BIT(3)			 // ALE output disable
#define	SCU_SYSCON1_PDCLKDIV			GENMASK(10, 8)	 // Clock divider of the PD-Bus and CLKOUT
#define	SCU_SYSCON1_PDCLKDIV_SHIFT		8
#define	SCU_SYSCON1_PDCLKDIV_DIV1		0x0
#define	SCU_SYSCON1_PDCLKDIV_DIV2		0x100
#define	SCU_SYSCON1_PDCLKDIV_DIV4		0x200
#define	SCU_SYSCON1_PDCLKDIV_DIV8		0x300
#define	SCU_SYSCON1_PDCLKDIV_DIV16		0x400


// SSC
// High-speed synchronous serial interface with FIFOs
/* Module identification */
#define	SSC_ID				MMIO16(0xF044)
#define	SSC_ID_REV			GENMASK(7, 0)	 // Module revision
#define	SSC_ID_REV_SHIFT	0
#define	SSC_ID_NUMBER		GENMASK(15, 8)	 // Module number
#define	SSC_ID_NUMBER_SHIFT	8


// TPU
// Time processing unit: GSM timer and RF control
/* Module identification */
#define	TPU_ID				MMIO16(0xE008)
#define	TPU_ID_REV			GENMASK(7, 0)	 // Module revision
#define	TPU_ID_REV_SHIFT	0
#define	TPU_ID_NUMBER		GENMASK(15, 8)	 // Module number
#define	TPU_ID_NUMBER_SHIFT	8

/* Time group enable, top part */
#define	TPU_TGERT			MMIO16(0xE046)

/* Timer parameters */
#define	TPU_TPARA			MMIO16(0xE048)
#define	TPU_TPARA_TINI		BIT(0)			 // Timer initialization
#define	TPU_TPARA_FDIS		BIT(1)			 // Fade-out unit disable


// WDT
// Watchdog timer of the C166S V1 chips: the input clock is selected by software, a reset keeps the flags of the earlier ones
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


// XBUS
// X-Bus controller
/* Address windows 1-6 */
#define	XBUS_XADRS1_(n)					MMIO16(0xF014 + ((n) * 0x2))
#define	XBUS_XADRS1_0					MMIO16(0xF014)
#define	XBUS_XADRS1_1					MMIO16(0xF016)
#define	XBUS_XADRS1_2					MMIO16(0xF018)
#define	XBUS_XADRS1_3					MMIO16(0xF01A)
#define	XBUS_XADRS1_4					MMIO16(0xF01C)
#define	XBUS_XADRS1_5					MMIO16(0xF01E)
#define	XBUS_XADRS1__RGSZ				GENMASK(3, 0)					 // Size of the window
#define	XBUS_XADRS1__RGSZ_SHIFT			0
#define	XBUS_XADRS1__RGSAD				GENMASK(15, 4)					 // Start address of the window
#define	XBUS_XADRS1__RGSAD_SHIFT		4

/* Bus control of the windows 1-6 */
#define	XBUS_XBCON1_(n)					MMIO16(0xF114 + ((n) * 0x2))
#define	XBUS_XBCON1_0					MMIO16(0xF114)
#define	XBUS_XBCON1_1					MMIO16(0xF116)
#define	XBUS_XBCON1_2					MMIO16(0xF118)
#define	XBUS_XBCON1_3					MMIO16(0xF11A)
#define	XBUS_XBCON1_4					MMIO16(0xF11C)
#define	XBUS_XBCON1_5					MMIO16(0xF11E)
#define	XBUS_XBCON1__MCTC				GENMASK(3, 0)					 // Memory cycle time: 15 minus the number of the wait states
#define	XBUS_XBCON1__MCTC_SHIFT			0
#define	XBUS_XBCON1__BTYP				BIT(7)							 // Bus type
#define	XBUS_XBCON1__BTYP_DEMUX_8BIT	0x0
#define	XBUS_XBCON1__BTYP_DEMUX_16BIT	0x80
#define	XBUS_XBCON1__BUSACT				BIT(10)							 // Bus active
#define	XBUS_XBCON1__RDYEN				BIT(12)							 // READY enable


// CGU
// Clock generation unit of the PMB7850
/* Module identification */
#define	CGU_ID					MMIO16(0xEFC8)
#define	CGU_ID_REV				GENMASK(7, 0)	 // Module revision
#define	CGU_ID_REV_SHIFT		0
#define	CGU_ID_NUMBER			GENMASK(15, 8)	 // Module number
#define	CGU_ID_NUMBER_SHIFT		8

/* Core clock */
#define	CGU_CORE_CLK			MMIO16(0xEFD0)
#define	CGU_CORE_CLK_DIV		GENMASK(10, 8)	 // Divider
#define	CGU_CORE_CLK_DIV_SHIFT	8
#define	CGU_CORE_CLK_DIV_DIV1	0x0
#define	CGU_CORE_CLK_DIV_DIV2	0x100

/* Module clocks */
#define	CGU_MOD_CLK				MMIO16(0xEFDA)
#define	CGU_MOD_CLK_ASC0		GENMASK(1, 0)	 // Clock of the ASC0
#define	CGU_MOD_CLK_ASC0_SHIFT	0
#define	CGU_MOD_CLK_ASC0_DIV2	0x0
#define	CGU_MOD_CLK_ASC0_DIV1	0x1
#define	CGU_MOD_CLK_SSC			GENMASK(5, 4)	 // Clock of the SSC
#define	CGU_MOD_CLK_SSC_SHIFT	4
#define	CGU_MOD_CLK_GPT			BIT(9)			 // Clock of the GPT
#define	CGU_MOD_CLK_GPT_DIV4	0x0
#define	CGU_MOD_CLK_GPT_DIV1	0x200
