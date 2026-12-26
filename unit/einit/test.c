#include "printf.h"
#include "test.h"

#define RESET_FLAGS (WDT_WDTCON_SWR | WDT_WDTCON_SHWR | WDT_WDTCON_LHWR | WDT_WDTCON_PONR)
#define XBUS_WINDOW 0x0E82

static bool can_change_syscon(void) {
	uint16_t saved = CORE_SYSCON;
	CORE_SYSCON = saved ^ CORE_SYSCON_VISIBLE;
	bool is_changed = CORE_SYSCON == (saved ^ CORE_SYSCON_VISIBLE);
	CORE_SYSCON = saved;
	return is_changed;
}

int main(void) {
	uint16_t reset_flags = WDT_WDTCON & RESET_FLAGS;
	uint16_t level = SCU_SCUSLS & SCU_SCUSLS_SL;
	bool is_open = can_change_syscon();
	__asm__ volatile("einit");
	uint16_t flags_after = WDT_WDTCON & RESET_FLAGS;
	uint16_t level_after = SCU_SCUSLS & SCU_SCUSLS_SL;
	bool is_open_after = can_change_syscon();
	uint16_t saved_window = XBUS_XADRS1_3;
	XBUS_XADRS1_3 = XBUS_WINDOW;
	uint16_t window = XBUS_XADRS1_3;
	XBUS_XADRS1_3 = saved_window;

	test_start("End of initialization");
	test_category("Before EINIT");
	test_eq_u32("the power-on sets every reset flag", RESET_FLAGS, reset_flags);
	test_eq_u32("the SCU registers are unprotected", SCU_SCUSLS_SL_UNPROTECTED, level);
	test_check("SYSCON is writable", is_open);
	test_category("After EINIT");
	test_eq_u32("the reset flags are clear", 0, flags_after);
	test_eq_u32("the SCU registers are write-protected", SCU_SCUSLS_SL_WRITE_PROTECTED, level_after);
	test_check("SYSCON is locked", !is_open_after);
	test_eq_u32("the X-Bus windows stay writable", XBUS_WINDOW, window);
	return test_finish();
}
