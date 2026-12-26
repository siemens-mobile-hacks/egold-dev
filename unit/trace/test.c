#include "trace.h"
#include "test.h"

void trace_hang(void);
void trace_hang_loop(void);

int main(void) {
	test_start("Trace over a hang");
	if (!test_is_after_restart()) {
		trace_start();
		trace_hang();
		test_check("the code hangs", false);
		return test_finish();
	}

	trace_print();
	uint32_t loop = (uint32_t) trace_hang_loop;
	test_eq_u32("the record keeps the last step", 2, TRACE_RECORD->step);
	test_eq_u32("the record has the IP of the loop", (uint16_t) loop, TRACE_RECORD->ip);
	test_eq_u32("the record has the segment of the loop", loop >> 16, TRACE_RECORD->csp);
	test_check("the record has the stack of the loop", test_in_range(TRACE_RECORD->sp, 0xFC00, 0xFDFE));
	return test_finish();
}
