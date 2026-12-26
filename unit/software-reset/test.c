#include "test.h"

#define RESET_TIMEOUT_US 150000

int main(void) {
	test_start("Software reset");
	test_expect_reset("SRST resets the chip");
	test_delay_us(1000);
	__asm__ volatile("srst");
	test_delay_us(RESET_TIMEOUT_US);
	test_check("the code does not continue after SRST", false);
	return test_finish();
}
