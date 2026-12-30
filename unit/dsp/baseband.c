#include "dsp/dsp-hw.h"
#include "dsp/tpu-events.h"
#include "test.h"

#define BUFFER_WORDS 0x100
#define INT_OFFSET 0x50
#define SC_WORDS 0x50
#define EQ_BUFFER 0x1000
#define FC_BUFFER 0x1200
#define MON_BUFFER 0x1400
#define SC_BUFFER 0x1600
#define FILL 0x5A5A

#define ON_TICK 2000
#define MIDDLE_TICK 5000
#define OFF_TICK 8400
#define END_TICK 8600
// The unit writes an I and a Q sample each 384 module clocks.
#define SAMPLE_TICKS (384 / TPU_TICK_CLOCKS)
#define WINDOW_WORDS ((OFF_TICK - ON_TICK) / SAMPLE_TICKS * 2)

struct receive_window {
	const char *name;
	enum tpu_event_code code;
	uint16_t status;
	uint16_t start_flags;
	uint16_t stop_flags;
	uint16_t position_flags;
	uint16_t done_flags;
	uint16_t buffer;
};

struct unit_state {
	uint16_t status;
	uint16_t pointer;
	uint16_t int0;
	uint16_t int2;
};

static const struct receive_window WINDOWS[] = {
	{ "Equalizer window", TPU_EVENT_EQON, TEAK_BB_CTRL_EQON, TEAK_INT_FINT0_EQSTART, TEAK_INT_FINT0_EQSTOP,
		TEAK_INT_FINT2_EQPOS, TEAK_INT_FINT2_EQDONE, EQ_BUFFER },
	{ "Frequency-correction window", TPU_EVENT_FCON, TEAK_BB_CTRL_FCON, TEAK_INT_FINT0_FCSTART,
		TEAK_INT_FINT0_FCSTOP, TEAK_INT_FINT2_FCPOS, TEAK_INT_FINT2_FCDONE, FC_BUFFER },
	{ "Monitor window", TPU_EVENT_MONON, TEAK_BB_CTRL_MONON, TEAK_INT_FINT0_MONSTART, 0, 0,
		TEAK_INT_FINT2_MONDONE, MON_BUFFER },
	{ "Second monitor window", TPU_EVENT_MONON2, TEAK_BB_CTRL_MONON, 0, 0, 0, TEAK_INT_FINT2_MON2DONE, MON_BUFFER },
};

static void clear_flags(void) {
	dsp_hw_write_data(TEAK_INT_RINT0, UINT16_MAX);
	dsp_hw_write_data(TEAK_INT_RINT1, UINT16_MAX);
	dsp_hw_write_data(TEAK_INT_RINT2, UINT16_MAX);
}

static struct unit_state read_state(void) {
	struct unit_state state;
	state.status = dsp_hw_read_data(TEAK_BB_CTRL);
	state.pointer = dsp_hw_read_data(TEAK_BB_WR_POINTER);
	state.int0 = dsp_hw_read_data(TEAK_INT_FINT0);
	// Printing to the ASC0 sets these flags.
	state.int2 = dsp_hw_read_data(TEAK_INT_FINT2) & ~(TEAK_INT_FINT2_ASC0A | TEAK_INT_FINT2_ASC0B);
	return state;
}

static void configure_buffers(void) {
	dsp_hw_write_data(TEAK_BB_EQ_START, EQ_BUFFER);
	dsp_hw_write_data(TEAK_BB_EQ_INT, EQ_BUFFER + INT_OFFSET);
	dsp_hw_write_data(TEAK_BB_EQ_END, EQ_BUFFER + BUFFER_WORDS);
	dsp_hw_write_data(TEAK_BB_FC_START, FC_BUFFER);
	dsp_hw_write_data(TEAK_BB_FC_INT, FC_BUFFER + INT_OFFSET);
	dsp_hw_write_data(TEAK_BB_FC_END, FC_BUFFER + BUFFER_WORDS);
	dsp_hw_write_data(TEAK_BB_MON_START, MON_BUFFER);
	dsp_hw_write_data(TEAK_BB_MON_END, MON_BUFFER + BUFFER_WORDS);
	dsp_hw_write_data(TEAK_BB_SC_START, SC_BUFFER);
	dsp_hw_write_data(TEAK_BB_SC_END, SC_BUFFER + SC_WORDS);
}

static bool start_window(enum tpu_event_code code, bool has_receiver) {
	const struct tpu_event events[] = {
		{ ON_TICK - 200, TPU_EVENT_NONE, has_receiver },
		{ ON_TICK, code, has_receiver },
		{ OFF_TICK, TPU_EVENT_WINDOW_OFF, false },
	};
	if (!tpu_start_frame(events, ARRAY_SIZE(events)))
		return false;
	clear_flags();
	return true;
}

static void test_window(const struct receive_window *window) {
	test_category(window->name);
	uint16_t last_address = window->buffer + WINDOW_WORDS;
	if (!start_window(window->code, true))
		return;
	if (!tpu_wait_for_tick(MIDDLE_TICK))
		return;
	struct unit_state middle = read_state();
	if (!tpu_wait_for_tick(END_TICK))
		return;
	struct unit_state end = read_state();
	tpu_stop();
	test_eq_u32("the status in the window", TEAK_BB_CTRL_RXON | window->status, middle.status);
	test_eq_u32("the interrupts of the window start", window->start_flags, middle.int0);
	test_eq_u32("the interrupt of the buffer position", window->position_flags, middle.int2);
	test_check("the samples go to the buffer of the window",
		test_in_range(middle.pointer, window->buffer + INT_OFFSET, last_address));
	test_eq_u32("the status after the window", 0, end.status);
	test_eq_u32("the interrupts of the window end", window->start_flags | window->stop_flags, end.int0);
	test_eq_u32("the interrupt of the last sample", window->position_flags | window->done_flags, end.int2);
	test_check("the number of the samples",
		test_in_range(end.pointer, last_address - 2, last_address + 2));
}

static void test_synchronization_window(void) {
	test_category("Synchronization window");
	dsp_hw_write_data(SC_BUFFER, FILL);
	dsp_hw_write_data(SC_BUFFER + SC_WORDS, FILL);
	if (!start_window(TPU_EVENT_SCON, true))
		return;
	if (!tpu_wait_for_tick(ON_TICK + 200))
		return;
	struct unit_state start = read_state();
	if (!tpu_wait_for_tick(MIDDLE_TICK))
		return;
	struct unit_state full = read_state();
	if (!tpu_wait_for_tick(END_TICK))
		return;
	uint16_t end_status = dsp_hw_read_data(TEAK_BB_CTRL);
	tpu_stop();
	test_eq_u32("the status in the window", TEAK_BB_CTRL_RXON | TEAK_BB_CTRL_SCON, start.status);
	test_eq_u32("the interrupt of the window start", TEAK_INT_FINT0_SCSTART, start.int0);
	test_eq_u32("the buffer is not full at the start", 0, start.int2);
	test_eq_u32("the full buffer stops the receiver", TEAK_BB_CTRL_SCON, full.status);
	test_eq_u32("the pointer stays at the end address", SC_BUFFER + SC_WORDS, full.pointer);
	test_eq_u32("the interrupt of the full buffer", TEAK_INT_FINT2_SCFULL, full.int2);
	test_eq_u32("the status after the window", 0, end_status);
	test_check("the first sample is in the buffer", dsp_hw_read_data(SC_BUFFER) != FILL);
	test_eq_u32("the word at the end address is not changed", FILL, dsp_hw_read_data(SC_BUFFER + SC_WORDS));
}

static void test_wrap(void) {
	test_category("Wrap of the buffer");
	dsp_hw_write_data(TEAK_BB_EQ_END, EQ_BUFFER + BUFFER_WORDS / 2);
	if (!start_window(TPU_EVENT_EQON, true))
		return;
	if (!tpu_wait_for_tick(END_TICK))
		return;
	tpu_stop();
	uint16_t expected = EQ_BUFFER + WINDOW_WORDS - BUFFER_WORDS / 2;
	test_check("the pointer continues at the start address",
		test_in_range(dsp_hw_read_data(TEAK_BB_WR_POINTER), expected - 2, expected + 2));
	dsp_hw_write_data(TEAK_BB_EQ_END, EQ_BUFFER + BUFFER_WORDS);
}

static void test_without_receiver(void) {
	test_category("Window without the receiver");
	uint16_t pointer = dsp_hw_read_data(TEAK_BB_WR_POINTER);
	if (!start_window(TPU_EVENT_EQON, false))
		return;
	if (!tpu_wait_for_tick(MIDDLE_TICK))
		return;
	struct unit_state middle = read_state();
	if (!tpu_wait_for_tick(END_TICK))
		return;
	tpu_stop();
	test_eq_u32("the status shows only the window", TEAK_BB_CTRL_EQON, middle.status);
	test_eq_u32("the start interrupt comes", TEAK_INT_FINT0_EQSTART, middle.int0);
	test_eq_u32("the pointer does not move", pointer, middle.pointer);
}

static void test_enable(void) {
	test_category("Enable bit");
	if (!start_window(TPU_EVENT_EQON, true))
		return;
	if (!tpu_wait_for_tick(ON_TICK + 1000))
		return;
	dsp_hw_write_data(TEAK_BB_CTRL, 0);
	uint16_t stopped = dsp_hw_read_data(TEAK_BB_WR_POINTER);
	if (!tpu_wait_for_tick(MIDDLE_TICK))
		return;
	dsp_hw_write_data(TEAK_BB_CTRL, TEAK_BB_CTRL_RXON);
	if (!tpu_wait_for_tick(END_TICK))
		return;
	uint16_t end = dsp_hw_read_data(TEAK_BB_WR_POINTER);
	tpu_stop();
	test_check("the unit runs before the stop", test_in_range(stopped, EQ_BUFFER + 2, EQ_BUFFER + INT_OFFSET));
	test_eq_u32("the unit starts again only with a window", stopped, end);
}

static void test_transmit_signal(void) {
	test_category("Transmit signal");
	static const struct tpu_event EVENTS[] = {
		{ ON_TICK, TPU_EVENT_TXON, false },
		{ OFF_TICK, TPU_EVENT_TXOFF, false },
	};
	if (!tpu_start_frame(EVENTS, ARRAY_SIZE(EVENTS)))
		return;
	clear_flags();
	if (!tpu_wait_for_tick(MIDDLE_TICK))
		return;
	uint16_t middle_status = dsp_hw_read_data(TEAK_MOD_STAT);
	uint16_t middle_flags = dsp_hw_read_data(TEAK_INT_FINT0);
	if (!tpu_wait_for_tick(END_TICK))
		return;
	uint16_t end_status = dsp_hw_read_data(TEAK_MOD_STAT);
	uint16_t end_flags = dsp_hw_read_data(TEAK_INT_FINT0);
	tpu_stop();
	test_eq_u32("the signal starts the modulator", TEAK_MOD_STAT_MSTAT, middle_status);
	test_eq_u32("the start interrupt", TEAK_INT_FINT0_TXSTART, middle_flags);
	test_eq_u32("the signal stops the modulator", 0, end_status);
	test_eq_u32("the stop interrupt", TEAK_INT_FINT0_TXSTART | TEAK_INT_FINT0_TXSTOP, end_flags);
}

static void test_interrupt_events(void) {
	test_category("Interrupt events");
	static const struct tpu_event EVENTS[] = {
		{ ON_TICK, TPU_EVENT_DSP14, false },
		{ OFF_TICK, TPU_EVENT_DSP15, false },
	};
	if (!tpu_start_frame(EVENTS, ARRAY_SIZE(EVENTS)))
		return;
	clear_flags();
	if (!tpu_wait_for_tick(MIDDLE_TICK))
		return;
	uint16_t middle_flags = dsp_hw_read_data(TEAK_INT_FINT1);
	if (!tpu_wait_for_tick(END_TICK))
		return;
	uint16_t end_flags = dsp_hw_read_data(TEAK_INT_FINT1);
	tpu_stop();
	test_eq_u32("the event 14", TEAK_INT_FINT1_TPU14, middle_flags);
	test_eq_u32("the event 15", TEAK_INT_FINT1_TPU14 | TEAK_INT_FINT1_TPU15, end_flags);
}

int main(void) {
	test_start("DSP baseband receiver and GSM timer events");
	if (!dsp_hw_reset())
		return test_finish();
	tpu_init();
	CGU_CLK_REQ |= CGU_CLK_REQ_BASEBAND;
	configure_buffers();
	dsp_hw_write_data(TEAK_BB_CTRL, TEAK_BB_CTRL_RXON);
	for (uint16_t i = 0; i < ARRAY_SIZE(WINDOWS); i++)
		test_window(&WINDOWS[i]);
	test_synchronization_window();
	test_wrap();
	test_without_receiver();
	test_enable();
	test_transmit_signal();
	test_interrupt_events();
	tpu_stop();
	CGU_CLK_REQ &= ~CGU_CLK_REQ_BASEBAND;
	return test_finish();
}
