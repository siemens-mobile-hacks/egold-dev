#include "printf.h"
#include "test.h"

#define PASSWORD 0x5A
#define PASSWORD_COMMAND(password) (0x9600 | ((password) ^ 0xFF))
#define UNLOCK_COMMAND(password) (0x8E00 | ((password) ^ 0xFF))

void scu_set_level(uint16_t password_command, uint16_t level_command);
void scu_write_unlocked(uint16_t unlock_command, uint16_t value);

static uint16_t get_level(void) {
	return SCU_SCUSLS & SCU_SCUSLS_SL;
}

// PDCLKDIV changes neither the core nor the timers.
static bool can_write(void) {
	uint16_t saved = SCU_SYSCON1;
	SCU_SYSCON1 = saved ^ SCU_SYSCON1_PDCLKDIV_DIV2;
	bool is_written = SCU_SYSCON1 != saved;
	SCU_SYSCON1 = saved;
	return is_written;
}

int main(void) {
	test_start("Protection of the SCU registers");
	uint16_t saved = SCU_SYSCON1;
	uint16_t changed = saved ^ SCU_SYSCON1_PDCLKDIV_DIV2;
	test_eq_u32("the boot ROM leaves the registers unprotected", SCU_SCUSLS_SL_UNPROTECTED, get_level());
	test_check("SYSCON1 is writable", can_write());

	test_category("Write protection");
	scu_set_level(PASSWORD_COMMAND(0), SCU_SCUSLS_SL_WRITE_PROTECTED | PASSWORD);
	test_eq_u32("the level changes", SCU_SCUSLS_SL_WRITE_PROTECTED, get_level());
	test_eq_u32("SCUSLS shows the new password", PASSWORD, SCU_SCUSLS & SCU_SCUSLS_PASSWORD);
	test_check("SYSCON1 is locked", !can_write());
	scu_write_unlocked(UNLOCK_COMMAND(PASSWORD), changed);
	test_eq_u32("the unlock command does not work at this level", saved, SCU_SYSCON1);

	test_category("Password");
	scu_set_level(PASSWORD_COMMAND(0), SCU_SCUSLS_SL_UNPROTECTED);
	test_eq_u32("the old password does not change the level", SCU_SCUSLS_SL_WRITE_PROTECTED, get_level());

	test_category("Low protection");
	scu_set_level(PASSWORD_COMMAND(PASSWORD), SCU_SCUSLS_SL_LOW_PROTECTED | PASSWORD);
	test_eq_u32("the level changes", SCU_SCUSLS_SL_LOW_PROTECTED, get_level());
	test_check("SYSCON1 is locked", !can_write());
	scu_write_unlocked(UNLOCK_COMMAND(PASSWORD), changed);
	test_eq_u32("the unlock command allows a write", changed, SCU_SYSCON1);
	SCU_SYSCON1 = saved;
	test_eq_u32("the unlock command allows only one write", changed, SCU_SYSCON1);

	test_category("No protection");
	scu_set_level(PASSWORD_COMMAND(PASSWORD), SCU_SCUSLS_SL_UNPROTECTED);
	test_eq_u32("the level changes back", SCU_SCUSLS_SL_UNPROTECTED, get_level());
	SCU_SYSCON1 = saved;
	test_eq_u32("SYSCON1 is writable again", saved, SCU_SYSCON1);
	return test_finish();
}
