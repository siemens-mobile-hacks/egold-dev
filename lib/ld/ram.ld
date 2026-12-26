ENTRY(_start)
MEMORY {
	RAM (rwx) : ORIGIN = 0x0200, LENGTH = 0xae00
}
SECTIONS {
	.text : { KEEP(*(.text.start)) *(.text .text.*) } > RAM
	.rodata : { *(.rodata .rodata.*) } > RAM
	.data : { *(.data .data.*) } > RAM
	.bss (NOLOAD) : ALIGN(2) {
		__bss_start = .;
		*(.bss .bss.* COMMON)
		. = ALIGN(2);
		__bss_end = .;
	} > RAM
	__stack_top = 0x8000;
}
