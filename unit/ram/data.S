	.data
	.balign 2
	.globl _image_start
	.globl _image_tail
_image_start:
	.short 0x5aa5
	.space 0xfffe
_image_tail:
	.short 0x1234

	.bss
	.balign 2
	.globl _bss_first
	.globl _bss_last
_bss_first:
	.space 0x1c0000
_bss_last:
	.space 2
