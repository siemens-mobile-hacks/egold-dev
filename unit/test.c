#include "sio.h"

int test_main(void);

int main(void) {
	int result = test_main();
	sio_putc('\x04');
	sio_putc(result != 0);
	return result;
}
