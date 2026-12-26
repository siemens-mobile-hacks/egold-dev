#pragma once
// IWYU pragma: private, include <egold.h>
#include <egold.h>

// GPIO numbers


// IRQ numbers
#define	CAPCOM1_CC0_IRQ			IRQ_ITC(16)
#define	CAPCOM1_CC1_IRQ			IRQ_ITC(17)
#define	CAPCOM1_CC2_IRQ			IRQ_ITC(18)
#define	CAPCOM1_CC3_IRQ			IRQ_ITC(19)
#define	CAPCOM1_CC4_IRQ			IRQ_ITC(20)
#define	CAPCOM1_CC5_IRQ			IRQ_ITC(21)
#define	CAPCOM1_CC6_IRQ			IRQ_ITC(22)
#define	CAPCOM1_CC7_IRQ			IRQ_ITC(23)
#define	CAPCOM2_CC16_IRQ		IRQ_ITC(24)
#define	CAPCOM2_CC17_IRQ		IRQ_ITC(25)
#define	CAPCOM2_CC18_IRQ		IRQ_ITC(26)
#define	CAPCOM2_CC19_IRQ		IRQ_ITC(27)
#define	CAPCOM2_CC20_IRQ		IRQ_ITC(28)
#define	CAPCOM2_CC21_IRQ		IRQ_ITC(29)
#define	CAPCOM2_CC22_IRQ		IRQ_ITC(30)
#define	CAPCOM2_CC23_IRQ		IRQ_ITC(31)
#define	CAPCOM1_T0_IRQ			IRQ_ITC(32)
#define	CAPCOM1_T1_IRQ			IRQ_ITC(33)
#define	GPT_T2_IRQ				IRQ_ITC(34)
#define	GPT_T3_IRQ				IRQ_ITC(35)
#define	GPT_T4_IRQ				IRQ_ITC(36)
#define	GPT_T5_IRQ				IRQ_ITC(37)
#define	GPT_T6_IRQ				IRQ_ITC(38)
#define	CAPCOM2_T7_IRQ			IRQ_ITC(39)
#define	CAPCOM2_T8_IRQ			IRQ_ITC(40)
#define	GPT_CAPREL_IRQ			IRQ_ITC(41)
#define	RTC_IRQ					IRQ_ITC(42)
#define	RTC_T14_IRQ				IRQ_ITC(43)
#define	ASC0_TX_IRQ				IRQ_ITC(44)
#define	ASC0_RX_IRQ				IRQ_ITC(45)
#define	ASC0_ERR_IRQ			IRQ_ITC(46)
#define	ASC0_TB_IRQ				IRQ_ITC(47)
#define	ASC0_ABSTART_IRQ		IRQ_ITC(48)
#define	ASC0_ABDET_IRQ			IRQ_ITC(49)
#define	ASC0_CTS_IRQ			IRQ_ITC(50)
#define	ASC0_TMO_IRQ			IRQ_ITC(51)
#define	ASC1_TX_IRQ				IRQ_ITC(52)
#define	ASC1_RX_IRQ				IRQ_ITC(53)
#define	ASC1_ERR_IRQ			IRQ_ITC(54)
#define	ASC1_TB_IRQ				IRQ_ITC(55)
#define	SSC_TX_IRQ				IRQ_ITC(56)
#define	SSC_RX_IRQ				IRQ_ITC(57)
#define	SSC_ERR_IRQ				IRQ_ITC(58)
#define	KEYPAD_IRQ				IRQ_ITC(62)
#define	SCCU_IRQ				IRQ_ITC(63)
#define	ASC0_AS_IRQ				IRQ_ITC(64)
#define	TPU_INT0_IRQ			IRQ_ITC(65)
#define	TPU_INT1_IRQ			IRQ_ITC(66)
#define	TPU_INT_GP0_IRQ			IRQ_ITC(67)
#define	TPU_INT_GP1_IRQ			IRQ_ITC(68)
#define	TPU_INT_GP2_IRQ			IRQ_ITC(69)
#define	TPU_INT_GP3_IRQ			IRQ_ITC(70)
#define	TPU_INT_GP4_IRQ			IRQ_ITC(71)
#define	MEAS_INT0_IRQ			IRQ_ITC(72)
#define	MEAS_INT1_IRQ			IRQ_ITC(73)
#define	MEAS_INT0_TOGGLE_IRQ	IRQ_ITC(74)
#define	MEAS_INT1_TOGGLE_IRQ	IRQ_ITC(75)
#define	TPU_RFSSC_IRQ			IRQ_ITC(76)
#define	I2C_DATA_IRQ			IRQ_ITC(77)
#define	I2C_PROTO_IRQ			IRQ_ITC(78)
#define	I2C_END_IRQ				IRQ_ITC(79)
#define	SIM_OK_IRQ				IRQ_ITC(80)
#define	SIM_ERR_IRQ				IRQ_ITC(81)
#define	SIM_IN_IRQ				IRQ_ITC(82)
#define	SCU_FEX0_IRQ			IRQ_ITC(83)
#define	SCU_FEX1_IRQ			IRQ_ITC(84)
#define	SCU_FEX2_IRQ			IRQ_ITC(85)
#define	SCU_FEX3_IRQ			IRQ_ITC(86)
#define	SCU_FEX4_IRQ			IRQ_ITC(87)
#define	SCU_FEX5_IRQ			IRQ_ITC(88)
#define	SCU_FEX6_IRQ			IRQ_ITC(89)
#define	SCU_FEX7_IRQ			IRQ_ITC(90)
#define	INTR_EXT_DSP0_IRQ		IRQ_ITC(91)
#define	INTR_EXT_DSP1_IRQ		IRQ_ITC(92)
#define	INTR_EXT_DSP2_IRQ		IRQ_ITC(93)
#define	INTR_EXT_DSP3_IRQ		IRQ_ITC(94)
#define	PEC_EOP_IRQ				IRQ_ITC(95)
#define	GEA_IRQ					IRQ_ITC(96)


// ASC0
// Asynchronous/synchronous serial interface with FIFOs, autobaud detection and flow control
/* Module identification */
#define	ASC0_ID							MMIO16(0xF036)
#define	ASC0_ID_REV						GENMASK(4, 0)	 // Module revision
#define	ASC0_ID_REV_SHIFT				0
#define	ASC0_ID_CFG						GENMASK(7, 5)	 // Module configuration
#define	ASC0_ID_CFG_SHIFT				5
#define	ASC0_ID_NUMBER					GENMASK(15, 8)	 // Module number
#define	ASC0_ID_NUMBER_SHIFT			8

/* Baud rate timer reload */
#define	ASC0_BG							MMIO16(0xF038)
#define	ASC0_BG_BR_VALUE				GENMASK(12, 0)	 // Reload value
#define	ASC0_BG_BR_VALUE_SHIFT			0

/* Fractional divider */
#define	ASC0_FDV						MMIO16(0xF03A)
#define	ASC0_FDV_FD_VALUE				GENMASK(8, 0)	 // Divider value
#define	ASC0_FDV_FD_VALUE_SHIFT			0

/* IrDA pulse mode and width */
#define	ASC0_PWM						MMIO16(0xF03C)
#define	ASC0_PWM_PW_VALUE				GENMASK(7, 0)	 // Pulse width
#define	ASC0_PWM_PW_VALUE_SHIFT			0
#define	ASC0_PWM_IRPW					BIT(8)			 // Pulse width selection
#define	ASC0_PWM_IRPW_BIT_TIME_3_16		0x0
#define	ASC0_PWM_IRPW_PW_VALUE			0x100

/* Transmit buffer */
#define	ASC0_TBUF						MMIO16(0xF03E)
#define	ASC0_TBUF_TD_VALUE				GENMASK(8, 0)	 // Transmit data
#define	ASC0_TBUF_TD_VALUE_SHIFT		0

/* Receive buffer */
#define	ASC0_RBUF						MMIO16(0xF040)
#define	ASC0_RBUF_RD_VALUE				GENMASK(8, 0)	 // Receive data
#define	ASC0_RBUF_RD_VALUE_SHIFT		0

/* Autobaud status */
#define	ASC0_ABSTAT						MMIO16(0xF042)
#define	ASC0_ABSTAT_FCSDET				BIT(0)			 // First character is a small letter
#define	ASC0_ABSTAT_FCCDET				BIT(1)			 // First character is a capital letter
#define	ASC0_ABSTAT_SCSDET				BIT(2)			 // Second character is a small letter
#define	ASC0_ABSTAT_SCCDET				BIT(3)			 // Second character is a capital letter
#define	ASC0_ABSTAT_DETWAIT				BIT(4)			 // Autobaud detection waits for the first character

/* Receive FIFO control */
#define	ASC0_RXFCON						MMIO16(0xF044)
#define	ASC0_RXFCON_RXFEN				BIT(0)			 // FIFO enable
#define	ASC0_RXFCON_RXFFLU				BIT(1)			 // FIFO flush
#define	ASC0_RXFCON_RXTMEN				BIT(2)			 // Transparent mode enable
#define	ASC0_RXFCON_RXFITL				GENMASK(13, 8)	 // Interrupt trigger level
#define	ASC0_RXFCON_RXFITL_SHIFT		8

/* Transmit FIFO control */
#define	ASC0_TXFCON						MMIO16(0xF046)
#define	ASC0_TXFCON_TXFEN				BIT(0)			 // FIFO enable
#define	ASC0_TXFCON_TXFFLU				BIT(1)			 // FIFO flush
#define	ASC0_TXFCON_TXTMEN				BIT(2)			 // Transparent mode enable
#define	ASC0_TXFCON_TXFITL				GENMASK(13, 8)	 // Interrupt trigger level
#define	ASC0_TXFCON_TXFITL_SHIFT		8

/* FIFO status */
#define	ASC0_FSTAT						MMIO16(0xF048)
#define	ASC0_FSTAT_RXFFL				GENMASK(5, 0)	 // Receive FIFO filling level
#define	ASC0_FSTAT_RXFFL_SHIFT			0
#define	ASC0_FSTAT_TXFFL				GENMASK(13, 8)	 // Transmit FIFO filling level
#define	ASC0_FSTAT_TXFFL_SHIFT			8

/* Receive time-out */
#define	ASC0_TMO						MMIO16(0xF04A)
#define	ASC0_TMO_TMO					GENMASK(15, 0)	 // Time-out value
#define	ASC0_TMO_TMO_SHIFT				0

/* Port input selection */
#define	ASC0_PISEL						MMIO16(0xFF52)
#define	ASC0_PISEL_RIS					BIT(0)			 // Receive input selection

/* Control */
#define	ASC0_CON						MMIO16(0xFF54)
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

/* Autobaud control */
#define	ASC0_ABCON						MMIO16(0xFF56)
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

/* Flow control */
#define	ASC0_FCCON						MMIO16(0xFF58)
#define	ASC0_FCCON_RTSEN				BIT(0)			 // Automatic RTS enable
#define	ASC0_FCCON_CTSEN				BIT(1)			 // Automatic CTS enable
#define	ASC0_FCCON_RTS					BIT(4)			 // RTS output state
#define	ASC0_FCCON_RTS_TRIGGER			GENMASK(13, 8)	 // Receive FIFO level that deactivates RTS
#define	ASC0_FCCON_RTS_TRIGGER_SHIFT	8

/* Flow control status */
#define	ASC0_FCSTAT						MMIO16(0xFF5A)
#define	ASC0_FCSTAT_CTS					BIT(0)			 // CTS input state


// ASC1
// Asynchronous/synchronous serial interface 1 with FIFOs
/* Module identification */
#define	ASC1_ID							MMIO16(0xF02C)
#define	ASC1_ID_REV						GENMASK(7, 0)	 // Module revision
#define	ASC1_ID_REV_SHIFT				0
#define	ASC1_ID_NUMBER					GENMASK(15, 8)	 // Module number
#define	ASC1_ID_NUMBER_SHIFT			8

/* Baud rate timer reload */
#define	ASC1_BG							MMIO16(0xF02E)
#define	ASC1_BG_BR_VALUE				GENMASK(12, 0)	 // Reload value
#define	ASC1_BG_BR_VALUE_SHIFT			0

/* Fractional divider */
#define	ASC1_FDV						MMIO16(0xF030)
#define	ASC1_FDV_FD_VALUE				GENMASK(8, 0)	 // Divider value
#define	ASC1_FDV_FD_VALUE_SHIFT			0

/* Transmit buffer */
#define	ASC1_TBUF						MMIO16(0xF032)
#define	ASC1_TBUF_TD_VALUE				GENMASK(8, 0)	 // Transmit data
#define	ASC1_TBUF_TD_VALUE_SHIFT		0

/* Receive buffer */
#define	ASC1_RBUF						MMIO16(0xF034)
#define	ASC1_RBUF_RD_VALUE				GENMASK(8, 0)	 // Receive data
#define	ASC1_RBUF_RD_VALUE_SHIFT		0

/* FIFO status */
#define	ASC1_FSTAT						MMIO16(0xF05A)
#define	ASC1_FSTAT_RXFFL				GENMASK(5, 0)	 // Receive FIFO filling level
#define	ASC1_FSTAT_RXFFL_SHIFT			0
#define	ASC1_FSTAT_TXFFL				GENMASK(13, 8)	 // Transmit FIFO filling level
#define	ASC1_FSTAT_TXFFL_SHIFT			8

/* Transmit FIFO control */
#define	ASC1_TXFCON						MMIO16(0xF05C)
#define	ASC1_TXFCON_TXFEN				BIT(0)			 // FIFO enable
#define	ASC1_TXFCON_TXFFLU				BIT(1)			 // FIFO flush
#define	ASC1_TXFCON_TXTMEN				BIT(2)			 // Transparent mode enable
#define	ASC1_TXFCON_TXFITL				GENMASK(13, 8)	 // Interrupt trigger level
#define	ASC1_TXFCON_TXFITL_SHIFT		8

/* Receive FIFO control */
#define	ASC1_RXFCON						MMIO16(0xF05E)
#define	ASC1_RXFCON_RXFEN				BIT(0)			 // FIFO enable
#define	ASC1_RXFCON_RXFFLU				BIT(1)			 // FIFO flush
#define	ASC1_RXFCON_RXTMEN				BIT(2)			 // Transparent mode enable
#define	ASC1_RXFCON_RXFITL				GENMASK(13, 8)	 // Interrupt trigger level
#define	ASC1_RXFCON_RXFITL_SHIFT		8

/* Port input selection */
#define	ASC1_PISEL						MMIO16(0xFF5C)
#define	ASC1_PISEL_RIS					BIT(0)			 // Receive input selection

/* Control */
#define	ASC1_CON						MMIO16(0xFF5E)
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


// CAPCOM1
// Capture/compare unit 1: channels 0-7, timers T0 and T1
/* Module identification */
#define	CAPCOM1_ID								MMIO16(0xF080)
#define	CAPCOM1_ID_REV							GENMASK(7, 0)					 // Module revision
#define	CAPCOM1_ID_REV_SHIFT					0
#define	CAPCOM1_ID_NUMBER						GENMASK(15, 8)					 // Module number
#define	CAPCOM1_ID_NUMBER_SHIFT					8

/* Capture/compare values of the channels 0-7 */
#define	CAPCOM1_CC0_(n)							MMIO16(0xF082 + ((n) * 0x2))
#define	CAPCOM1_CC0_0							MMIO16(0xF082)
#define	CAPCOM1_CC0_1							MMIO16(0xF084)
#define	CAPCOM1_CC0_2							MMIO16(0xF086)
#define	CAPCOM1_CC0_3							MMIO16(0xF088)
#define	CAPCOM1_CC0_4							MMIO16(0xF08A)
#define	CAPCOM1_CC0_5							MMIO16(0xF08C)
#define	CAPCOM1_CC0_6							MMIO16(0xF08E)
#define	CAPCOM1_CC0_7							MMIO16(0xF090)

/* Timer T0 reload */
#define	CAPCOM1_T0REL							MMIO16(0xF092)

/* Timer T1 reload */
#define	CAPCOM1_T1REL							MMIO16(0xF094)

/* Timer T0 */
#define	CAPCOM1_T0								MMIO16(0xF096)

/* Timer T1 */
#define	CAPCOM1_T1								MMIO16(0xF098)

/* Single event enable */
#define	CAPCOM1_SEE								MMIO16(0xF09A)
#define	CAPCOM1_SEE_SEE0						BIT(0)							 // Single event enable of the channel 0
#define	CAPCOM1_SEE_SEE1						BIT(1)							 // Single event enable of the channel 1
#define	CAPCOM1_SEE_SEE2						BIT(2)							 // Single event enable of the channel 2
#define	CAPCOM1_SEE_SEE3						BIT(3)							 // Single event enable of the channel 3
#define	CAPCOM1_SEE_SEE4						BIT(4)							 // Single event enable of the channel 4
#define	CAPCOM1_SEE_SEE5						BIT(5)							 // Single event enable of the channel 5
#define	CAPCOM1_SEE_SEE6						BIT(6)							 // Single event enable of the channel 6
#define	CAPCOM1_SEE_SEE7						BIT(7)							 // Single event enable of the channel 7

/* Single event mode */
#define	CAPCOM1_SEM								MMIO16(0xF09C)
#define	CAPCOM1_SEM_SEM0						BIT(0)							 // Single event mode of the channel 0
#define	CAPCOM1_SEM_SEM1						BIT(1)							 // Single event mode of the channel 1
#define	CAPCOM1_SEM_SEM2						BIT(2)							 // Single event mode of the channel 2
#define	CAPCOM1_SEM_SEM3						BIT(3)							 // Single event mode of the channel 3
#define	CAPCOM1_SEM_SEM4						BIT(4)							 // Single event mode of the channel 4
#define	CAPCOM1_SEM_SEM5						BIT(5)							 // Single event mode of the channel 5
#define	CAPCOM1_SEM_SEM6						BIT(6)							 // Single event mode of the channel 6
#define	CAPCOM1_SEM_SEM7						BIT(7)							 // Single event mode of the channel 7

/* Input/output control */
#define	CAPCOM1_IOC								MMIO16(0xF09E)
#define	CAPCOM1_IOC_ORSEL						BIT(0)							 // Output register select
#define	CAPCOM1_IOC_PL							BIT(1)							 // Port lock
#define	CAPCOM1_IOC_STAG						BIT(2)							 // Staggered mode disabled
#define	CAPCOM1_IOC_PDS							BIT(3)							 // Port direction select

/* Port input selection */
#define	CAPCOM1_PISEL							MMIO16(0xF0A0)
#define	CAPCOM1_PISEL_C1C0IS					BIT(0)							 // Input selection of the channels 0 and 1
#define	CAPCOM1_PISEL_C3C2IS					BIT(1)							 // Input selection of the channels 2 and 3
#define	CAPCOM1_PISEL_C5C4IS					BIT(2)							 // Input selection of the channels 4 and 5
#define	CAPCOM1_PISEL_C7C6IS					BIT(3)							 // Input selection of the channels 6 and 7
#define	CAPCOM1_PISEL_T0INIS					BIT(4)							 // Input selection of the timer T0
#define	CAPCOM1_PISEL_T1INIS					BIT(5)							 // Input selection of the timer T1

/* Timer control */
#define	CAPCOM1_T01CON							MMIO16(0xFFBC)
#define	CAPCOM1_T01CON_T0I						GENMASK(2, 0)					 // Timer T0 input selection: the prescaler in timer mode, the edge in counter mode
#define	CAPCOM1_T01CON_T0I_SHIFT				0
#define	CAPCOM1_T01CON_T0I_OVERFLOW_UNDERFLOW	0x0
#define	CAPCOM1_T01CON_T0I_RISING_EDGE			0x1
#define	CAPCOM1_T01CON_T0I_FALLING_EDGE			0x2
#define	CAPCOM1_T01CON_T0I_BOTH_EDGES			0x3
#define	CAPCOM1_T01CON_T0M						BIT(3)							 // Timer T0 mode
#define	CAPCOM1_T01CON_T0M_TIMER				0x0
#define	CAPCOM1_T01CON_T0M_COUNTER				0x8
#define	CAPCOM1_T01CON_T0R						BIT(6)							 // Timer T0 run
#define	CAPCOM1_T01CON_T1I						GENMASK(10, 8)					 // Timer T1 input selection: the prescaler in timer mode, the edge in counter mode
#define	CAPCOM1_T01CON_T1I_SHIFT				8
#define	CAPCOM1_T01CON_T1I_OVERFLOW_UNDERFLOW	0x0
#define	CAPCOM1_T01CON_T1I_RISING_EDGE			0x100
#define	CAPCOM1_T01CON_T1I_FALLING_EDGE			0x200
#define	CAPCOM1_T01CON_T1I_BOTH_EDGES			0x300
#define	CAPCOM1_T01CON_T1M						BIT(11)							 // Timer T1 mode
#define	CAPCOM1_T01CON_T1M_TIMER				0x0
#define	CAPCOM1_T01CON_T1M_COUNTER				0x800
#define	CAPCOM1_T01CON_T1R						BIT(14)							 // Timer T1 run

/* Mode control of the channels 0-3 */
#define	CAPCOM1_CCM0							MMIO16(0xFFBE)
#define	CAPCOM1_CCM0_MOD0						GENMASK(2, 0)					 // Mode of the channel 0
#define	CAPCOM1_CCM0_MOD0_SHIFT					0
#define	CAPCOM1_CCM0_MOD0_DISABLE				0x0
#define	CAPCOM1_CCM0_MOD0_RISING_EDGE			0x1
#define	CAPCOM1_CCM0_MOD0_FALLING_EDGE			0x2
#define	CAPCOM1_CCM0_MOD0_BOTH_EDGES			0x3
#define	CAPCOM1_CCM0_MOD0_MODE0					0x4
#define	CAPCOM1_CCM0_MOD0_MODE1					0x5
#define	CAPCOM1_CCM0_MOD0_MODE2					0x6
#define	CAPCOM1_CCM0_MOD0_MODE3					0x7
#define	CAPCOM1_CCM0_ACC0						BIT(3)							 // Timer of the channel 0
#define	CAPCOM1_CCM0_ACC0_T0					0x0
#define	CAPCOM1_CCM0_ACC0_T1					0x8
#define	CAPCOM1_CCM0_MOD1						GENMASK(6, 4)					 // Mode of the channel 1
#define	CAPCOM1_CCM0_MOD1_SHIFT					4
#define	CAPCOM1_CCM0_MOD1_DISABLE				0x0
#define	CAPCOM1_CCM0_MOD1_RISING_EDGE			0x10
#define	CAPCOM1_CCM0_MOD1_FALLING_EDGE			0x20
#define	CAPCOM1_CCM0_MOD1_BOTH_EDGES			0x30
#define	CAPCOM1_CCM0_MOD1_MODE0					0x40
#define	CAPCOM1_CCM0_MOD1_MODE1					0x50
#define	CAPCOM1_CCM0_MOD1_MODE2					0x60
#define	CAPCOM1_CCM0_MOD1_MODE3					0x70
#define	CAPCOM1_CCM0_ACC1						BIT(7)							 // Timer of the channel 1
#define	CAPCOM1_CCM0_ACC1_T0					0x0
#define	CAPCOM1_CCM0_ACC1_T1					0x80
#define	CAPCOM1_CCM0_MOD2						GENMASK(10, 8)					 // Mode of the channel 2
#define	CAPCOM1_CCM0_MOD2_SHIFT					8
#define	CAPCOM1_CCM0_MOD2_DISABLE				0x0
#define	CAPCOM1_CCM0_MOD2_RISING_EDGE			0x100
#define	CAPCOM1_CCM0_MOD2_FALLING_EDGE			0x200
#define	CAPCOM1_CCM0_MOD2_BOTH_EDGES			0x300
#define	CAPCOM1_CCM0_MOD2_MODE0					0x400
#define	CAPCOM1_CCM0_MOD2_MODE1					0x500
#define	CAPCOM1_CCM0_MOD2_MODE2					0x600
#define	CAPCOM1_CCM0_MOD2_MODE3					0x700
#define	CAPCOM1_CCM0_ACC2						BIT(11)							 // Timer of the channel 2
#define	CAPCOM1_CCM0_ACC2_T0					0x0
#define	CAPCOM1_CCM0_ACC2_T1					0x800
#define	CAPCOM1_CCM0_MOD3						GENMASK(14, 12)					 // Mode of the channel 3
#define	CAPCOM1_CCM0_MOD3_SHIFT					12
#define	CAPCOM1_CCM0_MOD3_DISABLE				0x0
#define	CAPCOM1_CCM0_MOD3_RISING_EDGE			0x1000
#define	CAPCOM1_CCM0_MOD3_FALLING_EDGE			0x2000
#define	CAPCOM1_CCM0_MOD3_BOTH_EDGES			0x3000
#define	CAPCOM1_CCM0_MOD3_MODE0					0x4000
#define	CAPCOM1_CCM0_MOD3_MODE1					0x5000
#define	CAPCOM1_CCM0_MOD3_MODE2					0x6000
#define	CAPCOM1_CCM0_MOD3_MODE3					0x7000
#define	CAPCOM1_CCM0_ACC3						BIT(15)							 // Timer of the channel 3
#define	CAPCOM1_CCM0_ACC3_T0					0x0
#define	CAPCOM1_CCM0_ACC3_T1					0x8000

/* Mode control of the channels 4-7 */
#define	CAPCOM1_CCM1							MMIO16(0xFFC0)
#define	CAPCOM1_CCM1_MOD4						GENMASK(2, 0)					 // Mode of the channel 4
#define	CAPCOM1_CCM1_MOD4_SHIFT					0
#define	CAPCOM1_CCM1_MOD4_DISABLE				0x0
#define	CAPCOM1_CCM1_MOD4_RISING_EDGE			0x1
#define	CAPCOM1_CCM1_MOD4_FALLING_EDGE			0x2
#define	CAPCOM1_CCM1_MOD4_BOTH_EDGES			0x3
#define	CAPCOM1_CCM1_MOD4_MODE0					0x4
#define	CAPCOM1_CCM1_MOD4_MODE1					0x5
#define	CAPCOM1_CCM1_MOD4_MODE2					0x6
#define	CAPCOM1_CCM1_MOD4_MODE3					0x7
#define	CAPCOM1_CCM1_ACC4						BIT(3)							 // Timer of the channel 4
#define	CAPCOM1_CCM1_ACC4_T0					0x0
#define	CAPCOM1_CCM1_ACC4_T1					0x8
#define	CAPCOM1_CCM1_MOD5						GENMASK(6, 4)					 // Mode of the channel 5
#define	CAPCOM1_CCM1_MOD5_SHIFT					4
#define	CAPCOM1_CCM1_MOD5_DISABLE				0x0
#define	CAPCOM1_CCM1_MOD5_RISING_EDGE			0x10
#define	CAPCOM1_CCM1_MOD5_FALLING_EDGE			0x20
#define	CAPCOM1_CCM1_MOD5_BOTH_EDGES			0x30
#define	CAPCOM1_CCM1_MOD5_MODE0					0x40
#define	CAPCOM1_CCM1_MOD5_MODE1					0x50
#define	CAPCOM1_CCM1_MOD5_MODE2					0x60
#define	CAPCOM1_CCM1_MOD5_MODE3					0x70
#define	CAPCOM1_CCM1_ACC5						BIT(7)							 // Timer of the channel 5
#define	CAPCOM1_CCM1_ACC5_T0					0x0
#define	CAPCOM1_CCM1_ACC5_T1					0x80
#define	CAPCOM1_CCM1_MOD6						GENMASK(10, 8)					 // Mode of the channel 6
#define	CAPCOM1_CCM1_MOD6_SHIFT					8
#define	CAPCOM1_CCM1_MOD6_DISABLE				0x0
#define	CAPCOM1_CCM1_MOD6_RISING_EDGE			0x100
#define	CAPCOM1_CCM1_MOD6_FALLING_EDGE			0x200
#define	CAPCOM1_CCM1_MOD6_BOTH_EDGES			0x300
#define	CAPCOM1_CCM1_MOD6_MODE0					0x400
#define	CAPCOM1_CCM1_MOD6_MODE1					0x500
#define	CAPCOM1_CCM1_MOD6_MODE2					0x600
#define	CAPCOM1_CCM1_MOD6_MODE3					0x700
#define	CAPCOM1_CCM1_ACC6						BIT(11)							 // Timer of the channel 6
#define	CAPCOM1_CCM1_ACC6_T0					0x0
#define	CAPCOM1_CCM1_ACC6_T1					0x800
#define	CAPCOM1_CCM1_MOD7						GENMASK(14, 12)					 // Mode of the channel 7
#define	CAPCOM1_CCM1_MOD7_SHIFT					12
#define	CAPCOM1_CCM1_MOD7_DISABLE				0x0
#define	CAPCOM1_CCM1_MOD7_RISING_EDGE			0x1000
#define	CAPCOM1_CCM1_MOD7_FALLING_EDGE			0x2000
#define	CAPCOM1_CCM1_MOD7_BOTH_EDGES			0x3000
#define	CAPCOM1_CCM1_MOD7_MODE0					0x4000
#define	CAPCOM1_CCM1_MOD7_MODE1					0x5000
#define	CAPCOM1_CCM1_MOD7_MODE2					0x6000
#define	CAPCOM1_CCM1_MOD7_MODE3					0x7000
#define	CAPCOM1_CCM1_ACC7						BIT(15)							 // Timer of the channel 7
#define	CAPCOM1_CCM1_ACC7_T0					0x0
#define	CAPCOM1_CCM1_ACC7_T1					0x8000

/* Double-register compare mode */
#define	CAPCOM1_DRM								MMIO16(0xFFC2)
#define	CAPCOM1_DRM_DR0M						GENMASK(1, 0)					 // Double-register mode of the channels 0 and 4
#define	CAPCOM1_DRM_DR0M_SHIFT					0
#define	CAPCOM1_DRM_DR0M_BY_MODE				0x0
#define	CAPCOM1_DRM_DR0M_DISABLED				0x1
#define	CAPCOM1_DRM_DR0M_ENABLED				0x2
#define	CAPCOM1_DRM_DR1M						GENMASK(3, 2)					 // Double-register mode of the channels 1 and 5
#define	CAPCOM1_DRM_DR1M_SHIFT					2
#define	CAPCOM1_DRM_DR1M_BY_MODE				0x0
#define	CAPCOM1_DRM_DR1M_DISABLED				0x4
#define	CAPCOM1_DRM_DR1M_ENABLED				0x8
#define	CAPCOM1_DRM_DR2M						GENMASK(5, 4)					 // Double-register mode of the channels 2 and 6
#define	CAPCOM1_DRM_DR2M_SHIFT					4
#define	CAPCOM1_DRM_DR2M_BY_MODE				0x0
#define	CAPCOM1_DRM_DR2M_DISABLED				0x10
#define	CAPCOM1_DRM_DR2M_ENABLED				0x20
#define	CAPCOM1_DRM_DR3M						GENMASK(7, 6)					 // Double-register mode of the channels 3 and 7
#define	CAPCOM1_DRM_DR3M_SHIFT					6
#define	CAPCOM1_DRM_DR3M_BY_MODE				0x0
#define	CAPCOM1_DRM_DR3M_DISABLED				0x40
#define	CAPCOM1_DRM_DR3M_ENABLED				0x80

/* Compare output */
#define	CAPCOM1_OUT								MMIO16(0xFFC4)
#define	CAPCOM1_OUT_CC0IO						BIT(0)							 // Output of the channel 0
#define	CAPCOM1_OUT_CC1IO						BIT(1)							 // Output of the channel 1
#define	CAPCOM1_OUT_CC2IO						BIT(2)							 // Output of the channel 2
#define	CAPCOM1_OUT_CC3IO						BIT(3)							 // Output of the channel 3
#define	CAPCOM1_OUT_CC4IO						BIT(4)							 // Output of the channel 4
#define	CAPCOM1_OUT_CC5IO						BIT(5)							 // Output of the channel 5
#define	CAPCOM1_OUT_CC6IO						BIT(6)							 // Output of the channel 6
#define	CAPCOM1_OUT_CC7IO						BIT(7)							 // Output of the channel 7


// CAPCOM2
// Capture/compare unit 2: channels 16-23, timers T7 and T8
/* Module identification */
#define	CAPCOM2_ID								MMIO16(0xF0A2)
#define	CAPCOM2_ID_REV							GENMASK(7, 0)					 // Module revision
#define	CAPCOM2_ID_REV_SHIFT					0
#define	CAPCOM2_ID_NUMBER						GENMASK(15, 8)					 // Module number
#define	CAPCOM2_ID_NUMBER_SHIFT					8

/* Capture/compare values of the channels 16-23 */
#define	CAPCOM2_CC16_(n)						MMIO16(0xF0A4 + ((n) * 0x2))
#define	CAPCOM2_CC16_0							MMIO16(0xF0A4)
#define	CAPCOM2_CC16_1							MMIO16(0xF0A6)
#define	CAPCOM2_CC16_2							MMIO16(0xF0A8)
#define	CAPCOM2_CC16_3							MMIO16(0xF0AA)
#define	CAPCOM2_CC16_4							MMIO16(0xF0AC)
#define	CAPCOM2_CC16_5							MMIO16(0xF0AE)
#define	CAPCOM2_CC16_6							MMIO16(0xF0B0)
#define	CAPCOM2_CC16_7							MMIO16(0xF0B2)

/* Timer T7 reload */
#define	CAPCOM2_T7REL							MMIO16(0xF0B4)

/* Timer T8 reload */
#define	CAPCOM2_T8REL							MMIO16(0xF0B6)

/* Timer T7 */
#define	CAPCOM2_T7								MMIO16(0xF0B8)

/* Timer T8 */
#define	CAPCOM2_T8								MMIO16(0xF0BA)

/* Single event enable */
#define	CAPCOM2_SEE								MMIO16(0xF0BC)
#define	CAPCOM2_SEE_SEE0						BIT(0)							 // Single event enable of the channel 16
#define	CAPCOM2_SEE_SEE1						BIT(1)							 // Single event enable of the channel 17
#define	CAPCOM2_SEE_SEE2						BIT(2)							 // Single event enable of the channel 18
#define	CAPCOM2_SEE_SEE3						BIT(3)							 // Single event enable of the channel 19
#define	CAPCOM2_SEE_SEE4						BIT(4)							 // Single event enable of the channel 20
#define	CAPCOM2_SEE_SEE5						BIT(5)							 // Single event enable of the channel 21
#define	CAPCOM2_SEE_SEE6						BIT(6)							 // Single event enable of the channel 22
#define	CAPCOM2_SEE_SEE7						BIT(7)							 // Single event enable of the channel 23

/* Single event mode */
#define	CAPCOM2_SEM								MMIO16(0xF0BE)
#define	CAPCOM2_SEM_SEM0						BIT(0)							 // Single event mode of the channel 16
#define	CAPCOM2_SEM_SEM1						BIT(1)							 // Single event mode of the channel 17
#define	CAPCOM2_SEM_SEM2						BIT(2)							 // Single event mode of the channel 18
#define	CAPCOM2_SEM_SEM3						BIT(3)							 // Single event mode of the channel 19
#define	CAPCOM2_SEM_SEM4						BIT(4)							 // Single event mode of the channel 20
#define	CAPCOM2_SEM_SEM5						BIT(5)							 // Single event mode of the channel 21
#define	CAPCOM2_SEM_SEM6						BIT(6)							 // Single event mode of the channel 22
#define	CAPCOM2_SEM_SEM7						BIT(7)							 // Single event mode of the channel 23

/* Input/output control */
#define	CAPCOM2_IOC								MMIO16(0xF0D4)
#define	CAPCOM2_IOC_ORSEL						BIT(0)							 // Output register select
#define	CAPCOM2_IOC_PL							BIT(1)							 // Port lock
#define	CAPCOM2_IOC_STAG						BIT(2)							 // Staggered mode disabled
#define	CAPCOM2_IOC_PDS							BIT(3)							 // Port direction select

/* Port input selection */
#define	CAPCOM2_PISEL							MMIO16(0xF0D6)
#define	CAPCOM2_PISEL_C17C16IS					BIT(0)							 // Input selection of the channels 16 and 17
#define	CAPCOM2_PISEL_C19C18IS					BIT(1)							 // Input selection of the channels 18 and 19
#define	CAPCOM2_PISEL_C21C20IS					BIT(2)							 // Input selection of the channels 20 and 21
#define	CAPCOM2_PISEL_C23C22IS					BIT(3)							 // Input selection of the channels 22 and 23
#define	CAPCOM2_PISEL_T7INIS					BIT(4)							 // Input selection of the timer T7
#define	CAPCOM2_PISEL_T8INIS					BIT(5)							 // Input selection of the timer T8

/* Timer control */
#define	CAPCOM2_T78CON							MMIO16(0xFFC6)
#define	CAPCOM2_T78CON_T7I						GENMASK(2, 0)					 // Timer T7 input selection: the prescaler in timer mode, the edge in counter mode
#define	CAPCOM2_T78CON_T7I_SHIFT				0
#define	CAPCOM2_T78CON_T7I_OVERFLOW_UNDERFLOW	0x0
#define	CAPCOM2_T78CON_T7I_RISING_EDGE			0x1
#define	CAPCOM2_T78CON_T7I_FALLING_EDGE			0x2
#define	CAPCOM2_T78CON_T7I_BOTH_EDGES			0x3
#define	CAPCOM2_T78CON_T7M						BIT(3)							 // Timer T7 mode
#define	CAPCOM2_T78CON_T7M_TIMER				0x0
#define	CAPCOM2_T78CON_T7M_COUNTER				0x8
#define	CAPCOM2_T78CON_T7R						BIT(6)							 // Timer T7 run
#define	CAPCOM2_T78CON_T8I						GENMASK(10, 8)					 // Timer T8 input selection: the prescaler in timer mode, the edge in counter mode
#define	CAPCOM2_T78CON_T8I_SHIFT				8
#define	CAPCOM2_T78CON_T8I_OVERFLOW_UNDERFLOW	0x0
#define	CAPCOM2_T78CON_T8I_RISING_EDGE			0x100
#define	CAPCOM2_T78CON_T8I_FALLING_EDGE			0x200
#define	CAPCOM2_T78CON_T8I_BOTH_EDGES			0x300
#define	CAPCOM2_T78CON_T8M						BIT(11)							 // Timer T8 mode
#define	CAPCOM2_T78CON_T8M_TIMER				0x0
#define	CAPCOM2_T78CON_T8M_COUNTER				0x800
#define	CAPCOM2_T78CON_T8R						BIT(14)							 // Timer T8 run

/* Mode control of the channels 16-19 */
#define	CAPCOM2_CCM4							MMIO16(0xFFC8)
#define	CAPCOM2_CCM4_MOD16						GENMASK(2, 0)					 // Mode of the channel 16
#define	CAPCOM2_CCM4_MOD16_SHIFT				0
#define	CAPCOM2_CCM4_MOD16_DISABLE				0x0
#define	CAPCOM2_CCM4_MOD16_RISING_EDGE			0x1
#define	CAPCOM2_CCM4_MOD16_FALLING_EDGE			0x2
#define	CAPCOM2_CCM4_MOD16_BOTH_EDGES			0x3
#define	CAPCOM2_CCM4_MOD16_MODE0				0x4
#define	CAPCOM2_CCM4_MOD16_MODE1				0x5
#define	CAPCOM2_CCM4_MOD16_MODE2				0x6
#define	CAPCOM2_CCM4_MOD16_MODE3				0x7
#define	CAPCOM2_CCM4_ACC16						BIT(3)							 // Timer of the channel 16
#define	CAPCOM2_CCM4_ACC16_T7					0x0
#define	CAPCOM2_CCM4_ACC16_T8					0x8
#define	CAPCOM2_CCM4_MOD17						GENMASK(6, 4)					 // Mode of the channel 17
#define	CAPCOM2_CCM4_MOD17_SHIFT				4
#define	CAPCOM2_CCM4_MOD17_DISABLE				0x0
#define	CAPCOM2_CCM4_MOD17_RISING_EDGE			0x10
#define	CAPCOM2_CCM4_MOD17_FALLING_EDGE			0x20
#define	CAPCOM2_CCM4_MOD17_BOTH_EDGES			0x30
#define	CAPCOM2_CCM4_MOD17_MODE0				0x40
#define	CAPCOM2_CCM4_MOD17_MODE1				0x50
#define	CAPCOM2_CCM4_MOD17_MODE2				0x60
#define	CAPCOM2_CCM4_MOD17_MODE3				0x70
#define	CAPCOM2_CCM4_ACC17						BIT(7)							 // Timer of the channel 17
#define	CAPCOM2_CCM4_ACC17_T7					0x0
#define	CAPCOM2_CCM4_ACC17_T8					0x80
#define	CAPCOM2_CCM4_MOD18						GENMASK(10, 8)					 // Mode of the channel 18
#define	CAPCOM2_CCM4_MOD18_SHIFT				8
#define	CAPCOM2_CCM4_MOD18_DISABLE				0x0
#define	CAPCOM2_CCM4_MOD18_RISING_EDGE			0x100
#define	CAPCOM2_CCM4_MOD18_FALLING_EDGE			0x200
#define	CAPCOM2_CCM4_MOD18_BOTH_EDGES			0x300
#define	CAPCOM2_CCM4_MOD18_MODE0				0x400
#define	CAPCOM2_CCM4_MOD18_MODE1				0x500
#define	CAPCOM2_CCM4_MOD18_MODE2				0x600
#define	CAPCOM2_CCM4_MOD18_MODE3				0x700
#define	CAPCOM2_CCM4_ACC18						BIT(11)							 // Timer of the channel 18
#define	CAPCOM2_CCM4_ACC18_T7					0x0
#define	CAPCOM2_CCM4_ACC18_T8					0x800
#define	CAPCOM2_CCM4_MOD19						GENMASK(14, 12)					 // Mode of the channel 19
#define	CAPCOM2_CCM4_MOD19_SHIFT				12
#define	CAPCOM2_CCM4_MOD19_DISABLE				0x0
#define	CAPCOM2_CCM4_MOD19_RISING_EDGE			0x1000
#define	CAPCOM2_CCM4_MOD19_FALLING_EDGE			0x2000
#define	CAPCOM2_CCM4_MOD19_BOTH_EDGES			0x3000
#define	CAPCOM2_CCM4_MOD19_MODE0				0x4000
#define	CAPCOM2_CCM4_MOD19_MODE1				0x5000
#define	CAPCOM2_CCM4_MOD19_MODE2				0x6000
#define	CAPCOM2_CCM4_MOD19_MODE3				0x7000
#define	CAPCOM2_CCM4_ACC19						BIT(15)							 // Timer of the channel 19
#define	CAPCOM2_CCM4_ACC19_T7					0x0
#define	CAPCOM2_CCM4_ACC19_T8					0x8000

/* Mode control of the channels 20-23 */
#define	CAPCOM2_CCM5							MMIO16(0xFFCA)
#define	CAPCOM2_CCM5_MOD20						GENMASK(2, 0)					 // Mode of the channel 20
#define	CAPCOM2_CCM5_MOD20_SHIFT				0
#define	CAPCOM2_CCM5_MOD20_DISABLE				0x0
#define	CAPCOM2_CCM5_MOD20_RISING_EDGE			0x1
#define	CAPCOM2_CCM5_MOD20_FALLING_EDGE			0x2
#define	CAPCOM2_CCM5_MOD20_BOTH_EDGES			0x3
#define	CAPCOM2_CCM5_MOD20_MODE0				0x4
#define	CAPCOM2_CCM5_MOD20_MODE1				0x5
#define	CAPCOM2_CCM5_MOD20_MODE2				0x6
#define	CAPCOM2_CCM5_MOD20_MODE3				0x7
#define	CAPCOM2_CCM5_ACC20						BIT(3)							 // Timer of the channel 20
#define	CAPCOM2_CCM5_ACC20_T7					0x0
#define	CAPCOM2_CCM5_ACC20_T8					0x8
#define	CAPCOM2_CCM5_MOD21						GENMASK(6, 4)					 // Mode of the channel 21
#define	CAPCOM2_CCM5_MOD21_SHIFT				4
#define	CAPCOM2_CCM5_MOD21_DISABLE				0x0
#define	CAPCOM2_CCM5_MOD21_RISING_EDGE			0x10
#define	CAPCOM2_CCM5_MOD21_FALLING_EDGE			0x20
#define	CAPCOM2_CCM5_MOD21_BOTH_EDGES			0x30
#define	CAPCOM2_CCM5_MOD21_MODE0				0x40
#define	CAPCOM2_CCM5_MOD21_MODE1				0x50
#define	CAPCOM2_CCM5_MOD21_MODE2				0x60
#define	CAPCOM2_CCM5_MOD21_MODE3				0x70
#define	CAPCOM2_CCM5_ACC21						BIT(7)							 // Timer of the channel 21
#define	CAPCOM2_CCM5_ACC21_T7					0x0
#define	CAPCOM2_CCM5_ACC21_T8					0x80
#define	CAPCOM2_CCM5_MOD22						GENMASK(10, 8)					 // Mode of the channel 22
#define	CAPCOM2_CCM5_MOD22_SHIFT				8
#define	CAPCOM2_CCM5_MOD22_DISABLE				0x0
#define	CAPCOM2_CCM5_MOD22_RISING_EDGE			0x100
#define	CAPCOM2_CCM5_MOD22_FALLING_EDGE			0x200
#define	CAPCOM2_CCM5_MOD22_BOTH_EDGES			0x300
#define	CAPCOM2_CCM5_MOD22_MODE0				0x400
#define	CAPCOM2_CCM5_MOD22_MODE1				0x500
#define	CAPCOM2_CCM5_MOD22_MODE2				0x600
#define	CAPCOM2_CCM5_MOD22_MODE3				0x700
#define	CAPCOM2_CCM5_ACC22						BIT(11)							 // Timer of the channel 22
#define	CAPCOM2_CCM5_ACC22_T7					0x0
#define	CAPCOM2_CCM5_ACC22_T8					0x800
#define	CAPCOM2_CCM5_MOD23						GENMASK(14, 12)					 // Mode of the channel 23
#define	CAPCOM2_CCM5_MOD23_SHIFT				12
#define	CAPCOM2_CCM5_MOD23_DISABLE				0x0
#define	CAPCOM2_CCM5_MOD23_RISING_EDGE			0x1000
#define	CAPCOM2_CCM5_MOD23_FALLING_EDGE			0x2000
#define	CAPCOM2_CCM5_MOD23_BOTH_EDGES			0x3000
#define	CAPCOM2_CCM5_MOD23_MODE0				0x4000
#define	CAPCOM2_CCM5_MOD23_MODE1				0x5000
#define	CAPCOM2_CCM5_MOD23_MODE2				0x6000
#define	CAPCOM2_CCM5_MOD23_MODE3				0x7000
#define	CAPCOM2_CCM5_ACC23						BIT(15)							 // Timer of the channel 23
#define	CAPCOM2_CCM5_ACC23_T7					0x0
#define	CAPCOM2_CCM5_ACC23_T8					0x8000

/* Double-register compare mode */
#define	CAPCOM2_DRM								MMIO16(0xFFCC)
#define	CAPCOM2_DRM_DR0M						GENMASK(1, 0)					 // Double-register mode of the channels 16 and 20
#define	CAPCOM2_DRM_DR0M_SHIFT					0
#define	CAPCOM2_DRM_DR0M_BY_MODE				0x0
#define	CAPCOM2_DRM_DR0M_DISABLED				0x1
#define	CAPCOM2_DRM_DR0M_ENABLED				0x2
#define	CAPCOM2_DRM_DR1M						GENMASK(3, 2)					 // Double-register mode of the channels 17 and 21
#define	CAPCOM2_DRM_DR1M_SHIFT					2
#define	CAPCOM2_DRM_DR1M_BY_MODE				0x0
#define	CAPCOM2_DRM_DR1M_DISABLED				0x4
#define	CAPCOM2_DRM_DR1M_ENABLED				0x8
#define	CAPCOM2_DRM_DR2M						GENMASK(5, 4)					 // Double-register mode of the channels 18 and 22
#define	CAPCOM2_DRM_DR2M_SHIFT					4
#define	CAPCOM2_DRM_DR2M_BY_MODE				0x0
#define	CAPCOM2_DRM_DR2M_DISABLED				0x10
#define	CAPCOM2_DRM_DR2M_ENABLED				0x20
#define	CAPCOM2_DRM_DR3M						GENMASK(7, 6)					 // Double-register mode of the channels 19 and 23
#define	CAPCOM2_DRM_DR3M_SHIFT					6
#define	CAPCOM2_DRM_DR3M_BY_MODE				0x0
#define	CAPCOM2_DRM_DR3M_DISABLED				0x40
#define	CAPCOM2_DRM_DR3M_ENABLED				0x80

/* Compare output */
#define	CAPCOM2_OUT								MMIO16(0xFFCE)
#define	CAPCOM2_OUT_CC16IO						BIT(0)							 // Output of the channel 16
#define	CAPCOM2_OUT_CC17IO						BIT(1)							 // Output of the channel 17
#define	CAPCOM2_OUT_CC18IO						BIT(2)							 // Output of the channel 18
#define	CAPCOM2_OUT_CC19IO						BIT(3)							 // Output of the channel 19
#define	CAPCOM2_OUT_CC20IO						BIT(4)							 // Output of the channel 20
#define	CAPCOM2_OUT_CC21IO						BIT(5)							 // Output of the channel 21
#define	CAPCOM2_OUT_CC22IO						BIT(6)							 // Output of the channel 22
#define	CAPCOM2_OUT_CC23IO						BIT(7)							 // Output of the channel 23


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
/* Module identification */
#define	GPT_ID							MMIO16(0xF0C4)
#define	GPT_ID_REV						GENMASK(7, 0)	 // Module revision
#define	GPT_ID_REV_SHIFT				0
#define	GPT_ID_NUMBER					GENMASK(15, 8)	 // Module number
#define	GPT_ID_NUMBER_SHIFT				8

/* Auxiliary timer T2 */
#define	GPT_T2							MMIO16(0xF0C6)

/* Core timer T3 */
#define	GPT_T3							MMIO16(0xF0C8)

/* Auxiliary timer T4 */
#define	GPT_T4							MMIO16(0xF0CA)

/* Auxiliary timer T5 */
#define	GPT_T5							MMIO16(0xF0CC)

/* Core timer T6 */
#define	GPT_T6							MMIO16(0xF0CE)

/* Capture/reload value of the block GPT2 */
#define	GPT_CAPREL						MMIO16(0xF0D0)

/* Port input selection */
#define	GPT_PISEL						MMIO16(0xF0D2)
#define	GPT_PISEL_T2INIS				BIT(0)			 // T2 count input
#define	GPT_PISEL_T3INIS				BIT(1)			 // T3 count input
#define	GPT_PISEL_T4INIS				BIT(2)			 // T4 count input
#define	GPT_PISEL_T2EUDIS				BIT(3)			 // T2 direction input
#define	GPT_PISEL_T3EUDIS				BIT(4)			 // T3 direction input
#define	GPT_PISEL_T4EUDIS				BIT(5)			 // T4 direction input
#define	GPT_PISEL_T5INIS				BIT(6)			 // T5 count input
#define	GPT_PISEL_T6INIS				BIT(7)			 // T6 count input
#define	GPT_PISEL_CAPINIS				BIT(8)			 // CAPREL capture input
#define	GPT_PISEL_T5EUDIS				BIT(9)			 // T5 direction input
#define	GPT_PISEL_T6EUDIS				BIT(10)			 // T6 direction input

/* Auxiliary timer T2 control */
#define	GPT_T2CON						MMIO16(0xFFB0)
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

/* Auxiliary timer T4 control */
#define	GPT_T4CON						MMIO16(0xFFB4)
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
#define	GPT_T5CON						MMIO16(0xFFB6)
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
#define	GPT_T6CON						MMIO16(0xFFB8)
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


// I2C
// I2C bus interface
/* Module identification */
#define	I2C_ID						MMIO16(0xFE60)
#define	I2C_ID_REV					GENMASK(7, 0)	 // Module revision
#define	I2C_ID_REV_SHIFT			0
#define	I2C_ID_NUMBER				GENMASK(15, 8)	 // Module number
#define	I2C_ID_NUMBER_SHIFT			8

/* Port input selection */
#define	I2C_PISEL					MMIO16(0xFE64)
#define	I2C_PISEL_SCLIS				BIT(0)			 // Clock input selection
#define	I2C_PISEL_SDAIS				BIT(4)			 // Data input selection

/* Status */
#define	I2C_ST						MMIO16(0xFFD4)
#define	I2C_ST_ADR					BIT(0)			 // Address phase after a start condition in slave mode
#define	I2C_ST_AL					BIT(1)			 // Arbitration lost
#define	I2C_ST_SLA					BIT(2)			 // Selected as a slave
#define	I2C_ST_LRB					BIT(3)			 // Last received bit
#define	I2C_ST_BB					BIT(4)			 // Bus busy
#define	I2C_ST_IRQD					BIT(5)			 // Data transfer interrupt request
#define	I2C_ST_IRQP					BIT(6)			 // Protocol interrupt request
#define	I2C_ST_IRQE					BIT(7)			 // End of transmission interrupt request
#define	I2C_ST_CO					GENMASK(10, 8)	 // Counter of the bytes transferred since the last data interrupt
#define	I2C_ST_CO_SHIFT				8
#define	I2C_ST_WM					GENMASK(15, 8)	 // Write mirror, CON.WMEN=1
#define	I2C_ST_WM_SHIFT				8
#define	I2C_ST_RMEN					BIT(15)			 // Read mirror enable, CON.WMEN=0

/* Address and baud rate mode */
#define	I2C_ADR						MMIO16(0xFFD6)
#define	I2C_ADR_ICA					GENMASK(9, 0)	 // Node address: bits 7-1 in the 7-bit mode, bits 9-0 in the 10-bit mode
#define	I2C_ADR_ICA_SHIFT			0
#define	I2C_ADR_PREDIV				GENMASK(14, 13)	 // Predivider of the baud rate generator
#define	I2C_ADR_PREDIV_SHIFT		13
#define	I2C_ADR_PREDIV_1			0x0
#define	I2C_ADR_PREDIV_8			0x2000
#define	I2C_ADR_PREDIV_64			0x4000
#define	I2C_ADR_BRPMOD				BIT(15)			 // Baud rate prescaler mode

/* Bus configuration */
#define	I2C_CFG						MMIO16(0xFFD8)
#define	I2C_CFG_SDAEN				BIT(0)			 // Data pin enable
#define	I2C_CFG_SCLEN				BIT(4)			 // Clock pin enable
#define	I2C_CFG_BRP					GENMASK(15, 8)	 // Baud rate prescaler
#define	I2C_CFG_BRP_SHIFT			8

/* Control */
#define	I2C_CON						MMIO16(0xFFDA)
#define	I2C_CON_M10					BIT(0)			 // 10-bit address mode
#define	I2C_CON_RSC					BIT(1)			 // Repeated start condition
#define	I2C_CON_MOD					GENMASK(3, 2)	 // Operating mode
#define	I2C_CON_MOD_SHIFT			2
#define	I2C_CON_MOD_DISABLED		0x0
#define	I2C_CON_MOD_SLAVE			0x4
#define	I2C_CON_MOD_MASTER			0x8
#define	I2C_CON_MOD_MULTI_MASTER	0xC
#define	I2C_CON_BUM					BIT(4)			 // Busy master
#define	I2C_CON_ACKDIS				BIT(5)			 // Acknowledge pulse disable
#define	I2C_CON_INT					BIT(6)			 // Interrupt flag deletion mode
#define	I2C_CON_TRX					BIT(7)			 // Transmit select
#define	I2C_CON_IGE					BIT(8)			 // Ignore IRQE
#define	I2C_CON_RM					GENMASK(15, 8)	 // Read mirror, ST.RMEN=1
#define	I2C_CON_RM_SHIFT			8
#define	I2C_CON_STP					BIT(9)			 // Stop master
#define	I2C_CON_CI					GENMASK(11, 10)	 // Length of the receive/transmit buffer in bytes
#define	I2C_CON_CI_SHIFT			10
#define	I2C_CON_CI_1				0x0
#define	I2C_CON_CI_2				0x400
#define	I2C_CON_CI_3				0x800
#define	I2C_CON_CI_4				0xC00
#define	I2C_CON_WMEN				BIT(15)			 // Write mirror enable, ST.RMEN=0

/* Receive/transmit buffer, low part */
#define	I2C_RTB_LO					MMIO16(0xFFDC)
#define	I2C_RTB_LO_RTB0				GENMASK(7, 0)	 // Byte 0
#define	I2C_RTB_LO_RTB0_SHIFT		0
#define	I2C_RTB_LO_RTB1				GENMASK(15, 8)	 // Byte 1
#define	I2C_RTB_LO_RTB1_SHIFT		8

/* Receive/transmit buffer, high part */
#define	I2C_RTB_HI					MMIO16(0xFFDE)
#define	I2C_RTB_HI_RTB2				GENMASK(7, 0)	 // Byte 2
#define	I2C_RTB_HI_RTB2_SHIFT		0
#define	I2C_RTB_HI_RTB3				GENMASK(15, 8)	 // Byte 3
#define	I2C_RTB_HI_RTB3_SHIFT		8


// INTR_EXT
// Interrupts between the MCU and the DSP and the break bus switch
/* Break bus switch */
#define	INTR_EXT_MCD_BBS								MMIO16(0xF026)
#define	INTR_EXT_MCD_BBS_BS_MCU							BIT(0)			 // Break bus driven by the MCU
#define	INTR_EXT_MCD_BBS_BS_DSP							BIT(1)			 // Break bus driven by the DSP
#define	INTR_EXT_MCD_BBS_BS_DSPEN						BIT(2)			 // DSP drives its break bus
#define	INTR_EXT_MCD_BBS_BT_MCU							BIT(3)			 // Break bus that stops the MCU
#define	INTR_EXT_MCD_BBS_BT_DSP							BIT(4)			 // Break bus that stops the DSP
#define	INTR_EXT_MCD_BBS_BT_DSPEN						BIT(5)			 // Break bus stops the DSP
#define	INTR_EXT_MCD_BBS_BS_PIN0						BIT(6)			 // Pin TRIG_IN drives the break bus 0
#define	INTR_EXT_MCD_BBS_BS_PIN1						BIT(7)			 // Pin TRIG_IN drives the break bus 1
#define	INTR_EXT_MCD_BBS_BT_PIN1						BIT(8)			 // Break bus 1 drives the pin TRIG_OUT
#define	INTR_EXT_MCD_BBS_TRIG_IN_LATCH					BIT(9)			 // Level of TRIG_IN at reset, 1 = boot from NAND flash
#define	INTR_EXT_MCD_BBS_BSS_MCU						BIT(12)			 // State of the break source MCU
#define	INTR_EXT_MCD_BBS_BSS_DSP						BIT(13)			 // State of the break source DSP
#define	INTR_EXT_MCD_BBS_BBS0							BIT(14)			 // State of the break bus 0
#define	INTR_EXT_MCD_BBS_BBS1							BIT(15)			 // State of the break bus 1

/* Interrupts and acknowledges between the MCU and the DSP */
#define	INTR_EXT_MCU_DSP_INT_ACK						MMIO16(0xFFA0)
#define	INTR_EXT_MCU_DSP_INT_ACK_MCU_TO_DSP_IRQ			GENMASK(3, 0)	 // Interrupt requests to the DSP
#define	INTR_EXT_MCU_DSP_INT_ACK_MCU_TO_DSP_IRQ_SHIFT	0
#define	INTR_EXT_MCU_DSP_INT_ACK_MCU_TO_DSP_ACK			GENMASK(7, 4)	 // Acknowledges of the MCU to the DSP
#define	INTR_EXT_MCU_DSP_INT_ACK_MCU_TO_DSP_ACK_SHIFT	4
#define	INTR_EXT_MCU_DSP_INT_ACK_DSP_TO_MCU_ACK			GENMASK(11, 8)	 // Acknowledges of the DSP to the MCU
#define	INTR_EXT_MCU_DSP_INT_ACK_DSP_TO_MCU_ACK_SHIFT	8


// ITC
// C166 interrupt controller
/* Interrupt control of one source */
#define	ITC_IC96			MMIO16(0xF112)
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


// OCDS
// On-chip debug support
/* Communication mode data */
#define	OCDS_COMDATA								MMIO16(0xF068)

/* Read/write mode data */
#define	OCDS_RWDATA									MMIO16(0xF06A)

/* JTAG interface status and control */
#define	OCDS_IOSR									MMIO16(0xF06C)
#define	OCDS_IOSR_RW_DISABLE						BIT(0)			 // Read/write mode disable
#define	OCDS_IOSR_RW_DIS_P							BIT(1)			 // Write enable of RW_DISABLE
#define	OCDS_IOSR_RW_ENABLED						BIT(2)			 // Read/write mode state kept by the software
#define	OCDS_IOSR_RW_EN_P							BIT(3)			 // Write enable of RW_ENABLED
#define	OCDS_IOSR_CRSYNC							BIT(4)			 // Debugger requests a value in COMDATA
#define	OCDS_IOSR_CWSYNC							BIT(5)			 // Debugger offers a value in COMDATA
#define	OCDS_IOSR_CW_ACK							BIT(6)			 // Acknowledge of the value read from COMDATA
#define	OCDS_IOSR_COM_SYNC							BIT(7)			 // COM_SYNC bit of the debugger
#define	OCDS_IOSR_DBG_ON							BIT(8)			 // Debugger connected
#define	OCDS_IOSR_CLNT_ON							BIT(9)			 // Client selected
#define	OCDS_IOSR_MTR_CTRL							BIT(14)			 // Monitor controlled tracing
#define	OCDS_IOSR_MTR_CTRL_P						BIT(15)			 // Write enable of MTR_CTRL

/* Task ID */
#define	OCDS_DTIDR									MMIO16(0xF0D8)

/* Selection and data of the comparison registers */
#define	OCDS_DCMPSP									MMIO16(0xF0EC)
#define	OCDS_DCMPSP_DCMP_DATA						GENMASK(7, 0)	 // Data, high part
#define	OCDS_DCMPSP_DCMP_DATA_SHIFT					0
#define	OCDS_DCMPSP_SELECT_DCMP						GENMASK(11, 8)	 // Comparison register
#define	OCDS_DCMPSP_SELECT_DCMP_SHIFT				8
#define	OCDS_DCMPSP_SELECT_DCMP_DCMP0				0x0
#define	OCDS_DCMPSP_SELECT_DCMP_DCMP1				0x100
#define	OCDS_DCMPSP_SELECT_DCMP_DCMP2				0x200
#define	OCDS_DCMPSP_SELECT_DCMP_DCMPL				0x400
#define	OCDS_DCMPSP_SELECT_DCMP_DCMPG				0x500

/* Data of the comparison registers */
#define	OCDS_DCMPDP									MMIO16(0xF0EE)

/* Hardware trigger event control */
#define	OCDS_DTREVT									MMIO16(0xF0F0)
#define	OCDS_DTREVT_EVENT_ACTION					GENMASK(2, 0)	 // Action
#define	OCDS_DTREVT_EVENT_ACTION_SHIFT				0
#define	OCDS_DTREVT_EVENT_ACTION_NONE				0x0
#define	OCDS_DTREVT_EVENT_ACTION_SOFTWARE_DEBUG		0x1
#define	OCDS_DTREVT_EVENT_ACTION_HALT_DEBUG			0x2
#define	OCDS_DTREVT_EVENT_ACTION_DPEC				0x5
#define	OCDS_DTREVT_EVENT_ACTION_EVENT_SOURCE_ONLY	0x7
#define	OCDS_DTREVT_PERIPHERALS_STOP				BIT(3)			 // Stop the peripherals
#define	OCDS_DTREVT_BREAK_AFTER_MAKE				BIT(4)			 // Break after the instruction instead of before
#define	OCDS_DTREVT_ACTIVATE_PIN					BIT(5)			 // Activate the break pin
#define	OCDS_DTREVT_MUX_R							GENMASK(7, 6)	 // Input of the range comparison
#define	OCDS_DTREVT_MUX_R_SHIFT						6
#define	OCDS_DTREVT_MUX_R_IP						0x0
#define	OCDS_DTREVT_MUX_R_DATA						0x40
#define	OCDS_DTREVT_MUX_R_W_ADR						0x80
#define	OCDS_DTREVT_MUX_R_R_ADR						0xC0
#define	OCDS_DTREVT_MUX_E							GENMASK(9, 8)	 // Input of the equality comparison
#define	OCDS_DTREVT_MUX_E_SHIFT						8
#define	OCDS_DTREVT_MUX_E_IP						0x0
#define	OCDS_DTREVT_MUX_E_DATA						0x100
#define	OCDS_DTREVT_MUX_E_W_ADR						0x200
#define	OCDS_DTREVT_MUX_E_TASKID					0x300
#define	OCDS_DTREVT_COM_R							GENMASK(11, 10)	 // Range comparison
#define	OCDS_DTREVT_COM_R_SHIFT						10
#define	OCDS_DTREVT_COM_R_DISABLED					0x0
#define	OCDS_DTREVT_COM_R_IN_RANGE					0x400
#define	OCDS_DTREVT_COM_R_OUT_OF_RANGE				0xC00
#define	OCDS_DTREVT_MASK_E							BIT(12)			 // Masked equality comparison: DCMP0 is the mask
#define	OCDS_DTREVT_SELECT_E						GENMASK(14, 13)	 // Equality comparison
#define	OCDS_DTREVT_SELECT_E_SHIFT					13
#define	OCDS_DTREVT_SELECT_E_DISABLED				0x0
#define	OCDS_DTREVT_SELECT_E_DCMP0					0x2000
#define	OCDS_DTREVT_SELECT_E_DCMP0_1				0x4000
#define	OCDS_DTREVT_SELECT_E_DCMP0_1_2				0x6000
#define	OCDS_DTREVT_COM_RE							BIT(15)			 // Combination of the two comparisons
#define	OCDS_DTREVT_COM_RE_OR						0x0
#define	OCDS_DTREVT_COM_RE_AND						0x8000

/* Break pin event control */
#define	OCDS_DEXEVT									MMIO16(0xF0F2)
#define	OCDS_DEXEVT_EVENT_ACTION					GENMASK(2, 0)	 // Action
#define	OCDS_DEXEVT_EVENT_ACTION_SHIFT				0
#define	OCDS_DEXEVT_EVENT_ACTION_NONE				0x0
#define	OCDS_DEXEVT_EVENT_ACTION_SOFTWARE_DEBUG		0x1
#define	OCDS_DEXEVT_EVENT_ACTION_HALT_DEBUG			0x2
#define	OCDS_DEXEVT_EVENT_ACTION_DPEC				0x5
#define	OCDS_DEXEVT_EVENT_ACTION_EVENT_SOURCE_ONLY	0x7
#define	OCDS_DEXEVT_PERIPHERALS_STOP				BIT(3)			 // Stop the peripherals
#define	OCDS_DEXEVT_ACTIVATE_PIN					BIT(5)			 // Activate the break pin

/* Software debug event control */
#define	OCDS_DSWEVT									MMIO16(0xF0F4)
#define	OCDS_DSWEVT_EVENT_ACTION					GENMASK(2, 0)	 // Action
#define	OCDS_DSWEVT_EVENT_ACTION_SHIFT				0
#define	OCDS_DSWEVT_EVENT_ACTION_NONE				0x0
#define	OCDS_DSWEVT_EVENT_ACTION_SOFTWARE_DEBUG		0x1
#define	OCDS_DSWEVT_EVENT_ACTION_HALT_DEBUG			0x2
#define	OCDS_DSWEVT_EVENT_ACTION_DPEC				0x5
#define	OCDS_DSWEVT_EVENT_ACTION_EVENT_SOURCE_ONLY	0x7
#define	OCDS_DSWEVT_PERIPHERALS_STOP				BIT(3)			 // Stop the peripherals
#define	OCDS_DSWEVT_ACTIVATE_PIN					BIT(5)			 // Activate the break pin

/* Instruction pointer */
#define	OCDS_DIP									MMIO16(0xF0F8)

/* Instruction pointer extension */
#define	OCDS_DIPX									MMIO16(0xF0FA)
#define	OCDS_DIPX_IPX								GENMASK(7, 0)	 // Segment
#define	OCDS_DIPX_IPX_SHIFT							0
#define	OCDS_DIPX_VERSION							GENMASK(15, 12)	 // OCDS version
#define	OCDS_DIPX_VERSION_SHIFT						12

/* Debug status */
#define	OCDS_DBGSR									MMIO16(0xF0FC)
#define	OCDS_DBGSR_DEBUG_ENABLED					BIT(0)			 // Debug support enabled
#define	OCDS_DBGSR_DEBUG_STATE						GENMASK(3, 2)	 // Debug state
#define	OCDS_DBGSR_DEBUG_STATE_SHIFT				2
#define	OCDS_DBGSR_DEBUG_STATE_USER					0x0
#define	OCDS_DBGSR_DEBUG_STATE_SOFTWARE_DEBUG		0x4
#define	OCDS_DBGSR_DEBUG_STATE_HALT_DEBUG			0x8
#define	OCDS_DBGSR_OCDS_P_SUSPEND					BIT(4)			 // Peripherals suspended
#define	OCDS_DBGSR_TRGEVT_R_CMP						BIT(7)			 // Range comparison matched
#define	OCDS_DBGSR_TRGEVT_E_CMP0					BIT(8)			 // Equality comparison 0 matched
#define	OCDS_DBGSR_TRGEVT_E_CMP1					BIT(9)			 // Equality comparison 1 matched
#define	OCDS_DBGSR_TRGEVT_E_CMP2					BIT(10)			 // Equality comparison 2 matched
#define	OCDS_DBGSR_EVENT_SOURCE						GENMASK(15, 13)	 // Source of the last event, one bit per source
#define	OCDS_DBGSR_EVENT_SOURCE_SHIFT				13
#define	OCDS_DBGSR_EVENT_SOURCE_NONE				0x0
#define	OCDS_DBGSR_EVENT_SOURCE_PIN					0x2000
#define	OCDS_DBGSR_EVENT_SOURCE_DEBUG_INSTRUCTION	0x4000
#define	OCDS_DBGSR_EVENT_SOURCE_HARDWARE_TRIGGER	0x8000


// PCL
// Port control logic: pins, serial number and monitor pins
/* Module identification */
#define	PCL_ID									MMIO16(0xF020)
#define	PCL_ID_REV								GENMASK(7, 0)					 // Module revision
#define	PCL_ID_REV_SHIFT						0
#define	PCL_ID_NUMBER							GENMASK(15, 8)					 // Module number
#define	PCL_ID_NUMBER_SHIFT						8

/* Serial number, word 0 */
#define	PCL_SNUM0								MMIO16(0xF050)
#define	PCL_SNUM0_PRODCODE0						GENMASK(5, 0)					 // Product code, character 0
#define	PCL_SNUM0_PRODCODE0_SHIFT				0
#define	PCL_SNUM0_PRODCODE1						GENMASK(11, 6)					 // Product code, character 1
#define	PCL_SNUM0_PRODCODE1_SHIFT				6
#define	PCL_SNUM0_WAFID6						GENMASK(15, 12)					 // Wafer ID, character 6, bits 0-3
#define	PCL_SNUM0_WAFID6_SHIFT					12

/* Serial number, word 1 */
#define	PCL_SNUM1								MMIO16(0xF052)
#define	PCL_SNUM1_WAFID0						GENMASK(5, 0)					 // Wafer ID, character 0
#define	PCL_SNUM1_WAFID0_SHIFT					0
#define	PCL_SNUM1_WAFID1						GENMASK(11, 6)					 // Wafer ID, character 1
#define	PCL_SNUM1_WAFID1_SHIFT					6
#define	PCL_SNUM1_WAFID6						BIT(12)							 // Wafer ID, character 6, bit 4
#define	PCL_SNUM1_CODING_TYPE					GENMASK(15, 13)					 // Coding type
#define	PCL_SNUM1_CODING_TYPE_SHIFT				13

/* Serial number, word 2 */
#define	PCL_SNUM2								MMIO16(0xF054)
#define	PCL_SNUM2_WAFID2						GENMASK(5, 0)					 // Wafer ID, character 2
#define	PCL_SNUM2_WAFID2_SHIFT					0
#define	PCL_SNUM2_WAFID3						GENMASK(11, 6)					 // Wafer ID, character 3
#define	PCL_SNUM2_WAFID3_SHIFT					6
#define	PCL_SNUM2_FAB_CODE						GENMASK(14, 12)					 // Factory
#define	PCL_SNUM2_FAB_CODE_SHIFT				12

/* Serial number, word 3 */
#define	PCL_SNUM3								MMIO16(0xF056)
#define	PCL_SNUM3_WAFID4						GENMASK(5, 0)					 // Wafer ID, character 4
#define	PCL_SNUM3_WAFID4_SHIFT					0
#define	PCL_SNUM3_WAFID5						GENMASK(11, 6)					 // Wafer ID, character 5
#define	PCL_SNUM3_WAFID5_SHIFT					6
#define	PCL_SNUM3_TEST_USE						GENMASK(15, 12)					 // For test use
#define	PCL_SNUM3_TEST_USE_SHIFT				12

/* Serial number, word 4 */
#define	PCL_SNUM4								MMIO16(0xF058)
#define	PCL_SNUM4_X								GENMASK(6, 0)					 // X coordinate on the wafer
#define	PCL_SNUM4_X_SHIFT						0
#define	PCL_SNUM4_Y								GENMASK(13, 7)					 // Y coordinate on the wafer
#define	PCL_SNUM4_Y_SHIFT						7
#define	PCL_SNUM4_WAFID6						BIT(15)							 // Wafer ID, character 6, bit 5

/* Control of the pads 0-13 */
#define	PCL_PCL0_(n)							MMIO16(0xF120 + ((n) * 0x2))
#define	PCL_PCL0_0								MMIO16(0xF120)
#define	PCL_PCL0_1								MMIO16(0xF122)
#define	PCL_PCL0_2								MMIO16(0xF124)
#define	PCL_PCL0_3								MMIO16(0xF126)
#define	PCL_PCL0_4								MMIO16(0xF128)
#define	PCL_PCL0_5								MMIO16(0xF12A)
#define	PCL_PCL0_6								MMIO16(0xF12C)
#define	PCL_PCL0_7								MMIO16(0xF12E)
#define	PCL_PCL0_8								MMIO16(0xF130)
#define	PCL_PCL0_9								MMIO16(0xF132)
#define	PCL_PCL0_10								MMIO16(0xF134)
#define	PCL_PCL0_11								MMIO16(0xF136)
#define	PCL_PCL0_12								MMIO16(0xF138)
#define	PCL_PCL0_13								MMIO16(0xF13A)
#define	PCL_PCL0__IS							GENMASK(1, 0)					 // Input selection
#define	PCL_PCL0__IS_SHIFT						0
#define	PCL_PCL0__IS_NONE						0x0
#define	PCL_PCL0__IS_ALT0						0x1
#define	PCL_PCL0__IS_ALT1						0x2
#define	PCL_PCL0__IS_ALT2						0x3
#define	PCL_PCL0__OS							GENMASK(5, 4)					 // Output selection
#define	PCL_PCL0__OS_SHIFT						4
#define	PCL_PCL0__OS_NONE						0x0
#define	PCL_PCL0__OS_ALT0						0x10
#define	PCL_PCL0__OS_ALT1						0x20
#define	PCL_PCL0__OS_ALT2						0x30
#define	PCL_PCL0__PS							BIT(8)							 // Pin controlled by
#define	PCL_PCL0__PS_ALT						0x0
#define	PCL_PCL0__PS_GPIO						0x100
#define	PCL_PCL0__DATA							BIT(9)							 // Pin level
#define	PCL_PCL0__DIR							BIT(10)							 // Direction
#define	PCL_PCL0__DIR_IN						0x0
#define	PCL_PCL0__DIR_OUT						0x400
#define	PCL_PCL0__PPEN							BIT(12)							 // Output driver
#define	PCL_PCL0__PPEN_PUSHPULL					0x0
#define	PCL_PCL0__PPEN_OPENDRAIN				0x1000
#define	PCL_PCL0__PDPU							GENMASK(14, 13)					 // Pull device
#define	PCL_PCL0__PDPU_SHIFT					13
#define	PCL_PCL0__PDPU_NONE						0x0
#define	PCL_PCL0__PDPU_PULLUP					0x2000
#define	PCL_PCL0__PDPU_PULLDOWN					0x4000
#define	PCL_PCL0__ENAQ							BIT(15)							 // Pin input disable

/* Flash write enable */
#define	PCL_FLASHIN								MMIO16(0xF13E)
#define	PCL_FLASHIN_WRITE_ENABLE_CS0			GENMASK(3, 0)					 // Writes to the chip select 0
#define	PCL_FLASHIN_WRITE_ENABLE_CS0_SHIFT		0
#define	PCL_FLASHIN_WRITE_ENABLE_CS0_ENABLED	0x6
#define	PCL_FLASHIN_WRITE_ENABLE_CS1			GENMASK(7, 4)					 // Writes to the chip select 1
#define	PCL_FLASHIN_WRITE_ENABLE_CS1_SHIFT		4
#define	PCL_FLASHIN_WRITE_ENABLE_CS1_ENABLED	0x60

/* Control of the pads 16-31 */
#define	PCL_PCL16_(n)							MMIO16(0xF1A0 + ((n) * 0x2))
#define	PCL_PCL16_0								MMIO16(0xF1A0)
#define	PCL_PCL16_1								MMIO16(0xF1A2)
#define	PCL_PCL16_2								MMIO16(0xF1A4)
#define	PCL_PCL16_3								MMIO16(0xF1A6)
#define	PCL_PCL16_4								MMIO16(0xF1A8)
#define	PCL_PCL16_5								MMIO16(0xF1AA)
#define	PCL_PCL16_6								MMIO16(0xF1AC)
#define	PCL_PCL16_7								MMIO16(0xF1AE)
#define	PCL_PCL16_8								MMIO16(0xF1B0)
#define	PCL_PCL16_9								MMIO16(0xF1B2)
#define	PCL_PCL16_10							MMIO16(0xF1B4)
#define	PCL_PCL16_11							MMIO16(0xF1B6)
#define	PCL_PCL16_12							MMIO16(0xF1B8)
#define	PCL_PCL16_13							MMIO16(0xF1BA)
#define	PCL_PCL16_14							MMIO16(0xF1BC)
#define	PCL_PCL16_15							MMIO16(0xF1BE)
#define	PCL_PCL16__IS							GENMASK(1, 0)					 // Input selection
#define	PCL_PCL16__IS_SHIFT						0
#define	PCL_PCL16__IS_NONE						0x0
#define	PCL_PCL16__IS_ALT0						0x1
#define	PCL_PCL16__IS_ALT1						0x2
#define	PCL_PCL16__IS_ALT2						0x3
#define	PCL_PCL16__OS							GENMASK(5, 4)					 // Output selection
#define	PCL_PCL16__OS_SHIFT						4
#define	PCL_PCL16__OS_NONE						0x0
#define	PCL_PCL16__OS_ALT0						0x10
#define	PCL_PCL16__OS_ALT1						0x20
#define	PCL_PCL16__OS_ALT2						0x30
#define	PCL_PCL16__PS							BIT(8)							 // Pin controlled by
#define	PCL_PCL16__PS_ALT						0x0
#define	PCL_PCL16__PS_GPIO						0x100
#define	PCL_PCL16__DATA							BIT(9)							 // Pin level
#define	PCL_PCL16__DIR							BIT(10)							 // Direction
#define	PCL_PCL16__DIR_IN						0x0
#define	PCL_PCL16__DIR_OUT						0x400
#define	PCL_PCL16__PPEN							BIT(12)							 // Output driver
#define	PCL_PCL16__PPEN_PUSHPULL				0x0
#define	PCL_PCL16__PPEN_OPENDRAIN				0x1000
#define	PCL_PCL16__PDPU							GENMASK(14, 13)					 // Pull device
#define	PCL_PCL16__PDPU_SHIFT					13
#define	PCL_PCL16__PDPU_NONE					0x0
#define	PCL_PCL16__PDPU_PULLUP					0x2000
#define	PCL_PCL16__PDPU_PULLDOWN				0x4000
#define	PCL_PCL16__ENAQ							BIT(15)							 // Pin input disable

/* Control of the pads 32-38 */
#define	PCL_PCL32_(n)							MMIO16(0xF1C2 + ((n) * 0x2))
#define	PCL_PCL32_0								MMIO16(0xF1C2)
#define	PCL_PCL32_1								MMIO16(0xF1C4)
#define	PCL_PCL32_2								MMIO16(0xF1C6)
#define	PCL_PCL32_3								MMIO16(0xF1C8)
#define	PCL_PCL32_4								MMIO16(0xF1CA)
#define	PCL_PCL32_5								MMIO16(0xF1CC)
#define	PCL_PCL32_6								MMIO16(0xF1CE)
#define	PCL_PCL32__IS							GENMASK(1, 0)					 // Input selection
#define	PCL_PCL32__IS_SHIFT						0
#define	PCL_PCL32__IS_NONE						0x0
#define	PCL_PCL32__IS_ALT0						0x1
#define	PCL_PCL32__IS_ALT1						0x2
#define	PCL_PCL32__IS_ALT2						0x3
#define	PCL_PCL32__OS							GENMASK(5, 4)					 // Output selection
#define	PCL_PCL32__OS_SHIFT						4
#define	PCL_PCL32__OS_NONE						0x0
#define	PCL_PCL32__OS_ALT0						0x10
#define	PCL_PCL32__OS_ALT1						0x20
#define	PCL_PCL32__OS_ALT2						0x30
#define	PCL_PCL32__PS							BIT(8)							 // Pin controlled by
#define	PCL_PCL32__PS_ALT						0x0
#define	PCL_PCL32__PS_GPIO						0x100
#define	PCL_PCL32__DATA							BIT(9)							 // Pin level
#define	PCL_PCL32__DIR							BIT(10)							 // Direction
#define	PCL_PCL32__DIR_IN						0x0
#define	PCL_PCL32__DIR_OUT						0x400
#define	PCL_PCL32__PPEN							BIT(12)							 // Output driver
#define	PCL_PCL32__PPEN_PUSHPULL				0x0
#define	PCL_PCL32__PPEN_OPENDRAIN				0x1000
#define	PCL_PCL32__PDPU							GENMASK(14, 13)					 // Pull device
#define	PCL_PCL32__PDPU_SHIFT					13
#define	PCL_PCL32__PDPU_NONE					0x0
#define	PCL_PCL32__PDPU_PULLUP					0x2000
#define	PCL_PCL32__PDPU_PULLDOWN				0x4000
#define	PCL_PCL32__ENAQ							BIT(15)							 // Pin input disable

/* Control of the pad 14 */
#define	PCL_PCL14								MMIO16(0xF1D2)
#define	PCL_PCL14_IS							GENMASK(1, 0)					 // Input selection
#define	PCL_PCL14_IS_SHIFT						0
#define	PCL_PCL14_IS_NONE						0x0
#define	PCL_PCL14_IS_ALT0						0x1
#define	PCL_PCL14_IS_ALT1						0x2
#define	PCL_PCL14_IS_ALT2						0x3
#define	PCL_PCL14_OS							GENMASK(5, 4)					 // Output selection
#define	PCL_PCL14_OS_SHIFT						4
#define	PCL_PCL14_OS_NONE						0x0
#define	PCL_PCL14_OS_ALT0						0x10
#define	PCL_PCL14_OS_ALT1						0x20
#define	PCL_PCL14_OS_ALT2						0x30
#define	PCL_PCL14_PS							BIT(8)							 // Pin controlled by
#define	PCL_PCL14_PS_ALT						0x0
#define	PCL_PCL14_PS_GPIO						0x100
#define	PCL_PCL14_DATA							BIT(9)							 // Pin level
#define	PCL_PCL14_DIR							BIT(10)							 // Direction
#define	PCL_PCL14_DIR_IN						0x0
#define	PCL_PCL14_DIR_OUT						0x400
#define	PCL_PCL14_PPEN							BIT(12)							 // Output driver
#define	PCL_PCL14_PPEN_PUSHPULL					0x0
#define	PCL_PCL14_PPEN_OPENDRAIN				0x1000
#define	PCL_PCL14_PDPU							GENMASK(14, 13)					 // Pull device
#define	PCL_PCL14_PDPU_SHIFT					13
#define	PCL_PCL14_PDPU_NONE						0x0
#define	PCL_PCL14_PDPU_PULLUP					0x2000
#define	PCL_PCL14_PDPU_PULLDOWN					0x4000
#define	PCL_PCL14_ENAQ							BIT(15)							 // Pin input disable

/* Control of the pads 39-51 */
#define	PCL_PCL39_(n)							MMIO16(0xFF20 + ((n) * 0x2))
#define	PCL_PCL39_0								MMIO16(0xFF20)
#define	PCL_PCL39_1								MMIO16(0xFF22)
#define	PCL_PCL39_2								MMIO16(0xFF24)
#define	PCL_PCL39_3								MMIO16(0xFF26)
#define	PCL_PCL39_4								MMIO16(0xFF28)
#define	PCL_PCL39_5								MMIO16(0xFF2A)
#define	PCL_PCL39_6								MMIO16(0xFF2C)
#define	PCL_PCL39_7								MMIO16(0xFF2E)
#define	PCL_PCL39_8								MMIO16(0xFF30)
#define	PCL_PCL39_9								MMIO16(0xFF32)
#define	PCL_PCL39_10							MMIO16(0xFF34)
#define	PCL_PCL39_11							MMIO16(0xFF36)
#define	PCL_PCL39_12							MMIO16(0xFF38)
#define	PCL_PCL39__IS							GENMASK(1, 0)					 // Input selection
#define	PCL_PCL39__IS_SHIFT						0
#define	PCL_PCL39__IS_NONE						0x0
#define	PCL_PCL39__IS_ALT0						0x1
#define	PCL_PCL39__IS_ALT1						0x2
#define	PCL_PCL39__IS_ALT2						0x3
#define	PCL_PCL39__OS							GENMASK(5, 4)					 // Output selection
#define	PCL_PCL39__OS_SHIFT						4
#define	PCL_PCL39__OS_NONE						0x0
#define	PCL_PCL39__OS_ALT0						0x10
#define	PCL_PCL39__OS_ALT1						0x20
#define	PCL_PCL39__OS_ALT2						0x30
#define	PCL_PCL39__PS							BIT(8)							 // Pin controlled by
#define	PCL_PCL39__PS_ALT						0x0
#define	PCL_PCL39__PS_GPIO						0x100
#define	PCL_PCL39__DATA							BIT(9)							 // Pin level
#define	PCL_PCL39__DIR							BIT(10)							 // Direction
#define	PCL_PCL39__DIR_IN						0x0
#define	PCL_PCL39__DIR_OUT						0x400
#define	PCL_PCL39__PPEN							BIT(12)							 // Output driver
#define	PCL_PCL39__PPEN_PUSHPULL				0x0
#define	PCL_PCL39__PPEN_OPENDRAIN				0x1000
#define	PCL_PCL39__PDPU							GENMASK(14, 13)					 // Pull device
#define	PCL_PCL39__PDPU_SHIFT					13
#define	PCL_PCL39__PDPU_NONE					0x0
#define	PCL_PCL39__PDPU_PULLUP					0x2000
#define	PCL_PCL39__PDPU_PULLDOWN				0x4000
#define	PCL_PCL39__ENAQ							BIT(15)							 // Pin input disable

/* Pull-down control of the external bus */
#define	PCL_EBU_PDC								MMIO16(0xFF3A)
#define	PCL_EBU_PDC_PDW							BIT(8)							 // Weak pull-down of the address and data lines, for the idle mode

/* Control of the pads 53-57 */
#define	PCL_PCL53_(n)							MMIO16(0xFF3C + ((n) * 0x2))
#define	PCL_PCL53_0								MMIO16(0xFF3C)
#define	PCL_PCL53_1								MMIO16(0xFF3E)
#define	PCL_PCL53_2								MMIO16(0xFF40)
#define	PCL_PCL53_3								MMIO16(0xFF42)
#define	PCL_PCL53_4								MMIO16(0xFF44)
#define	PCL_PCL53__IS							GENMASK(1, 0)					 // Input selection
#define	PCL_PCL53__IS_SHIFT						0
#define	PCL_PCL53__IS_NONE						0x0
#define	PCL_PCL53__IS_ALT0						0x1
#define	PCL_PCL53__IS_ALT1						0x2
#define	PCL_PCL53__IS_ALT2						0x3
#define	PCL_PCL53__OS							GENMASK(5, 4)					 // Output selection
#define	PCL_PCL53__OS_SHIFT						4
#define	PCL_PCL53__OS_NONE						0x0
#define	PCL_PCL53__OS_ALT0						0x10
#define	PCL_PCL53__OS_ALT1						0x20
#define	PCL_PCL53__OS_ALT2						0x30
#define	PCL_PCL53__PS							BIT(8)							 // Pin controlled by
#define	PCL_PCL53__PS_ALT						0x0
#define	PCL_PCL53__PS_GPIO						0x100
#define	PCL_PCL53__DATA							BIT(9)							 // Pin level
#define	PCL_PCL53__DIR							BIT(10)							 // Direction
#define	PCL_PCL53__DIR_IN						0x0
#define	PCL_PCL53__DIR_OUT						0x400
#define	PCL_PCL53__PPEN							BIT(12)							 // Output driver
#define	PCL_PCL53__PPEN_PUSHPULL				0x0
#define	PCL_PCL53__PPEN_OPENDRAIN				0x1000
#define	PCL_PCL53__PDPU							GENMASK(14, 13)					 // Pull device
#define	PCL_PCL53__PDPU_SHIFT					13
#define	PCL_PCL53__PDPU_NONE					0x0
#define	PCL_PCL53__PDPU_PULLUP					0x2000
#define	PCL_PCL53__PDPU_PULLDOWN				0x4000
#define	PCL_PCL53__ENAQ							BIT(15)							 // Pin input disable

/* Monitor pin 1 control */
#define	PCL_MON_CR1								MMIO16(0xFF46)
#define	PCL_MON_CR1_SIGNAL_SELECT				GENMASK(6, 0)					 // Signal of the block
#define	PCL_MON_CR1_SIGNAL_SELECT_SHIFT			0
#define	PCL_MON_CR1_BLOCK_SELECT				GENMASK(11, 8)					 // Monitored block
#define	PCL_MON_CR1_BLOCK_SELECT_SHIFT			8
#define	PCL_MON_CR1_BLOCK_SELECT_DSP_INT		0x0
#define	PCL_MON_CR1_BLOCK_SELECT_DSP_ANA		0x100
#define	PCL_MON_CR1_BLOCK_SELECT_CIPHER_A53		0x200
#define	PCL_MON_CR1_BLOCK_SELECT_CGU			0x300
#define	PCL_MON_CR1_BLOCK_SELECT_PADS			0x400
#define	PCL_MON_CR1_BLOCK_SELECT_INTR_EXT		0x500
#define	PCL_MON_CR1_BLOCK_SELECT_PCL_PER		0x600
#define	PCL_MON_CR1_BLOCK_SELECT_GPRS_GEA3		0x700
#define	PCL_MON_CR1_BLOCK_SELECT_MCU_PER		0x800
#define	PCL_MON_CR1_PDPU						GENMASK(14, 13)					 // Pull device
#define	PCL_MON_CR1_PDPU_SHIFT					13
#define	PCL_MON_CR1_PDPU_NONE					0x0
#define	PCL_MON_CR1_PDPU_PULLUP					0x2000
#define	PCL_MON_CR1_PDPU_PULLDOWN				0x4000
#define	PCL_MON_CR1_ENAQ						BIT(15)							 // Direction
#define	PCL_MON_CR1_ENAQ_OUT					0x0
#define	PCL_MON_CR1_ENAQ_IN						0x8000

/* Monitor pin 2 control */
#define	PCL_MON_CR2								MMIO16(0xFF48)
#define	PCL_MON_CR2_SIGNAL_SELECT				GENMASK(6, 0)					 // Signal of the block
#define	PCL_MON_CR2_SIGNAL_SELECT_SHIFT			0
#define	PCL_MON_CR2_BLOCK_SELECT				GENMASK(11, 8)					 // Monitored block
#define	PCL_MON_CR2_BLOCK_SELECT_SHIFT			8
#define	PCL_MON_CR2_BLOCK_SELECT_DSP_INT		0x0
#define	PCL_MON_CR2_BLOCK_SELECT_DSP_ANA		0x100
#define	PCL_MON_CR2_BLOCK_SELECT_CIPHER_A53		0x200
#define	PCL_MON_CR2_BLOCK_SELECT_CGU			0x300
#define	PCL_MON_CR2_BLOCK_SELECT_PADS			0x400
#define	PCL_MON_CR2_BLOCK_SELECT_INTR_EXT		0x500
#define	PCL_MON_CR2_BLOCK_SELECT_PCL_PER		0x600
#define	PCL_MON_CR2_BLOCK_SELECT_GPRS_GEA3		0x700
#define	PCL_MON_CR2_BLOCK_SELECT_MCU_PER		0x800
#define	PCL_MON_CR2_PDPU						GENMASK(14, 13)					 // Pull device
#define	PCL_MON_CR2_PDPU_SHIFT					13
#define	PCL_MON_CR2_PDPU_NONE					0x0
#define	PCL_MON_CR2_PDPU_PULLUP					0x2000
#define	PCL_MON_CR2_PDPU_PULLDOWN				0x4000
#define	PCL_MON_CR2_ENAQ						BIT(15)							 // Direction
#define	PCL_MON_CR2_ENAQ_OUT					0x0
#define	PCL_MON_CR2_ENAQ_IN						0x8000

/* Control of the pad 15 */
#define	PCL_PCL15								MMIO16(0xFFA6)
#define	PCL_PCL15_IS							GENMASK(1, 0)					 // Input selection
#define	PCL_PCL15_IS_SHIFT						0
#define	PCL_PCL15_IS_NONE						0x0
#define	PCL_PCL15_IS_ALT0						0x1
#define	PCL_PCL15_IS_ALT1						0x2
#define	PCL_PCL15_IS_ALT2						0x3
#define	PCL_PCL15_OS							GENMASK(5, 4)					 // Output selection
#define	PCL_PCL15_OS_SHIFT						4
#define	PCL_PCL15_OS_NONE						0x0
#define	PCL_PCL15_OS_ALT0						0x10
#define	PCL_PCL15_OS_ALT1						0x20
#define	PCL_PCL15_OS_ALT2						0x30
#define	PCL_PCL15_PS							BIT(8)							 // Pin controlled by
#define	PCL_PCL15_PS_ALT						0x0
#define	PCL_PCL15_PS_GPIO						0x100
#define	PCL_PCL15_DATA							BIT(9)							 // Pin level
#define	PCL_PCL15_DIR							BIT(10)							 // Direction
#define	PCL_PCL15_DIR_IN						0x0
#define	PCL_PCL15_DIR_OUT						0x400
#define	PCL_PCL15_PPEN							BIT(12)							 // Output driver
#define	PCL_PCL15_PPEN_PUSHPULL					0x0
#define	PCL_PCL15_PPEN_OPENDRAIN				0x1000
#define	PCL_PCL15_PDPU							GENMASK(14, 13)					 // Pull device
#define	PCL_PCL15_PDPU_SHIFT					13
#define	PCL_PCL15_PDPU_NONE						0x0
#define	PCL_PCL15_PDPU_PULLUP					0x2000
#define	PCL_PCL15_PDPU_PULLDOWN					0x4000
#define	PCL_PCL15_ENAQ							BIT(15)							 // Pin input disable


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


// PMC
// Page mode control of the external bus
/* Page mode timer of the chip select 0 */
#define	PMC_TIMER0					MMIO16(0xF028)
#define	PMC_TIMER0_TIMER_MAX		GENMASK(14, 0)	 // Time limit
#define	PMC_TIMER0_TIMER_MAX_SHIFT	0
#define	PMC_TIMER0_EN				BIT(15)			 // Enable

/* Page mode timer of the chip select 1 */
#define	PMC_TIMER1					MMIO16(0xF02A)
#define	PMC_TIMER1_TIMER_MAX		GENMASK(14, 0)	 // Time limit
#define	PMC_TIMER1_TIMER_MAX_SHIFT	0
#define	PMC_TIMER1_EN				BIT(15)			 // Enable

/* Page mode control of the chip select 0 */
#define	PMC_PMC0					MMIO16(0xFFA2)
#define	PMC_PMC0_OFFPWS				GENMASK(3, 1)	 // Off-page access wait states
#define	PMC_PMC0_OFFPWS_SHIFT		1
#define	PMC_PMC0_ONPWS				GENMASK(6, 5)	 // On-page access wait states
#define	PMC_PMC0_ONPWS_SHIFT		5
#define	PMC_PMC0_MEMCS				BIT(7)			 // Flash memory on the chip select
#define	PMC_PMC0_PSIZE				BIT(8)			 // Page size
#define	PMC_PMC0_PSIZE_WORDS4		0x0
#define	PMC_PMC0_PSIZE_WORDS8		0x100
#define	PMC_PMC0_PAEN				BIT(15)			 // Page mode enable

/* Page mode control of the chip select 1 */
#define	PMC_PMC1					MMIO16(0xFFA4)
#define	PMC_PMC1_OFFPWS				GENMASK(3, 1)	 // Off-page access wait states
#define	PMC_PMC1_OFFPWS_SHIFT		1
#define	PMC_PMC1_ONPWS				GENMASK(6, 5)	 // On-page access wait states
#define	PMC_PMC1_ONPWS_SHIFT		5
#define	PMC_PMC1_MEMCS				BIT(7)			 // Flash memory on the chip select
#define	PMC_PMC1_PSIZE				BIT(8)			 // Page size
#define	PMC_PMC1_PSIZE_WORDS4		0x0
#define	PMC_PMC1_PSIZE_WORDS8		0x100
#define	PMC_PMC1_PAEN				BIT(15)			 // Page mode enable


// PORT
// Ports P0 and P1 of the C166 core
/* Port P0 direction, low byte */
#define	PORT_DP0L	MMIO16(0xF100)

/* Port P0 direction, high byte */
#define	PORT_DP0H	MMIO16(0xF102)

/* Port P1 direction, low byte */
#define	PORT_DP1L	MMIO16(0xF104)

/* Port P1 direction, high byte */
#define	PORT_DP1H	MMIO16(0xF106)

/* Port P0 data, low byte */
#define	PORT_P0L	MMIO16(0xFF00)

/* Port P0 data, high byte */
#define	PORT_P0H	MMIO16(0xFF02)

/* Port P1 data, low byte */
#define	PORT_P1L	MMIO16(0xFF04)

/* Port P1 data, high byte */
#define	PORT_P1H	MMIO16(0xFF06)


// RTC
// Real time clock
/* Module identification */
#define	RTC_ID				MMIO16(0xFE30)
#define	RTC_ID_REV			GENMASK(7, 0)	 // Module revision
#define	RTC_ID_REV_SHIFT	0
#define	RTC_ID_NUMBER		GENMASK(15, 8)	 // Module number
#define	RTC_ID_NUMBER_SHIFT	8

/* Control */
#define	RTC_CON				MMIO16(0xFE34)
#define	RTC_CON_RUN			BIT(0)			 // Run
#define	RTC_CON_PRE			BIT(1)			 // Input prescaler enable
#define	RTC_CON_T14DEC		BIT(2)			 // Decrement T14
#define	RTC_CON_T14INC		BIT(3)			 // Increment T14
#define	RTC_CON_ACCPOS		BIT(15)			 // Register access possible

/* Timer T14 reload */
#define	RTC_T14_REL			MMIO16(0xFE38)

/* Timer T14 count */
#define	RTC_T14_CNT			MMIO16(0xFE3A)

/* Count, low word */
#define	RTC_CNT_LO			MMIO16(0xFE3C)

/* Count, high word */
#define	RTC_CNT_HI			MMIO16(0xFE3E)

/* Reload, low word */
#define	RTC_REL_LO			MMIO16(0xFE40)

/* Reload, high word */
#define	RTC_REL_HI			MMIO16(0xFE42)

/* Shell control */
#define	RTC_CTRL			MMIO16(0xFE4C)
#define	RTC_CTRL_RTCOUTEN	BIT(0)			 // External interrupt output enable
#define	RTC_CTRL_RTCINT		BIT(1)			 // Interrupt status
#define	RTC_CTRL_32KEN		BIT(2)			 // 32 kHz clock enable
#define	RTC_CTRL_PU32K		BIT(3)			 // 32 kHz oscillator power-up
#define	RTC_CTRL_CLK_SEL	BIT(4)			 // Logic clock selection
#define	RTC_CTRL_CLR_RTCINT	BIT(8)			 // Clear RTCINT
#define	RTC_CTRL_RTCBAD		BIT(9)			 // Contents lost by a supply voltage drop
#define	RTC_CTRL_CLR_RTCBAD	BIT(10)			 // Clear RTCBAD

/* Alarm, low word */
#define	RTC_ALARM_LO		MMIO16(0xFE50)

/* Alarm, high word */
#define	RTC_ALARM_HI		MMIO16(0xFE52)

/* Interrupt sub-node control */
#define	RTC_ISNC			MMIO16(0xFFD0)
#define	RTC_ISNC_T14IE		BIT(0)			 // T14 overflow interrupt enable
#define	RTC_ISNC_T14IR		BIT(1)			 // T14 overflow interrupt request
#define	RTC_ISNC_RTC0IE		BIT(2)			 // Section CNT0 interrupt enable
#define	RTC_ISNC_RTC0IR		BIT(3)			 // Section CNT0 interrupt request
#define	RTC_ISNC_RTC1IE		BIT(4)			 // Section CNT1 interrupt enable
#define	RTC_ISNC_RTC1IR		BIT(5)			 // Section CNT1 interrupt request
#define	RTC_ISNC_RTC2IE		BIT(6)			 // Section CNT2 interrupt enable
#define	RTC_ISNC_RTC2IR		BIT(7)			 // Section CNT2 interrupt request
#define	RTC_ISNC_RTC3IE		BIT(8)			 // Section CNT3 interrupt enable
#define	RTC_ISNC_RTC3IR		BIT(9)			 // Section CNT3 interrupt request
#define	RTC_ISNC_ALARMIE	BIT(10)			 // Alarm interrupt enable
#define	RTC_ISNC_ALARMIR	BIT(11)			 // Alarm interrupt request


// SCU
// System control unit: reset, protection, external interrupts, clocks and identification
/* Module identification */
#define	SCU_ID							MMIO16(0xF00E)
#define	SCU_ID_REV						GENMASK(7, 0)	 // Module revision
#define	SCU_ID_REV_SHIFT				0
#define	SCU_ID_NUMBER					GENMASK(15, 8)	 // Module number
#define	SCU_ID_NUMBER_SHIFT				8

/* Redesign tracing */
#define	SCU_IDRT						MMIO16(0xF070)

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

/* Port P0 latched at reset, high byte */
#define	SCU_RP0H						MMIO16(0xF108)
#define	SCU_RP0H_WRC					BIT(0)			 // Write configuration
#define	SCU_RP0H_CSSEL					GENMASK(2, 1)	 // Number of the chip selects
#define	SCU_RP0H_CSSEL_SHIFT			1
#define	SCU_RP0H_SALSEL					GENMASK(4, 3)	 // Number of the segment address lines
#define	SCU_RP0H_SALSEL_SHIFT			3

/* Port P0 latched at reset, low byte */
#define	SCU_RP0L						MMIO16(0xF10A)
#define	SCU_RP0L_BUSTYP					GENMASK(7, 6)	 // Bus type
#define	SCU_RP0L_BUSTYP_SHIFT			6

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

/* System control 2 */
#define	SCU_SYSCON2						MMIO16(0xF1D0)

/* System control 3 */
#define	SCU_SYSCON3						MMIO16(0xF1D4)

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

/* Reset control */
#define	SCU_RSTCON						MMIO16(0xF1E0)
#define	SCU_RSTCON_RSTLEN				GENMASK(1, 0)	 // Length of the reset sequence
#define	SCU_RSTCON_RSTLEN_SHIFT			0
#define	SCU_RSTCON_RSTLEN_TCL1024		0x0
#define	SCU_RSTCON_RSTLEN_TCL2048		0x1
#define	SCU_RSTCON_RSTLEN_TCL4096		0x2

/* Frequency output control */
#define	SCU_FOCON						MMIO16(0xFFAA)
#define	SCU_FOCON_FOCNT					GENMASK(5, 0)	 // Counter
#define	SCU_FOCON_FOCNT_SHIFT			0
#define	SCU_FOCON_FOTL					BIT(6)			 // Toggle latch
#define	SCU_FOCON_FORV					GENMASK(13, 8)	 // Reload value
#define	SCU_FOCON_FORV_SHIFT			8
#define	SCU_FOCON_FOSS					BIT(14)			 // Output signal
#define	SCU_FOCON_FOSS_TOGGLE_LATCH		0x0
#define	SCU_FOCON_FOSS_COUNTER			0x4000
#define	SCU_FOCON_FOEN					BIT(15)			 // Output enable


// SSC
// High-speed synchronous serial interface with FIFOs
/* Port input selection */
#define	SSC_PISEL				MMIO16(0xF0E0)
#define	SSC_PISEL_MIS			BIT(0)			 // Master mode receive input selection
#define	SSC_PISEL_SIS			BIT(1)			 // Slave mode receive input selection
#define	SSC_PISEL_CIS			BIT(2)			 // Slave mode clock input selection

/* Baud rate timer reload */
#define	SSC_BR					MMIO16(0xF0E2)
#define	SSC_BR_BR_VALUE			GENMASK(15, 0)	 // Reload value
#define	SSC_BR_BR_VALUE_SHIFT	0

/* Receive buffer */
#define	SSC_RB					MMIO16(0xF0E4)
#define	SSC_RB_RB_VALUE			GENMASK(15, 0)	 // Receive data
#define	SSC_RB_RB_VALUE_SHIFT	0

/* Transmit buffer */
#define	SSC_TB					MMIO16(0xF0E6)
#define	SSC_TB_TB_VALUE			GENMASK(15, 0)	 // Transmit data
#define	SSC_TB_TB_VALUE_SHIFT	0

/* Module identification */
#define	SSC_ID					MMIO16(0xF0E8)
#define	SSC_ID_REV				GENMASK(7, 0)	 // Module revision
#define	SSC_ID_REV_SHIFT		0
#define	SSC_ID_NUMBER			GENMASK(15, 8)	 // Module number
#define	SSC_ID_NUMBER_SHIFT		8

/* Control */
#define	SSC_CON					MMIO16(0xFF4A)
#define	SSC_CON_BC				GENMASK(3, 0)	 // Bit count
#define	SSC_CON_BC_SHIFT		0
#define	SSC_CON_BM				GENMASK(3, 0)	 // Data width
#define	SSC_CON_BM_SHIFT		0
#define	SSC_CON_BM_2			0x1
#define	SSC_CON_BM_3			0x2
#define	SSC_CON_BM_4			0x3
#define	SSC_CON_BM_5			0x4
#define	SSC_CON_BM_6			0x5
#define	SSC_CON_BM_7			0x6
#define	SSC_CON_BM_8			0x7
#define	SSC_CON_BM_9			0x8
#define	SSC_CON_BM_10			0x9
#define	SSC_CON_BM_11			0xA
#define	SSC_CON_BM_12			0xB
#define	SSC_CON_BM_13			0xC
#define	SSC_CON_BM_14			0xD
#define	SSC_CON_BM_15			0xE
#define	SSC_CON_BM_16			0xF
#define	SSC_CON_HB				BIT(4)			 // Heading bit
#define	SSC_CON_HB_LSB			0x0
#define	SSC_CON_HB_MSB			0x10
#define	SSC_CON_PH				BIT(5)			 // Clock phase
#define	SSC_CON_PO				BIT(6)			 // Clock polarity
#define	SSC_CON_LB				BIT(7)			 // Loop-back mode
#define	SSC_CON_TE				BIT(8)			 // Transmit error flag
#define	SSC_CON_TEN				BIT(8)			 // Transmit error enable
#define	SSC_CON_RE				BIT(9)			 // Receive error flag
#define	SSC_CON_REN				BIT(9)			 // Receive error enable
#define	SSC_CON_PE				BIT(10)			 // Phase error flag
#define	SSC_CON_PEN				BIT(10)			 // Phase error enable
#define	SSC_CON_BE				BIT(11)			 // Baud rate error flag
#define	SSC_CON_BEN				BIT(11)			 // Baud rate error enable
#define	SSC_CON_AREN			BIT(12)			 // Automatic reset enable
#define	SSC_CON_BSY				BIT(12)			 // Busy flag
#define	SSC_CON_MS				BIT(14)			 // Master select
#define	SSC_CON_MS_SLAVE		0x0
#define	SSC_CON_MS_MASTER		0x4000
#define	SSC_CON_EN				BIT(15)			 // Module enable

/* Receive FIFO control */
#define	SSC_RXFCON				MMIO16(0xFF4C)
#define	SSC_RXFCON_RXFEN		BIT(0)			 // FIFO enable
#define	SSC_RXFCON_RXFLU		BIT(1)			 // FIFO flush
#define	SSC_RXFCON_RXTMEN		BIT(2)			 // Transparent mode enable
#define	SSC_RXFCON_RXFITL		GENMASK(13, 8)	 // Interrupt trigger level
#define	SSC_RXFCON_RXFITL_SHIFT	8

/* Transmit FIFO control */
#define	SSC_TXFCON				MMIO16(0xFF4E)
#define	SSC_TXFCON_TXFEN		BIT(0)			 // FIFO enable
#define	SSC_TXFCON_TXFLU		BIT(1)			 // FIFO flush
#define	SSC_TXFCON_TXTMEN		BIT(2)			 // Transparent mode enable
#define	SSC_TXFCON_TXFITL		GENMASK(13, 8)	 // Interrupt trigger level
#define	SSC_TXFCON_TXFITL_SHIFT	8

/* FIFO status */
#define	SSC_FSTAT				MMIO16(0xFF50)
#define	SSC_FSTAT_RXFFL			GENMASK(5, 0)	 // Receive FIFO filling level
#define	SSC_FSTAT_RXFFL_SHIFT	0
#define	SSC_FSTAT_TXFFL			GENMASK(13, 8)	 // Transmit FIFO filling level
#define	SSC_FSTAT_TXFFL_SHIFT	8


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


// TPU
// Time processing unit: GSM timer and RF control
#define	TPU_RFRAM_BASE					0xE080
#define	TPU_RFRAM_SIZE					0x380
#define	TPU_RFRAM(n)					MMIO16(TPU_RFRAM_BASE + ((n) * 0x2))

#define	TPU_RAM_BASE					0xE400
#define	TPU_RAM_SIZE					0x400
#define	TPU_RAM(n)						MMIO16(TPU_RAM_BASE + ((n) * 0x2))

/* Module identification */
#define	TPU_ID							MMIO16(0xE008)
#define	TPU_ID_REV						GENMASK(7, 0)							 // Module revision
#define	TPU_ID_REV_SHIFT				0
#define	TPU_ID_NUMBER					GENMASK(15, 8)							 // Module number
#define	TPU_ID_NUMBER_SHIFT				8

/* RF control 1 */
#define	TPU_RFCON1						MMIO16(0xE010)
#define	TPU_RFCON1_STBSEL				GENMASK(3, 0)							 // Active level of the strobes RFSTR0-3, 1 = high
#define	TPU_RFCON1_STBSEL_SHIFT			0
#define	TPU_RFCON1_RFISSCP				BIT(8)									 // Clock polarity of the RF interface
#define	TPU_RFCON1_RFISSCP_IDLE_LOW		0x0
#define	TPU_RFCON1_RFISSCP_IDLE_HIGH	0x100
#define	TPU_RFCON1_RAMTYPE				BIT(9)									 // Partitioning of the RF RAM
#define	TPU_RFCON1_RAMTYPE_1			0x0
#define	TPU_RFCON1_RAMTYPE_2			0x200

/* RF control 2 */
#define	TPU_RFCON2						MMIO16(0xE014)
#define	TPU_RFCON2_SSCBM				GENMASK(3, 0)							 // Telegram length minus 1
#define	TPU_RFCON2_SSCBM_SHIFT			0
#define	TPU_RFCON2_SSCHB				BIT(4)									 // Heading bit
#define	TPU_RFCON2_SSCHB_LSB			0x0
#define	TPU_RFCON2_SSCHB_MSB			0x10
#define	TPU_RFCON2_SSCPB				BIT(5)									 // Clock phase
#define	TPU_RFCON2_SSCSB				GENMASK(10, 8)							 // Strobe
#define	TPU_RFCON2_SSCSB_SHIFT			8
#define	TPU_RFCON2_SSCSB_RFSTR0			0x0
#define	TPU_RFCON2_SSCSB_RFSTR1			0x100
#define	TPU_RFCON2_SSCSB_RFSTR2			0x200
#define	TPU_RFCON2_SSCSB_RFSTR3			0x300
#define	TPU_RFCON2_SSCFB				BIT(13)									 // Clock frequency
#define	TPU_RFCON2_SSCFB_6_50MHZ		0x0
#define	TPU_RFCON2_SSCFB_3_25MHZ		0x2000
#define	TPU_RFCON2_SSCEN				BIT(15)									 // RF SSC enable

/* RF SSC transmit buffer */
#define	TPU_RFSSCTB						MMIO16(0xE018)

/* Timer correction */
#define	TPU_TCOR						MMIO16(0xE01C)
#define	TPU_TCOR_TCOR					GENMASK(14, 0)							 // Correction value
#define	TPU_TCOR_TCOR_SHIFT				0
#define	TPU_TCOR_CTRL					BIT(15)									 // Correction control

/* Timer overflow value */
#define	TPU_TOVF						MMIO16(0xE020)
#define	TPU_TOVF_TOVF					GENMASK(14, 0)							 // Overflow value
#define	TPU_TOVF_TOVF_SHIFT				0

/* Timer interrupt 1 */
#define	TPU_TINT1						MMIO16(0xE024)
#define	TPU_TINT1_TINT					GENMASK(14, 0)							 // Counter value of the interrupt
#define	TPU_TINT1_TINT_SHIFT			0

/* Timer interrupt 2 */
#define	TPU_TINT2						MMIO16(0xE028)
#define	TPU_TINT2_TINT					GENMASK(14, 0)							 // Counter value of the interrupt
#define	TPU_TINT2_TINT_SHIFT			0

/* Timer offset */
#define	TPU_TOFFSET						MMIO16(0xE02C)
#define	TPU_TOFFSET_TCOFF				GENMASK(14, 0)							 // Offset value
#define	TPU_TOFFSET_TCOFF_SHIFT			0
#define	TPU_TOFFSET_CTRL				BIT(15)									 // Take the offset over after the next counter overflow instead of at once

/* Frame skip */
#define	TPU_TFSKIP						MMIO16(0xE030)
#define	TPU_TFSKIP_SKIPN				BIT(0)									 // Skip the next counter reset
#define	TPU_TFSKIP_SKIPC				BIT(1)									 // Skip the current counter reset

/* Counter latch */
#define	TPU_TCLT						MMIO16(0xE034)
#define	TPU_TCLT_TCLT					GENMASK(14, 0)							 // Counter value
#define	TPU_TCLT_TCLT_SHIFT				0

/* Current timing event address */
#define	TPU_TCEAP						MMIO16(0xE038)
#define	TPU_TCEAP_TCEAP					GENMASK(8, 0)							 // Address in the timer RAM
#define	TPU_TCEAP_TCEAP_SHIFT			0

/* Top address of the timing events */
#define	TPU_TEAPT						MMIO16(0xE03C)
#define	TPU_TEAPT_TEAPT					GENMASK(8, 0)							 // Address in the timer RAM
#define	TPU_TEAPT_TEAPT_SHIFT			0

/* Bottom address of the timing events */
#define	TPU_TEAPB						MMIO16(0xE040)
#define	TPU_TEAPB_TEAPB					GENMASK(8, 0)							 // Address in the timer RAM
#define	TPU_TEAPB_TEAPB_SHIFT			0

/* Time group enable, bottom part */
#define	TPU_TGERB						MMIO16(0xE044)

/* Time group enable, top part */
#define	TPU_TGERT						MMIO16(0xE046)

/* Timer parameters */
#define	TPU_TPARA						MMIO16(0xE048)
#define	TPU_TPARA_TINI					BIT(0)									 // Timer initialization
#define	TPU_TPARA_FDIS					BIT(1)									 // Fade-out unit disable

/* Fade-out 1 */
#define	TPU_TFADE1						MMIO16(0xE04C)

/* Fade-out 2 */
#define	TPU_TFADE2						MMIO16(0xE04E)
#define	TPU_TFADE2_TFADE				GENMASK(7, 0)							 // Fade-out value
#define	TPU_TFADE2_TFADE_SHIFT			0

/* GSM clock divider numerator, low part */
#define	TPU_GSMCLK1B					MMIO16(0xE054)

/* GSM clock divider numerator, high part */
#define	TPU_GSMCLK1T					MMIO16(0xE056)
#define	TPU_GSMCLK1T_K					GENMASK(13, 0)							 // Bits 16-29
#define	TPU_GSMCLK1T_K_SHIFT			0

/* GSM clock divider denominator, low part */
#define	TPU_GSMCLK2B					MMIO16(0xE058)

/* GSM clock divider denominator, high part */
#define	TPU_GSMCLK2T					MMIO16(0xE05A)
#define	TPU_GSMCLK2T_L					GENMASK(13, 0)							 // Bits 16-29
#define	TPU_GSMCLK2T_L_SHIFT			0

/* GSM clock divider control */
#define	TPU_GSMCLK3						MMIO16(0xE05C)
#define	TPU_GSMCLK3_LOAD				BIT(0)									 // Load K and L
#define	TPU_GSMCLK3_INIT				BIT(1)									 // Initialize K and L


// LPSA
// Programmable logic between the timer outputs and pins
#define	LPSA_RAM_BASE					0xEC80
#define	LPSA_RAM_SIZE					0x80
#define	LPSA_RAM(n)						MMIO16(LPSA_RAM_BASE + ((n) * 0x2))

/* Module identification */
#define	LPSA_ID							MMIO16(0xEC08)
#define	LPSA_ID_REV						GENMASK(7, 0)						 // Module revision
#define	LPSA_ID_REV_SHIFT				0
#define	LPSA_ID_NUMBER					GENMASK(15, 8)						 // Module number
#define	LPSA_ID_NUMBER_SHIFT			8

/* Control */
#define	LPSA_LPACON						MMIO16(0xEC10)
#define	LPSA_LPACON_RAMCLKEN			BIT(0)								 // RAM clock enable
#define	LPSA_LPACON_LAOUT0EN			BIT(4)								 // Output 0 enable
#define	LPSA_LPACON_LAOUT1EN			BIT(5)								 // Output 1 enable
#define	LPSA_LPACON_LAOUT2EN			BIT(6)								 // Output 2 enable
#define	LPSA_LPACON_LAOUT3EN			BIT(7)								 // Output 3 enable

/* Input selection */
#define	LPSA_LPASEL						MMIO16(0xEC12)
#define	LPSA_LPASEL_IN0_SEL				GENMASK(1, 0)						 // Source of the input 0
#define	LPSA_LPASEL_IN0_SEL_SHIFT		0
#define	LPSA_LPASEL_IN0_SEL_GPIO48		0x0
#define	LPSA_LPASEL_IN0_SEL_TOUT0		0x1
#define	LPSA_LPASEL_IN0_SEL_CC00IO		0x2
#define	LPSA_LPASEL_IN0_SEL_DSPOUT0		0x3
#define	LPSA_LPASEL_IN1_SEL				GENMASK(3, 2)						 // Source of the input 1
#define	LPSA_LPASEL_IN1_SEL_SHIFT		2
#define	LPSA_LPASEL_IN1_SEL_GPIO47		0x0
#define	LPSA_LPASEL_IN1_SEL_TOUT1		0x4
#define	LPSA_LPASEL_IN1_SEL_CC01IO		0x8
#define	LPSA_LPASEL_IN1_SEL_DSPOUT1		0xC
#define	LPSA_LPASEL_IN2_SEL				GENMASK(5, 4)						 // Source of the input 2
#define	LPSA_LPASEL_IN2_SEL_SHIFT		4
#define	LPSA_LPASEL_IN2_SEL_GPIO46		0x0
#define	LPSA_LPASEL_IN2_SEL_TOUT9		0x10
#define	LPSA_LPASEL_IN2_SEL_CC22IO		0x20
#define	LPSA_LPASEL_IN2_SEL_MON1		0x30
#define	LPSA_LPASEL_IN3_SEL				GENMASK(7, 6)						 // Source of the input 3
#define	LPSA_LPASEL_IN3_SEL_SHIFT		6
#define	LPSA_LPASEL_IN3_SEL_GPIO44		0x0
#define	LPSA_LPASEL_IN3_SEL_TOUT10		0x40
#define	LPSA_LPASEL_IN3_SEL_CC23IO		0x80
#define	LPSA_LPASEL_IN3_SEL_MON2		0xC0
#define	LPSA_LPASEL_IN4_SEL				GENMASK(9, 8)						 // Source of the input 4
#define	LPSA_LPASEL_IN4_SEL_SHIFT		8
#define	LPSA_LPASEL_IN4_SEL_GPIO50		0x0
#define	LPSA_LPASEL_IN4_SEL_RTCOUT_N	0x300
#define	LPSA_LPASEL_IN5_SEL				GENMASK(11, 10)						 // Source of the input 5
#define	LPSA_LPASEL_IN5_SEL_SHIFT		10
#define	LPSA_LPASEL_IN5_SEL_GPIO49		0x0
#define	LPSA_LPASEL_IN5_SEL_VCXO_EN		0xC00
#define	LPSA_LPASEL_IN6_SEL				GENMASK(13, 12)						 // Source of the input 6
#define	LPSA_LPASEL_IN6_SEL_SHIFT		12
#define	LPSA_LPASEL_IN6_SEL_RXON		0x1000
#define	LPSA_LPASEL_IN6_SEL_RSTOUT_Q	0x3000
#define	LPSA_LPASEL_IN7_SEL				GENMASK(15, 14)						 // Source of the input 7
#define	LPSA_LPASEL_IN7_SEL_SHIFT		14
#define	LPSA_LPASEL_IN7_SEL_TXON		0x4000


// CGU
// Clock generation unit
/* Module identification */
#define	CGU_ID									MMIO16(0xED00)
#define	CGU_ID_REV								GENMASK(7, 0)	 // Module revision
#define	CGU_ID_REV_SHIFT						0
#define	CGU_ID_NUMBER							GENMASK(15, 8)	 // Module number
#define	CGU_ID_NUMBER_SHIFT						8

/* RTC interface enable */
#define	CGU_RTCIF								MMIO16(0xED02)
#define	CGU_RTCIF_RTCIFEN						GENMASK(7, 0)	 // Interface enable
#define	CGU_RTCIF_RTCIFEN_SHIFT					0
#define	CGU_RTCIF_RTCIFEN_ENABLED				0xAA

/* Master clock control */
#define	CGU_MST_CLK_CTRL						MMIO16(0xED04)
#define	CGU_MST_CLK_CTRL_CPUH					BIT(0)			 // Clock of the MCU and the serial interfaces above 26 MHz
#define	CGU_MST_CLK_CTRL_CPUPRE					GENMASK(3, 1)	 // MCU clock divider, a power of 2
#define	CGU_MST_CLK_CTRL_CPUPRE_SHIFT			1
#define	CGU_MST_CLK_CTRL_MSEN					GENMASK(5, 4)	 // Mixed signal clock
#define	CGU_MST_CLK_CTRL_MSEN_SHIFT				4
#define	CGU_MST_CLK_CTRL_MSEN_CLK_IN			0x0
#define	CGU_MST_CLK_CTRL_MSEN_DISABLE_01		0x10
#define	CGU_MST_CLK_CTRL_MSEN_PLL				0x20
#define	CGU_MST_CLK_CTRL_MSEN_DISABLE_11		0x30
#define	CGU_MST_CLK_CTRL_AFCEN					BIT(6)			 // AFC clock enable
#define	CGU_MST_CLK_CTRL_AFC32KEN				BIT(7)			 // AFC clock enable in standby
#define	CGU_MST_CLK_CTRL_CLKOUT_26_EN			BIT(8)			 // CLKOUT_26 enable, bit 0 of CLK_OUTL_EN
#define	CGU_MST_CLK_CTRL_CLKOUT_32K_EN			BIT(9)			 // CLKOUT_32K enable, bit 1 of CLK_OUTL_EN
#define	CGU_MST_CLK_CTRL_CLKOUT_SEL				GENMASK(11, 10)	 // Clock on CLK_OUT, bits 2-3 of CLK_OUTL_EN
#define	CGU_MST_CLK_CTRL_CLKOUT_SEL_SHIFT		10
#define	CGU_MST_CLK_CTRL_CLKOUT_SEL_OFF			0x0
#define	CGU_MST_CLK_CTRL_CLKOUT_SEL_PDBUS		0x400
#define	CGU_MST_CLK_CTRL_CLKOUT_SEL_XBUS		0x800
#define	CGU_MST_CLK_CTRL_CLKOUT_SEL_CPU_MASTER	0xC00
#define	CGU_MST_CLK_CTRL_CBUSH					BIT(12)			 // Update of the GSM timer
#define	CGU_MST_CLK_CTRL_DSP_SEL				GENMASK(15, 13)	 // DSP clock
#define	CGU_MST_CLK_CTRL_DSP_SEL_SHIFT			13
#define	CGU_MST_CLK_CTRL_DSP_SEL_CLK_IN			0x0
#define	CGU_MST_CLK_CTRL_DSP_SEL_PHS1			0x2000
#define	CGU_MST_CLK_CTRL_DSP_SEL_PLL			0x4000
#define	CGU_MST_CLK_CTRL_DSP_SEL_CLK32K			0x6000
#define	CGU_MST_CLK_CTRL_DSP_SEL_OFF			0x8000

/* PLL control */
#define	CGU_PLL_CTRL							MMIO16(0xED06)
#define	CGU_PLL_CTRL_PLL_POWERUP				BIT(0)			 // PLL power-up
#define	CGU_PLL_CTRL_PLL_BYPASS_N				BIT(1)			 // PLL bypass disable
#define	CGU_PLL_CTRL_PLL_SH_POWERUP				BIT(2)			 // Shaper power-up
#define	CGU_PLL_CTRL_PLL_SH_BYPASS_N			BIT(3)			 // Shaper bypass disable
#define	CGU_PLL_CTRL_PLL_M						GENMASK(7, 4)	 // Input divider, divide by M+1
#define	CGU_PLL_CTRL_PLL_M_SHIFT				4
#define	CGU_PLL_CTRL_PLL_N						GENMASK(13, 8)	 // Feedback divider, multiply by N+1
#define	CGU_PLL_CTRL_PLL_N_SHIFT				8
#define	CGU_PLL_CTRL_PLL_SH_INVEL				BIT(14)			 // Shaper output inversion
#define	CGU_PLL_CTRL_PLL_LOCKED					BIT(15)			 // PLL locked

/* Control of the phase shifter 1 */
#define	CGU_PHX_CTRL							MMIO16(0xED08)
#define	CGU_PHX_CTRL_PHS1_POWERUP				BIT(1)			 // Phase shifter 1 power-up
#define	CGU_PHX_CTRL_PHS1_BYPASS_N				BIT(2)			 // Phase shifter 1 bypass disable
#define	CGU_PHX_CTRL_PHS_Y						GENMASK(11, 8)	 // Divider Y
#define	CGU_PHX_CTRL_PHS_Y_SHIFT				8
#define	CGU_PHX_CTRL_PHS_X						GENMASK(14, 12)	 // Divider X
#define	CGU_PHX_CTRL_PHS_X_SHIFT				12

/* Peripheral clock selection, the values are for a 52 MHz master clock */
#define	CGU_SIFCLKS								MMIO16(0xED0A)
#define	CGU_SIFCLKS_ASC0CL						GENMASK(1, 0)	 // ASC0 clock
#define	CGU_SIFCLKS_ASC0CL_SHIFT				0
#define	CGU_SIFCLKS_ASC0CL_6_5MHZ				0x0
#define	CGU_SIFCLKS_ASC0CL_13MHZ				0x1
#define	CGU_SIFCLKS_ASC0CL_26MHZ				0x2
#define	CGU_SIFCLKS_ASC0CL_52MHZ				0x3
#define	CGU_SIFCLKS_ASC1CL						GENMASK(3, 2)	 // ASC1 clock
#define	CGU_SIFCLKS_ASC1CL_SHIFT				2
#define	CGU_SIFCLKS_ASC1CL_6_5MHZ				0x0
#define	CGU_SIFCLKS_ASC1CL_13MHZ				0x4
#define	CGU_SIFCLKS_ASC1CL_26MHZ				0x8
#define	CGU_SIFCLKS_ASC1CL_52MHZ				0xC
#define	CGU_SIFCLKS_IICCL						GENMASK(5, 4)	 // I2C clock
#define	CGU_SIFCLKS_IICCL_SHIFT					4
#define	CGU_SIFCLKS_IICCL_6_5MHZ				0x0
#define	CGU_SIFCLKS_IICCL_13MHZ					0x10
#define	CGU_SIFCLKS_IICCL_26MHZ					0x20
#define	CGU_SIFCLKS_IICCL_52MHZ					0x30
#define	CGU_SIFCLKS_SSCCL						GENMASK(7, 6)	 // SSC clock
#define	CGU_SIFCLKS_SSCCL_SHIFT					6
#define	CGU_SIFCLKS_SSCCL_6_5MHZ				0x0
#define	CGU_SIFCLKS_SSCCL_13MHZ					0x40
#define	CGU_SIFCLKS_SSCCL_26MHZ					0x80
#define	CGU_SIFCLKS_SSCCL_52MHZ					0xC0
#define	CGU_SIFCLKS_CAPCOMCL1					GENMASK(9, 8)	 // CAPCOM1 clock
#define	CGU_SIFCLKS_CAPCOMCL1_SHIFT				8
#define	CGU_SIFCLKS_CAPCOMCL1_3_25MHZ			0x0
#define	CGU_SIFCLKS_CAPCOMCL1_6_5MHZ			0x100
#define	CGU_SIFCLKS_CAPCOMCL1_13MHZ				0x200
#define	CGU_SIFCLKS_CAPCOMCL1_26MHZ				0x300
#define	CGU_SIFCLKS_CAPCOMCL2					GENMASK(11, 10)	 // CAPCOM2 clock
#define	CGU_SIFCLKS_CAPCOMCL2_SHIFT				10
#define	CGU_SIFCLKS_CAPCOMCL2_3_25MHZ			0x0
#define	CGU_SIFCLKS_CAPCOMCL2_6_5MHZ			0x400
#define	CGU_SIFCLKS_CAPCOMCL2_13MHZ				0x800
#define	CGU_SIFCLKS_CAPCOMCL2_26MHZ				0xC00
#define	CGU_SIFCLKS_GPTCL						GENMASK(13, 12)	 // GPT clock
#define	CGU_SIFCLKS_GPTCL_SHIFT					12
#define	CGU_SIFCLKS_GPTCL_3_25MHZ				0x0
#define	CGU_SIFCLKS_GPTCL_6_5MHZ				0x1000
#define	CGU_SIFCLKS_GPTCL_13MHZ					0x2000
#define	CGU_SIFCLKS_GPTCL_26MHZ					0x3000
#define	CGU_SIFCLKS_PCL							GENMASK(15, 14)	 // PCL clock
#define	CGU_SIFCLKS_PCL_SHIFT					14
#define	CGU_SIFCLKS_PCL_6_5MHZ					0x0
#define	CGU_SIFCLKS_PCL_13MHZ					0x4000
#define	CGU_SIFCLKS_PCL_26MHZ					0x8000
#define	CGU_SIFCLKS_PCL_52MHZ					0xC000

/* Reset control and clock status */
#define	CGU_RST_CTRL_STA						MMIO16(0xED0C)
#define	CGU_RST_CTRL_STA_RTC_RESET				BIT(0)			 // RTC reset
#define	CGU_RST_CTRL_STA_SIM_RESET				BIT(1)			 // SIM reset
#define	CGU_RST_CTRL_STA_DSP_RESET				BIT(2)			 // DSP reset
#define	CGU_RST_CTRL_STA_LMRAMROMCL				BIT(3)			 // Wait state of the LM RAM and ROM
#define	CGU_RST_CTRL_STA_RTCCL					GENMASK(5, 4)	 // RTC clock
#define	CGU_RST_CTRL_STA_RTCCL_SHIFT			4
#define	CGU_RST_CTRL_STA_RTCCL_6_5MHZ			0x0
#define	CGU_RST_CTRL_STA_RTCCL_13MHZ			0x10
#define	CGU_RST_CTRL_STA_RTCCL_26MHZ			0x20
#define	CGU_RST_CTRL_STA_RTCCL_52MHZ			0x30
#define	CGU_RST_CTRL_STA_SCCUCL					GENMASK(7, 6)	 // SCCU clock
#define	CGU_RST_CTRL_STA_SCCUCL_SHIFT			6
#define	CGU_RST_CTRL_STA_SCCUCL_6_5MHZ			0x0
#define	CGU_RST_CTRL_STA_SCCUCL_13MHZ			0x40
#define	CGU_RST_CTRL_STA_SCCUCL_26MHZ			0x80
#define	CGU_RST_CTRL_STA_SCCUCL_52MHZ			0xC0
#define	CGU_RST_CTRL_STA_PLL_PHS2_CORR_RESYNC	BIT(12)			 // Counter error of the phase shifter 2
#define	CGU_RST_CTRL_STA_PLL_CLKREF_FAIL_RESYNC	BIT(13)			 // No reference clock
#define	CGU_RST_CTRL_STA_PLL_PHS1_CORR_RESYNC	BIT(14)			 // Counter error of the phase shifter 1
#define	CGU_RST_CTRL_STA_DSP_STATUS				BIT(15)			 // DSP clocked

/* Control of the phase shifter 2 */
#define	CGU_PHX2_CTRL							MMIO16(0xED0E)
#define	CGU_PHX2_CTRL_PHS2_POWERUP				BIT(1)			 // Phase shifter 2 power-up
#define	CGU_PHX2_CTRL_PHS2_BYPASS_N				BIT(2)			 // Phase shifter 2 bypass disable
#define	CGU_PHX2_CTRL_PHS_Y						GENMASK(11, 8)	 // Divider Y
#define	CGU_PHX2_CTRL_PHS_Y_SHIFT				8
#define	CGU_PHX2_CTRL_PHS_X						GENMASK(14, 12)	 // Divider X
#define	CGU_PHX2_CTRL_PHS_X_SHIFT				12


// GEA
// GPRS cipher unit
/* Module identification */
#define	GEA_ID						MMIO16(0xED48)
#define	GEA_ID_REV					GENMASK(7, 0)	 // Module revision
#define	GEA_ID_REV_SHIFT			0
#define	GEA_ID_NUMBER				GENMASK(15, 8)	 // Module number
#define	GEA_ID_NUMBER_SHIFT			8

/* Control */
#define	GEA_CTRL					MMIO16(0xED50)
#define	GEA_CTRL_INIT				BIT(0)			 // Start of the initialization
#define	GEA_CTRL_IN_SIZE			BIT(1)			 // Input size
#define	GEA_CTRL_DIRECTION			BIT(2)			 // Direction
#define	GEA_CTRL_DIRECTION_UPLINK	0x0
#define	GEA_CTRL_DIRECTION_DOWNLINK	0x4
#define	GEA_CTRL_CRC_CTRL			BIT(3)			 // CRC enable
#define	GEA_CTRL_CIPH_CTRL			BIT(4)			 // Ciphering enable
#define	GEA_CTRL_VALID_IN			BIT(5)			 // Input data accepted
#define	GEA_CTRL_VALID_OUT			BIT(6)			 // Output data valid
#define	GEA_CTRL_GEA_MODE			GENMASK(8, 7)	 // Algorithm
#define	GEA_CTRL_GEA_MODE_SHIFT		7
#define	GEA_CTRL_GEA_MODE_GEA1		0x0
#define	GEA_CTRL_GEA_MODE_GEA2		0x80
#define	GEA_CTRL_GEA_MODE_GEA3		0x100
#define	GEA_CTRL_START_KASUMI		BIT(9)			 // Start of the KASUMI core, GEA3 only

/* Input data */
#define	GEA_I_DATA					MMIO16(0xED52)

/* Output data */
#define	GEA_O_DATA					MMIO16(0xED54)

/* Frame check sequence, low part */
#define	GEA_FCS_REG_0				MMIO16(0xED56)

/* Frame check sequence, high part */
#define	GEA_FCS_REG_1				MMIO16(0xED58)

/* Cipher input 0; GEA3: INPUT_REG_00 */
#define	GEA_INPUT_REG_0				MMIO16(0xED5A)

/* Cipher input 1; GEA3: INPUT_REG_01 */
#define	GEA_INPUT_REG_1				MMIO16(0xED5C)

/* CRC polynomial 0; GEA3: INPUT_REG_10 */
#define	GEA_POLYNOM_0				MMIO16(0xED5E)

/* CRC polynomial 1; GEA3: INPUT_REG_11 */
#define	GEA_POLYNOM_1				MMIO16(0xED60)

/* Cipher key 0; GEA3: KC_REG_0_L */
#define	GEA_KC_REG_0				MMIO16(0xED62)

/* Cipher key 1; GEA3: KC_REG_0_H */
#define	GEA_KC_REG_1				MMIO16(0xED64)

/* Cipher key 2; GEA3: KC_REG_1_L */
#define	GEA_KC_REG_2				MMIO16(0xED66)

/* Cipher key 3; GEA3: KC_REG_1_H */
#define	GEA_KC_REG_3				MMIO16(0xED68)

/* Cipher key, only GEA3 */
#define	GEA_KC_REG_2_L				MMIO16(0xED6A)

/* Cipher key, only GEA3 */
#define	GEA_KC_REG_2_H				MMIO16(0xED6C)

/* Cipher key, only GEA3 */
#define	GEA_KC_REG_3_L				MMIO16(0xED6E)

/* Cipher key, only GEA3 */
#define	GEA_KC_REG_3_H				MMIO16(0xED70)


// AFC
// Automatic frequency correction
/* Module identification */
#define	AFC_ID					MMIO16(0xEF08)
#define	AFC_ID_REV				GENMASK(7, 0)	 // Module revision
#define	AFC_ID_REV_SHIFT		0
#define	AFC_ID_NUMBER			GENMASK(15, 8)	 // Module number
#define	AFC_ID_NUMBER_SHIFT		8

/* Reference value */
#define	AFC_AFCVAL				MMIO16(0xEF0A)
#define	AFC_AFCVAL_AFC			GENMASK(14, 0)	 // Pulse number modulation value
#define	AFC_AFCVAL_AFC_SHIFT	0
#define	AFC_AFCVAL_ENAFC		BIT(15)			 // Output enable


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


// XBIU
// DSP access to the memory space of the MCU, MCU side; the DSP side is ifx-dsp/XBIU
/* Module identification */
#define	XBIU_ID					MMIO16(0xEF28)
#define	XBIU_ID_REV				GENMASK(7, 0)	 // Module revision
#define	XBIU_ID_REV_SHIFT		0
#define	XBIU_ID_NUMBER			GENMASK(15, 8)	 // Module number
#define	XBIU_ID_NUMBER_SHIFT	8

/* Data: BIU_DATA_W on a read, BIU_DATA_R on a write */
#define	XBIU_BIU_DATA			MMIO16(0xEF2A)


// MCS
// Communication flags and semaphores between the MCU and the DSP, MCU side
/* Communication flag set */
#define	MCS_MCU_CFS					MMIO16(0xEF2C)
#define	MCS_MCU_CFS_CFS0			BIT(0)			 // Set the communication flag 0
#define	MCS_MCU_CFS_CFS1			BIT(1)			 // Set the communication flag 1
#define	MCS_MCU_CFS_CFS2			BIT(2)			 // Set the communication flag 2
#define	MCS_MCU_CFS_CFS3			BIT(3)			 // Set the communication flag 3
#define	MCS_MCU_CFS_CFS4			BIT(4)			 // Set the communication flag 4
#define	MCS_MCU_CFS_CFS5			BIT(5)			 // Set the communication flag 5
#define	MCS_MCU_CFS_CFS6			BIT(6)			 // Set the communication flag 6
#define	MCS_MCU_CFS_CFS7			BIT(7)			 // Set the communication flag 7
#define	MCS_MCU_CFS_CFS8			BIT(8)			 // Set the communication flag 8
#define	MCS_MCU_CFS_CFS9			BIT(9)			 // Set the communication flag 9
#define	MCS_MCU_CFS_CFS10			BIT(10)			 // Set the communication flag 10
#define	MCS_MCU_CFS_CFS11			BIT(11)			 // Set the communication flag 11
#define	MCS_MCU_CFS_CFS12			BIT(12)			 // Set the communication flag 12
#define	MCS_MCU_CFS_CFS13			BIT(13)			 // Set the communication flag 13
#define	MCS_MCU_CFS_CFS14			BIT(14)			 // Set the communication flag 14
#define	MCS_MCU_CFS_CFS15			BIT(15)			 // Set the communication flag 15

/* Communication flag reset */
#define	MCS_MCU_CFR					MMIO16(0xEF2E)
#define	MCS_MCU_CFR_CFR0			BIT(0)			 // Reset the communication flag 0
#define	MCS_MCU_CFR_CFR1			BIT(1)			 // Reset the communication flag 1
#define	MCS_MCU_CFR_CFR2			BIT(2)			 // Reset the communication flag 2
#define	MCS_MCU_CFR_CFR3			BIT(3)			 // Reset the communication flag 3
#define	MCS_MCU_CFR_CFR4			BIT(4)			 // Reset the communication flag 4
#define	MCS_MCU_CFR_CFR5			BIT(5)			 // Reset the communication flag 5
#define	MCS_MCU_CFR_CFR6			BIT(6)			 // Reset the communication flag 6
#define	MCS_MCU_CFR_CFR7			BIT(7)			 // Reset the communication flag 7
#define	MCS_MCU_CFR_CFR8			BIT(8)			 // Reset the communication flag 8
#define	MCS_MCU_CFR_CFR9			BIT(9)			 // Reset the communication flag 9
#define	MCS_MCU_CFR_CFR10			BIT(10)			 // Reset the communication flag 10
#define	MCS_MCU_CFR_CFR11			BIT(11)			 // Reset the communication flag 11
#define	MCS_MCU_CFR_CFR12			BIT(12)			 // Reset the communication flag 12
#define	MCS_MCU_CFR_CFR13			BIT(13)			 // Reset the communication flag 13
#define	MCS_MCU_CFR_CFR14			BIT(14)			 // Reset the communication flag 14
#define	MCS_MCU_CFR_CFR15			BIT(15)			 // Reset the communication flag 15

/* Communication flag status */
#define	MCS_MCU_CFSTA				MMIO16(0xEF30)
#define	MCS_MCU_CFSTA_CFSTA0		BIT(0)			 // State of the communication flag 0
#define	MCS_MCU_CFSTA_CFSTA1		BIT(1)			 // State of the communication flag 1
#define	MCS_MCU_CFSTA_CFSTA2		BIT(2)			 // State of the communication flag 2
#define	MCS_MCU_CFSTA_CFSTA3		BIT(3)			 // State of the communication flag 3
#define	MCS_MCU_CFSTA_CFSTA4		BIT(4)			 // State of the communication flag 4
#define	MCS_MCU_CFSTA_CFSTA5		BIT(5)			 // State of the communication flag 5
#define	MCS_MCU_CFSTA_CFSTA6		BIT(6)			 // State of the communication flag 6
#define	MCS_MCU_CFSTA_CFSTA7		BIT(7)			 // State of the communication flag 7
#define	MCS_MCU_CFSTA_CFSTA8		BIT(8)			 // State of the communication flag 8
#define	MCS_MCU_CFSTA_CFSTA9		BIT(9)			 // State of the communication flag 9
#define	MCS_MCU_CFSTA_CFSTA10		BIT(10)			 // State of the communication flag 10
#define	MCS_MCU_CFSTA_CFSTA11		BIT(11)			 // State of the communication flag 11
#define	MCS_MCU_CFSTA_CFSTA12		BIT(12)			 // State of the communication flag 12
#define	MCS_MCU_CFSTA_CFSTA13		BIT(13)			 // State of the communication flag 13
#define	MCS_MCU_CFSTA_CFSTA14		BIT(14)			 // State of the communication flag 14
#define	MCS_MCU_CFSTA_CFSTA15		BIT(15)			 // State of the communication flag 15

/* Module identification of the communication flags */
#define	MCS_MCU_CFID				MMIO16(0xEF32)
#define	MCS_MCU_CFID_REV			GENMASK(7, 0)	 // Module revision
#define	MCS_MCU_CFID_REV_SHIFT		0
#define	MCS_MCU_CFID_NUMBER			GENMASK(15, 8)	 // Module number
#define	MCS_MCU_CFID_NUMBER_SHIFT	8

/* Semaphore set, DSP_SEMS in the register map */
#define	MCS_MCU_SEMS				MMIO16(0xEF34)
#define	MCS_MCU_SEMS_SEMS0			BIT(0)			 // Set the semaphore 0
#define	MCS_MCU_SEMS_SEMS1			BIT(1)			 // Set the semaphore 1
#define	MCS_MCU_SEMS_SEMS2			BIT(2)			 // Set the semaphore 2
#define	MCS_MCU_SEMS_SEMS3			BIT(3)			 // Set the semaphore 3
#define	MCS_MCU_SEMS_SEMS4			BIT(4)			 // Set the semaphore 4
#define	MCS_MCU_SEMS_SEMS5			BIT(5)			 // Set the semaphore 5
#define	MCS_MCU_SEMS_SEMS6			BIT(6)			 // Set the semaphore 6
#define	MCS_MCU_SEMS_SEMS7			BIT(7)			 // Set the semaphore 7
#define	MCS_MCU_SEMS_SEMS8			BIT(8)			 // Set the semaphore 8
#define	MCS_MCU_SEMS_SEMS9			BIT(9)			 // Set the semaphore 9
#define	MCS_MCU_SEMS_SEMS10			BIT(10)			 // Set the semaphore 10
#define	MCS_MCU_SEMS_SEMS11			BIT(11)			 // Set the semaphore 11
#define	MCS_MCU_SEMS_SEMS12			BIT(12)			 // Set the semaphore 12
#define	MCS_MCU_SEMS_SEMS13			BIT(13)			 // Set the semaphore 13
#define	MCS_MCU_SEMS_SEMS14			BIT(14)			 // Set the semaphore 14
#define	MCS_MCU_SEMS_SEMS15			BIT(15)			 // Set the semaphore 15

/* Semaphore reset, DSP_SEMR in the register map */
#define	MCS_MCU_SEMR				MMIO16(0xEF36)
#define	MCS_MCU_SEMR_SEMR0			BIT(0)			 // Reset the semaphore 0
#define	MCS_MCU_SEMR_SEMR1			BIT(1)			 // Reset the semaphore 1
#define	MCS_MCU_SEMR_SEMR2			BIT(2)			 // Reset the semaphore 2
#define	MCS_MCU_SEMR_SEMR3			BIT(3)			 // Reset the semaphore 3
#define	MCS_MCU_SEMR_SEMR4			BIT(4)			 // Reset the semaphore 4
#define	MCS_MCU_SEMR_SEMR5			BIT(5)			 // Reset the semaphore 5
#define	MCS_MCU_SEMR_SEMR6			BIT(6)			 // Reset the semaphore 6
#define	MCS_MCU_SEMR_SEMR7			BIT(7)			 // Reset the semaphore 7
#define	MCS_MCU_SEMR_SEMR8			BIT(8)			 // Reset the semaphore 8
#define	MCS_MCU_SEMR_SEMR9			BIT(9)			 // Reset the semaphore 9
#define	MCS_MCU_SEMR_SEMR10			BIT(10)			 // Reset the semaphore 10
#define	MCS_MCU_SEMR_SEMR11			BIT(11)			 // Reset the semaphore 11
#define	MCS_MCU_SEMR_SEMR12			BIT(12)			 // Reset the semaphore 12
#define	MCS_MCU_SEMR_SEMR13			BIT(13)			 // Reset the semaphore 13
#define	MCS_MCU_SEMR_SEMR14			BIT(14)			 // Reset the semaphore 14
#define	MCS_MCU_SEMR_SEMR15			BIT(15)			 // Reset the semaphore 15

/* Semaphore state, DSP_SEM in the register map */
#define	MCS_MCU_SEM					MMIO16(0xEF38)
#define	MCS_MCU_SEM_SEM0			BIT(0)			 // State of the semaphore 0
#define	MCS_MCU_SEM_SEM1			BIT(1)			 // State of the semaphore 1
#define	MCS_MCU_SEM_SEM2			BIT(2)			 // State of the semaphore 2
#define	MCS_MCU_SEM_SEM3			BIT(3)			 // State of the semaphore 3
#define	MCS_MCU_SEM_SEM4			BIT(4)			 // State of the semaphore 4
#define	MCS_MCU_SEM_SEM5			BIT(5)			 // State of the semaphore 5
#define	MCS_MCU_SEM_SEM6			BIT(6)			 // State of the semaphore 6
#define	MCS_MCU_SEM_SEM7			BIT(7)			 // State of the semaphore 7
#define	MCS_MCU_SEM_SEM8			BIT(8)			 // State of the semaphore 8
#define	MCS_MCU_SEM_SEM9			BIT(9)			 // State of the semaphore 9
#define	MCS_MCU_SEM_SEM10			BIT(10)			 // State of the semaphore 10
#define	MCS_MCU_SEM_SEM11			BIT(11)			 // State of the semaphore 11
#define	MCS_MCU_SEM_SEM12			BIT(12)			 // State of the semaphore 12
#define	MCS_MCU_SEM_SEM13			BIT(13)			 // State of the semaphore 13
#define	MCS_MCU_SEM_SEM14			BIT(14)			 // State of the semaphore 14
#define	MCS_MCU_SEM_SEM15			BIT(15)			 // State of the semaphore 15

/* Module identification of the semaphores */
#define	MCS_MCU_SEMID				MMIO16(0xEF3A)
#define	MCS_MCU_SEMID_REV			GENMASK(7, 0)	 // Module revision
#define	MCS_MCU_SEMID_REV_SHIFT		0
#define	MCS_MCU_SEMID_NUMBER		GENMASK(15, 8)	 // Module number
#define	MCS_MCU_SEMID_NUMBER_SHIFT	8


// MEAS
// Measurement interface and analog control
/* Module identification */
#define	MEAS_ID								MMIO16(0xEF40)
#define	MEAS_ID_REV							GENMASK(7, 0)					 // Module revision
#define	MEAS_ID_REV_SHIFT					0
#define	MEAS_ID_NUMBER						GENMASK(15, 8)					 // Module number
#define	MEAS_ID_NUMBER_SHIFT				8

/* Analog control 1 */
#define	MEAS_ANA_CTRL1						MMIO16(0xEF48)
#define	MEAS_ANA_CTRL1_RXREF_PU				BIT(0)							 // RX reference buffer enable
#define	MEAS_ANA_CTRL1_BG_PWUP				BIT(1)							 // Band gap power-up
#define	MEAS_ANA_CTRL1_PA_OFF1				BIT(2)							 // Analog offset correction of PAOUT1
#define	MEAS_ANA_CTRL1_PA_OFF1_NONE			0x0
#define	MEAS_ANA_CTRL1_PA_OFF1_MINUS_50MV	0x4
#define	MEAS_ANA_CTRL1_TX_DIS				BIT(4)							 // Analog part of the modulator disable
#define	MEAS_ANA_CTRL1_TXREF_PU				BIT(8)							 // TX reference buffer enable
#define	MEAS_ANA_CTRL1_PAOPM1				BIT(14)							 // Output buffer mode of PAOUT1
#define	MEAS_ANA_CTRL1_PAOPM1_STANDARD		0x0
#define	MEAS_ANA_CTRL1_PAOPM1_ENHANCED		0x4000

/* Analog control 2 */
#define	MEAS_ANA_CTRL2						MMIO16(0xEF4A)
#define	MEAS_ANA_CTRL2_PA_CAL1				GENMASK(5, 0)					 // Digital offset correction of PAOUT1
#define	MEAS_ANA_CTRL2_PA_CAL1_SHIFT		0
#define	MEAS_ANA_CTRL2_TREF					GENMASK(15, 12)					 // Common mode voltage of the TX path
#define	MEAS_ANA_CTRL2_TREF_SHIFT			12
#define	MEAS_ANA_CTRL2_TREF_0_955V			0x0
#define	MEAS_ANA_CTRL2_TREF_1_010V			0x1000
#define	MEAS_ANA_CTRL2_TREF_1_065V			0x2000
#define	MEAS_ANA_CTRL2_TREF_1_120V			0x3000
#define	MEAS_ANA_CTRL2_TREF_1_175V			0x4000
#define	MEAS_ANA_CTRL2_TREF_1_230V			0x5000
#define	MEAS_ANA_CTRL2_TREF_1_285V			0x6000
#define	MEAS_ANA_CTRL2_TREF_1_340V			0x7000
#define	MEAS_ANA_CTRL2_TREF_0_900V			0xF000

/* Measurement control 1 */
#define	MEAS_MEAS_CTRL1						MMIO16(0xEF4C)
#define	MEAS_MEAS_CTRL1_MX					GENMASK(5, 0)					 // Measurement mode
#define	MEAS_MEAS_CTRL1_MX_SHIFT			0
#define	MEAS_MEAS_CTRL1_MX_OFF				0x0
#define	MEAS_MEAS_CTRL1_MX_M0				0x1
#define	MEAS_MEAS_CTRL1_MX_M1				0x2
#define	MEAS_MEAS_CTRL1_MX_M2				0x3
#define	MEAS_MEAS_CTRL1_MX_M7				0x8
#define	MEAS_MEAS_CTRL1_MX_M8				0x9
#define	MEAS_MEAS_CTRL1_MX_M9				0xA
#define	MEAS_MEAS_CTRL1_MX_M10				0xB
#define	MEAS_MEAS_CTRL1_MX_M0_M9_A			0xC
#define	MEAS_MEAS_CTRL1_MX_M1_M9_A			0xD
#define	MEAS_MEAS_CTRL1_MX_M2_M9_A			0xE
#define	MEAS_MEAS_CTRL1_MX_M7_M8_A			0x13
#define	MEAS_MEAS_CTRL1_MX_M1_M8_A			0x14
#define	MEAS_MEAS_CTRL1_MX_M2_M7_A			0x15
#define	MEAS_MEAS_CTRL1_MX_M0_M9_B			0x18
#define	MEAS_MEAS_CTRL1_MX_M1_M9_B			0x19
#define	MEAS_MEAS_CTRL1_MX_M2_M9_B			0x1A
#define	MEAS_MEAS_CTRL1_MX_M1_M8_B			0x1D
#define	MEAS_MEAS_CTRL1_MX_M7_M8_B			0x20
#define	MEAS_MEAS_CTRL1_MX_M2_M7_B			0x21
#define	MEAS_MEAS_CTRL1_MX_PAOUTOF1			0x24
#define	MEAS_MEAS_CTRL1_MX_PAOUTOF2			0x25
#define	MEAS_MEAS_CTRL1_MX_TXOFI			0x26
#define	MEAS_MEAS_CTRL1_MX_TXOFQ			0x27
#define	MEAS_MEAS_CTRL1_MX_ADCCAL			0x2A
#define	MEAS_MEAS_CTRL1_MX_TICD1			0x2B
#define	MEAS_MEAS_CTRL1_MX_TICD2			0x2C
#define	MEAS_MEAS_CTRL1_MX_TICR1			0x2D
#define	MEAS_MEAS_CTRL1_MX_TICR2			0x2E
#define	MEAS_MEAS_CTRL1_MX_TICDIFF			0x2F
#define	MEAS_MEAS_CTRL1_MX_TICREF			0x30
#define	MEAS_MEAS_CTRL1_INV					BIT(6)							 // Pre-amplifier input inversion
#define	MEAS_MEAS_CTRL1_CSEL				BIT(11)							 // Fast settling of the pre-amplifier
#define	MEAS_MEAS_CTRL1_TC					GENMASK(14, 12)					 // Current source
#define	MEAS_MEAS_CTRL1_TC_SHIFT			12
#define	MEAS_MEAS_CTRL1_TC_OFF				0x0
#define	MEAS_MEAS_CTRL1_TC_I_30				0x1000
#define	MEAS_MEAS_CTRL1_TC_I_60				0x2000
#define	MEAS_MEAS_CTRL1_TC_I_90				0x3000
#define	MEAS_MEAS_CTRL1_TC_I_120			0x4000
#define	MEAS_MEAS_CTRL1_TC_I_150			0x5000
#define	MEAS_MEAS_CTRL1_TC_I_180			0x6000
#define	MEAS_MEAS_CTRL1_TC_I_210			0x7000

/* Measurement control 2 */
#define	MEAS_MEAS_CTRL2						MMIO16(0xEF4E)
#define	MEAS_MEAS_CTRL2_FREQ				GENMASK(2, 0)					 // Sampling rate
#define	MEAS_MEAS_CTRL2_FREQ_SHIFT			0
#define	MEAS_MEAS_CTRL2_FREQ_SINGLE_SHOT	0x0
#define	MEAS_MEAS_CTRL2_FREQ_DIV_640		0x1
#define	MEAS_MEAS_CTRL2_FREQ_DIV_320		0x2
#define	MEAS_MEAS_CTRL2_FREQ_DIV_160		0x3
#define	MEAS_MEAS_CTRL2_FREQ_DIV_80			0x4
#define	MEAS_MEAS_CTRL2_FREQ_DIV_40			0x5
#define	MEAS_MEAS_CTRL2_FREQ_DIV_20			0x6
#define	MEAS_MEAS_CTRL2_FREQ_DIV_15			0x7
#define	MEAS_MEAS_CTRL2_BUFSIZE				GENMASK(5, 3)					 // Output buffer size
#define	MEAS_MEAS_CTRL2_BUFSIZE_SHIFT		3
#define	MEAS_MEAS_CTRL2_BUFSIZE_1			0x0
#define	MEAS_MEAS_CTRL2_BUFSIZE_2			0x8
#define	MEAS_MEAS_CTRL2_BUFSIZE_3			0x10
#define	MEAS_MEAS_CTRL2_BUFSIZE_4			0x18
#define	MEAS_MEAS_CTRL2_BUFSIZE_5			0x20
#define	MEAS_MEAS_CTRL2_BUFSIZE_6			0x28
#define	MEAS_MEAS_CTRL2_BUFSIZE_7			0x30
#define	MEAS_MEAS_CTRL2_BUFSIZE_8			0x38
#define	MEAS_MEAS_CTRL2_MXREF				GENMASK(9, 6)					 // Reference measurement mode
#define	MEAS_MEAS_CTRL2_MXREF_SHIFT			6
#define	MEAS_MEAS_CTRL2_MXREF_OFF			0x0
#define	MEAS_MEAS_CTRL2_MXREF_M0			0x40
#define	MEAS_MEAS_CTRL2_MXREF_M1			0x80
#define	MEAS_MEAS_CTRL2_MXREF_M2			0xC0
#define	MEAS_MEAS_CTRL2_MXREF_M7			0x200
#define	MEAS_MEAS_CTRL2_MXREF_M8			0x240
#define	MEAS_MEAS_CTRL2_MXREF_M9			0x280
#define	MEAS_MEAS_CTRL2_MXREF_M10			0x2C0
#define	MEAS_MEAS_CTRL2_MXREF_M0_M9_A		0x300
#define	MEAS_MEAS_CTRL2_MXREF_M1_M9_A		0x340
#define	MEAS_MEAS_CTRL2_MXREF_M2_M9_A		0x380
#define	MEAS_MEAS_CTRL2_ENSTOP				BIT(11)							 // Circular buffer disable
#define	MEAS_MEAS_CTRL2_ENTRIG				BIT(12)							 // Triggered mode enable
#define	MEAS_MEAS_CTRL2_ADCON				BIT(13)							 // ADC and pre-amplifier power-up
#define	MEAS_MEAS_CTRL2_START				BIT(15)							 // Start a conversion

/* Measurement status */
#define	MEAS_MEAS_STAT						MMIO16(0xEF50)
#define	MEAS_MEAS_STAT_WPTR					GENMASK(2, 0)					 // Index of the latest result
#define	MEAS_MEAS_STAT_WPTR_SHIFT			0
#define	MEAS_MEAS_STAT_BUSY					BIT(14)							 // Conversion in progress or ADC powered down
#define	MEAS_MEAS_STAT_READY				BIT(15)							 // Data ready

/* Measurement results */
#define	MEAS_MEAS_DATA(n)					MMIO16(0xEF54 + ((n) * 0x4))
#define	MEAS_MEAS_DATA0						MMIO16(0xEF54)
#define	MEAS_MEAS_DATA1						MMIO16(0xEF58)
#define	MEAS_MEAS_DATA2						MMIO16(0xEF5C)
#define	MEAS_MEAS_DATA3						MMIO16(0xEF60)
#define	MEAS_MEAS_DATA4						MMIO16(0xEF64)
#define	MEAS_MEAS_DATA5						MMIO16(0xEF68)
#define	MEAS_MEAS_DATA6						MMIO16(0xEF6C)
#define	MEAS_MEAS_DATA7						MMIO16(0xEF70)
#define	MEAS_MEAS_DATA_DATA					GENMASK(11, 0)					 // Result
#define	MEAS_MEAS_DATA_DATA_SHIFT			0

/* Clock control */
#define	MEAS_MEAS_CLK						MMIO16(0xEF74)
#define	MEAS_MEAS_CLK_K						GENMASK(4, 0)					 // Numerator of the fractional divider
#define	MEAS_MEAS_CLK_K_SHIFT				0
#define	MEAS_MEAS_CLK_L						GENMASK(14, 8)					 // Denominator of the fractional divider
#define	MEAS_MEAS_CLK_L_SHIFT				8


// SCCU
// Standby clock control unit
/* Module identification */
#define	SCCU_ID						MMIO16(0xEF80)
#define	SCCU_ID_REV					GENMASK(7, 0)	 // Module revision
#define	SCCU_ID_REV_SHIFT			0
#define	SCCU_ID_NUMBER				GENMASK(15, 8)	 // Module number
#define	SCCU_ID_NUMBER_SHIFT		8

/* Sleep duration value */
#define	SCCU_TDMINL					MMIO16(0xEF84)
#define	SCCU_TDMINL_TDMAIN			GENMASK(12, 0)	 // Sleep time in TDMA frames minus 1
#define	SCCU_TDMINL_TDMAIN_SHIFT	0

/* Sleep control */
#define	SCCU_SLPCTRL				MMIO16(0xEF88)
#define	SCCU_SLPCTRL_REFEN			BIT(0)			 // Reference measurement enable
#define	SCCU_SLPCTRL_SLPEN			BIT(1)			 // Sleep enable
#define	SCCU_SLPCTRL_SLPRST			BIT(2)			 // Reset the sleep counter
#define	SCCU_SLPCTRL_SLPSTP			BIT(3)			 // Stop the sleep
#define	SCCU_SLPCTRL_REFERR			BIT(4)			 // Reference error flag
#define	SCCU_SLPCTRL_HWACTDI		BIT(5)			 // Sleep start activation disable

/* Switch control */
#define	SCCU_SCCTRL					MMIO16(0xEF8C)
#define	SCCU_SCCTRL_UCSLP			BIT(0)			 // Sleep command
#define	SCCU_SCCTRL_UCWUP			BIT(1)			 // Wakeup command
#define	SCCU_SCCTRL_SSCRST			BIT(2)			 // Reset command

/* Reference value written by the MCU */
#define	SCCU_REFINL					MMIO16(0xEF90)
#define	SCCU_REFINL_REFIN			GENMASK(12, 0)	 // Reference value, 1 LSB = 1.043 ppm
#define	SCCU_REFINL_REFIN_SHIFT		0

/* Crystal periods per TDMA frame */
#define	SCCU_NQTZ					MMIO16(0xEF94)
#define	SCCU_NQTZ_NQTZ				GENMASK(7, 0)	 // Number of the slow crystal periods in one TDMA frame
#define	SCCU_NQTZ_NQTZ_SHIFT		0

/* Wait time */
#define	SCCU_WAITL					MMIO16(0xEF98)
#define	SCCU_WAITL_WAIT				GENMASK(6, 0)	 // VCXO start-up time; bit 6 exists only on the PMB7880
#define	SCCU_WAITL_WAIT_SHIFT		0

/* Pre-wakeup time */
#define	SCCU_WAITH					MMIO16(0xEF9A)
#define	SCCU_WAITH_PREWUP			GENMASK(1, 0)	 // Pre-wakeup time in TDMA frames minus 1
#define	SCCU_WAITH_PREWUP_SHIFT		0

/* Hardware wakeup control, low part */
#define	SCCU_HWWAKEUPL				MMIO16(0xEF9C)
#define	SCCU_HWWAKEUPL_RTC_EN		BIT(8)			 // Wakeup by the RTC
#define	SCCU_HWWAKEUPL_KPD_EN		BIT(9)			 // Wakeup by the keypad
#define	SCCU_HWWAKEUPL_SIM_EN		BIT(10)			 // Wakeup by the insertion or removal of the SIM
#define	SCCU_HWWAKEUPL_EXT_EN		BIT(12)			 // Wakeup by the CAPCOM or external interrupt pins

/* Hardware wakeup control, high part */
#define	SCCU_HWWAKEUPH				MMIO16(0xEF9E)
#define	SCCU_HWWAKEUPH_ICU_EN		BIT(0)			 // Wakeup by an interrupt request to the CPU

/* Sleep duration status */
#define	SCCU_TDMOUTL				MMIO16(0xEFA0)
#define	SCCU_TDMOUTL_TDMAOUT		GENMASK(12, 0)	 // Frames minus 1 during which the GSM timer was frozen
#define	SCCU_TDMOUTL_TDMAOUT_SHIFT	0

/* Result of the reference measurement, fine part */
#define	SCCU_REFL					MMIO16(0xEFA4)
#define	SCCU_REFL_REFOUT			GENMASK(12, 0)	 // Reference frequency, 1 LSB = 1.043 ppm
#define	SCCU_REFL_REFOUT_SHIFT		0

/* Result of the reference measurement, coarse part */
#define	SCCU_REFH					MMIO16(0xEFA6)
#define	SCCU_REFH_REFPOS			GENMASK(12, 0)	 // Slow crystal frequency, 1 LSB = 1/8 TDMA frame
#define	SCCU_REFH_REFPOS_SHIFT		0

/* Clock status */
#define	SCCU_CLKSTA					MMIO16(0xEFA8)
#define	SCCU_CLKSTA_CPUCLK			BIT(0)			 // MCU clock
#define	SCCU_CLKSTA_GSMCLK			BIT(1)			 // System interface clock

/* State machine status */
#define	SCCU_SMSTA					MMIO16(0xEFAC)
#define	SCCU_SMSTA_UC_ON			BIT(0)			 // MCU on
#define	SCCU_SMSTA_UC_OFF			BIT(1)			 // MCU off
#define	SCCU_SMSTA_TCXO_OFF			BIT(2)			 // TCXO off
#define	SCCU_SMSTA_TCXO_ON			BIT(3)			 // TCXO on
#define	SCCU_SMSTA_SHAP_ON			BIT(4)			 // Shaper on

/* Standby power control */
#define	SCCU_SPCR					MMIO16(0xEFBC)
#define	SCCU_SPCR_DPDN				BIT(0)			 // DSP supply domain off in standby
#define	SCCU_SPCR_APDN				BIT(1)			 // Analog supply domain off in standby
#define	SCCU_SPCR_DROFF				BIT(5)			 // DSP ROM off immediately
#define	SCCU_SPCR_DREN				BIT(6)			 // DSP ROM off while the VCXO and the shaper are off


// SIM
// SIM card interface
/* Module identification */
#define	SIM_ID						MMIO16(0xEFC0)
#define	SIM_ID_REV					GENMASK(7, 0)	 // Module revision
#define	SIM_ID_REV_SHIFT			0
#define	SIM_ID_NUMBER				GENMASK(15, 8)	 // Module number
#define	SIM_ID_NUMBER_SHIFT			8

/* Control */
#define	SIM_CTRL					MMIO16(0xEFC4)
#define	SIM_CTRL_INCON				BIT(0)			 // Inverse character convention
#define	SIM_CTRL_SIMT0				BIT(1)			 // Hardware T=0 protocol
#define	SIM_CTRL_SIMIOL				BIT(2)			 // I/O line enable
#define	SIM_CTRL_SIMEN				BIT(3)			 // Interface enable
#define	SIM_CTRL_SIMVCC				BIT(4)			 // Supply voltage enable
#define	SIM_CTRL_SIMRST				BIT(5)			 // Reset output level
#define	SIM_CTRL_ERROFF				BIT(6)			 // Error signalling disable
#define	SIM_CTRL_RPTOFF				BIT(7)			 // Character repetition disable
#define	SIM_CTRL_APDWN				BIT(8)			 // Automatic power-down enable
#define	SIM_CTRL_SIMPDWN			BIT(9)			 // Power-down
#define	SIM_CTRL_SIMON				BIT(10)			 // Card clock enable
#define	SIM_CTRL_CLKSEL				BIT(11)			 // Card clock
#define	SIM_CTRL_CLKSEL_3_25MHZ		0x0
#define	SIM_CTRL_CLKSEL_1_08MHZ		0x800
#define	SIM_CTRL_CLKHIGH			BIT(12)			 // Level of the stopped clock
#define	SIM_CTRL_UARTON				BIT(13)			 // UART clock enable
#define	SIM_CTRL_SMCSWACT			BIT(14)			 // Smart card interface switch

/* Baud rate factor */
#define	SIM_BRF						MMIO16(0xEFC8)
#define	SIM_BRF_BRF					GENMASK(6, 0)	 // Baud rate factor
#define	SIM_BRF_BRF_SHIFT			0

/* Status */
#define	SIM_STATUS					MMIO16(0xEFCC)
#define	SIM_STATUS_UARTOK			BIT(0)			 // Character transferred
#define	SIM_STATUS_PARINT			BIT(1)			 // Parity error
#define	SIM_STATUS_OVRRUN			BIT(2)			 // Overrun
#define	SIM_STATUS_T0END			BIT(3)			 // T=0 instruction completed
#define	SIM_STATUS_SIMDET			BIT(4)			 // SIM present
#define	SIM_STATUS_CHTIMEOUT		BIT(5)			 // Character timer expired

/* Interrupt enable */
#define	SIM_IRQEN					MMIO16(0xEFD0)
#define	SIM_IRQEN_ENOKINT			BIT(0)			 // UARTOK interrupt enable
#define	SIM_IRQEN_ENPAR				BIT(1)			 // PARINT interrupt enable
#define	SIM_IRQEN_ENOVR				BIT(2)			 // OVRRUN interrupt enable
#define	SIM_IRQEN_ENT0END			BIT(3)			 // T0END interrupt enable
#define	SIM_IRQEN_ENCHTIMER			BIT(4)			 // Character timer interrupt enable
#define	SIM_IRQEN_ENBWTTIMER		BIT(5)			 // Block waiting timer interrupt enable

/* Spacing from reception to transmission */
#define	SIM_RXSPC					MMIO16(0xEFD4)

/* Spacing between transmitted characters */
#define	SIM_TXSPC					MMIO16(0xEFD8)

/* Character timer, bits 0-15 */
#define	SIM_CHTIMER1				MMIO16(0xEFDC)

/* Character timer, bits 16-23 */
#define	SIM_CHTIMER2				MMIO16(0xEFDE)
#define	SIM_CHTIMER2_CHTIMER		GENMASK(7, 0)	 // Bits 16-23
#define	SIM_CHTIMER2_CHTIMER_SHIFT	0

/* Block waiting timer, bits 16-23 */
#define	SIM_BWT2					MMIO16(0xEFE6)
#define	SIM_BWT2_BWT				GENMASK(7, 0)	 // Bits 16-23
#define	SIM_BWT2_BWT_SHIFT			0

/* Transmit buffer */
#define	SIM_TX						MMIO16(0xEFE8)
#define	SIM_TX_TX					GENMASK(7, 0)	 // Character
#define	SIM_TX_TX_SHIFT				0

/* Receive buffer */
#define	SIM_RX						MMIO16(0xEFEC)
#define	SIM_RX_RX					GENMASK(7, 0)	 // Character
#define	SIM_RX_RX_SHIFT				0

/* T=0 instruction */
#define	SIM_INS						MMIO16(0xEFF0)
#define	SIM_INS_INS					GENMASK(7, 0)	 // Instruction byte
#define	SIM_INS_INS_SHIFT			0
#define	SIM_INS_INSDIR				BIT(8)			 // Direction
#define	SIM_INS_INSDIR_TRANSMIT		0x0
#define	SIM_INS_INSDIR_RECEIVE		0x100

/* T=0 parameter 3 */
#define	SIM_P3						MMIO16(0xEFF4)
#define	SIM_P3_P3					GENMASK(7, 0)	 // Number of the bytes to transfer
#define	SIM_P3_P3_SHIFT				0

/* T=0 status word 1 */
#define	SIM_SW1						MMIO16(0xEFF8)
#define	SIM_SW1_SW1					GENMASK(7, 0)	 // Status byte
#define	SIM_SW1_SW1_SHIFT			0

/* T=0 status word 2 */
#define	SIM_SW2						MMIO16(0xEFFC)
#define	SIM_SW2_SW2					GENMASK(7, 0)	 // Status byte
#define	SIM_SW2_SW2_SHIFT			0
