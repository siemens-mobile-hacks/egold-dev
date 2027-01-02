# E-GOLD bare-metal development

Experimental C60 Test point boot via ASC0 at 115200 8N1. The phone must
already accept the normal Mask ROM RAM loader. No flash programming is involved.
The RAM probe follows the C60 Freia loader. The loader
and applications share timer T3 to keep the external watchdog running.

## Build and run

Install llvm-c166 (c166-clang and c166-llvm-* on PATH), CMake 3.20+,
Node.js 22.18+, pnpm 12 and Perl. From the project root:

```sh
cmake -S . -B build
cmake --build build
./unit/run.sh startup -d /dev/ttyUSB0
```

The runner builds the requested target and loader, then uses boot.sh.

The emulator [pmb887x-emu](https://github.com/siemens-mobile-hacks/pmb887x-emu) runs the same tests without a phone:

```sh
tools/unit.py -d siemens-c60 --unit-root egold-bsp/unit -u startup -- --headless
```

The first boot installs the locked host dependencies. Auto ignition pulses DTR
for 500 ms with 250 ms gaps until the phone replies A0. Use --invert-ignition
for an inverted DTR cable or --no-ignition for manual power-on. The connection timeout is 30 seconds.

For a standalone application, call egold_app(name sources...) in CMake,
implement int main(void), then run ./boot.sh --raw -d DEVICE path/to/name.bin.
This streams raw UART output until interrupted. Without --raw the tool reads the results of a unit test.
The build puts the loader of an application next to it as name.loader.bin. Use --loader FILE to override it.

## Registers and pins

`egold.h` provides the registers and pins of the selected board.
The headers in `lib/gen` are generated: change the descriptions in [hwdb](https://github.com/siemens-mobile-hacks/hwdb) and run `tools/gen_headers.pl c166 EGOLD_DEV/lib/gen` there.
Select another board with `cmake -DBOARD=NAME`, the default is `siemens-c60`.

| Name | Meaning |
|---|---|
| `GPT_T3CON` | Register `T3CON` of the module `GPT` |
| `GPT_T3CON_T3R` | Bit or field mask, multi-bit fields also have `_SHIFT` |
| `IRQ_CONTROL(ASC0_TX_IRQ)` | Interrupt control register of an interrupt, from `irq.h` |
| `GPIO_WA_DOG` | Pin by its board name, for `gpio_get()` and `gpio_toggle()` from `gpio.h` |

## Unit tests

Register a test with `add_peripheral_test(name sources...)` in
`unit/CMakeLists.txt`. Each test owns main and returns test_finish().

```c
#include "test.h"

static volatile uint16_t cleared;

int main(void) {
	test_start("RAM startup");
	test_eq_u32("startup clears BSS", 0, cleared);
	return test_finish();
}
```

Use test_category for headings, test_check for conditions, test_eq_u32 for
registers and test_eq_memory for byte comparisons. test_skip counts as a
skipped assertion. test_is_qemu is true in the emulator: skip there only a
check of something that QEMU leaves out on purpose. test_check_invariant reports
only failures.

| Helper | Use |
|---|---|
| `test_wait_for_flag()`, `test_delay_us()` | Bounded waits up to 160 ms that serve the external watchdog |
| `stopwatch_get()`, `stopwatch_elapsed_us()` | Time from T6, which belongs to the harness and overflows every 161 ms |
| `irq_set_handler()` | Writes the vector of an interrupt or trap into the RAM at address 0 |
| `test_expect_reset(name)` | The last check of a test: call it right before the reset, the host passes it unless the test reports a failure within a second |
| `test_expect_restart()` | Saves the counters in the RAM and asks the host to upload the test again after a reset by the internal watchdog |
| `test_is_after_restart()` | True in the second run |

A test can ask the host to act on the serial port. The host runs the commands in the printed order:

| Line | Action |
|---|---|
| `# HOST-CMD: SEND 0041ff` | Sends the bytes |
| `# HOST-CMD: SEND_SEQUENCE 4096` | Sends that many bytes that count from 0 and wrap after 255 |
| `# HOST-CMD: BREAK 20` | Holds a break for 20 ms |
| `# HOST-CMD: DTR 1` | Sets DTR, which switches the charger input of the phone with an auto-ignition cable |
| `# HOST-CMD: PRESS END_CALL` | Asks for a press of the key, the name is the one of `hwdb/board`. The emulator presses it, on a phone a person has five minutes |
| `# HOST-CMD: RELEASE END_CALL` | Asks for its release |
| `# HOST-CMD: WAIT 20` | Waits 20 ms, enough for the test to change the setup of ASC0 after printing |
| `# HOST-CMD: EXPECT 41` | Fails unless these bytes arrive |
| `# HOST-CMD: BAUDRATE 9600` | Changes the speed of the port |
| `# HOST-CMD: FORMAT 8E1` | Changes the format of the port: `8N1`, `8E1` or `8O1` |

Join several commands with `; ` in one line: `# HOST-CMD: WAIT 20; SEND 41`.
Put everything that follows a `BAUDRATE` or `FORMAT` into the same line, because the port loses input while it reopens.

An unexpected NMI, stack or class B trap prints `Bail out!` and stops: the test fails and the phone turns off.
A test may reset the chip once.
Only a reset by the internal watchdog before `EINIT` keeps the power, so only such a test can restart. `SRST` and a reset after `EINIT` turn the phone off.
The second upload always uses `ramloader`.
Register a test that needs the running internal watchdog with `add_peripheral_test(name KEEP_WATCHDOG sources...)`: its loader is then `ramloader-watchdog`.

`unit/trace` finds the place where code hangs. `trace_start()` clears a record in the internal RAM and arms the watchdog.
The code writes its step to `TRACE_STEP`, T4 records `IP`, `CSP`, `PSW` and `SP` after 10 ms, and `trace_print()` shows them after the restart.
The `scan` test prints the core and X-Bus registers of the chip.

The `rom-dump` test prints the 2 KiB boot ROM as Intel HEX and compares its hash with the PMB7850 ROM.
The dumps are in `rom/brom/SOC.bin`:

```sh
./unit/run.sh rom-dump -d /dev/ttyUSB0 | grep -a '^:' > /tmp/rom.hex
objcopy -I ihex -O binary /tmp/rom.hex rom/brom/pmb7850.bin
```

Like the PMB887x BSP, test_finish prints the TAP plan, a result line and a
NUL terminator. The reader requires results numbered consecutively
from 1, exactly one matching plan, no failures or bailouts and a final
`# result: PASS (0 failed)`. Rebuild older EOT-based tests before use.
Ten seconds of silence cause a host timeout.

## Instruction tests

The `isa-*` tests run instructions on the phone and compare the core with results that were captured there before.
Use them to check an emulator: a failure prints the code, the input, the expected and the actual changes.
The opcode map prints only the words with another length or trap, or the hash of the opcode.

| Test | Contents |
|---|---|
| `isa-alu` | Arithmetic and logic in every operand form, all operands of the byte operations |
| `isa-arith` | Shifts, multiplication, division, `PRIOR`, compare with increment, bits and bit fields |
| `isa-move` | Moves, addressing, `DPP`, `EXTP`, `EXTS`, word accesses to odd addresses |
| `isa-flow` | Jumps with all conditions and flags, calls and returns |
| `isa-sequences` | Instruction pairs, `PSW`, `SP`, `CP` and `MDx` as operands, code that changes itself |
| `isa-sfr` | Special registers as short operands and bits, with and without `EXTR`, `EXTPR` and `EXTSR`, and through their addresses |
| `isa-stack` | `STKOV` and `STKUN` limits for every instruction that moves `SP`, special registers on the stack |
| `isa-operands` | Odd addresses, pointers at the end of a segment, 1000 divisions without an overflow |
| `isa-adjacent` | Jumps right after a write of `PSW`, jumps and calls inside of `EXT*`, changing code, register bank in the bit-addressable memory |
| `isa-random` | 1000 random sequences with memory, stack, page and segment overrides and subroutines |
| `isa-opcode-map` | Every first word that is safe to run: its length or trap and a hash of the state |

The cases are in `unit/isa/corpus`, Perl scripts that call `add_case()` with the code and the changes of the base state.
The results are in `unit/isa/golden`. They have the hash of the corpus, so the build fails when the corpus is newer.
Capture them again after each change of a corpus:

```sh
./unit/isa/capture.sh alu /dev/ttyUSB0
```

It runs the test twice and stores the results only when both runs agree.
Take the results only from a phone, never from an emulator.

## DSP tests

The `dsp-*` tests measure the DSP of the PMB7850, an OakDSPCore with the Mask ROM 1203.
They use the boot commands of the ROM to read and write the DSP memory, and load small DSP programs for the rest.

| Test | Contents |
|---|---|
| `dsp-rom-dump` | Prints the program ROM and the data ROM, see `rom/dsp/README.md` |
| `dsp-memory` | Memory map, fixed words, what a DSP reset keeps |
| `dsp-mcs` | Flags, semaphores and interrupts between the MCU and the DSP |
| `dsp-interrupts` | Priority, nesting, context switch, `rep` and `bkrep` |
| `dsp-instructions` | 915 instruction forms with the results of the phone |
| `dsp-clock` | Clock sources and dividers, stop and wake-up of the core, work while the MCU does not read a flag |
| `dsp-chip-reset` | What a reset of the whole chip clears in the DSP, uses the internal watchdog |
| `dsp-timer` | Both timers |
| `dsp-xbiu` | Access of the DSP to the MCU bus and the time of a transfer |
| `dsp-cipher` | A5/1 and A5/2 with published vectors |
| `dsp-acs` | Add-compare-select unit for Viterbi algorithms |
| `dsp-modulator` | Speed and interrupt position of the modulator |
| `dsp-baseband` | Receiver buffers and the events of the GSM timer |
| `dsp-i2s` | Audio output: buffers, sample rates and the order of the channels |
| `dsp-i2s-format` | Frame format on the I2S pins. Only for a phone: the emulator moves whole samples and never changes these pins |
| `dsp-voice` | Voice input samples |

`dsp-baseband` never switches an output of the GSM timer to the RF part.

After a change of a DSP program run `unit/dsp/build_images.pl`. It needs `teak-assembler` and the `bsp` repository next to this one.
After a change of the instruction cases capture the results again. The script stores them only when two runs agree:

```sh
./unit/dsp/capture.sh /dev/ttyUSB0
```

## External watchdog

The C60 D0950 requires alternating WDOG edges. The first rising edge starts
monitoring. The next edge must follow T1 (up to 400 ms) and precede T2
(at least 2600 ms). See Siemens A60/A62/A65/C60/C61/MC60 level 2.5
service manual V2.1, page 38, and the C60 diagram set, pages 6 and 8.

The loader starts T3 and toggles WA_DOG about once per second while
receiving bytes. If the transfer stalls, the external watchdog can power
the phone off. The application inherits the pin level and elapsed ticks.
Do not reset T3 or change its clock while using this driver. It polls T3
without enabling interrupts. It assumes the boot clock (~25391 ticks/s).

Standalone applications call wdt_init() once and wdt_serve() frequently
from the main loop, including long waits. The default interval is 550 ms.
wdt_init_custom(ms) and wdt_set_interval(ms) clamp to 500–2000 ms.
wdt_get_elapsed_us() measures time since the last edge within one T3
period (~2.58 s). wdt_set_max_execution_time(ms) converts the deadline
to timer ticks once. Zero removes the software deadline. Stopping service
lets the power controller turn off the phone.

test_start initializes the driver. Assertions and categories refresh a
three-second service deadline. Call wdt_serve() while polling hardware
and test_watchdog_reset() when a long test makes progress. A stalled test
must not renew its own deadline indefinitely. Run the watchdog test with
`./unit/run.sh wdt -d /dev/ttyUSB1`.

## Memory and wire protocol

- Mask ROM: sync 55 → A0, LEN8 + loader + XOR8 → A5. Entry 00:FA00.
- RAM loader: A7 after RAM probe, LEN24 little-endian + app + XOR8 → A5,
  then jump to 02:0000. This final A5 is specific to this loader.
  Both XORs cover payload bytes only. Loader errors send 5A and reset.
- Rebuild the loader and applications together. Old images linked at 00:0200
  and loaders using A6 and LEN16 are incompatible with this protocol.
- The loader selects a 2 MiB window on CS1 or CS2. The image and BSS share
  020000–1FFFFF (1920 KiB). The first two segments stay outside the image
  to keep the stacks, registers and boot area separate.
- The C60 has 2 MiB of external RAM, which repeats in a wider window.
  010000–0107FF is the boot ROM and 010800–04FFFF is the internal SRAM.
  Both cover the external RAM; `ROMEN=0` in `SYSCON` uncovers it.
- Sequential code must not run from the SRAM at 04FFFE into the external RAM
  at 050000: the phone loses instructions. Jumps and data can cross this address.
- B000–BFFF is reserved for the descending R0 stack. The system stack starts
  at FDFE. Startup clears BSS with segmented writes and interrupts off,
  checking the watchdog at segment boundaries. For the LLVM
  C166 large model, DPP1 maps page 2 and DPP2 maps page 1. R0 starts at
  8000, so its first push lands at physical BFFE. DPP0 and DPP3 stay
  identity mapped. Use __sfr for peripheral registers.
  Initialized data is loaded in place. ASC0 keeps the ROM baud rate.
- Each function must fit within a single 64 KiB code segment. The total
  image limit does not change the compiler's limits on individual objects.
  Run ./unit/run.sh ram -d /dev/ttyUSB1 to test a transfer across 64 KiB
  and BSS clearing through the last segment.

## Host checks

```sh
pnpm install --frozen-lockfile
pnpm --dir host typecheck
pnpm --dir host test
```

## Formatted output

Include "printf.h" for printf, sprintf, snprintf and
their va_list variants. Console output goes to ASC0 via sio_putc. Use %u
for a 16-bit unsigned int and %lu or %08lX for a 32-bit unsigned long.
Floating point, long long and %n are disabled. The library sources and MIT
license are from eyalroz/printf at 22318ed6bd87b0d597b4a4868d5b00daf66540fd,
the same revision as the PMB887x BSP.

Run ./unit/run.sh printf-output -d /dev/ttyUSB1 to check formatting on hardware.
