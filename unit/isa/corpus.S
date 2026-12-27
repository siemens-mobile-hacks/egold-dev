#include "egold.h"
#include "layout.h"
#include ISA_CORPUS_INCLUDE

#if defined(ISA_CAPTURE) || !__has_include(ISA_GOLDEN_INCLUDE)
#define ISA_HAS_GOLDEN 0
#else
#define ISA_HAS_GOLDEN 1
#endif

	.section .rodata.isa,"a",@progbits
	.balign 2
	.globl _isa_golden, _isa_has_golden
_isa_golden:
#if ISA_HAS_GOLDEN
#include ISA_GOLDEN_INCLUDE
#if ISA_GOLDEN_HASH != ISA_CORPUS_HASH
#error The golden results belong to another corpus, run unit/isa/capture.sh
#endif
#endif
_isa_has_golden:
	.word ISA_HAS_GOLDEN
