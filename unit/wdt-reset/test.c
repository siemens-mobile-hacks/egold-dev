#include "test.h"

#define RESET_TIMEOUT_US 150000

// The overflow comes after 322 ms.
int main(void) {
	test_start("Watchdog reset after EINIT");
	test_expect_reset("the internal watchdog resets the chip after EINIT");
	test_delay_us(1000);
	__asm__ volatile("einit");
	WDT_WDTCON = WDT_WDTCON_WDTIN;
	__asm__ volatile("srvwdt");
	for (uint16_t index = 0; index < 4; index++)
		test_delay_us(RESET_TIMEOUT_US);
	test_check("the code does not continue after the overflow", false);
	return test_finish();
}
