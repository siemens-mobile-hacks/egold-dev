#pragma once
// IWYU pragma: private, include <egold.h>
#include <egold.h>

// GPIO numbers
#define	GPIO_P3_0	3616
#define	GPIO_P3_1	3617
#define	GPIO_P3_2	3618
#define	GPIO_P3_3	3619
#define	GPIO_P3_4	3620
#define	GPIO_P3_5	3621
#define	GPIO_P3_6	3622
#define	GPIO_P3_7	3623
#define	GPIO_P3_8	3624
#define	GPIO_P3_9	3625
#define	GPIO_P3_10	3626
#define	GPIO_P3_11	3627
#define	GPIO_P4_1	3649
#define	GPIO_P4_2	3650
#define	GPIO_P4_5	3653
#define	GPIO_P4_6	3654
#define	GPIO_P4_7	3655
#define	GPIO_P6_12	3692
#define	GPIO_P6_13	3693
#define	GPIO_P7_3	3715
#define	GPIO_P7_4	3716
#define	GPIO_P7_5	3717
#define	GPIO_P7_7	3719
#define	GPIO_P7_10	3722
#define	GPIO_P8_2	3746
#define	GPIO_P8_13	3757


// IRQ numbers
#define	CAPCOM1_CC0_IRQ		IRQ_ITC(16)
#define	CAPCOM1_CC1_IRQ		IRQ_ITC(17)
#define	CAPCOM1_CC2_IRQ		IRQ_ITC(18)
#define	CAPCOM1_CC3_IRQ		IRQ_ITC(19)
#define	CAPCOM1_CC4_IRQ		IRQ_ITC(20)
#define	CAPCOM1_CC5_IRQ		IRQ_ITC(21)
#define	CAPCOM1_CC6_IRQ		IRQ_ITC(22)
#define	INTR_EXT_DSP0_IRQ	IRQ_ITC(23)
#define	SCU_FEX0_IRQ		IRQ_ITC(24)
#define	SCU_FEX1_IRQ		IRQ_ITC(25)
#define	SCU_FEX2_IRQ		IRQ_ITC(26)
#define	SCU_FEX3_IRQ		IRQ_ITC(27)
#define	SCU_FEX4_IRQ		IRQ_ITC(28)
#define	SCU_FEX5_IRQ		IRQ_ITC(29)
#define	SCU_FEX6_IRQ		IRQ_ITC(30)
#define	SCU_FEX7_IRQ		IRQ_ITC(31)
#define	CAPCOM1_T0_IRQ		IRQ_ITC(32)
#define	CAPCOM1_T1_IRQ		IRQ_ITC(33)
#define	GPT_T2_IRQ			IRQ_ITC(34)
#define	GPT_T3_IRQ			IRQ_ITC(35)
#define	GPT_T4_IRQ			IRQ_ITC(36)
#define	GPT_T5_IRQ			IRQ_ITC(37)
#define	GPT_T6_IRQ			IRQ_ITC(38)
#define	GPT_CAPREL_IRQ		IRQ_ITC(39)
#define	INTR_EXT_DSP1_IRQ	IRQ_ITC(40)
#define	INTR_EXT_DSP2_IRQ	IRQ_ITC(41)
#define	ASC0_TX_IRQ			IRQ_ITC(42)
#define	ASC0_RX_IRQ			IRQ_ITC(43)
#define	ASC0_ERR_IRQ		IRQ_ITC(44)
#define	SSC_TX_IRQ			IRQ_ITC(45)
#define	SSC_RX_IRQ			IRQ_ITC(46)
#define	SSC_ERR_IRQ			IRQ_ITC(47)
#define	CAPCOM2_CC0_IRQ		IRQ_ITC(48)
#define	CAPCOM2_CC1_IRQ		IRQ_ITC(49)
#define	CAPCOM2_CC2_IRQ		IRQ_ITC(50)
#define	CAPCOM2_CC3_IRQ		IRQ_ITC(51)
#define	CAPCOM2_CC4_IRQ		IRQ_ITC(52)
#define	CAPCOM2_CC5_IRQ		IRQ_ITC(53)
#define	CAPCOM2_CC6_IRQ		IRQ_ITC(54)
#define	KEYPAD_IRQ			IRQ_ITC(55)
#define	ASC1_TX_IRQ			IRQ_ITC(56)
#define	ASC1_RX_IRQ			IRQ_ITC(57)
#define	ASC1_ERR_IRQ		IRQ_ITC(58)
#define	ASC1_TBUF_IRQ		IRQ_ITC(59)
#define	CAPCOM2_T0_IRQ		IRQ_ITC(61)
#define	CAPCOM2_T1_IRQ		IRQ_ITC(62)
#define	TPU_INT0_IRQ		IRQ_ITC(64)
#define	TPU_INT1_IRQ		IRQ_ITC(65)
#define	TPU_INT_GP0_IRQ		IRQ_ITC(66)
#define	TPU_INT_GP1_IRQ		IRQ_ITC(67)
#define	SIM_OK_IRQ			IRQ_ITC(68)
#define	SIM_ERR_IRQ			IRQ_ITC(69)
#define	ASC0_TBUF_IRQ		IRQ_ITC(71)
#define	ASC0_ABSTART_IRQ	IRQ_ITC(72)
#define	PEC_EOP_IRQ			IRQ_ITC(76)
#define	TPU_INT_GP2_IRQ		IRQ_ITC(77)
#define	TPU_INT_GP3_IRQ		IRQ_ITC(78)
#define	I2C_IRQ				IRQ_ITC(80)
#define	ASC0_ABDET_IRQ		IRQ_ITC(82)


// ASC0
// USART interface (see ASCx in TC1766 datasheet)
/* Autobaud status */
#define	ASC0_ABSTAT						MMIO16(0xF0B8)
#define	ASC0_ABSTAT_FCSDET				BIT(0)			 // First character with small letter detected
#define	ASC0_ABSTAT_FCCDET				BIT(1)			 // First character with capital letter detected
#define	ASC0_ABSTAT_SCSDET				BIT(2)			 // Second character with small letter detected
#define	ASC0_ABSTAT_SCCDET				BIT(3)			 // Second character with capital letter detected
#define	ASC0_ABSTAT_DETWAIT				BIT(4)			 // Autobaud detect is waiting

/* FIFO status */
#define	ASC0_FSTAT						MMIO16(0xF0BA)
#define	ASC0_FSTAT_RXFFL				GENMASK(5, 0)	 // Receive FIFO filling level mask
#define	ASC0_FSTAT_RXFFL_SHIFT			0
#define	ASC0_FSTAT_TXFFL				GENMASK(13, 8)	 // Transmit FIFO filling level mask
#define	ASC0_FSTAT_TXFFL_SHIFT			8

/* Transmit FIFO control */
#define	ASC0_TXFCON						MMIO16(0xF0C4)
#define	ASC0_TXFCON_TXFEN				BIT(0)			 // Transmit FIFO enable
#define	ASC0_TXFCON_TXFFLU				BIT(1)			 // Transmit FIFO flush
#define	ASC0_TXFCON_TXTMEN				BIT(2)			 // Transmit FIFO transparent mode enable
#define	ASC0_TXFCON_TXFITL				GENMASK(13, 8)	 // Transmit FIFO interrupt trigger level
#define	ASC0_TXFCON_TXFITL_SHIFT		8

/* Receive FIFO control */
#define	ASC0_RXFCON						MMIO16(0xF0C6)
#define	ASC0_RXFCON_RXFEN				BIT(0)			 // Receive FIFO enable
#define	ASC0_RXFCON_RXFFLU				BIT(1)			 // Receive FIFO flush
#define	ASC0_RXFCON_RXTMEN				BIT(2)			 // Receive FIFO transparent mode enable
#define	ASC0_RXFCON_RXFITL				GENMASK(13, 8)	 // Receive FIFO interrupt trigger level
#define	ASC0_RXFCON_RXFITL_SHIFT		8

/* Autobaud control */
#define	ASC0_ABCON						MMIO16(0xF1B8)
#define	ASC0_ABCON_ABEN					BIT(0)			 // Autobaud detection enable
#define	ASC0_ABCON_AUREN				BIT(1)			 // Auto control of CON.REN (too complex for here)
#define	ASC0_ABCON_ABSTEN				BIT(2)			 // Start of autobaud detect interrupt (0: dis; 1: en)
#define	ASC0_ABCON_ABDETEN				BIT(3)			 // Autobaud detection interrupt enable (0: dis; 1: en)
#define	ASC0_ABCON_FCDETEN				BIT(4)			 // Autobaud detected interrupt already after the first character
#define	ASC0_ABCON_ABEM_ECHO_DET		BIT(8)			 // Autobaud echo mode enabled during detection
#define	ASC0_ABCON_ABEM_ECHO_ALWAYS		BIT(9)			 // Autobaud echo mode always enabled
#define	ASC0_ABCON_TXINV				BIT(10)			 // Transmit invert enable (0: disable; 1: enable)
#define	ASC0_ABCON_RXINV				BIT(11)			 // Receive invert enable (0: disable; 1: enable)

/* IrDA pulse mode and width */
#define	ASC0_PMW						MMIO16(0xFEAA)
#define	ASC0_PMW_PW_VALUE				GENMASK(7, 0)	 // IrDA Pulse Width Value
#define	ASC0_PMW_PW_VALUE_SHIFT			0
#define	ASC0_PMW_IRPW					BIT(8)			 // IrDA Pulse Width Selection
#define	ASC0_PMW_IRPW_BIT_TIME_3_16		0x0
#define	ASC0_PMW_IRPW_PW_VALUE			0x100

/* Transmit buffer */
#define	ASC0_TXB						MMIO16(0xFEB0)
#define	ASC0_TXB_TD_VALUE				GENMASK(8, 0)	 // Transmit data
#define	ASC0_TXB_TD_VALUE_SHIFT			0

/* Receive buffer */
#define	ASC0_RXB						MMIO16(0xFEB2)
#define	ASC0_RXB_RD_VALUE				GENMASK(8, 0)	 // Receive data
#define	ASC0_RXB_RD_VALUE_SHIFT			0

/* Baud rate timer reload */
#define	ASC0_BG							MMIO16(0xFEB4)
#define	ASC0_BG_BR_VALUE				GENMASK(12, 0)	 // Baud rate timer reload value
#define	ASC0_BG_BR_VALUE_SHIFT			0

/* Fractional divider */
#define	ASC0_FDV						MMIO16(0xFEB6)
#define	ASC0_FDV_FD_VALUE				GENMASK(8, 0)	 // Fractional divider value
#define	ASC0_FDV_FD_VALUE_SHIFT			0

/* Control */
#define	ASC0_CON						MMIO16(0xFFB0)
#define	ASC0_CON_M						GENMASK(2, 0)	 // ASC Mode Control.
#define	ASC0_CON_M_SHIFT				0
#define	ASC0_CON_M_SYNC_8BIT			0x0
#define	ASC0_CON_M_ASYNC_8BIT			0x1
#define	ASC0_CON_M_ASYNC_IRDA_8BIT		0x2
#define	ASC0_CON_M_ASYNC_PARITY_7BIT	0x3
#define	ASC0_CON_M_ASYNC_9BIT			0x4
#define	ASC0_CON_M_ASYNC_WAKE_UP_8BIT	0x5
#define	ASC0_CON_M_ASYNC_PARITY_8BIT	0x7
#define	ASC0_CON_STP					BIT(3)			 // Number of stop bits (0: 1 stop bit; 1: two stop bits)
#define	ASC0_CON_STP_ONE				0x0
#define	ASC0_CON_STP_TWO				0x8
#define	ASC0_CON_REN					BIT(4)			 // Receiver bit enable (0: disable; 1: enable)
#define	ASC0_CON_PEN					BIT(5)			 // Parity check enable (0: ignore; 1: check), inverts the received data in the IrDA mode
#define	ASC0_CON_FEN					BIT(6)			 // Framing error check (0: ignore; 1: check)
#define	ASC0_CON_OEN					BIT(7)			 // Overrun check enable (0: ignore; 1: check)
#define	ASC0_CON_PE						BIT(8)			 // Parity error flag
#define	ASC0_CON_FE						BIT(9)			 // Framing error flag
#define	ASC0_CON_OE						BIT(10)			 // Overrun error flag
#define	ASC0_CON_FDE					BIT(11)			 // Fraction divider enable (0: disable; 1: enable)
#define	ASC0_CON_ODD					BIT(12)			 // Parity selection (0: even; 1: odd)
#define	ASC0_CON_BRS					BIT(13)			 // Baudrate selection (0: Pre-scaler /2; 1: Pre-scaler / 3)
#define	ASC0_CON_BRS_DIV2				0x0
#define	ASC0_CON_BRS_DIV3				0x2000
#define	ASC0_CON_LB						BIT(14)			 // Loopback mode (0: disable; 1: enable)
#define	ASC0_CON_CON_R					BIT(15)			 // Baud rate generator run control (0: disable; 1: enable)

/* Module Identifier Register */
#define	ASC0_ID							MMIO16(0xFFF6)
#define	ASC0_ID_REV						GENMASK(4, 0)	 // Module revision
#define	ASC0_ID_REV_SHIFT				0
#define	ASC0_ID_CFG						GENMASK(7, 5)	 // Module configuration
#define	ASC0_ID_CFG_SHIFT				5
#define	ASC0_ID_NUMBER					GENMASK(15, 8)	 // Module number
#define	ASC0_ID_NUMBER_SHIFT			8


// ASC1
// USART interface (see ASCx in TC1766 datasheet)
/* Transmit FIFO control */
#define	ASC1_TXFCON						MMIO16(0xF0A4)
#define	ASC1_TXFCON_TXFEN				BIT(0)			 // Transmit FIFO enable
#define	ASC1_TXFCON_TXFFLU				BIT(1)			 // Transmit FIFO flush
#define	ASC1_TXFCON_TXTMEN				BIT(2)			 // Transmit FIFO transparent mode enable
#define	ASC1_TXFCON_TXFITL				GENMASK(13, 8)	 // Transmit FIFO interrupt trigger level
#define	ASC1_TXFCON_TXFITL_SHIFT		8

/* Receive FIFO control */
#define	ASC1_RXFCON						MMIO16(0xF0A6)
#define	ASC1_RXFCON_RXFEN				BIT(0)			 // Receive FIFO enable
#define	ASC1_RXFCON_RXFFLU				BIT(1)			 // Receive FIFO flush
#define	ASC1_RXFCON_RXTMEN				BIT(2)			 // Receive FIFO transparent mode enable
#define	ASC1_RXFCON_RXFITL				GENMASK(13, 8)	 // Receive FIFO interrupt trigger level
#define	ASC1_RXFCON_RXFITL_SHIFT		8

/* FIFO status */
#define	ASC1_FSTAT						MMIO16(0xF0BE)
#define	ASC1_FSTAT_RXFFL				GENMASK(5, 0)	 // Receive FIFO filling level mask
#define	ASC1_FSTAT_RXFFL_SHIFT			0
#define	ASC1_FSTAT_TXFFL				GENMASK(13, 8)	 // Transmit FIFO filling level mask
#define	ASC1_FSTAT_TXFFL_SHIFT			8

/* Transmit buffer */
#define	ASC1_TXB						MMIO16(0xFE70)
#define	ASC1_TXB_TD_VALUE				GENMASK(8, 0)	 // Transmit data
#define	ASC1_TXB_TD_VALUE_SHIFT			0

/* Receive buffer */
#define	ASC1_RXB						MMIO16(0xFE72)
#define	ASC1_RXB_RD_VALUE				GENMASK(8, 0)	 // Receive data
#define	ASC1_RXB_RD_VALUE_SHIFT			0

/* Baud rate timer reload */
#define	ASC1_BG							MMIO16(0xFE74)
#define	ASC1_BG_BR_VALUE				GENMASK(12, 0)	 // Baud rate timer reload value
#define	ASC1_BG_BR_VALUE_SHIFT			0

/* Fractional divider */
#define	ASC1_FDV						MMIO16(0xFE76)
#define	ASC1_FDV_FD_VALUE				GENMASK(8, 0)	 // Fractional divider value
#define	ASC1_FDV_FD_VALUE_SHIFT			0

/* IrDA pulse mode and width */
#define	ASC1_PMW						MMIO16(0xFEAC)
#define	ASC1_PMW_PW_VALUE				GENMASK(7, 0)	 // IrDA Pulse Width Value
#define	ASC1_PMW_PW_VALUE_SHIFT			0
#define	ASC1_PMW_IRPW					BIT(8)			 // IrDA Pulse Width Selection
#define	ASC1_PMW_IRPW_BIT_TIME_3_16		0x0
#define	ASC1_PMW_IRPW_PW_VALUE			0x100

/* Control */
#define	ASC1_CON						MMIO16(0xFFB8)
#define	ASC1_CON_M						GENMASK(2, 0)	 // ASC Mode Control.
#define	ASC1_CON_M_SHIFT				0
#define	ASC1_CON_M_SYNC_8BIT			0x0
#define	ASC1_CON_M_ASYNC_8BIT			0x1
#define	ASC1_CON_M_ASYNC_IRDA_8BIT		0x2
#define	ASC1_CON_M_ASYNC_PARITY_7BIT	0x3
#define	ASC1_CON_M_ASYNC_9BIT			0x4
#define	ASC1_CON_M_ASYNC_WAKE_UP_8BIT	0x5
#define	ASC1_CON_M_ASYNC_PARITY_8BIT	0x7
#define	ASC1_CON_STP					BIT(3)			 // Number of stop bits (0: 1 stop bit; 1: two stop bits)
#define	ASC1_CON_STP_ONE				0x0
#define	ASC1_CON_STP_TWO				0x8
#define	ASC1_CON_REN					BIT(4)			 // Receiver bit enable (0: disable; 1: enable)
#define	ASC1_CON_PEN					BIT(5)			 // Parity check enable (0: ignore; 1: check), inverts the received data in the IrDA mode
#define	ASC1_CON_FEN					BIT(6)			 // Framing error check (0: ignore; 1: check)
#define	ASC1_CON_OEN					BIT(7)			 // Overrun check enable (0: ignore; 1: check)
#define	ASC1_CON_PE						BIT(8)			 // Parity error flag
#define	ASC1_CON_FE						BIT(9)			 // Framing error flag
#define	ASC1_CON_OE						BIT(10)			 // Overrun error flag
#define	ASC1_CON_FDE					BIT(11)			 // Fraction divider enable (0: disable; 1: enable)
#define	ASC1_CON_ODD					BIT(12)			 // Parity selection (0: even; 1: odd)
#define	ASC1_CON_BRS					BIT(13)			 // Baudrate selection (0: Pre-scaler /2; 1: Pre-scaler / 3)
#define	ASC1_CON_BRS_DIV2				0x0
#define	ASC1_CON_BRS_DIV3				0x2000
#define	ASC1_CON_LB						BIT(14)			 // Loopback mode (0: disable; 1: enable)
#define	ASC1_CON_CON_R					BIT(15)			 // Baud rate generator run control (0: disable; 1: enable)

/* Module Identifier Register */
#define	ASC1_ID							MMIO16(0xFFF4)
#define	ASC1_ID_REV						GENMASK(4, 0)	 // Module revision
#define	ASC1_ID_REV_SHIFT				0
#define	ASC1_ID_CFG						GENMASK(7, 5)	 // Module configuration
#define	ASC1_ID_CFG_SHIFT				5
#define	ASC1_ID_NUMBER					GENMASK(15, 8)	 // Module number
#define	ASC1_ID_NUMBER_SHIFT			8


// CAPCOM1
// CAPture/COMpare (see drivers/clocksource/xgold_capcom_timer.c)
/* Single event mode */
#define	CAPCOM1_SEM								MMIO16(0xFE2C)
#define	CAPCOM1_SEM_SEM0						BIT(0)							 // Single event mode of the channel 0
#define	CAPCOM1_SEM_SEM1						BIT(1)							 // Single event mode of the channel 1
#define	CAPCOM1_SEM_SEM2						BIT(2)							 // Single event mode of the channel 2
#define	CAPCOM1_SEM_SEM3						BIT(3)							 // Single event mode of the channel 3
#define	CAPCOM1_SEM_SEM4						BIT(4)							 // Single event mode of the channel 4
#define	CAPCOM1_SEM_SEM5						BIT(5)							 // Single event mode of the channel 5
#define	CAPCOM1_SEM_SEM6						BIT(6)							 // Single event mode of the channel 6
#define	CAPCOM1_SEM_SEM7						BIT(7)							 // Single event mode of the channel 7

/* Single event enable */
#define	CAPCOM1_SEE								MMIO16(0xFE2E)
#define	CAPCOM1_SEE_SEE0						BIT(0)							 // Single event enable of the channel 0
#define	CAPCOM1_SEE_SEE1						BIT(1)							 // Single event enable of the channel 1
#define	CAPCOM1_SEE_SEE2						BIT(2)							 // Single event enable of the channel 2
#define	CAPCOM1_SEE_SEE3						BIT(3)							 // Single event enable of the channel 3
#define	CAPCOM1_SEE_SEE4						BIT(4)							 // Single event enable of the channel 4
#define	CAPCOM1_SEE_SEE5						BIT(5)							 // Single event enable of the channel 5
#define	CAPCOM1_SEE_SEE6						BIT(6)							 // Single event enable of the channel 6
#define	CAPCOM1_SEE_SEE7						BIT(7)							 // Single event enable of the channel 7

/* Timer T0 */
#define	CAPCOM1_T0								MMIO16(0xFE50)
#define	CAPCOM1_T0_T0							GENMASK(15, 0)
#define	CAPCOM1_T0_T0_SHIFT						0

/* Timer T1 */
#define	CAPCOM1_T1								MMIO16(0xFE52)
#define	CAPCOM1_T1_T1							GENMASK(15, 0)
#define	CAPCOM1_T1_T1_SHIFT						0

/* Timer T0 reload */
#define	CAPCOM1_T0REL							MMIO16(0xFE54)
#define	CAPCOM1_T0REL_T0REL						GENMASK(15, 0)
#define	CAPCOM1_T0REL_T0REL_SHIFT				0

/* Timer T1 reload */
#define	CAPCOM1_T1REL							MMIO16(0xFE56)
#define	CAPCOM1_T1REL_T1REL						GENMASK(15, 0)
#define	CAPCOM1_T1REL_T1REL_SHIFT				0

/* Capture/compare values of the channels 0-7 */
#define	CAPCOM1_CC(n)							MMIO16(0xFE80 + ((n) * 0x2))
#define	CAPCOM1_CC0								MMIO16(0xFE80)
#define	CAPCOM1_CC1								MMIO16(0xFE82)
#define	CAPCOM1_CC2								MMIO16(0xFE84)
#define	CAPCOM1_CC3								MMIO16(0xFE86)
#define	CAPCOM1_CC4								MMIO16(0xFE88)
#define	CAPCOM1_CC5								MMIO16(0xFE8A)
#define	CAPCOM1_CC6								MMIO16(0xFE8C)
#define	CAPCOM1_CC7								MMIO16(0xFE8E)

/* Timer control */
#define	CAPCOM1_T01CON							MMIO16(0xFF50)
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
#define	CAPCOM1_T01CON_T0R_DISABLED				0x0
#define	CAPCOM1_T01CON_T0R_ENABLED				0x40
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
#define	CAPCOM1_T01CON_T1R_DISABLED				0x0
#define	CAPCOM1_T01CON_T1R_ENABLED				0x4000

/* Mode control of the channels 0-3 */
#define	CAPCOM1_CCM0							MMIO16(0xFF52)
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
#define	CAPCOM1_CCM1							MMIO16(0xFF54)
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
#define	CAPCOM1_DRM								MMIO16(0xFF5A)
#define	CAPCOM1_DRM_DR0M						GENMASK(1, 0)					 // Double-register mode of the channels 0 and 4
#define	CAPCOM1_DRM_DR0M_SHIFT					0
#define	CAPCOM1_DRM_DR0M_CON					0x0
#define	CAPCOM1_DRM_DR0M_DIS					0x1
#define	CAPCOM1_DRM_DR0M_EN						0x2
#define	CAPCOM1_DRM_DR0M_RES					0x3
#define	CAPCOM1_DRM_DR1M						GENMASK(3, 2)					 // Double-register mode of the channels 1 and 5
#define	CAPCOM1_DRM_DR1M_SHIFT					2
#define	CAPCOM1_DRM_DR1M_CON					0x0
#define	CAPCOM1_DRM_DR1M_DIS					0x4
#define	CAPCOM1_DRM_DR1M_EN						0x8
#define	CAPCOM1_DRM_DR1M_RES					0xC
#define	CAPCOM1_DRM_DR2M						GENMASK(5, 4)					 // Double-register mode of the channels 2 and 6
#define	CAPCOM1_DRM_DR2M_SHIFT					4
#define	CAPCOM1_DRM_DR2M_CON					0x0
#define	CAPCOM1_DRM_DR2M_DIS					0x10
#define	CAPCOM1_DRM_DR2M_EN						0x20
#define	CAPCOM1_DRM_DR2M_RES					0x30
#define	CAPCOM1_DRM_DR3M						GENMASK(7, 6)					 // Double-register mode of the channels 3 and 7
#define	CAPCOM1_DRM_DR3M_SHIFT					6
#define	CAPCOM1_DRM_DR3M_CON					0x0
#define	CAPCOM1_DRM_DR3M_DIS					0x40
#define	CAPCOM1_DRM_DR3M_EN						0x80
#define	CAPCOM1_DRM_DR3M_RES					0xC0

/* Compare output */
#define	CAPCOM1_OUT								MMIO16(0xFF5C)
#define	CAPCOM1_OUT_O0							BIT(0)							 // Output of the channel 0
#define	CAPCOM1_OUT_O1							BIT(1)							 // Output of the channel 1
#define	CAPCOM1_OUT_O2							BIT(2)							 // Output of the channel 2
#define	CAPCOM1_OUT_O3							BIT(3)							 // Output of the channel 3
#define	CAPCOM1_OUT_O4							BIT(4)							 // Output of the channel 4
#define	CAPCOM1_OUT_O5							BIT(5)							 // Output of the channel 5
#define	CAPCOM1_OUT_O6							BIT(6)							 // Output of the channel 6
#define	CAPCOM1_OUT_O7							BIT(7)							 // Output of the channel 7

/* Module identification */
#define	CAPCOM1_ID								MMIO16(0xFFEC)
#define	CAPCOM1_ID_REV							GENMASK(7, 0)
#define	CAPCOM1_ID_REV_SHIFT					0
#define	CAPCOM1_ID_NUMBER						GENMASK(15, 8)
#define	CAPCOM1_ID_NUMBER_SHIFT					8


// CAPCOM2
// CAPture/COMpare (see drivers/clocksource/xgold_capcom_timer.c)
/* Timer T0 */
#define	CAPCOM2_T0								MMIO16(0xF050)
#define	CAPCOM2_T0_T0							GENMASK(15, 0)
#define	CAPCOM2_T0_T0_SHIFT						0

/* Timer T1 */
#define	CAPCOM2_T1								MMIO16(0xF052)
#define	CAPCOM2_T1_T1							GENMASK(15, 0)
#define	CAPCOM2_T1_T1_SHIFT						0

/* Timer T0 reload */
#define	CAPCOM2_T0REL							MMIO16(0xF054)
#define	CAPCOM2_T0REL_T0REL						GENMASK(15, 0)
#define	CAPCOM2_T0REL_T0REL_SHIFT				0

/* Timer T1 reload */
#define	CAPCOM2_T1REL							MMIO16(0xF056)
#define	CAPCOM2_T1REL_T1REL						GENMASK(15, 0)
#define	CAPCOM2_T1REL_T1REL_SHIFT				0

/* Single event mode */
#define	CAPCOM2_SEM								MMIO16(0xFE28)
#define	CAPCOM2_SEM_SEM0						BIT(0)							 // Single event mode of the channel 0
#define	CAPCOM2_SEM_SEM1						BIT(1)							 // Single event mode of the channel 1
#define	CAPCOM2_SEM_SEM2						BIT(2)							 // Single event mode of the channel 2
#define	CAPCOM2_SEM_SEM3						BIT(3)							 // Single event mode of the channel 3
#define	CAPCOM2_SEM_SEM4						BIT(4)							 // Single event mode of the channel 4
#define	CAPCOM2_SEM_SEM5						BIT(5)							 // Single event mode of the channel 5
#define	CAPCOM2_SEM_SEM6						BIT(6)							 // Single event mode of the channel 6
#define	CAPCOM2_SEM_SEM7						BIT(7)							 // Single event mode of the channel 7

/* Single event enable */
#define	CAPCOM2_SEE								MMIO16(0xFE2A)
#define	CAPCOM2_SEE_SEE0						BIT(0)							 // Single event enable of the channel 0
#define	CAPCOM2_SEE_SEE1						BIT(1)							 // Single event enable of the channel 1
#define	CAPCOM2_SEE_SEE2						BIT(2)							 // Single event enable of the channel 2
#define	CAPCOM2_SEE_SEE3						BIT(3)							 // Single event enable of the channel 3
#define	CAPCOM2_SEE_SEE4						BIT(4)							 // Single event enable of the channel 4
#define	CAPCOM2_SEE_SEE5						BIT(5)							 // Single event enable of the channel 5
#define	CAPCOM2_SEE_SEE6						BIT(6)							 // Single event enable of the channel 6
#define	CAPCOM2_SEE_SEE7						BIT(7)							 // Single event enable of the channel 7

/* Capture/compare values of the channels 0-7 */
#define	CAPCOM2_CC(n)							MMIO16(0xFE60 + ((n) * 0x2))
#define	CAPCOM2_CC0								MMIO16(0xFE60)
#define	CAPCOM2_CC1								MMIO16(0xFE62)
#define	CAPCOM2_CC2								MMIO16(0xFE64)
#define	CAPCOM2_CC3								MMIO16(0xFE66)
#define	CAPCOM2_CC4								MMIO16(0xFE68)
#define	CAPCOM2_CC5								MMIO16(0xFE6A)
#define	CAPCOM2_CC6								MMIO16(0xFE6C)
#define	CAPCOM2_CC7								MMIO16(0xFE6E)

/* Timer control */
#define	CAPCOM2_T01CON							MMIO16(0xFF20)
#define	CAPCOM2_T01CON_T0I						GENMASK(2, 0)					 // Timer T0 input selection: the prescaler in timer mode, the edge in counter mode
#define	CAPCOM2_T01CON_T0I_SHIFT				0
#define	CAPCOM2_T01CON_T0I_OVERFLOW_UNDERFLOW	0x0
#define	CAPCOM2_T01CON_T0I_RISING_EDGE			0x1
#define	CAPCOM2_T01CON_T0I_FALLING_EDGE			0x2
#define	CAPCOM2_T01CON_T0I_BOTH_EDGES			0x3
#define	CAPCOM2_T01CON_T0M						BIT(3)							 // Timer T0 mode
#define	CAPCOM2_T01CON_T0M_TIMER				0x0
#define	CAPCOM2_T01CON_T0M_COUNTER				0x8
#define	CAPCOM2_T01CON_T0R						BIT(6)							 // Timer T0 run
#define	CAPCOM2_T01CON_T0R_DISABLED				0x0
#define	CAPCOM2_T01CON_T0R_ENABLED				0x40
#define	CAPCOM2_T01CON_T1I						GENMASK(10, 8)					 // Timer T1 input selection: the prescaler in timer mode, the edge in counter mode
#define	CAPCOM2_T01CON_T1I_SHIFT				8
#define	CAPCOM2_T01CON_T1I_OVERFLOW_UNDERFLOW	0x0
#define	CAPCOM2_T01CON_T1I_RISING_EDGE			0x100
#define	CAPCOM2_T01CON_T1I_FALLING_EDGE			0x200
#define	CAPCOM2_T01CON_T1I_BOTH_EDGES			0x300
#define	CAPCOM2_T01CON_T1M						BIT(11)							 // Timer T1 mode
#define	CAPCOM2_T01CON_T1M_TIMER				0x0
#define	CAPCOM2_T01CON_T1M_COUNTER				0x800
#define	CAPCOM2_T01CON_T1R						BIT(14)							 // Timer T1 run
#define	CAPCOM2_T01CON_T1R_DISABLED				0x0
#define	CAPCOM2_T01CON_T1R_ENABLED				0x4000

/* Mode control of the channels 0-3 */
#define	CAPCOM2_CCM0							MMIO16(0xFF22)
#define	CAPCOM2_CCM0_MOD0						GENMASK(2, 0)					 // Mode of the channel 0
#define	CAPCOM2_CCM0_MOD0_SHIFT					0
#define	CAPCOM2_CCM0_MOD0_DISABLE				0x0
#define	CAPCOM2_CCM0_MOD0_RISING_EDGE			0x1
#define	CAPCOM2_CCM0_MOD0_FALLING_EDGE			0x2
#define	CAPCOM2_CCM0_MOD0_BOTH_EDGES			0x3
#define	CAPCOM2_CCM0_MOD0_MODE0					0x4
#define	CAPCOM2_CCM0_MOD0_MODE1					0x5
#define	CAPCOM2_CCM0_MOD0_MODE2					0x6
#define	CAPCOM2_CCM0_MOD0_MODE3					0x7
#define	CAPCOM2_CCM0_ACC0						BIT(3)							 // Timer of the channel 0
#define	CAPCOM2_CCM0_ACC0_T0					0x0
#define	CAPCOM2_CCM0_ACC0_T1					0x8
#define	CAPCOM2_CCM0_MOD1						GENMASK(6, 4)					 // Mode of the channel 1
#define	CAPCOM2_CCM0_MOD1_SHIFT					4
#define	CAPCOM2_CCM0_MOD1_DISABLE				0x0
#define	CAPCOM2_CCM0_MOD1_RISING_EDGE			0x10
#define	CAPCOM2_CCM0_MOD1_FALLING_EDGE			0x20
#define	CAPCOM2_CCM0_MOD1_BOTH_EDGES			0x30
#define	CAPCOM2_CCM0_MOD1_MODE0					0x40
#define	CAPCOM2_CCM0_MOD1_MODE1					0x50
#define	CAPCOM2_CCM0_MOD1_MODE2					0x60
#define	CAPCOM2_CCM0_MOD1_MODE3					0x70
#define	CAPCOM2_CCM0_ACC1						BIT(7)							 // Timer of the channel 1
#define	CAPCOM2_CCM0_ACC1_T0					0x0
#define	CAPCOM2_CCM0_ACC1_T1					0x80
#define	CAPCOM2_CCM0_MOD2						GENMASK(10, 8)					 // Mode of the channel 2
#define	CAPCOM2_CCM0_MOD2_SHIFT					8
#define	CAPCOM2_CCM0_MOD2_DISABLE				0x0
#define	CAPCOM2_CCM0_MOD2_RISING_EDGE			0x100
#define	CAPCOM2_CCM0_MOD2_FALLING_EDGE			0x200
#define	CAPCOM2_CCM0_MOD2_BOTH_EDGES			0x300
#define	CAPCOM2_CCM0_MOD2_MODE0					0x400
#define	CAPCOM2_CCM0_MOD2_MODE1					0x500
#define	CAPCOM2_CCM0_MOD2_MODE2					0x600
#define	CAPCOM2_CCM0_MOD2_MODE3					0x700
#define	CAPCOM2_CCM0_ACC2						BIT(11)							 // Timer of the channel 2
#define	CAPCOM2_CCM0_ACC2_T0					0x0
#define	CAPCOM2_CCM0_ACC2_T1					0x800
#define	CAPCOM2_CCM0_MOD3						GENMASK(14, 12)					 // Mode of the channel 3
#define	CAPCOM2_CCM0_MOD3_SHIFT					12
#define	CAPCOM2_CCM0_MOD3_DISABLE				0x0
#define	CAPCOM2_CCM0_MOD3_RISING_EDGE			0x1000
#define	CAPCOM2_CCM0_MOD3_FALLING_EDGE			0x2000
#define	CAPCOM2_CCM0_MOD3_BOTH_EDGES			0x3000
#define	CAPCOM2_CCM0_MOD3_MODE0					0x4000
#define	CAPCOM2_CCM0_MOD3_MODE1					0x5000
#define	CAPCOM2_CCM0_MOD3_MODE2					0x6000
#define	CAPCOM2_CCM0_MOD3_MODE3					0x7000
#define	CAPCOM2_CCM0_ACC3						BIT(15)							 // Timer of the channel 3
#define	CAPCOM2_CCM0_ACC3_T0					0x0
#define	CAPCOM2_CCM0_ACC3_T1					0x8000

/* Mode control of the channels 4-7 */
#define	CAPCOM2_CCM1							MMIO16(0xFF24)
#define	CAPCOM2_CCM1_MOD4						GENMASK(2, 0)					 // Mode of the channel 4
#define	CAPCOM2_CCM1_MOD4_SHIFT					0
#define	CAPCOM2_CCM1_MOD4_DISABLE				0x0
#define	CAPCOM2_CCM1_MOD4_RISING_EDGE			0x1
#define	CAPCOM2_CCM1_MOD4_FALLING_EDGE			0x2
#define	CAPCOM2_CCM1_MOD4_BOTH_EDGES			0x3
#define	CAPCOM2_CCM1_MOD4_MODE0					0x4
#define	CAPCOM2_CCM1_MOD4_MODE1					0x5
#define	CAPCOM2_CCM1_MOD4_MODE2					0x6
#define	CAPCOM2_CCM1_MOD4_MODE3					0x7
#define	CAPCOM2_CCM1_ACC4						BIT(3)							 // Timer of the channel 4
#define	CAPCOM2_CCM1_ACC4_T0					0x0
#define	CAPCOM2_CCM1_ACC4_T1					0x8
#define	CAPCOM2_CCM1_MOD5						GENMASK(6, 4)					 // Mode of the channel 5
#define	CAPCOM2_CCM1_MOD5_SHIFT					4
#define	CAPCOM2_CCM1_MOD5_DISABLE				0x0
#define	CAPCOM2_CCM1_MOD5_RISING_EDGE			0x10
#define	CAPCOM2_CCM1_MOD5_FALLING_EDGE			0x20
#define	CAPCOM2_CCM1_MOD5_BOTH_EDGES			0x30
#define	CAPCOM2_CCM1_MOD5_MODE0					0x40
#define	CAPCOM2_CCM1_MOD5_MODE1					0x50
#define	CAPCOM2_CCM1_MOD5_MODE2					0x60
#define	CAPCOM2_CCM1_MOD5_MODE3					0x70
#define	CAPCOM2_CCM1_ACC5						BIT(7)							 // Timer of the channel 5
#define	CAPCOM2_CCM1_ACC5_T0					0x0
#define	CAPCOM2_CCM1_ACC5_T1					0x80
#define	CAPCOM2_CCM1_MOD6						GENMASK(10, 8)					 // Mode of the channel 6
#define	CAPCOM2_CCM1_MOD6_SHIFT					8
#define	CAPCOM2_CCM1_MOD6_DISABLE				0x0
#define	CAPCOM2_CCM1_MOD6_RISING_EDGE			0x100
#define	CAPCOM2_CCM1_MOD6_FALLING_EDGE			0x200
#define	CAPCOM2_CCM1_MOD6_BOTH_EDGES			0x300
#define	CAPCOM2_CCM1_MOD6_MODE0					0x400
#define	CAPCOM2_CCM1_MOD6_MODE1					0x500
#define	CAPCOM2_CCM1_MOD6_MODE2					0x600
#define	CAPCOM2_CCM1_MOD6_MODE3					0x700
#define	CAPCOM2_CCM1_ACC6						BIT(11)							 // Timer of the channel 6
#define	CAPCOM2_CCM1_ACC6_T0					0x0
#define	CAPCOM2_CCM1_ACC6_T1					0x800
#define	CAPCOM2_CCM1_MOD7						GENMASK(14, 12)					 // Mode of the channel 7
#define	CAPCOM2_CCM1_MOD7_SHIFT					12
#define	CAPCOM2_CCM1_MOD7_DISABLE				0x0
#define	CAPCOM2_CCM1_MOD7_RISING_EDGE			0x1000
#define	CAPCOM2_CCM1_MOD7_FALLING_EDGE			0x2000
#define	CAPCOM2_CCM1_MOD7_BOTH_EDGES			0x3000
#define	CAPCOM2_CCM1_MOD7_MODE0					0x4000
#define	CAPCOM2_CCM1_MOD7_MODE1					0x5000
#define	CAPCOM2_CCM1_MOD7_MODE2					0x6000
#define	CAPCOM2_CCM1_MOD7_MODE3					0x7000
#define	CAPCOM2_CCM1_ACC7						BIT(15)							 // Timer of the channel 7
#define	CAPCOM2_CCM1_ACC7_T0					0x0
#define	CAPCOM2_CCM1_ACC7_T1					0x8000

/* Double-register compare mode */
#define	CAPCOM2_DRM								MMIO16(0xFF2A)
#define	CAPCOM2_DRM_DR0M						GENMASK(1, 0)					 // Double-register mode of the channels 0 and 4
#define	CAPCOM2_DRM_DR0M_SHIFT					0
#define	CAPCOM2_DRM_DR0M_CON					0x0
#define	CAPCOM2_DRM_DR0M_DIS					0x1
#define	CAPCOM2_DRM_DR0M_EN						0x2
#define	CAPCOM2_DRM_DR0M_RES					0x3
#define	CAPCOM2_DRM_DR1M						GENMASK(3, 2)					 // Double-register mode of the channels 1 and 5
#define	CAPCOM2_DRM_DR1M_SHIFT					2
#define	CAPCOM2_DRM_DR1M_CON					0x0
#define	CAPCOM2_DRM_DR1M_DIS					0x4
#define	CAPCOM2_DRM_DR1M_EN						0x8
#define	CAPCOM2_DRM_DR1M_RES					0xC
#define	CAPCOM2_DRM_DR2M						GENMASK(5, 4)					 // Double-register mode of the channels 2 and 6
#define	CAPCOM2_DRM_DR2M_SHIFT					4
#define	CAPCOM2_DRM_DR2M_CON					0x0
#define	CAPCOM2_DRM_DR2M_DIS					0x10
#define	CAPCOM2_DRM_DR2M_EN						0x20
#define	CAPCOM2_DRM_DR2M_RES					0x30
#define	CAPCOM2_DRM_DR3M						GENMASK(7, 6)					 // Double-register mode of the channels 3 and 7
#define	CAPCOM2_DRM_DR3M_SHIFT					6
#define	CAPCOM2_DRM_DR3M_CON					0x0
#define	CAPCOM2_DRM_DR3M_DIS					0x40
#define	CAPCOM2_DRM_DR3M_EN						0x80
#define	CAPCOM2_DRM_DR3M_RES					0xC0

/* Compare output */
#define	CAPCOM2_OUT								MMIO16(0xFF2C)
#define	CAPCOM2_OUT_O0							BIT(0)							 // Output of the channel 0
#define	CAPCOM2_OUT_O1							BIT(1)							 // Output of the channel 1
#define	CAPCOM2_OUT_O2							BIT(2)							 // Output of the channel 2
#define	CAPCOM2_OUT_O3							BIT(3)							 // Output of the channel 3
#define	CAPCOM2_OUT_O4							BIT(4)							 // Output of the channel 4
#define	CAPCOM2_OUT_O5							BIT(5)							 // Output of the channel 5
#define	CAPCOM2_OUT_O6							BIT(6)							 // Output of the channel 6
#define	CAPCOM2_OUT_O7							BIT(7)							 // Output of the channel 7

/* Module identification */
#define	CAPCOM2_ID								MMIO16(0xFFEE)
#define	CAPCOM2_ID_REV							GENMASK(7, 0)
#define	CAPCOM2_ID_REV_SHIFT					0
#define	CAPCOM2_ID_NUMBER						GENMASK(15, 8)
#define	CAPCOM2_ID_NUMBER_SHIFT					8


// GPT
// General purpose timer unit: block GPT1 with T2-T4, block GPT2 with T5, T6 and CAPREL (see GPT12 in AURIX TC27x datasheet)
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


// INTR_EXT
// Interrupts between the MCU and the DSP and the break bus switch
/* Interrupts and acknowledges between the MCU and the DSP */
#define	INTR_EXT_MCU_DSP_INT_ACK						MMIO16(0xF1B2)
#define	INTR_EXT_MCU_DSP_INT_ACK_MCU_TO_DSP_IRQ			GENMASK(3, 0)	 // Interrupt requests to the DSP
#define	INTR_EXT_MCU_DSP_INT_ACK_MCU_TO_DSP_IRQ_SHIFT	0
#define	INTR_EXT_MCU_DSP_INT_ACK_MCU_TO_DSP_ACK			GENMASK(7, 4)	 // Acknowledges of the MCU to the DSP
#define	INTR_EXT_MCU_DSP_INT_ACK_MCU_TO_DSP_ACK_SHIFT	4
#define	INTR_EXT_MCU_DSP_INT_ACK_DSP_TO_MCU_ACK			GENMASK(11, 8)	 // Acknowledges of the DSP to the MCU
#define	INTR_EXT_MCU_DSP_INT_ACK_DSP_TO_MCU_ACK_SHIFT	8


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
#define	KEYPAD_ID_REV				GENMASK(7, 0)
#define	KEYPAD_ID_REV_SHIFT			0
#define	KEYPAD_ID_NUMBER			GENMASK(15, 8)
#define	KEYPAD_ID_NUMBER_SHIFT		8

/* Keypad input */
#define	KEYPAD_KBDINP				MMIO16(0xEF1A)
#define	KEYPAD_KBDINP_KYIN			GENMASK(4, 0)	 // Input lines; line 4 exists only in the 5x5 mode
#define	KEYPAD_KBDINP_KYIN_SHIFT	0

/* Keypad output */
#define	KEYPAD_KBDOUT				MMIO16(0xEF1C)
#define	KEYPAD_KBDOUT_KYOUT			GENMASK(5, 0)	 // Output lines
#define	KEYPAD_KBDOUT_KYOUT_SHIFT	0


// MCS
// Communication flags and semaphores between the MCU and the DSP, MCU side
/* Semaphore set, DSP_SEMS in the register map */
#define	MCS_MCU_SEMS				MMIO16(0xEF32)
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
#define	MCS_MCU_SEMR				MMIO16(0xEF34)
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
#define	MCS_MCU_SEM					MMIO16(0xEF36)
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

/* Module identification of the communication flags */
#define	MCS_MCU_CFID				MMIO16(0xEF38)
#define	MCS_MCU_CFID_REV			GENMASK(7, 0)
#define	MCS_MCU_CFID_REV_SHIFT		0
#define	MCS_MCU_CFID_NUMBER			GENMASK(15, 8)
#define	MCS_MCU_CFID_NUMBER_SHIFT	8

/* Communication flag set */
#define	MCS_MCU_CFS					MMIO16(0xEF3A)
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
#define	MCS_MCU_CFR					MMIO16(0xEF3C)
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
#define	MCS_MCU_CFSTA				MMIO16(0xEF3E)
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


// PORT
// Ports P0-P8 (C167CR User's Manual) with function selection
/* Inputs of the keypad module */
#define	PORT_PADIE				MMIO16(0xF09A)
#define	PORT_PADIE_UNK0			GENMASK(4, 0)
#define	PORT_PADIE_UNK0_SHIFT	0
#define	PORT_PADIE_KP6			BIT(5)			 // Input KP6
#define	PORT_PADIE_KP7			BIT(6)			 // Input KP7
#define	PORT_PADIE_KP8			BIT(7)			 // Input KP8
#define	PORT_PADIE_KP9			BIT(8)			 // Input KP9

/* Open-drain outputs of the pads */
#define	PORT_PADOD				MMIO16(0xF09C)
#define	PORT_PADOD_UNK0			GENMASK(4, 0)
#define	PORT_PADOD_UNK0_SHIFT	0
#define	PORT_PADOD_UNK5			BIT(5)			 // Probably the open-drain output of SCL of the I2C, not proven
#define	PORT_PADOD_SDA			BIT(6)			 // Open-drain output of SDA of the I2C

/* Pull-ups of the pads */
#define	PORT_PADPU				MMIO16(0xF09E)
#define	PORT_PADPU_KP6			BIT(0)			 // Pull-up of KP6
#define	PORT_PADPU_KP7			BIT(1)			 // Pull-up of KP7
#define	PORT_PADPU_KP8			BIT(2)			 // Pull-up of KP8
#define	PORT_PADPU_KP9			BIT(3)			 // Pull-up of KP9
#define	PORT_PADPU_P3_10		BIT(4)			 // Pull-up of P3.10

/* Port P3 function selection, bit 0 */
#define	PORT_P3ALT0				MMIO16(0xF124)

/* Port P3 function selection, bit 1 */
#define	PORT_P3ALT1				MMIO16(0xF126)

/* Port P4 function selection, bit 0 */
#define	PORT_P4ALT0				MMIO16(0xF128)

/* Port P4 function selection, bit 1 */
#define	PORT_P4ALT1				MMIO16(0xF12A)

/* Port P6 function selection, bit 0 */
#define	PORT_P6ALT0				MMIO16(0xF12C)

/* Port P6 function selection, bit 1 */
#define	PORT_P6ALT1				MMIO16(0xF12E)

/* Port P7 function selection, bit 0 */
#define	PORT_P7ALT0				MMIO16(0xF130)

/* Port P7 function selection, bit 1 */
#define	PORT_P7ALT1				MMIO16(0xF132)

/* Port P8 function selection, bit 0 */
#define	PORT_P8ALT0				MMIO16(0xF134)

/* Port P8 function selection, bit 1 */
#define	PORT_P8ALT1				MMIO16(0xF136)

/* Port P3 data */
#define	PORT_P3					MMIO16(0xFFC4)

/* Port P3 direction */
#define	PORT_DP3				MMIO16(0xFFC6)

/* Port P4 data */
#define	PORT_P4					MMIO16(0xFFC8)

/* Port P4 direction */
#define	PORT_DP4				MMIO16(0xFFCA)

/* Port P6 data */
#define	PORT_P6					MMIO16(0xFFCC)

/* Port P6 direction */
#define	PORT_DP6				MMIO16(0xFFCE)

/* Port P7 data */
#define	PORT_P7					MMIO16(0xFFD0)

/* Port P7 direction */
#define	PORT_DP7				MMIO16(0xFFD2)

/* Port P8 data */
#define	PORT_P8					MMIO16(0xFFD4)

/* Port P8 direction */
#define	PORT_DP8				MMIO16(0xFFD6)


// SCCU
// Standby clock control unit
/* Module identification */
#define	SCCU_ID					MMIO16(0xEF88)
#define	SCCU_ID_REV				GENMASK(7, 0)
#define	SCCU_ID_REV_SHIFT		0
#define	SCCU_ID_NUMBER			GENMASK(15, 8)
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
#define	SCU_ID_REV						GENMASK(7, 0)
#define	SCU_ID_REV_SHIFT				0
#define	SCU_ID_NUMBER					GENMASK(15, 8)
#define	SCU_ID_NUMBER_SHIFT				8

/* Identification of the emulator, no register on the chip */
#define	SCU_EMU_ID						MMIO16(0xF074)
#define	SCU_EMU_ID_VALUE				GENMASK(15, 0)
#define	SCU_EMU_ID_VALUE_SHIFT			0
#define	SCU_EMU_ID_VALUE_QEMU			0x5145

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


// SIM
// SIM card interface
/* SIM Interface Identification Register */
#define	SIM_ID						MMIO16(0xEF48)
#define	SIM_ID_REV					GENMASK(7, 0)
#define	SIM_ID_REV_SHIFT			0
#define	SIM_ID_NUMBER				GENMASK(15, 8)
#define	SIM_ID_NUMBER_SHIFT			8

/* SIM Control Register */
#define	SIM_CTRL					MMIO16(0xEF50)
#define	SIM_CTRL_INCON				BIT(0)			 // 0: direct convention, LSB first, logic 1 is high level; 1: inverse convention, MSB first, logic 1 is low level
#define	SIM_CTRL_SIMT0				BIT(1)			 // 0: character based mode, used during ATR; 1: instruction mode, the T=0 protocol is handled in hardware
#define	SIM_CTRL_SIMIOL				BIT(2)			 // 0: SIM I/O is held at low level; 1: SIM I/O line enabled
#define	SIM_CTRL_SIMEN				BIT(3)			 // SIM interface enable
#define	SIM_CTRL_SIMVCC				BIT(4)			 // 0: SIM supply voltage is removed (CCVZ high); 1: SIM supply voltage is applied (CCVZ low)
#define	SIM_CTRL_SIMRST				BIT(5)			 // Level of the SIMRST signal
#define	SIM_CTRL_ERROFF				BIT(6)			 // Disables error signalling during transmission and reception
#define	SIM_CTRL_RPTOFF				BIT(7)			 // Switches off character retransmission
#define	SIM_CTRL_APDWN				BIT(8)			 // Automatic power down of the SIM on a falling edge of CCIN
#define	SIM_CTRL_SIMPDWN			BIT(9)			 // 0: SIM signals can be controlled manually; 1: SIM is powered down, SIM signals stay disabled, SIMEN is disabled after 5 cycles of 13 MHz
#define	SIM_CTRL_SIMON				BIT(10)			 // Switches on the 3.25 MHz SIM clock
#define	SIM_CTRL_CLKSEL				BIT(11)			 // SIM clock, 1.08 MHz must only be used between commands
#define	SIM_CTRL_CLKSEL_3_25MHZ		0x0
#define	SIM_CTRL_CLKSEL_1_08MHZ		0x800
#define	SIM_CTRL_CLKHIGH			BIT(12)			 // 0: SIM clock stops at a low level; 1: SIM clock stops at a high level
#define	SIM_CTRL_UARTON				BIT(13)			 // Switches on the UART and T=0 clock
#define	SIM_CTRL_SMCSWACT			BIT(14)			 // 0: data output is connected to SMC_IO, SMC_IOSW is high; 1: inverted data output is connected to SMC_IOSW, SMC_IO is a tri-state input

/* SIM Baud Rate Factor Register, BRF = F / (4 * D) */
#define	SIM_BRF						MMIO16(0xEF52)
#define	SIM_BRF_BRF					GENMASK(6, 0)	 // SIM Baud Rate Factor, legal values are 2 to 127
#define	SIM_BRF_BRF_SHIFT			0

/* SIM Status Register, write 0 to clear PARINT, OVRRUN, T0END and CHTIMEOUT */
#define	SIM_STATUS					MMIO16(0xEF54)
#define	SIM_STATUS_UARTOK			BIT(0)			 // UART Ready Interrupt, one byte was received or transmitted without errors
#define	SIM_STATUS_PARINT			BIT(1)			 // UART Parity Error Interrupt, in receive or transmit direction
#define	SIM_STATUS_OVRRUN			BIT(2)			 // UART Overrun Error, TX was written before the previous byte was sent or a byte was received before RX was read
#define	SIM_STATUS_T0END			BIT(3)			 // T=0 Instruction Ended, refer to SW1 and SW2 for the status
#define	SIM_STATUS_SIMDET			BIT(4)			 // SIM Present Indication, can always be read
#define	SIM_STATUS_CHTIMEOUT		BIT(5)			 // Character Timer Has Timed Out, in T=0 mode a WWT time out

/* SIM Interrupt Enable Register */
#define	SIM_IRQEN					MMIO16(0xEF56)
#define	SIM_IRQEN_ENOKINT			BIT(0)			 // UARTOK Interrupt Enable
#define	SIM_IRQEN_ENPAR				BIT(1)			 // PARINT Interrupt Enable
#define	SIM_IRQEN_ENOVR				BIT(2)			 // OVRRUN Interrupt Enable
#define	SIM_IRQEN_ENT0END			BIT(3)			 // T0END Interrupt Enable
#define	SIM_IRQEN_ENCHTIMER			BIT(4)			 // Character Timer Interrupt Enable
#define	SIM_IRQEN_ENBWTTIMER		BIT(5)			 // BWT Timer Interrupt Enable

/* SIM Transmit Register */
#define	SIM_TX						MMIO16(0xEF58)
#define	SIM_TX_TX					GENMASK(7, 0)	 // Data byte to be transmitted to the SIM card
#define	SIM_TX_TX_SHIFT				0

/* SIM Receive Register */
#define	SIM_RX						MMIO16(0xEF5A)
#define	SIM_RX_RX					GENMASK(7, 0)	 // Data byte received from the SIM card
#define	SIM_RX_RX_SHIFT				0

/* SIM Instruction Class Register, a write starts the T=0 instruction, write it after P3 */
#define	SIM_INS						MMIO16(0xEF5C)
#define	SIM_INS_INS					GENMASK(7, 0)	 // Instruction code
#define	SIM_INS_INS_SHIFT			0
#define	SIM_INS_INSDIR				BIT(8)			 // Instruction Direction, seen from the T=0 controller
#define	SIM_INS_INSDIR_TRANSMIT		0x0
#define	SIM_INS_INSDIR_RECEIVE		0x100

/* SIM Parameter 3 Register */
#define	SIM_P3						MMIO16(0xEF5E)
#define	SIM_P3_P3					GENMASK(7, 0)	 // Number of bytes to receive or transmit depending on INS.INSDIR
#define	SIM_P3_P3_SHIFT				0

/* SIM Status Word 1 Register, always holds the last procedure byte sent by the SIM */
#define	SIM_SW1						MMIO16(0xEF60)
#define	SIM_SW1_SW1					GENMASK(7, 0)	 // Status Word 1
#define	SIM_SW1_SW1_SHIFT			0

/* SIM Status Word 2 Register */
#define	SIM_SW2						MMIO16(0xEF62)
#define	SIM_SW2_SW2					GENMASK(7, 0)	 // Status Word 2
#define	SIM_SW2_SW2_SHIFT			0

/* SIM Receive Spacing Register */
#define	SIM_RXSPC					MMIO16(0xEF64)
#define	SIM_RXSPC_RXSPC				GENMASK(7, 0)	 // Spacing between a received command response character and the next transmitted character, in 1/16 ETU
#define	SIM_RXSPC_RXSPC_SHIFT		0

/* SIM Transmit Spacing Register */
#define	SIM_TXSPC					MMIO16(0xEF66)
#define	SIM_TXSPC_TXSPC				GENMASK(7, 0)	 // Extra spacing between successive transmitted characters for the character, T=0 mode, in ETU
#define	SIM_TXSPC_TXSPC_SHIFT		0

/* SIM Character Timer Register 1, bits 15:0 of the timer in ETU */
#define	SIM_CHTIMER1				MMIO16(0xEF6A)

/* SIM Character Timer Register 2 */
#define	SIM_CHTIMER2				MMIO16(0xEF6C)
#define	SIM_CHTIMER2_CHTIMER		GENMASK(7, 0)	 // SIM Character Timer, bits 23:16
#define	SIM_CHTIMER2_CHTIMER_SHIFT	0


// SSC
// SSC, an SPI controller (see SSC0 in lantiq)
/* Module identification */
#define	SSC_ID					MMIO16(0xF044)
#define	SSC_ID_REV				GENMASK(7, 0)
#define	SSC_ID_REV_SHIFT		0
#define	SSC_ID_NUMBER			GENMASK(15, 8)
#define	SSC_ID_NUMBER_SHIFT		8

/* Transmit Buffer Register */
#define	SSC_TB					MMIO16(0xF0B0)
#define	SSC_TB_TB_VALUE			GENMASK(15, 0)	 // Transmit Data Register Value
#define	SSC_TB_TB_VALUE_SHIFT	0

/* Receive Buffer Register */
#define	SSC_RB					MMIO16(0xF0B2)
#define	SSC_RB_RB_VALUE			GENMASK(15, 0)	 // Receive Data Register Value
#define	SSC_RB_RB_VALUE_SHIFT	0

/* Baud Rate Timer Reload Register */
#define	SSC_BR					MMIO16(0xF0B4)
#define	SSC_BR_BR_VALUE			GENMASK(15, 0)	 // Baud Rate Timer/Reload Register Value
#define	SSC_BR_BR_VALUE_SHIFT	0

/* Control Register */
#define	SSC_CON					MMIO16(0xFFB2)
#define	SSC_CON_BC				GENMASK(3, 0)	 // Bit Count Status
#define	SSC_CON_BC_SHIFT		0
#define	SSC_CON_BM				GENMASK(3, 0)	 // Data Width Selection
#define	SSC_CON_BM_SHIFT		0
#define	SSC_CON_BM_1			0x0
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
#define	SSC_CON_HB				BIT(4)			 // Heading Bit Control
#define	SSC_CON_HB_LSB			0x0
#define	SSC_CON_HB_MSB			0x10
#define	SSC_CON_PH				BIT(5)			 // Clock Phase Control (CPHA)
#define	SSC_CON_PH_0			0x0
#define	SSC_CON_PH_1			0x20
#define	SSC_CON_PO				BIT(6)			 // Clock Polarity Control (CPOL)
#define	SSC_CON_PO_0			0x0
#define	SSC_CON_PO_1			0x40
#define	SSC_CON_LB				BIT(7)			 // Loop-Back Control
#define	SSC_CON_TE				BIT(8)			 // Transmit Error Flag
#define	SSC_CON_TEN				BIT(8)			 // Transmit Error Enable
#define	SSC_CON_RE				BIT(9)			 // Receive Error Flag
#define	SSC_CON_REN				BIT(9)			 // Receive Error Enable
#define	SSC_CON_PE				BIT(10)			 // Phase Error Flag
#define	SSC_CON_PEN				BIT(10)			 // Phase Error Enable
#define	SSC_CON_BE				BIT(11)			 // Baud Rate Error Flag
#define	SSC_CON_BEN				BIT(11)			 // Baud Rate Error Enable
#define	SSC_CON_AREN			BIT(12)			 // Automatic Reset Enable
#define	SSC_CON_BSY				BIT(12)			 // Busy Flag
#define	SSC_CON_LOCK			BIT(13)			 // Lock bit for the 8 MSB bits of the Transmist data register
#define	SSC_CON_MS				BIT(14)			 // Master Select
#define	SSC_CON_MS_SLAVE		0x0
#define	SSC_CON_MS_MASTER		0x4000
#define	SSC_CON_EN				BIT(15)			 // Enable Bit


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


// TPU
// Time processing unit: GSM timer and RF control
#define	TPU_RFRAM_BASE			0xE080
#define	TPU_RFRAM_SIZE			0x380
#define	TPU_RFRAM(n)			MMIO16(TPU_RFRAM_BASE + ((n) * 0x2))

#define	TPU_RAM_BASE			0xE400
#define	TPU_RAM_SIZE			0x400
#define	TPU_RAM(n)				MMIO16(TPU_RAM_BASE + ((n) * 0x2))

/* Module identification */
#define	TPU_ID					MMIO16(0xE008)
#define	TPU_ID_REV				GENMASK(7, 0)
#define	TPU_ID_REV_SHIFT		0
#define	TPU_ID_NUMBER			GENMASK(15, 8)
#define	TPU_ID_NUMBER_SHIFT		8

/* Timer correction */
#define	TPU_TCOR				MMIO16(0xE020)
#define	TPU_TCOR_TCOR			GENMASK(14, 0)							 // Correction value
#define	TPU_TCOR_TCOR_SHIFT		0
#define	TPU_TCOR_CTRL			BIT(15)									 // Correction control

/* Timer overflow value */
#define	TPU_TOVF				MMIO16(0xE022)
#define	TPU_TOVF_TOVF			GENMASK(14, 0)							 // Overflow value
#define	TPU_TOVF_TOVF_SHIFT		0

/* Timer interrupt 1 */
#define	TPU_TINT1				MMIO16(0xE024)
#define	TPU_TINT1_TINT			GENMASK(14, 0)							 // Counter value of the interrupt
#define	TPU_TINT1_TINT_SHIFT	0

/* Timer interrupt 2 */
#define	TPU_TINT2				MMIO16(0xE026)
#define	TPU_TINT2_TINT			GENMASK(14, 0)							 // Counter value of the interrupt
#define	TPU_TINT2_TINT_SHIFT	0

/* Timer offset */
#define	TPU_TOFFSET				MMIO16(0xE030)
#define	TPU_TOFFSET_TCOFF		GENMASK(14, 0)							 // Offset value
#define	TPU_TOFFSET_TCOFF_SHIFT	0
#define	TPU_TOFFSET_CTRL		BIT(15)									 // Take the offset over after the next counter overflow instead of at once

/* Frame skip */
#define	TPU_TFSKIP				MMIO16(0xE032)
#define	TPU_TFSKIP_SKIPN		BIT(0)									 // Skip the next counter reset
#define	TPU_TFSKIP_SKIPC		BIT(1)									 // Skip the current counter reset

/* Counter latch */
#define	TPU_TCLT				MMIO16(0xE034)
#define	TPU_TCLT_TCLT			GENMASK(14, 0)							 // Counter value
#define	TPU_TCLT_TCLT_SHIFT		0

/* Bottom address of the timing events */
#define	TPU_TEAPB				MMIO16(0xE040)
#define	TPU_TEAPB_TEAPB			GENMASK(8, 0)							 // Address in the timer RAM
#define	TPU_TEAPB_TEAPB_SHIFT	0

/* Top address of the timing events */
#define	TPU_TEAPT				MMIO16(0xE042)
#define	TPU_TEAPT_TEAPT			GENMASK(8, 0)							 // Address in the timer RAM
#define	TPU_TEAPT_TEAPT_SHIFT	0

/* Time group enable, top part */
#define	TPU_TGERT				MMIO16(0xE046)

/* Time group enable, bottom part */
#define	TPU_TGERB				MMIO16(0xE048)

/* Timer parameters */
#define	TPU_TPARA				MMIO16(0xE060)
#define	TPU_TPARA_TINI			BIT(0)									 // Timer initialization
#define	TPU_TPARA_FDIS			BIT(1)									 // Fade-out unit disable

/* Fade-out 1 */
#define	TPU_TFADE1				MMIO16(0xE062)

/* Fade-out 2 */
#define	TPU_TFADE2				MMIO16(0xE064)
#define	TPU_TFADE2_TFADE		GENMASK(7, 0)							 // Fade-out value
#define	TPU_TFADE2_TFADE_SHIFT	0


// I2C
// I2C master interface for a single-master bus, 64-byte transmit buffer, 1-byte receive buffer
#define	I2C_TXBUF_BASE		0xEC80
#define	I2C_TXBUF_SIZE		0x80
#define	I2C_TXBUF(n)		MMIO16(I2C_TXBUF_BASE + ((n) * 0x2))

/* Module identification */
#define	I2C_ID				MMIO16(0xEC08)
#define	I2C_ID_REV			GENMASK(7, 0)
#define	I2C_ID_REV_SHIFT	0
#define	I2C_ID_NUMBER		GENMASK(15, 8)
#define	I2C_ID_NUMBER_SHIFT	8

/* Control */
#define	I2C_CON				MMIO16(0xEC10)
#define	I2C_CON_DONE_IE		BIT(0)									 // Interrupt at the end of the transfer
#define	I2C_CON_RXRDY_IE	BIT(1)									 // Interrupt at a received byte
#define	I2C_CON_ERROR_IE	BIT(2)									 // Interrupt at a missing acknowledge
#define	I2C_CON_UNK3		BIT(3)
#define	I2C_CON_SERIAL		BIT(4)									 // Clock and data only: no start, no acknowledge and no stop condition
#define	I2C_CON_SHIFT_UP	BIT(5)									 // Shift from the first bit to the higher bits
#define	I2C_CON_UNK6		BIT(6)									 // No effect found
#define	I2C_CON_RESET		BIT(7)									 // Stops the transfer and clears STAT, the other registers keep their values
#define	I2C_CON_BITS		GENMASK(11, 8)							 // Number of the data bits in a word minus 1
#define	I2C_CON_BITS_SHIFT	8
#define	I2C_CON_UNK12		BIT(12)									 // The firmware sets it, no effect found

/* Transfer status, the software can set and clear the flags */
#define	I2C_STAT			MMIO16(0xEC12)
#define	I2C_STAT_BUSY		BIT(0)									 // Write 1 to start a transfer, 0 after its end. Write 0 does not stop a running transfer
#define	I2C_STAT_DONE		BIT(1)									 // End of the transfer, also set after a received byte and after an error
#define	I2C_STAT_RXRDY		BIT(2)									 // Data receive completed, the byte is in RXB
#define	I2C_STAT_ERROR		BIT(3)									 // No acknowledge. The unit drops the other words and sends a stop condition

/* Length of the transfer */
#define	I2C_LEN				MMIO16(0xEC14)
#define	I2C_LEN_LEN			GENMASK(5, 0)							 // Number of the words minus 1
#define	I2C_LEN_LEN_SHIFT	0

/* Receive buffer */
#define	I2C_RXB				MMIO16(0xEC16)
#define	I2C_RXB_RX			GENMASK(7, 0)							 // Received byte
#define	I2C_RXB_RX_SHIFT	0

/* Serial clock */
#define	I2C_DIV				MMIO16(0xEC18)
#define	I2C_DIV_DIV			GENMASK(5, 0)							 // One bit takes 4 * (DIV + 1) input clocks
#define	I2C_DIV_DIV_SHIFT	0


// GEA
// GPRS cipher unit
/* GPRS Identification Register */
#define	GEA_ID						MMIO16(0xEC48)
#define	GEA_ID_REV					GENMASK(7, 0)
#define	GEA_ID_REV_SHIFT			0
#define	GEA_ID_NUMBER				GENMASK(15, 8)
#define	GEA_ID_NUMBER_SHIFT			8

/* GPRS Control Register */
#define	GEA_CTRL					MMIO16(0xEC50)
#define	GEA_CTRL_INIT				BIT(0)			 // Initialization Phase Indicator, set to 1 by the MCU, reset to 0 by the GPRS block
#define	GEA_CTRL_IN_SIZE			BIT(1)			 // 0: transfers 8 bits from I_DATA to O_DATA; 1: transfers 16 bits
#define	GEA_CTRL_DIRECTION			BIT(2)			 // Selects the encoding/decoding procedure
#define	GEA_CTRL_DIRECTION_UPLINK	0x0
#define	GEA_CTRL_DIRECTION_DOWNLINK	0x4
#define	GEA_CTRL_CRC_CTRL			BIT(3)			 // CRC calculation switched on
#define	GEA_CTRL_CIPH_CTRL			BIT(4)			 // Ciphering switched on
#define	GEA_CTRL_VALID_IN			BIT(5)			 // 0: data can be written into I_DATA; 1: the MCU has written I_DATA, the content is processed
#define	GEA_CTRL_VALID_OUT			BIT(6)			 // O_DATA has a valid content, raises the interrupt GEA3_int, reset after a read of O_DATA
#define	GEA_CTRL_GEA_MODE			GENMASK(8, 7)	 // GEA Mode Selection
#define	GEA_CTRL_GEA_MODE_SHIFT		7
#define	GEA_CTRL_GEA_MODE_GEA1		0x0
#define	GEA_CTRL_GEA_MODE_GEA2		0x80
#define	GEA_CTRL_GEA_MODE_GEA3		0x100
#define	GEA_CTRL_START_KASUMI		BIT(9)			 // Starts Kasumi in stand alone operation, reset by hardware when ciphering is done, only GEA3

/* GPRS Input Data Register */
#define	GEA_I_DATA					MMIO16(0xEC52)

/* GPRS Output Data Register, a read clears the GEA3_int interrupt */
#define	GEA_O_DATA					MMIO16(0xEC54)

/* GPRS Checksum Register 0, CRC(31:16) */
#define	GEA_FCS_REG_0				MMIO16(0xEC56)

/* GPRS Checksum Register 1, CRC(15:0) */
#define	GEA_FCS_REG_1				MMIO16(0xEC58)

/* GPRS Input Key Register 0, Input Key(31:16); GEA3: INPUT_REG_00, INPUT(23:16), INPUT(31:24) */
#define	GEA_INPUT_REG_0				MMIO16(0xEC5A)

/* GPRS Input Key Register 1, Input Key(15:0); GEA3: INPUT_REG_01, INPUT(7:0), INPUT(15:8) */
#define	GEA_INPUT_REG_1				MMIO16(0xEC5C)

/* GPRS Polynom Configuration Register 0, POLYNOM(31:16); GEA3: INPUT_REG_10, INPUT(55:48), INPUT(63:56) */
#define	GEA_POLYNOM_0				MMIO16(0xEC5E)

/* GPRS Polynom Configuration Register 1, POLYNOM(15:0); GEA3: INPUT_REG_11, INPUT(39:32), INPUT(47:40) */
#define	GEA_POLYNOM_1				MMIO16(0xEC60)

/* GPRS Cipher Key Register 0, KC(55:48), KC(63:56); GEA3: KC_REG_0_L, KC(23:16), KC(31:24) */
#define	GEA_KC_REG_0				MMIO16(0xEC62)

/* GPRS Cipher Key Register 1, KC(39:32), KC(47:40); GEA3: KC_REG_0_H, KC(7:0), KC(15:8) */
#define	GEA_KC_REG_1				MMIO16(0xEC64)

/* GPRS Cipher Key Register 2, KC(23:16), KC(31:24); GEA3: KC_REG_1_L, KC(55:48), KC(63:56) */
#define	GEA_KC_REG_2				MMIO16(0xEC66)

/* GPRS Cipher Key Register 3, KC(7:0), KC(15:8); GEA3: KC_REG_1_H, KC(39:32), KC(47:40) */
#define	GEA_KC_REG_3				MMIO16(0xEC68)


// LPSA
// Logic Arranger (LPSA), 64x16-bit RAM with the logical combinations of the input signals IN0..7
#define	LPSA_RAM_BASE					0xED80
#define	LPSA_RAM_SIZE					0x80
#define	LPSA_RAM(n)						MMIO16(LPSA_RAM_BASE + ((n) * 0x2))

/* LPSA Identification Register */
#define	LPSA_ID							MMIO16(0xED08)
#define	LPSA_ID_REV						GENMASK(7, 0)
#define	LPSA_ID_REV_SHIFT				0
#define	LPSA_ID_NUMBER					GENMASK(15, 8)
#define	LPSA_ID_NUMBER_SHIFT			8

/* LPSA Control Register */
#define	LPSA_LPACON						MMIO16(0xED10)
#define	LPSA_LPACON_RAMCLKEN			BIT(0)								 // Enables Clock for Arranger RAM, 0: last value kept valid at LPAOUT0..3; 1: LPAOUT0..3 are updated with each clock cycle
#define	LPSA_LPACON_LAOUT0EN			BIT(4)								 // Enables Output LPAOUT0, 0 when disabled
#define	LPSA_LPACON_LAOUT1EN			BIT(5)								 // Enables Output LPAOUT1, 0 when disabled
#define	LPSA_LPACON_LAOUT2EN			BIT(6)								 // Enables Output LPAOUT2, 0 when disabled
#define	LPSA_LPACON_LAOUT3EN			BIT(7)								 // Enables Output LPAOUT3, 0 when disabled

/* LPSA Select Register */
#define	LPSA_LPASEL						MMIO16(0xED12)
#define	LPSA_LPASEL_IN0_SEL				GENMASK(1, 0)						 // Port Signal Selector for IN0
#define	LPSA_LPASEL_IN0_SEL_SHIFT		0
#define	LPSA_LPASEL_IN0_SEL_GPIO48		0x0
#define	LPSA_LPASEL_IN0_SEL_TOUT0		0x1
#define	LPSA_LPASEL_IN0_SEL_CC00IO		0x2
#define	LPSA_LPASEL_IN0_SEL_DSPOUT0		0x3
#define	LPSA_LPASEL_IN1_SEL				GENMASK(3, 2)						 // Port Signal Selector for IN1
#define	LPSA_LPASEL_IN1_SEL_SHIFT		2
#define	LPSA_LPASEL_IN1_SEL_GPIO47		0x0
#define	LPSA_LPASEL_IN1_SEL_TOUT1		0x4
#define	LPSA_LPASEL_IN1_SEL_CC01IO		0x8
#define	LPSA_LPASEL_IN1_SEL_DSPOUT1		0xC
#define	LPSA_LPASEL_IN2_SEL				GENMASK(5, 4)						 // Port Signal Selector for IN2
#define	LPSA_LPASEL_IN2_SEL_SHIFT		4
#define	LPSA_LPASEL_IN2_SEL_GPIO46		0x0
#define	LPSA_LPASEL_IN2_SEL_TOUT9		0x10
#define	LPSA_LPASEL_IN2_SEL_CC22IO		0x20
#define	LPSA_LPASEL_IN2_SEL_MON1		0x30
#define	LPSA_LPASEL_IN3_SEL				GENMASK(7, 6)						 // Port Signal Selector for IN3
#define	LPSA_LPASEL_IN3_SEL_SHIFT		6
#define	LPSA_LPASEL_IN3_SEL_GPIO44		0x0
#define	LPSA_LPASEL_IN3_SEL_TOUT10		0x40
#define	LPSA_LPASEL_IN3_SEL_CC23IO		0x80
#define	LPSA_LPASEL_IN3_SEL_MON2		0xC0
#define	LPSA_LPASEL_IN4_SEL				GENMASK(9, 8)						 // Port Signal Selector for IN4
#define	LPSA_LPASEL_IN4_SEL_SHIFT		8
#define	LPSA_LPASEL_IN4_SEL_GPIO50		0x0
#define	LPSA_LPASEL_IN4_SEL_RTCOUT_N	0x300
#define	LPSA_LPASEL_IN5_SEL				GENMASK(11, 10)						 // Port Signal Selector for IN5
#define	LPSA_LPASEL_IN5_SEL_SHIFT		10
#define	LPSA_LPASEL_IN5_SEL_GPIO49		0x0
#define	LPSA_LPASEL_IN5_SEL_VCXO_EN		0xC00
#define	LPSA_LPASEL_IN6_SEL				GENMASK(13, 12)						 // Port Signal Selector for IN6
#define	LPSA_LPASEL_IN6_SEL_SHIFT		12
#define	LPSA_LPASEL_IN6_SEL_RXON		0x1000
#define	LPSA_LPASEL_IN6_SEL_RSTOUT_Q	0x3000
#define	LPSA_LPASEL_IN7_SEL				GENMASK(15, 14)						 // Port Signal Selector for IN7
#define	LPSA_LPASEL_IN7_SEL_SHIFT		14
#define	LPSA_LPASEL_IN7_SEL_TXON		0x4000


// AFC
// Automatic frequency correction
/* AFC Identification Register */
#define	AFC_ID					MMIO16(0xEF08)
#define	AFC_ID_REV				GENMASK(7, 0)
#define	AFC_ID_REV_SHIFT		0
#define	AFC_ID_NUMBER			GENMASK(15, 8)
#define	AFC_ID_NUMBER_SHIFT		8

/* AFC Reference Value Register */
#define	AFC_AFCVAL				MMIO16(0xEF0A)
#define	AFC_AFCVAL_AFC			GENMASK(14, 0)	 // Number of high pulses, bits 14:4 per 2048 clock cycles in standard 11-bit applications with bits 3:0 = 0
#define	AFC_AFCVAL_AFC_SHIFT	0
#define	AFC_AFCVAL_ENAFC		BIT(15)			 // AFC Enable, 0: data transmission disabled, AFC pin is in tristate; 1: data transmission enabled


// CGU
// Clock generation unit
/* Module identification */
#define	CGU_ID							MMIO16(0xEFC8)
#define	CGU_ID_REV						GENMASK(7, 0)
#define	CGU_ID_REV_SHIFT				0
#define	CGU_ID_NUMBER					GENMASK(15, 8)
#define	CGU_ID_NUMBER_SHIFT				8

/* Core clock */
#define	CGU_CORE_CLK					MMIO16(0xEFD0)
#define	CGU_CORE_CLK_PLL_ENABLE			BIT(0)			 // Enable the PLL
#define	CGU_CORE_CLK_DSP_PLL			BIT(1)			 // Clock the DSP from the PLL
#define	CGU_CORE_CLK_DIV				GENMASK(10, 8)	 // Divider
#define	CGU_CORE_CLK_DIV_SHIFT			8
#define	CGU_CORE_CLK_DIV_DIV1			0x0
#define	CGU_CORE_CLK_DIV_DIV2			0x100
#define	CGU_CORE_CLK_MODULE_CLK			BIT(15)			 // Clock of the modules outside the DSP and input of the PLL
#define	CGU_CORE_CLK_MODULE_CLK_DIV2	0x0
#define	CGU_CORE_CLK_MODULE_CLK_DIV1	0x8000

/* Clock requests */
#define	CGU_CLK_REQ						MMIO16(0xEFD4)
#define	CGU_CLK_REQ_AFE					BIT(0)			 // Request of the clock of the voice front end
#define	CGU_CLK_REQ_BASEBAND			BIT(1)			 // Request of the clock of the baseband receiver
#define	CGU_CLK_REQ_DSP					BIT(2)			 // Request of the DSP clock

/* Clock status */
#define	CGU_CLK_STAT					MMIO16(0xEFD8)
#define	CGU_CLK_STAT_AFE				BIT(0)			 // The clock of the voice front end is requested
#define	CGU_CLK_STAT_BASEBAND			BIT(1)			 // The clock of the baseband receiver is requested
#define	CGU_CLK_STAT_DSP				BIT(2)			 // The DSP clock is requested

/* Module clocks */
#define	CGU_MOD_CLK						MMIO16(0xEFDA)
#define	CGU_MOD_CLK_ASC0				GENMASK(1, 0)	 // Clock of the ASC0
#define	CGU_MOD_CLK_ASC0_SHIFT			0
#define	CGU_MOD_CLK_ASC0_DIV2			0x0
#define	CGU_MOD_CLK_ASC0_DIV1			0x1
#define	CGU_MOD_CLK_SSC					GENMASK(5, 4)	 // Clock of the SSC
#define	CGU_MOD_CLK_SSC_SHIFT			4
#define	CGU_MOD_CLK_SSC_DIV2			0x0
#define	CGU_MOD_CLK_SSC_DIV1_01			0x10
#define	CGU_MOD_CLK_SSC_DIV1_10			0x20
#define	CGU_MOD_CLK_SSC_DIV1_11			0x30
#define	CGU_MOD_CLK_CAPCOM				GENMASK(7, 6)	 // Clock of the CAPCOM1 and the CAPCOM2
#define	CGU_MOD_CLK_CAPCOM_SHIFT		6
#define	CGU_MOD_CLK_CAPCOM_DIV4			0x0
#define	CGU_MOD_CLK_CAPCOM_DIV2			0x40
#define	CGU_MOD_CLK_CAPCOM_DIV1_10		0x80
#define	CGU_MOD_CLK_CAPCOM_DIV1_11		0xC0
#define	CGU_MOD_CLK_GPT					BIT(9)			 // Clock of the GPT
#define	CGU_MOD_CLK_GPT_DIV4			0x0
#define	CGU_MOD_CLK_GPT_DIV1			0x200

/* DSP control */
#define	CGU_DSP_CTRL					MMIO16(0xEFE0)
#define	CGU_DSP_CTRL_RESET				BIT(0)			 // DSP reset
#define	CGU_DSP_CTRL_DIV2				BIT(15)			 // Divide the clock of the DSP core by 2 and the clock of the DSP modules by 1.5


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
