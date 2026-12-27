ENTRY(_start)
MEMORY {
	RAM (rwx) : ORIGIN = 0x020000, LENGTH = 0x1e0000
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
	/* Data of any size. It is the last one, so it does not move the paged data across a page boundary. */
	.huge_data : { *(.huge_data) } > RAM
	__stack_top = 0x8000;
}
