#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "egold.h"
#include "gen/dsp.h"

#define DSP_HW_ROM_VERSION 0x1203
#define DSP_HW_HARDWARE_VERSION 0xA030
#define DSP_HW_TRANSFER_WORDS 509
#define DSP_HW_DONE 0xA55A
// The index of the first data word of a transfer in the shared RAM.
#define DSP_HW_DATA_INDEX 3

#define DSP_HW_SHARED_ADDRESS 0xE800
// The words of the shared RAM. The word n is at the DSP address TEAK_SHARED_RAM_BASE + n.
#define DSP_HW_SHARED ((volatile uint16_t __sfr *) DSP_HW_SHARED_ADDRESS)

// A typedef, because the compiler drops __huge from the type of a function result.
typedef const uint8_t __huge dsp_image_t;

enum dsp_command {
	DSP_COMMAND_PLOAD,
	DSP_COMMAND_DLOAD,
	DSP_COMMAND_BRANCH,
	DSP_COMMAND_PREAD,
	DSP_COMMAND_DREAD,
};

// Starts the boot loop of the Mask ROM again.
bool dsp_hw_reset(void);
// Each function below fails the test when the DSP does not answer and then does nothing until the next reset.
bool dsp_hw_read(enum dsp_command command, uint16_t address, uint16_t *values, uint16_t words);
bool dsp_hw_write(enum dsp_command command, uint16_t address, const uint16_t *values, uint16_t words);
uint16_t dsp_hw_read_data(uint16_t address);
void dsp_hw_write_data(uint16_t address, uint16_t value);
// Loads the records of a container of teak-assembler and branches to its entry. Returns the end of the container.
dsp_image_t *dsp_hw_run_image(dsp_image_t *image);
// Runs a program until it writes DSP_HW_DONE to the word of the shared RAM. Returns NULL when it does not end.
dsp_image_t *dsp_hw_execute_image(dsp_image_t *image, uint16_t done_index);
