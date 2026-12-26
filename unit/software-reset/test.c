#include "printf.h"
#include "test.h"

#define RESET_TIMEOUT_US 150000

int main(void) {
	uint16_t control = WDT_WDTCON;
	test_start("Software reset");
	printf("# WDTCON=%04X\n", control);
	if (!test_is_after_reset()) {
		test_expect_reset();
		test_delay_us(1000);
		__asm__ volatile("srst");
		test_delay_us(RESET_TIMEOUT_US);
		test_check("SRST resets the chip", false);
		return test_finish();
	}

	test_check("SRST resets the chip", true);
	test_check("the reset does not set WDTR", (control & WDT_WDTCON_WDTR) == 0);
	return test_finish();
}
