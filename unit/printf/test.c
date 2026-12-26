#include "printf.h"
#include "test.h"

_Static_assert(sizeof(void *) == 4, "Expected C166 large model");

int main(void) {
	static const char expected[] = "RAM -17 5AA5 89abcdef";
	char output[sizeof(expected)];
	test_start("Formatted output");
	int length = snprintf(output, sizeof(output), "%s %d %04X %08lx", "RAM", -17, 0x5aa5u, 0x89abcdeful);
	test_eq_u32("snprintf length", sizeof(expected) - 1, length);
	test_eq_memory("string, signed and hexadecimal arguments", expected, output, sizeof(expected));
	return test_finish();
}
