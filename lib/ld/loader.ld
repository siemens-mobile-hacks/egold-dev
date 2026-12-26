ENTRY(_start)
MEMORY {
	IRAM (rwx) : ORIGIN = 0xfa00, LENGTH = 255
}
SECTIONS {
	.text : { KEEP(*(.text)) } > IRAM
}
