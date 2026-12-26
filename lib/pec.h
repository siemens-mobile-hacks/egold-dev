#pragma once

#include "egold.h"

#define PEC_CHANNELS_PER_LEVEL 4

struct pec_pointers {
	uint16_t source;
	uint16_t destination;
};

// The pointers are in the internal RAM: channels 0-7, 8-11 and 12-15.
#define PEC_POINTERS ((volatile struct pec_pointers __huge *) 0xFCE0)
#define PEC_POINTERS_8 ((volatile struct pec_pointers __huge *) 0xFCD0)
#define PEC_POINTERS_12 ((volatile struct pec_pointers __huge *) 0xFCC0)
