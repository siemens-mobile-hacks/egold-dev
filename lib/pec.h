#pragma once

#include "egold.h"

#define PEC_CHANNELS_PER_LEVEL 4

struct pec_pointers {
	uint16_t source;
	uint16_t destination;
};

// The pointers of the channels 0-7 are in the internal RAM.
#define PEC_POINTERS ((volatile struct pec_pointers __huge *) 0xFCE0)
