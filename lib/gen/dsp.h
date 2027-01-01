#pragma once

#ifdef C167
#include "c167_dsp.h" // IWYU pragma: export
#endif

#ifdef PMB7850
#include "pmb7850_dsp.h" // IWYU pragma: export
#endif

#ifdef PMB7860
#include "pmb7860_dsp.h" // IWYU pragma: export
#endif

#ifdef PMB7870
#include "pmb7870_dsp.h" // IWYU pragma: export
#endif

#ifdef PMB7880
#include "pmb7880_dsp.h" // IWYU pragma: export
#endif

#ifdef PMB78XX
#include "pmb78xx_dsp.h" // IWYU pragma: export
#endif

#ifdef SUPER10
#include "super10_dsp.h" // IWYU pragma: export
#endif

// TeakLite peripheral registers
/* Interrupt 0 flag register (read-only, modified by hardware) */
#define	TEAK_INT_FINT0						(TEAK_INT_BASE + 0x00)
/* MCU interrupt 0 */
#define	TEAK_INT_FINT0_MCU0					0x0001
#define	TEAK_INT_FINT0_MCU0_SHIFT			0
/* MCU interrupt 1 */
#define	TEAK_INT_FINT0_MCU1					0x0002
#define	TEAK_INT_FINT0_MCU1_SHIFT			1
/* MCU interrupt 2 */
#define	TEAK_INT_FINT0_MCU2					0x0004
#define	TEAK_INT_FINT0_MCU2_SHIFT			2
/* Transmit start signal */
#define	TEAK_INT_FINT0_TXSTART				0x0020
#define	TEAK_INT_FINT0_TXSTART_SHIFT		5
/* Equalizer window start */
#define	TEAK_INT_FINT0_EQSTART				0x0040
#define	TEAK_INT_FINT0_EQSTART_SHIFT		6
/* Frequency-correction window start */
#define	TEAK_INT_FINT0_FCSTART				0x0080
#define	TEAK_INT_FINT0_FCSTART_SHIFT		7
/* Monitor window start */
#define	TEAK_INT_FINT0_MONSTART				0x0100
#define	TEAK_INT_FINT0_MONSTART_SHIFT		8
/* Synchronization window start */
#define	TEAK_INT_FINT0_SCSTART				0x0200
#define	TEAK_INT_FINT0_SCSTART_SHIFT		9
/* Transmit stop signal */
#define	TEAK_INT_FINT0_TXSTOP				0x0400
#define	TEAK_INT_FINT0_TXSTOP_SHIFT			10
/* Equalizer window stop */
#define	TEAK_INT_FINT0_EQSTOP				0x0800
#define	TEAK_INT_FINT0_EQSTOP_SHIFT			11
/* Frequency-correction window stop */
#define	TEAK_INT_FINT0_FCSTOP				0x1000
#define	TEAK_INT_FINT0_FCSTOP_SHIFT			12
/* I2S transmit interrupt */
#define	TEAK_INT_FINT0_I2STX				0x4000
#define	TEAK_INT_FINT0_I2STX_SHIFT			14
/* Interrupt 0 enable register */
#define	TEAK_INT_EINT0						(TEAK_INT_BASE + 0x01)
/* MCU interrupt 0 enable */
#define	TEAK_INT_EINT0_MCU0					0x0001
#define	TEAK_INT_EINT0_MCU0_SHIFT			0
/* MCU interrupt 1 enable */
#define	TEAK_INT_EINT0_MCU1					0x0002
#define	TEAK_INT_EINT0_MCU1_SHIFT			1
/* MCU interrupt 2 enable */
#define	TEAK_INT_EINT0_MCU2					0x0004
#define	TEAK_INT_EINT0_MCU2_SHIFT			2
/* Transmit start signal enable */
#define	TEAK_INT_EINT0_TXSTART				0x0020
#define	TEAK_INT_EINT0_TXSTART_SHIFT		5
/* Equalizer window start enable */
#define	TEAK_INT_EINT0_EQSTART				0x0040
#define	TEAK_INT_EINT0_EQSTART_SHIFT		6
/* Frequency-correction window start enable */
#define	TEAK_INT_EINT0_FCSTART				0x0080
#define	TEAK_INT_EINT0_FCSTART_SHIFT		7
/* Monitor window start enable */
#define	TEAK_INT_EINT0_MONSTART				0x0100
#define	TEAK_INT_EINT0_MONSTART_SHIFT		8
/* Synchronization window start enable */
#define	TEAK_INT_EINT0_SCSTART				0x0200
#define	TEAK_INT_EINT0_SCSTART_SHIFT		9
/* Transmit stop signal enable */
#define	TEAK_INT_EINT0_TXSTOP				0x0400
#define	TEAK_INT_EINT0_TXSTOP_SHIFT			10
/* Equalizer window stop enable */
#define	TEAK_INT_EINT0_EQSTOP				0x0800
#define	TEAK_INT_EINT0_EQSTOP_SHIFT			11
/* Frequency-correction window stop enable */
#define	TEAK_INT_EINT0_FCSTOP				0x1000
#define	TEAK_INT_EINT0_FCSTOP_SHIFT			12
/* I2S transmit interrupt enable */
#define	TEAK_INT_EINT0_I2STX				0x4000
#define	TEAK_INT_EINT0_I2STX_SHIFT			14
/* Interrupt 0 reset register (write-only) */
#define	TEAK_INT_RINT0						(TEAK_INT_BASE + 0x02)
/* MCU interrupt 0 reset */
#define	TEAK_INT_RINT0_MCU0					0x0001
#define	TEAK_INT_RINT0_MCU0_SHIFT			0
/* MCU interrupt 1 reset */
#define	TEAK_INT_RINT0_MCU1					0x0002
#define	TEAK_INT_RINT0_MCU1_SHIFT			1
/* MCU interrupt 2 reset */
#define	TEAK_INT_RINT0_MCU2					0x0004
#define	TEAK_INT_RINT0_MCU2_SHIFT			2
/* Transmit start signal reset */
#define	TEAK_INT_RINT0_TXSTART				0x0020
#define	TEAK_INT_RINT0_TXSTART_SHIFT		5
/* Equalizer window start reset */
#define	TEAK_INT_RINT0_EQSTART				0x0040
#define	TEAK_INT_RINT0_EQSTART_SHIFT		6
/* Frequency-correction window start reset */
#define	TEAK_INT_RINT0_FCSTART				0x0080
#define	TEAK_INT_RINT0_FCSTART_SHIFT		7
/* Monitor window start reset */
#define	TEAK_INT_RINT0_MONSTART				0x0100
#define	TEAK_INT_RINT0_MONSTART_SHIFT		8
/* Synchronization window start reset */
#define	TEAK_INT_RINT0_SCSTART				0x0200
#define	TEAK_INT_RINT0_SCSTART_SHIFT		9
/* Transmit stop signal reset */
#define	TEAK_INT_RINT0_TXSTOP				0x0400
#define	TEAK_INT_RINT0_TXSTOP_SHIFT			10
/* Equalizer window stop reset */
#define	TEAK_INT_RINT0_EQSTOP				0x0800
#define	TEAK_INT_RINT0_EQSTOP_SHIFT			11
/* Frequency-correction window stop reset */
#define	TEAK_INT_RINT0_FCSTOP				0x1000
#define	TEAK_INT_RINT0_FCSTOP_SHIFT			12
/* I2S transmit interrupt reset */
#define	TEAK_INT_RINT0_I2STX				0x4000
#define	TEAK_INT_RINT0_I2STX_SHIFT			14
/* Interrupt 0 set register (write-only) */
#define	TEAK_INT_SINT0						(TEAK_INT_BASE + 0x03)
/* MCU interrupt 0 set */
#define	TEAK_INT_SINT0_MCU0					0x0001
#define	TEAK_INT_SINT0_MCU0_SHIFT			0
/* MCU interrupt 1 set */
#define	TEAK_INT_SINT0_MCU1					0x0002
#define	TEAK_INT_SINT0_MCU1_SHIFT			1
/* MCU interrupt 2 set */
#define	TEAK_INT_SINT0_MCU2					0x0004
#define	TEAK_INT_SINT0_MCU2_SHIFT			2
/* Transmit start signal set */
#define	TEAK_INT_SINT0_TXSTART				0x0020
#define	TEAK_INT_SINT0_TXSTART_SHIFT		5
/* Equalizer window start set */
#define	TEAK_INT_SINT0_EQSTART				0x0040
#define	TEAK_INT_SINT0_EQSTART_SHIFT		6
/* Frequency-correction window start set */
#define	TEAK_INT_SINT0_FCSTART				0x0080
#define	TEAK_INT_SINT0_FCSTART_SHIFT		7
/* Monitor window start set */
#define	TEAK_INT_SINT0_MONSTART				0x0100
#define	TEAK_INT_SINT0_MONSTART_SHIFT		8
/* Synchronization window start set */
#define	TEAK_INT_SINT0_SCSTART				0x0200
#define	TEAK_INT_SINT0_SCSTART_SHIFT		9
/* Transmit stop signal set */
#define	TEAK_INT_SINT0_TXSTOP				0x0400
#define	TEAK_INT_SINT0_TXSTOP_SHIFT			10
/* Equalizer window stop set */
#define	TEAK_INT_SINT0_EQSTOP				0x0800
#define	TEAK_INT_SINT0_EQSTOP_SHIFT			11
/* Frequency-correction window stop set */
#define	TEAK_INT_SINT0_FCSTOP				0x1000
#define	TEAK_INT_SINT0_FCSTOP_SHIFT			12
/* I2S transmit interrupt set */
#define	TEAK_INT_SINT0_I2STX				0x4000
#define	TEAK_INT_SINT0_I2STX_SHIFT			14
/* Interrupt 1 flag register (read-only, modified by hardware) */
#define	TEAK_INT_FINT1						(TEAK_INT_BASE + 0x04)
/* MCU interrupt 3 */
#define	TEAK_INT_FINT1_MCU3					0x0001
#define	TEAK_INT_FINT1_MCU3_SHIFT			0
/* Voice sample */
#define	TEAK_INT_FINT1_AFE					0x0002
#define	TEAK_INT_FINT1_AFE_SHIFT			1
/* Cipher interrupt */
#define	TEAK_INT_FINT1_CIPH					0x0004
#define	TEAK_INT_FINT1_CIPH_SHIFT			2
/* Modulator interrupt */
#define	TEAK_INT_FINT1_MODU					0x0008
#define	TEAK_INT_FINT1_MODU_SHIFT			3
/* Event 14 of the GSM timer */
#define	TEAK_INT_FINT1_TPU14				0x0010
#define	TEAK_INT_FINT1_TPU14_SHIFT			4
/* Timer 1 compare 0 interrupt */
#define	TEAK_INT_FINT1_TMR10				0x0020
#define	TEAK_INT_FINT1_TMR10_SHIFT			5
/* Timer 1 compare 1 interrupt */
#define	TEAK_INT_FINT1_TMR11				0x0040
#define	TEAK_INT_FINT1_TMR11_SHIFT			6
/* Timer 2 interrupt */
#define	TEAK_INT_FINT1_TMR2					0x0080
#define	TEAK_INT_FINT1_TMR2_SHIFT			7
/* Event 15 of the GSM timer */
#define	TEAK_INT_FINT1_TPU15				0x0200
#define	TEAK_INT_FINT1_TPU15_SHIFT			9
/* Interrupt 1 enable register */
#define	TEAK_INT_EINT1						(TEAK_INT_BASE + 0x05)
/* MCU interrupt 3 enable */
#define	TEAK_INT_EINT1_MCU3					0x0001
#define	TEAK_INT_EINT1_MCU3_SHIFT			0
/* Voice sample enable */
#define	TEAK_INT_EINT1_AFE					0x0002
#define	TEAK_INT_EINT1_AFE_SHIFT			1
/* Cipher interrupt enable */
#define	TEAK_INT_EINT1_CIPH					0x0004
#define	TEAK_INT_EINT1_CIPH_SHIFT			2
/* Modulator interrupt enable */
#define	TEAK_INT_EINT1_MODU					0x0008
#define	TEAK_INT_EINT1_MODU_SHIFT			3
/* Event 14 of the GSM timer enable */
#define	TEAK_INT_EINT1_TPU14				0x0010
#define	TEAK_INT_EINT1_TPU14_SHIFT			4
/* Timer 1 compare 0 interrupt enable */
#define	TEAK_INT_EINT1_TMR10				0x0020
#define	TEAK_INT_EINT1_TMR10_SHIFT			5
/* Timer 1 compare 1 interrupt enable */
#define	TEAK_INT_EINT1_TMR11				0x0040
#define	TEAK_INT_EINT1_TMR11_SHIFT			6
/* Timer 2 interrupt enable */
#define	TEAK_INT_EINT1_TMR2					0x0080
#define	TEAK_INT_EINT1_TMR2_SHIFT			7
/* Event 15 of the GSM timer enable */
#define	TEAK_INT_EINT1_TPU15				0x0200
#define	TEAK_INT_EINT1_TPU15_SHIFT			9
/* Interrupt 1 reset register (write-only) */
#define	TEAK_INT_RINT1						(TEAK_INT_BASE + 0x06)
/* MCU interrupt 3 reset */
#define	TEAK_INT_RINT1_MCU3					0x0001
#define	TEAK_INT_RINT1_MCU3_SHIFT			0
/* Voice sample reset */
#define	TEAK_INT_RINT1_AFE					0x0002
#define	TEAK_INT_RINT1_AFE_SHIFT			1
/* Cipher interrupt reset */
#define	TEAK_INT_RINT1_CIPH					0x0004
#define	TEAK_INT_RINT1_CIPH_SHIFT			2
/* Modulator interrupt reset */
#define	TEAK_INT_RINT1_MODU					0x0008
#define	TEAK_INT_RINT1_MODU_SHIFT			3
/* Event 14 of the GSM timer reset */
#define	TEAK_INT_RINT1_TPU14				0x0010
#define	TEAK_INT_RINT1_TPU14_SHIFT			4
/* Timer 1 compare 0 interrupt reset */
#define	TEAK_INT_RINT1_TMR10				0x0020
#define	TEAK_INT_RINT1_TMR10_SHIFT			5
/* Timer 1 compare 1 interrupt reset */
#define	TEAK_INT_RINT1_TMR11				0x0040
#define	TEAK_INT_RINT1_TMR11_SHIFT			6
/* Timer 2 interrupt reset */
#define	TEAK_INT_RINT1_TMR2					0x0080
#define	TEAK_INT_RINT1_TMR2_SHIFT			7
/* Event 15 of the GSM timer reset */
#define	TEAK_INT_RINT1_TPU15				0x0200
#define	TEAK_INT_RINT1_TPU15_SHIFT			9
/* Interrupt 1 set register (write-only) */
#define	TEAK_INT_SINT1						(TEAK_INT_BASE + 0x07)
/* MCU interrupt 3 set */
#define	TEAK_INT_SINT1_MCU3					0x0001
#define	TEAK_INT_SINT1_MCU3_SHIFT			0
/* Voice sample set */
#define	TEAK_INT_SINT1_AFE					0x0002
#define	TEAK_INT_SINT1_AFE_SHIFT			1
/* Cipher interrupt set */
#define	TEAK_INT_SINT1_CIPH					0x0004
#define	TEAK_INT_SINT1_CIPH_SHIFT			2
/* Modulator interrupt set */
#define	TEAK_INT_SINT1_MODU					0x0008
#define	TEAK_INT_SINT1_MODU_SHIFT			3
/* Event 14 of the GSM timer set */
#define	TEAK_INT_SINT1_TPU14				0x0010
#define	TEAK_INT_SINT1_TPU14_SHIFT			4
/* Timer 1 compare 0 interrupt set */
#define	TEAK_INT_SINT1_TMR10				0x0020
#define	TEAK_INT_SINT1_TMR10_SHIFT			5
/* Timer 1 compare 1 interrupt set */
#define	TEAK_INT_SINT1_TMR11				0x0040
#define	TEAK_INT_SINT1_TMR11_SHIFT			6
/* Timer 2 interrupt set */
#define	TEAK_INT_SINT1_TMR2					0x0080
#define	TEAK_INT_SINT1_TMR2_SHIFT			7
/* Event 15 of the GSM timer set */
#define	TEAK_INT_SINT1_TPU15				0x0200
#define	TEAK_INT_SINT1_TPU15_SHIFT			9
/* Interrupt 2 flag register (read-only, modified by hardware) */
#define	TEAK_INT_FINT2						(TEAK_INT_BASE + 0x08)
/* Equalizer buffer position */
#define	TEAK_INT_FINT2_EQPOS				0x0001
#define	TEAK_INT_FINT2_EQPOS_SHIFT			0
/* Frequency-correction buffer position */
#define	TEAK_INT_FINT2_FCPOS				0x0002
#define	TEAK_INT_FINT2_FCPOS_SHIFT			1
/* Synchronization buffer full */
#define	TEAK_INT_FINT2_SCFULL				0x0008
#define	TEAK_INT_FINT2_SCFULL_SHIFT			3
/* Equalizer samples complete */
#define	TEAK_INT_FINT2_EQDONE				0x0010
#define	TEAK_INT_FINT2_EQDONE_SHIFT			4
/* Frequency-correction samples complete */
#define	TEAK_INT_FINT2_FCDONE				0x0020
#define	TEAK_INT_FINT2_FCDONE_SHIFT			5
/* Activity of the transmit line of the ASC0, first event */
#define	TEAK_INT_FINT2_ASC0A				0x0040
#define	TEAK_INT_FINT2_ASC0A_SHIFT			6
/* Activity of the transmit line of the ASC0, second event */
#define	TEAK_INT_FINT2_ASC0B				0x0200
#define	TEAK_INT_FINT2_ASC0B_SHIFT			9
/* Monitor samples complete */
#define	TEAK_INT_FINT2_MONDONE				0x2000
#define	TEAK_INT_FINT2_MONDONE_SHIFT		13
/* Monitor samples of the event 5 complete */
#define	TEAK_INT_FINT2_MON2DONE				0x4000
#define	TEAK_INT_FINT2_MON2DONE_SHIFT		14
/* Interrupt 2 enable register */
#define	TEAK_INT_EINT2						(TEAK_INT_BASE + 0x09)
/* Equalizer buffer position enable */
#define	TEAK_INT_EINT2_EQPOS				0x0001
#define	TEAK_INT_EINT2_EQPOS_SHIFT			0
/* Frequency-correction buffer position enable */
#define	TEAK_INT_EINT2_FCPOS				0x0002
#define	TEAK_INT_EINT2_FCPOS_SHIFT			1
/* Synchronization buffer full enable */
#define	TEAK_INT_EINT2_SCFULL				0x0008
#define	TEAK_INT_EINT2_SCFULL_SHIFT			3
/* Equalizer samples complete enable */
#define	TEAK_INT_EINT2_EQDONE				0x0010
#define	TEAK_INT_EINT2_EQDONE_SHIFT			4
/* Frequency-correction samples complete enable */
#define	TEAK_INT_EINT2_FCDONE				0x0020
#define	TEAK_INT_EINT2_FCDONE_SHIFT			5
/* Activity of the transmit line of the ASC0, first event enable */
#define	TEAK_INT_EINT2_ASC0A				0x0040
#define	TEAK_INT_EINT2_ASC0A_SHIFT			6
/* Activity of the transmit line of the ASC0, second event enable */
#define	TEAK_INT_EINT2_ASC0B				0x0200
#define	TEAK_INT_EINT2_ASC0B_SHIFT			9
/* Monitor samples complete enable */
#define	TEAK_INT_EINT2_MONDONE				0x2000
#define	TEAK_INT_EINT2_MONDONE_SHIFT		13
/* Monitor samples of the event 5 complete enable */
#define	TEAK_INT_EINT2_MON2DONE				0x4000
#define	TEAK_INT_EINT2_MON2DONE_SHIFT		14
/* Interrupt 2 reset register (write-only) */
#define	TEAK_INT_RINT2						(TEAK_INT_BASE + 0x0A)
/* Equalizer buffer position reset */
#define	TEAK_INT_RINT2_EQPOS				0x0001
#define	TEAK_INT_RINT2_EQPOS_SHIFT			0
/* Frequency-correction buffer position reset */
#define	TEAK_INT_RINT2_FCPOS				0x0002
#define	TEAK_INT_RINT2_FCPOS_SHIFT			1
/* Synchronization buffer full reset */
#define	TEAK_INT_RINT2_SCFULL				0x0008
#define	TEAK_INT_RINT2_SCFULL_SHIFT			3
/* Equalizer samples complete reset */
#define	TEAK_INT_RINT2_EQDONE				0x0010
#define	TEAK_INT_RINT2_EQDONE_SHIFT			4
/* Frequency-correction samples complete reset */
#define	TEAK_INT_RINT2_FCDONE				0x0020
#define	TEAK_INT_RINT2_FCDONE_SHIFT			5
/* Activity of the transmit line of the ASC0, first event reset */
#define	TEAK_INT_RINT2_ASC0A				0x0040
#define	TEAK_INT_RINT2_ASC0A_SHIFT			6
/* Activity of the transmit line of the ASC0, second event reset */
#define	TEAK_INT_RINT2_ASC0B				0x0200
#define	TEAK_INT_RINT2_ASC0B_SHIFT			9
/* Monitor samples complete reset */
#define	TEAK_INT_RINT2_MONDONE				0x2000
#define	TEAK_INT_RINT2_MONDONE_SHIFT		13
/* Monitor samples of the event 5 complete reset */
#define	TEAK_INT_RINT2_MON2DONE				0x4000
#define	TEAK_INT_RINT2_MON2DONE_SHIFT		14
/* Interrupt 2 set register (write-only) */
#define	TEAK_INT_SINT2						(TEAK_INT_BASE + 0x0B)
/* Equalizer buffer position set */
#define	TEAK_INT_SINT2_EQPOS				0x0001
#define	TEAK_INT_SINT2_EQPOS_SHIFT			0
/* Frequency-correction buffer position set */
#define	TEAK_INT_SINT2_FCPOS				0x0002
#define	TEAK_INT_SINT2_FCPOS_SHIFT			1
/* Synchronization buffer full set */
#define	TEAK_INT_SINT2_SCFULL				0x0008
#define	TEAK_INT_SINT2_SCFULL_SHIFT			3
/* Equalizer samples complete set */
#define	TEAK_INT_SINT2_EQDONE				0x0010
#define	TEAK_INT_SINT2_EQDONE_SHIFT			4
/* Frequency-correction samples complete set */
#define	TEAK_INT_SINT2_FCDONE				0x0020
#define	TEAK_INT_SINT2_FCDONE_SHIFT			5
/* Activity of the transmit line of the ASC0, first event set */
#define	TEAK_INT_SINT2_ASC0A				0x0040
#define	TEAK_INT_SINT2_ASC0A_SHIFT			6
/* Activity of the transmit line of the ASC0, second event set */
#define	TEAK_INT_SINT2_ASC0B				0x0200
#define	TEAK_INT_SINT2_ASC0B_SHIFT			9
/* Monitor samples complete set */
#define	TEAK_INT_SINT2_MONDONE				0x2000
#define	TEAK_INT_SINT2_MONDONE_SHIFT		13
/* Monitor samples of the event 5 complete set */
#define	TEAK_INT_SINT2_MON2DONE				0x4000
#define	TEAK_INT_SINT2_MON2DONE_SHIFT		14
/* DSP-to-MCU interrupt register, a write of 1 inverts the bit */
#define	TEAK_INT_TOMCU						(TEAK_INT_BASE + 0x0C)
/* MCU interrupt line 0 request */
#define	TEAK_INT_TOMCU_TOMCU0				0x0001
#define	TEAK_INT_TOMCU_TOMCU0_SHIFT			0
/* MCU interrupt line 1 request */
#define	TEAK_INT_TOMCU_TOMCU1				0x0002
#define	TEAK_INT_TOMCU_TOMCU1_SHIFT			1
/* MCU interrupt line 2 request */
#define	TEAK_INT_TOMCU_TOMCU2				0x0004
#define	TEAK_INT_TOMCU_TOMCU2_SHIFT			2
/* Status and control register */
#define	TEAK_CIPH_CSTAT						(TEAK_CIPH_BASE + 0x00)
/* Cipher unit active and start */
#define	TEAK_CIPH_CSTAT_CACT				0x0001
#define	TEAK_CIPH_CSTAT_CACT_SHIFT			0
/* A52 algorithm select */
#define	TEAK_CIPH_CSTAT_A52					0x0002
#define	TEAK_CIPH_CSTAT_A52_SHIFT			1
/* Key word 0 */
#define	TEAK_CIPH_KEY0						(TEAK_CIPH_BASE + 0x01)
/* Cipher key bits 15:0 */
#define	TEAK_CIPH_KEY0_VALUE				0xFFFF
#define	TEAK_CIPH_KEY0_VALUE_SHIFT			0
/* Key word 1 */
#define	TEAK_CIPH_KEY1						(TEAK_CIPH_BASE + 0x02)
/* Cipher key bits 31:16 */
#define	TEAK_CIPH_KEY1_VALUE				0xFFFF
#define	TEAK_CIPH_KEY1_VALUE_SHIFT			0
/* Key word 2 */
#define	TEAK_CIPH_KEY2						(TEAK_CIPH_BASE + 0x03)
/* Cipher key bits 47:32 */
#define	TEAK_CIPH_KEY2_VALUE				0xFFFF
#define	TEAK_CIPH_KEY2_VALUE_SHIFT			0
/* Key word 3 */
#define	TEAK_CIPH_KEY3						(TEAK_CIPH_BASE + 0x04)
/* Cipher key bits 63:48 */
#define	TEAK_CIPH_KEY3_VALUE				0xFFFF
#define	TEAK_CIPH_KEY3_VALUE_SHIFT			0
/* A51/A52 T modulo 26 */
#define	TEAK_CIPH_TMOD26					(TEAK_CIPH_BASE + 0x05)
/* TDMA frame number modulo 26 */
#define	TEAK_CIPH_TMOD26_T26N				0x001F
#define	TEAK_CIPH_TMOD26_T26N_SHIFT			0
/* A51/A52 T modulo 51 */
#define	TEAK_CIPH_TMOD51					(TEAK_CIPH_BASE + 0x06)
/* TDMA frame number modulo 51 */
#define	TEAK_CIPH_TMOD51_T51N				0x003F
#define	TEAK_CIPH_TMOD51_T51N_SHIFT			0
/* A51/A52 superframe number */
#define	TEAK_CIPH_SFNUM						(TEAK_CIPH_BASE + 0x07)
/* Superframe number within a hyperframe */
#define	TEAK_CIPH_SFNUM_SFN					0x07FF
#define	TEAK_CIPH_SFNUM_SFN_SHIFT			0
/* Control register */
#define	TEAK_TMR1_CTRL						(TEAK_TMR1_BASE + 0x00)
/* Timer clock enable */
#define	TEAK_TMR1_CTRL_DT1ENA				0x0001
#define	TEAK_TMR1_CTRL_DT1ENA_SHIFT			0
/* Restart timer from zero */
#define	TEAK_TMR1_CTRL_RESTART				0x0002
#define	TEAK_TMR1_CTRL_RESTART_SHIFT		1
/* Timer active status */
#define	TEAK_TMR1_CTRL_DT1ACT				0x0004
#define	TEAK_TMR1_CTRL_DT1ACT_SHIFT			2
/* Counter register (read-only) */
#define	TEAK_TMR1_CNT						(TEAK_TMR1_BASE + 0x01)
/* Current counter value */
#define	TEAK_TMR1_CNT_T1CNT					0x0FFF
#define	TEAK_TMR1_CNT_T1CNT_SHIFT			0
/* Interrupt compare register 0 */
#define	TEAK_TMR1_INT0						(TEAK_TMR1_BASE + 0x02)
/* Interrupt compare value 0 */
#define	TEAK_TMR1_INT0_T1INT0				0x0FFF
#define	TEAK_TMR1_INT0_T1INT0_SHIFT			0
/* Interrupt compare register 1 */
#define	TEAK_TMR1_INT1						(TEAK_TMR1_BASE + 0x03)
/* Interrupt compare value 1 */
#define	TEAK_TMR1_INT1_T1INT1				0x0FFF
#define	TEAK_TMR1_INT1_T1INT1_SHIFT			0
/* Control register */
#define	TEAK_TMR2_CTRL						(TEAK_TMR2_BASE + 0x00)
/* Timer active and clock enable */
#define	TEAK_TMR2_CTRL_DT2ACT				0x0001
#define	TEAK_TMR2_CTRL_DT2ACT_SHIFT			0
/* Counter register */
#define	TEAK_TMR2_CNT						(TEAK_TMR2_BASE + 0x01)
/* Counter and start value */
#define	TEAK_TMR2_CNT_T2CNT					0xFFFF
#define	TEAK_TMR2_CNT_T2CNT_SHIFT			0
/* Maximum register */
#define	TEAK_TMR2_MAX						(TEAK_TMR2_BASE + 0x02)
/* Interrupt and wrap-around value */
#define	TEAK_TMR2_MAX_T2MAX					0xFFFF
#define	TEAK_TMR2_MAX_T2MAX_SHIFT			0
/* Control register */
#define	TEAK_ACS_CTRL						(TEAK_ACS_BASE + 0x00)
/* Enable the unit */
#define	TEAK_ACS_CTRL_ENABLE				0x0001
#define	TEAK_ACS_CTRL_ENABLE_SHIFT			0
/* ext2 collects the decisions, two bits for each step, and a write of ext2 also sets METRIC_B */
#define	TEAK_ACS_CTRL_DECISIONS				0x0002
#define	TEAK_ACS_CTRL_DECISIONS_SHIFT		1
/* Next path metric A, the same register as a write of ext0 */
#define	TEAK_ACS_IN0						(TEAK_ACS_BASE + 0x01)
/* Next path metric B, the same register as a write of ext1 */
#define	TEAK_ACS_IN1						(TEAK_ACS_BASE + 0x02)
/* Branch metric of path A, the same register as a write of ext2 */
#define	TEAK_ACS_IN2						(TEAK_ACS_BASE + 0x03)
/* Common branch metric, the same register as a write of ext3 */
#define	TEAK_ACS_IN3						(TEAK_ACS_BASE + 0x04)
/* Start value of ext2 (write-only) */
#define	TEAK_ACS_OUT2_INIT					(TEAK_ACS_BASE + 0x08)
/* Start value of ext3 (write-only) */
#define	TEAK_ACS_OUT3_INIT					(TEAK_ACS_BASE + 0x09)
/* Branch metric of path B */
#define	TEAK_ACS_METRIC_B					(TEAK_ACS_BASE + 0x0A)
/* Current path metric A */
#define	TEAK_ACS_PATH_A						(TEAK_ACS_BASE + 0x0B)
/* Current path metric B */
#define	TEAK_ACS_PATH_B						(TEAK_ACS_BASE + 0x0C)
/* Control register */
#define	TEAK_MOD_CTRL						(TEAK_MOD_BASE + 0x00)
/* Swap I and Q outputs */
#define	TEAK_MOD_CTRL_IQSWAP				0x0001
#define	TEAK_MOD_CTRL_IQSWAP_SHIFT			0
/* Software modulator clock enable */
#define	TEAK_MOD_CTRL_MSWACT				0x0100
#define	TEAK_MOD_CTRL_MSWACT_SHIFT			8
/* Status register (read-only) */
#define	TEAK_MOD_STAT						(TEAK_MOD_BASE + 0x01)
/* Modulator active status */
#define	TEAK_MOD_STAT_MSTAT					0x0001
#define	TEAK_MOD_STAT_MSTAT_SHIFT			0
/* Interrupt address */
#define	TEAK_MOD_INT_ADDR					(TEAK_MOD_BASE + 0x02)
/* Dual-port RAM interrupt address */
#define	TEAK_MOD_INT_ADDR_MINT_ADDR			0x01FF
#define	TEAK_MOD_INT_ADDR_MINT_ADDR_SHIFT	0
/* I offset correction register */
#define	TEAK_MOD_OCI						(TEAK_MOD_BASE + 0x03)
/* Signed I offset correction value */
#define	TEAK_MOD_OCI_VALUE					0x07FF
#define	TEAK_MOD_OCI_VALUE_SHIFT			0
/* Q offset correction register */
#define	TEAK_MOD_OCQ						(TEAK_MOD_BASE + 0x04)
/* Signed Q offset correction value */
#define	TEAK_MOD_OCQ_VALUE					0x07FF
#define	TEAK_MOD_OCQ_VALUE_SHIFT			0
/* I amplitude correction register */
#define	TEAK_MOD_ACI						(TEAK_MOD_BASE + 0x05)
/* I amplitude correction value */
#define	TEAK_MOD_ACI_VALUE					0x007F
#define	TEAK_MOD_ACI_VALUE_SHIFT			0
/* Q amplitude correction register */
#define	TEAK_MOD_ACQ						(TEAK_MOD_BASE + 0x06)
/* Q amplitude correction value */
#define	TEAK_MOD_ACQ_VALUE					0x007F
#define	TEAK_MOD_ACQ_VALUE_SHIFT			0
/* Frequency correction register */
#define	TEAK_MOD_FC							(TEAK_MOD_BASE + 0x07)
/* Signed GMSK frequency correction value */
#define	TEAK_MOD_FC_VALUE					0x0FFF
#define	TEAK_MOD_FC_VALUE_SHIFT				0
/* Sample buffer of the channel 0 */
#define	TEAK_I2S_DATA0						(TEAK_I2S_BASE + 0x00)
/* Write position (read-only) */
#define	TEAK_I2S_DATA0_WRADDR				0x001F
#define	TEAK_I2S_DATA0_WRADDR_SHIFT			0
/* Read position (read-only) */
#define	TEAK_I2S_DATA0_RDADDR				0x03E0
#define	TEAK_I2S_DATA0_RDADDR_SHIFT			5
/* Sample buffer of the channel 1 */
#define	TEAK_I2S_DATA1						(TEAK_I2S_BASE + 0x01)
/* Write position (read-only) */
#define	TEAK_I2S_DATA1_WRADDR				0x001F
#define	TEAK_I2S_DATA1_WRADDR_SHIFT			0
/* Read position (read-only) */
#define	TEAK_I2S_DATA1_RDADDR				0x03E0
#define	TEAK_I2S_DATA1_RDADDR_SHIFT			5
/* Control register */
#define	TEAK_I2S_CTRL						(TEAK_I2S_BASE + 0x02)
/* Module clock enable */
#define	TEAK_I2S_CTRL_I2SON					0x0001
#define	TEAK_I2S_CTRL_I2SON_SHIFT			0
/* Start data transmission */
#define	TEAK_I2S_CTRL_I2STXSTART			0x0002
#define	TEAK_I2S_CTRL_I2STXSTART_SHIFT		1
/* Frame period in module clocks, 3 gives 2368 clocks without the divider */
#define	TEAK_I2S_CTRL_PERIOD				0x000C
#define	TEAK_I2S_CTRL_PERIOD_SHIFT			2
#define	TEAK_I2S_CTRL_PERIOD_CLOCKS_2368	0x0
#define	TEAK_I2S_CTRL_PERIOD_CLOCKS_2176	0x4
#define	TEAK_I2S_CTRL_PERIOD_CLOCKS_3264	0x8
/* Divider of the frame rate, 3 gives 2368 clocks with every PERIOD */
#define	TEAK_I2S_CTRL_DIV					0x0030
#define	TEAK_I2S_CTRL_DIV_SHIFT				4
#define	TEAK_I2S_CTRL_DIV_DIV1				0x0
#define	TEAK_I2S_CTRL_DIV_DIV2				0x10
#define	TEAK_I2S_CTRL_DIV_DIV4				0x20
/* The first bit comes with the edge of the word select line, 0 delays it by one clock */
#define	TEAK_I2S_CTRL_LEFT_ALIGNED			0x0040
#define	TEAK_I2S_CTRL_LEFT_ALIGNED_SHIFT	6
#define	TEAK_I2S_CTRL_UNK7					0x0080
#define	TEAK_I2S_CTRL_UNK7_SHIFT			7
/* Interrupt level: half of the number of samples in the buffer */
#define	TEAK_I2S_CTRL_INTLEVEL				0x0F00
#define	TEAK_I2S_CTRL_INTLEVEL_SHIFT		8
/* Output sample */
#define	TEAK_AFE_OUT_DATA					(TEAK_AFE_BASE + 0x00)
/* Sample */
#define	TEAK_AFE_OUT_DATA_VALUE				0xFFFF
#define	TEAK_AFE_OUT_DATA_VALUE_SHIFT		0
/* Input sample (read-only) */
#define	TEAK_AFE_IN_DATA					(TEAK_AFE_BASE + 0x01)
/* Sample */
#define	TEAK_AFE_IN_DATA_VALUE				0xFFFF
#define	TEAK_AFE_IN_DATA_VALUE_SHIFT		0
/* Control register */
#define	TEAK_AFE_CTRL						(TEAK_AFE_BASE + 0x02)
/* Stop the samples and their interrupt */
#define	TEAK_AFE_CTRL_STOP					0x0001
#define	TEAK_AFE_CTRL_STOP_SHIFT			0
#define	TEAK_AFE_CTRL_UNK1					0x0002
#define	TEAK_AFE_CTRL_UNK1_SHIFT			1
#define	TEAK_AFE_CTRL_UNK2					0x0004
#define	TEAK_AFE_CTRL_UNK2_SHIFT			2
#define	TEAK_AFE_CTRL_UNK3					0x0008
#define	TEAK_AFE_CTRL_UNK3_SHIFT			3
/* Control and status register */
#define	TEAK_BB_CTRL						(TEAK_BB_BASE + 0x00)
/* Receiver is running; a write of 1 enables the unit from the next window on, 0 stops it */
#define	TEAK_BB_CTRL_RXON					0x0001
#define	TEAK_BB_CTRL_RXON_SHIFT				0
/* Equalizer window (read-only) */
#define	TEAK_BB_CTRL_EQON					0x0002
#define	TEAK_BB_CTRL_EQON_SHIFT				1
/* Frequency-correction window (read-only) */
#define	TEAK_BB_CTRL_FCON					0x0004
#define	TEAK_BB_CTRL_FCON_SHIFT				2
/* Monitor window (read-only) */
#define	TEAK_BB_CTRL_MONON					0x0008
#define	TEAK_BB_CTRL_MONON_SHIFT			3
/* Synchronization window (read-only) */
#define	TEAK_BB_CTRL_SCON					0x0010
#define	TEAK_BB_CTRL_SCON_SHIFT				4
/* Address of the next sample (read-only) */
#define	TEAK_BB_WR_POINTER					(TEAK_BB_BASE + 0x01)
/* Address in the X RAM */
#define	TEAK_BB_WR_POINTER_VALUE			0x3FFF
#define	TEAK_BB_WR_POINTER_VALUE_SHIFT		0
/* Start address of the EQ buffer */
#define	TEAK_BB_EQ_START					(TEAK_BB_BASE + 0x02)
/* Address in the X RAM */
#define	TEAK_BB_EQ_START_VALUE				0x3FFF
#define	TEAK_BB_EQ_START_VALUE_SHIFT		0
/* Interrupt address of the EQ buffer */
#define	TEAK_BB_EQ_INT						(TEAK_BB_BASE + 0x03)
/* Address in the X RAM */
#define	TEAK_BB_EQ_INT_VALUE				0x3FFF
#define	TEAK_BB_EQ_INT_VALUE_SHIFT			0
/* End address of the EQ buffer */
#define	TEAK_BB_EQ_END						(TEAK_BB_BASE + 0x04)
/* Address in the X RAM */
#define	TEAK_BB_EQ_END_VALUE				0x3FFF
#define	TEAK_BB_EQ_END_VALUE_SHIFT			0
/* Start address of the FC buffer */
#define	TEAK_BB_FC_START					(TEAK_BB_BASE + 0x05)
/* Address in the X RAM */
#define	TEAK_BB_FC_START_VALUE				0x3FFF
#define	TEAK_BB_FC_START_VALUE_SHIFT		0
/* Interrupt address of the FC buffer */
#define	TEAK_BB_FC_INT						(TEAK_BB_BASE + 0x06)
/* Address in the X RAM */
#define	TEAK_BB_FC_INT_VALUE				0x3FFF
#define	TEAK_BB_FC_INT_VALUE_SHIFT			0
/* End address of the FC buffer */
#define	TEAK_BB_FC_END						(TEAK_BB_BASE + 0x07)
/* Address in the X RAM */
#define	TEAK_BB_FC_END_VALUE				0x3FFF
#define	TEAK_BB_FC_END_VALUE_SHIFT			0
/* Start address of the MON buffer */
#define	TEAK_BB_MON_START					(TEAK_BB_BASE + 0x08)
/* Address in the X RAM */
#define	TEAK_BB_MON_START_VALUE				0x3FFF
#define	TEAK_BB_MON_START_VALUE_SHIFT		0
/* End address of the MON buffer */
#define	TEAK_BB_MON_END						(TEAK_BB_BASE + 0x09)
/* Address in the X RAM */
#define	TEAK_BB_MON_END_VALUE				0x3FFF
#define	TEAK_BB_MON_END_VALUE_SHIFT			0
/* Start address of the SC buffer */
#define	TEAK_BB_SC_START					(TEAK_BB_BASE + 0x0A)
/* Address in the X RAM */
#define	TEAK_BB_SC_START_VALUE				0x3FFF
#define	TEAK_BB_SC_START_VALUE_SHIFT		0
/* End address of the SC buffer */
#define	TEAK_BB_SC_END						(TEAK_BB_BASE + 0x0B)
/* Address in the X RAM */
#define	TEAK_BB_SC_END_VALUE				0x3FFF
#define	TEAK_BB_SC_END_VALUE_SHIFT			0
/* Control register (read/write) */
#define	TEAK_XBIU_CTRL						(TEAK_XBIU_BASE + 0x00)
/* Transfer request and acknowledge */
#define	TEAK_XBIU_CTRL_RQACK				0x0001
#define	TEAK_XBIU_CTRL_RQACK_SHIFT			0
/* Transfer instruction */
#define	TEAK_XBIU_CTRL_INSTR				0x0006
#define	TEAK_XBIU_CTRL_INSTR_SHIFT			1
#define	TEAK_XBIU_CTRL_INSTR_BYTE_WRITE		0x2
#define	TEAK_XBIU_CTRL_INSTR_WORD_WRITE		0x4
#define	TEAK_XBIU_CTRL_INSTR_WORD_READ		0x6
/* Controller-space address low register (read/write) */
#define	TEAK_XBIU_SD_ADDRL					(TEAK_XBIU_BASE + 0x01)
/* Controller-space address bits 15:0 */
#define	TEAK_XBIU_SD_ADDRL_ADDR				0xFFFF
#define	TEAK_XBIU_SD_ADDRL_ADDR_SHIFT		0
/* Controller-space address high register (read/write) */
#define	TEAK_XBIU_SD_ADDRH					(TEAK_XBIU_BASE + 0x02)
/* Controller-space address bits 23:16 */
#define	TEAK_XBIU_SD_ADDRH_ADDR				0x00FF
#define	TEAK_XBIU_SD_ADDRH_ADDR_SHIFT		0
/* Read data register (read-only) */
#define	TEAK_XBIU_DATA_R					(TEAK_XBIU_BASE + 0x03)
/* Data read from controller space */
#define	TEAK_XBIU_DATA_R_DATA				0xFFFF
#define	TEAK_XBIU_DATA_R_DATA_SHIFT			0
/* Write data register (write-only) */
#define	TEAK_XBIU_DATA_W					(TEAK_XBIU_BASE + 0x03)
/* Data written to controller space */
#define	TEAK_XBIU_DATA_W_DATA				0xFFFF
#define	TEAK_XBIU_DATA_W_DATA_SHIFT			0
/* DSP communication flag status register (read-only) */
#define	TEAK_MCS_CFSTA						(TEAK_MCS_BASE + 0x00)
/* Communication flag 0 status */
#define	TEAK_MCS_CFSTA_CF0					0x0001
#define	TEAK_MCS_CFSTA_CF0_SHIFT			0
/* Communication flag 1 status */
#define	TEAK_MCS_CFSTA_CF1					0x0002
#define	TEAK_MCS_CFSTA_CF1_SHIFT			1
/* Communication flag 2 status */
#define	TEAK_MCS_CFSTA_CF2					0x0004
#define	TEAK_MCS_CFSTA_CF2_SHIFT			2
/* Communication flag 3 status */
#define	TEAK_MCS_CFSTA_CF3					0x0008
#define	TEAK_MCS_CFSTA_CF3_SHIFT			3
/* Communication flag 4 status */
#define	TEAK_MCS_CFSTA_CF4					0x0010
#define	TEAK_MCS_CFSTA_CF4_SHIFT			4
/* Communication flag 5 status */
#define	TEAK_MCS_CFSTA_CF5					0x0020
#define	TEAK_MCS_CFSTA_CF5_SHIFT			5
/* Communication flag 6 status */
#define	TEAK_MCS_CFSTA_CF6					0x0040
#define	TEAK_MCS_CFSTA_CF6_SHIFT			6
/* Communication flag 7 status */
#define	TEAK_MCS_CFSTA_CF7					0x0080
#define	TEAK_MCS_CFSTA_CF7_SHIFT			7
/* Communication flag 8 status */
#define	TEAK_MCS_CFSTA_CF8					0x0100
#define	TEAK_MCS_CFSTA_CF8_SHIFT			8
/* Communication flag 9 status */
#define	TEAK_MCS_CFSTA_CF9					0x0200
#define	TEAK_MCS_CFSTA_CF9_SHIFT			9
/* Communication flag 10 status */
#define	TEAK_MCS_CFSTA_CF10					0x0400
#define	TEAK_MCS_CFSTA_CF10_SHIFT			10
/* Communication flag 11 status */
#define	TEAK_MCS_CFSTA_CF11					0x0800
#define	TEAK_MCS_CFSTA_CF11_SHIFT			11
/* Communication flag 12 status */
#define	TEAK_MCS_CFSTA_CF12					0x1000
#define	TEAK_MCS_CFSTA_CF12_SHIFT			12
/* Communication flag 13 status */
#define	TEAK_MCS_CFSTA_CF13					0x2000
#define	TEAK_MCS_CFSTA_CF13_SHIFT			13
/* Communication flag 14 status */
#define	TEAK_MCS_CFSTA_CF14					0x4000
#define	TEAK_MCS_CFSTA_CF14_SHIFT			14
/* Communication flag 15 status */
#define	TEAK_MCS_CFSTA_CF15					0x8000
#define	TEAK_MCS_CFSTA_CF15_SHIFT			15
/* DSP communication flag set register (write-only) */
#define	TEAK_MCS_CFSET						(TEAK_MCS_BASE + 0x01)
/* Set communication flag 0 */
#define	TEAK_MCS_CFSET_CF0					0x0001
#define	TEAK_MCS_CFSET_CF0_SHIFT			0
/* Set communication flag 1 */
#define	TEAK_MCS_CFSET_CF1					0x0002
#define	TEAK_MCS_CFSET_CF1_SHIFT			1
/* Set communication flag 2 */
#define	TEAK_MCS_CFSET_CF2					0x0004
#define	TEAK_MCS_CFSET_CF2_SHIFT			2
/* Set communication flag 3 */
#define	TEAK_MCS_CFSET_CF3					0x0008
#define	TEAK_MCS_CFSET_CF3_SHIFT			3
/* Set communication flag 4 */
#define	TEAK_MCS_CFSET_CF4					0x0010
#define	TEAK_MCS_CFSET_CF4_SHIFT			4
/* Set communication flag 5 */
#define	TEAK_MCS_CFSET_CF5					0x0020
#define	TEAK_MCS_CFSET_CF5_SHIFT			5
/* Set communication flag 6 */
#define	TEAK_MCS_CFSET_CF6					0x0040
#define	TEAK_MCS_CFSET_CF6_SHIFT			6
/* Set communication flag 7 */
#define	TEAK_MCS_CFSET_CF7					0x0080
#define	TEAK_MCS_CFSET_CF7_SHIFT			7
/* Set communication flag 8 */
#define	TEAK_MCS_CFSET_CF8					0x0100
#define	TEAK_MCS_CFSET_CF8_SHIFT			8
/* Set communication flag 9 */
#define	TEAK_MCS_CFSET_CF9					0x0200
#define	TEAK_MCS_CFSET_CF9_SHIFT			9
/* Set communication flag 10 */
#define	TEAK_MCS_CFSET_CF10					0x0400
#define	TEAK_MCS_CFSET_CF10_SHIFT			10
/* Set communication flag 11 */
#define	TEAK_MCS_CFSET_CF11					0x0800
#define	TEAK_MCS_CFSET_CF11_SHIFT			11
/* Set communication flag 12 */
#define	TEAK_MCS_CFSET_CF12					0x1000
#define	TEAK_MCS_CFSET_CF12_SHIFT			12
/* Set communication flag 13 */
#define	TEAK_MCS_CFSET_CF13					0x2000
#define	TEAK_MCS_CFSET_CF13_SHIFT			13
/* Set communication flag 14 */
#define	TEAK_MCS_CFSET_CF14					0x4000
#define	TEAK_MCS_CFSET_CF14_SHIFT			14
/* Set communication flag 15 */
#define	TEAK_MCS_CFSET_CF15					0x8000
#define	TEAK_MCS_CFSET_CF15_SHIFT			15
/* DSP communication flag reset register (write-only) */
#define	TEAK_MCS_CFR						(TEAK_MCS_BASE + 0x02)
/* Reset communication flag 0 */
#define	TEAK_MCS_CFR_CF0					0x0001
#define	TEAK_MCS_CFR_CF0_SHIFT				0
/* Reset communication flag 1 */
#define	TEAK_MCS_CFR_CF1					0x0002
#define	TEAK_MCS_CFR_CF1_SHIFT				1
/* Reset communication flag 2 */
#define	TEAK_MCS_CFR_CF2					0x0004
#define	TEAK_MCS_CFR_CF2_SHIFT				2
/* Reset communication flag 3 */
#define	TEAK_MCS_CFR_CF3					0x0008
#define	TEAK_MCS_CFR_CF3_SHIFT				3
/* Reset communication flag 4 */
#define	TEAK_MCS_CFR_CF4					0x0010
#define	TEAK_MCS_CFR_CF4_SHIFT				4
/* Reset communication flag 5 */
#define	TEAK_MCS_CFR_CF5					0x0020
#define	TEAK_MCS_CFR_CF5_SHIFT				5
/* Reset communication flag 6 */
#define	TEAK_MCS_CFR_CF6					0x0040
#define	TEAK_MCS_CFR_CF6_SHIFT				6
/* Reset communication flag 7 */
#define	TEAK_MCS_CFR_CF7					0x0080
#define	TEAK_MCS_CFR_CF7_SHIFT				7
/* Reset communication flag 8 */
#define	TEAK_MCS_CFR_CF8					0x0100
#define	TEAK_MCS_CFR_CF8_SHIFT				8
/* Reset communication flag 9 */
#define	TEAK_MCS_CFR_CF9					0x0200
#define	TEAK_MCS_CFR_CF9_SHIFT				9
/* Reset communication flag 10 */
#define	TEAK_MCS_CFR_CF10					0x0400
#define	TEAK_MCS_CFR_CF10_SHIFT				10
/* Reset communication flag 11 */
#define	TEAK_MCS_CFR_CF11					0x0800
#define	TEAK_MCS_CFR_CF11_SHIFT				11
/* Reset communication flag 12 */
#define	TEAK_MCS_CFR_CF12					0x1000
#define	TEAK_MCS_CFR_CF12_SHIFT				12
/* Reset communication flag 13 */
#define	TEAK_MCS_CFR_CF13					0x2000
#define	TEAK_MCS_CFR_CF13_SHIFT				13
/* Reset communication flag 14 */
#define	TEAK_MCS_CFR_CF14					0x4000
#define	TEAK_MCS_CFR_CF14_SHIFT				14
/* Reset communication flag 15 */
#define	TEAK_MCS_CFR_CF15					0x8000
#define	TEAK_MCS_CFR_CF15_SHIFT				15
/* MCU semaphore status register (read-only) */
#define	TEAK_MCS_MCU_SEM					(TEAK_MCS_BASE + 0x03)
/* Semaphore 0 status */
#define	TEAK_MCS_MCU_SEM_SEM0				0x0001
#define	TEAK_MCS_MCU_SEM_SEM0_SHIFT			0
/* Semaphore 1 status */
#define	TEAK_MCS_MCU_SEM_SEM1				0x0002
#define	TEAK_MCS_MCU_SEM_SEM1_SHIFT			1
/* Semaphore 2 status */
#define	TEAK_MCS_MCU_SEM_SEM2				0x0004
#define	TEAK_MCS_MCU_SEM_SEM2_SHIFT			2
/* Semaphore 3 status */
#define	TEAK_MCS_MCU_SEM_SEM3				0x0008
#define	TEAK_MCS_MCU_SEM_SEM3_SHIFT			3
/* Semaphore 4 status */
#define	TEAK_MCS_MCU_SEM_SEM4				0x0010
#define	TEAK_MCS_MCU_SEM_SEM4_SHIFT			4
/* Semaphore 5 status */
#define	TEAK_MCS_MCU_SEM_SEM5				0x0020
#define	TEAK_MCS_MCU_SEM_SEM5_SHIFT			5
/* Semaphore 6 status */
#define	TEAK_MCS_MCU_SEM_SEM6				0x0040
#define	TEAK_MCS_MCU_SEM_SEM6_SHIFT			6
/* Semaphore 7 status */
#define	TEAK_MCS_MCU_SEM_SEM7				0x0080
#define	TEAK_MCS_MCU_SEM_SEM7_SHIFT			7
/* Semaphore 8 status */
#define	TEAK_MCS_MCU_SEM_SEM8				0x0100
#define	TEAK_MCS_MCU_SEM_SEM8_SHIFT			8
/* Semaphore 9 status */
#define	TEAK_MCS_MCU_SEM_SEM9				0x0200
#define	TEAK_MCS_MCU_SEM_SEM9_SHIFT			9
/* Semaphore 10 status */
#define	TEAK_MCS_MCU_SEM_SEM10				0x0400
#define	TEAK_MCS_MCU_SEM_SEM10_SHIFT		10
/* Semaphore 11 status */
#define	TEAK_MCS_MCU_SEM_SEM11				0x0800
#define	TEAK_MCS_MCU_SEM_SEM11_SHIFT		11
/* Semaphore 12 status */
#define	TEAK_MCS_MCU_SEM_SEM12				0x1000
#define	TEAK_MCS_MCU_SEM_SEM12_SHIFT		12
/* Semaphore 13 status */
#define	TEAK_MCS_MCU_SEM_SEM13				0x2000
#define	TEAK_MCS_MCU_SEM_SEM13_SHIFT		13
/* Semaphore 14 status */
#define	TEAK_MCS_MCU_SEM_SEM14				0x4000
#define	TEAK_MCS_MCU_SEM_SEM14_SHIFT		14
/* Semaphore 15 status */
#define	TEAK_MCS_MCU_SEM_SEM15				0x8000
#define	TEAK_MCS_MCU_SEM_SEM15_SHIFT		15
/* MCU semaphore set register (write-only) */
#define	TEAK_MCS_MCU_SEMS					(TEAK_MCS_BASE + 0x04)
/* Request semaphore 0 */
#define	TEAK_MCS_MCU_SEMS_SEM0				0x0001
#define	TEAK_MCS_MCU_SEMS_SEM0_SHIFT		0
/* Request semaphore 1 */
#define	TEAK_MCS_MCU_SEMS_SEM1				0x0002
#define	TEAK_MCS_MCU_SEMS_SEM1_SHIFT		1
/* Request semaphore 2 */
#define	TEAK_MCS_MCU_SEMS_SEM2				0x0004
#define	TEAK_MCS_MCU_SEMS_SEM2_SHIFT		2
/* Request semaphore 3 */
#define	TEAK_MCS_MCU_SEMS_SEM3				0x0008
#define	TEAK_MCS_MCU_SEMS_SEM3_SHIFT		3
/* Request semaphore 4 */
#define	TEAK_MCS_MCU_SEMS_SEM4				0x0010
#define	TEAK_MCS_MCU_SEMS_SEM4_SHIFT		4
/* Request semaphore 5 */
#define	TEAK_MCS_MCU_SEMS_SEM5				0x0020
#define	TEAK_MCS_MCU_SEMS_SEM5_SHIFT		5
/* Request semaphore 6 */
#define	TEAK_MCS_MCU_SEMS_SEM6				0x0040
#define	TEAK_MCS_MCU_SEMS_SEM6_SHIFT		6
/* Request semaphore 7 */
#define	TEAK_MCS_MCU_SEMS_SEM7				0x0080
#define	TEAK_MCS_MCU_SEMS_SEM7_SHIFT		7
/* Request semaphore 8 */
#define	TEAK_MCS_MCU_SEMS_SEM8				0x0100
#define	TEAK_MCS_MCU_SEMS_SEM8_SHIFT		8
/* Request semaphore 9 */
#define	TEAK_MCS_MCU_SEMS_SEM9				0x0200
#define	TEAK_MCS_MCU_SEMS_SEM9_SHIFT		9
/* Request semaphore 10 */
#define	TEAK_MCS_MCU_SEMS_SEM10				0x0400
#define	TEAK_MCS_MCU_SEMS_SEM10_SHIFT		10
/* Request semaphore 11 */
#define	TEAK_MCS_MCU_SEMS_SEM11				0x0800
#define	TEAK_MCS_MCU_SEMS_SEM11_SHIFT		11
/* Request semaphore 12 */
#define	TEAK_MCS_MCU_SEMS_SEM12				0x1000
#define	TEAK_MCS_MCU_SEMS_SEM12_SHIFT		12
/* Request semaphore 13 */
#define	TEAK_MCS_MCU_SEMS_SEM13				0x2000
#define	TEAK_MCS_MCU_SEMS_SEM13_SHIFT		13
/* Request semaphore 14 */
#define	TEAK_MCS_MCU_SEMS_SEM14				0x4000
#define	TEAK_MCS_MCU_SEMS_SEM14_SHIFT		14
/* Request semaphore 15 */
#define	TEAK_MCS_MCU_SEMS_SEM15				0x8000
#define	TEAK_MCS_MCU_SEMS_SEM15_SHIFT		15
/* MCU semaphore reset register (write-only) */
#define	TEAK_MCS_MCU_SEMR					(TEAK_MCS_BASE + 0x05)
/* Release semaphore 0 */
#define	TEAK_MCS_MCU_SEMR_SEM0				0x0001
#define	TEAK_MCS_MCU_SEMR_SEM0_SHIFT		0
/* Release semaphore 1 */
#define	TEAK_MCS_MCU_SEMR_SEM1				0x0002
#define	TEAK_MCS_MCU_SEMR_SEM1_SHIFT		1
/* Release semaphore 2 */
#define	TEAK_MCS_MCU_SEMR_SEM2				0x0004
#define	TEAK_MCS_MCU_SEMR_SEM2_SHIFT		2
/* Release semaphore 3 */
#define	TEAK_MCS_MCU_SEMR_SEM3				0x0008
#define	TEAK_MCS_MCU_SEMR_SEM3_SHIFT		3
/* Release semaphore 4 */
#define	TEAK_MCS_MCU_SEMR_SEM4				0x0010
#define	TEAK_MCS_MCU_SEMR_SEM4_SHIFT		4
/* Release semaphore 5 */
#define	TEAK_MCS_MCU_SEMR_SEM5				0x0020
#define	TEAK_MCS_MCU_SEMR_SEM5_SHIFT		5
/* Release semaphore 6 */
#define	TEAK_MCS_MCU_SEMR_SEM6				0x0040
#define	TEAK_MCS_MCU_SEMR_SEM6_SHIFT		6
/* Release semaphore 7 */
#define	TEAK_MCS_MCU_SEMR_SEM7				0x0080
#define	TEAK_MCS_MCU_SEMR_SEM7_SHIFT		7
/* Release semaphore 8 */
#define	TEAK_MCS_MCU_SEMR_SEM8				0x0100
#define	TEAK_MCS_MCU_SEMR_SEM8_SHIFT		8
/* Release semaphore 9 */
#define	TEAK_MCS_MCU_SEMR_SEM9				0x0200
#define	TEAK_MCS_MCU_SEMR_SEM9_SHIFT		9
/* Release semaphore 10 */
#define	TEAK_MCS_MCU_SEMR_SEM10				0x0400
#define	TEAK_MCS_MCU_SEMR_SEM10_SHIFT		10
/* Release semaphore 11 */
#define	TEAK_MCS_MCU_SEMR_SEM11				0x0800
#define	TEAK_MCS_MCU_SEMR_SEM11_SHIFT		11
/* Release semaphore 12 */
#define	TEAK_MCS_MCU_SEMR_SEM12				0x1000
#define	TEAK_MCS_MCU_SEMR_SEM12_SHIFT		12
/* Release semaphore 13 */
#define	TEAK_MCS_MCU_SEMR_SEM13				0x2000
#define	TEAK_MCS_MCU_SEMR_SEM13_SHIFT		13
/* Release semaphore 14 */
#define	TEAK_MCS_MCU_SEMR_SEM14				0x4000
#define	TEAK_MCS_MCU_SEMR_SEM14_SHIFT		14
/* Release semaphore 15 */
#define	TEAK_MCS_MCU_SEMR_SEM15				0x8000
#define	TEAK_MCS_MCU_SEMR_SEM15_SHIFT		15
/* DSP debug register */
#define	TEAK_DSP_DEBUG						(TEAK_DSP_BASE + 0x00)
/* DSP control register (write-only) */
#define	TEAK_DSP_CTRL						(TEAK_DSP_BASE + 0x01)
/* Disable the DSP core clock */
#define	TEAK_DSP_CTRL_DSPDIS				0x0001
#define	TEAK_DSP_CTRL_DSPDIS_SHIFT			0
/* DSP identification register (read-only, hard-wired) */
#define	TEAK_DSP_ID							(TEAK_DSP_BASE + 0x02)
/* Hardware revision number */
#define	TEAK_DSP_ID_DSPID					0xFFFF
#define	TEAK_DSP_ID_DSPID_SHIFT				0
