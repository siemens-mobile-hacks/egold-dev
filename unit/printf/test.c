#include <stdbool.h>
#include "printf.h"
#include "sio.h"

_Static_assert(sizeof(void *) == 4, "Expected C166 large model");

int test_main(void) {
	static const char expected[] = "RAM -17 5AA5 89abcdef";
	char output[sizeof(expected)];
	int length = snprintf(output, sizeof(output), "%s %d %04X %08lx", "RAM", -17, 0x5aa5u, 0x89abcdeful);
	sio_puts("TAP version 13\n1..1\n");
	bool passed = length == sizeof(expected) - 1;
	for (size_t i = 0; passed && i < sizeof(expected); i++)
		passed = output[i] == expected[i];

	printf("%sok %d - formatted output\n", passed ? "" : "not ", 1);
	return !passed;
}
