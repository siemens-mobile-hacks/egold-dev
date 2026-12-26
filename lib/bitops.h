#pragma once

#ifdef __ASSEMBLER__
#define BIT(n) (1 << (n))
#else
#define BIT(n) (1u << (n))
#endif

#define GENMASK(h, l) ((BIT((h) - (l)) * 2 - 1) << (l))
