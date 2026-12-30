	.section .huge_data,"a",@progbits
	.balign 2
	.globl _dsp_instruction_images
_dsp_instruction_images:
	.incbin "dsp/instructions-images.bin"
	.balign 2
	.globl _dsp_instruction_golden
_dsp_instruction_golden:
#if !defined(DSP_CAPTURE)
	.incbin "dsp/instructions-golden.bin"
#endif
