# E-GOLD bare-metal development

Experimental C60 Test point boot via ASC0 at 115200 8N1. The phone must
already accept the normal Mask ROM RAM loader. No flash programming is involved.
The bus settings and RAM probe follow the C60 Freia loader. The startup and printf-output
tests passed on hardware. The loader sets P4.1 high and omits the periodic
T3 handler used by Freia. Long-term power retention is unverified.

## Build and run

Install llvm-c166 (c166-clang and c166-llvm-* on PATH), CMake 3.20+,
Node.js 22.18+ and pnpm 12. From the project root:

```sh
cmake -S . -B build
cmake --build build
./unit/run.sh startup -d /dev/ttyUSB0
```

The runner builds the requested target and loader, then uses boot.sh.
The first boot installs the locked host dependencies. Auto ignition pulses DTR
for 500 ms with 250 ms gaps until the phone replies A0. Use --invert-ignition
for an inverted DTR cable or --no-ignition for manual power-on. The connection timeout is 30 seconds.

For a standalone application, call egold_app(name sources...) in CMake,
implement int main(void), then run ./boot.sh -d DEVICE path/to/name.bin.
This streams raw UART output until interrupted. Use --loader FILE to override
build/loaders/ramloader.bin.

For a test, add add_unit_test(name sources...) in unit/CMakeLists.txt.
Implement int test_main(void), emit TAP through sio_puts and return zero
on success. The test wrapper sends EOT (04) followed by status 00 or 01.
The --test reader forwards complete lines to stdout. Success requires
status 00, a single flat TAP plan (1..N), N passing results and no failing
results or bailouts. Ten seconds of silence cause a timeout.

## Memory and wire protocol

- Mask ROM: sync 55 → A0, LEN8 + loader + XOR8 → A5. Entry 00:FA00.
- RAM loader: A6 after RAM probe, LEN16 little-endian + app + XOR8 → A5,
  then jump to 00:0200. This final A5 is specific to this loader.
  Both XORs cover payload bytes only. Loader errors send 5A and reset.
- The application image and BSS share 0200–AFFF. B000–BFFF is reserved
  for the descending R0 stack. The system stack starts at FDFE.
  Startup clears BSS with identity mapping and interrupts off. For the LLVM
  C166 large model, DPP1 maps page 2 and DPP2 maps page 1. R0 starts at
  8000, so its first push lands at physical BFFE. DPP0 and DPP3 stay
  identity mapped. Use __sfr for peripheral registers.
  Initialized data is loaded in place. ASC0 keeps the ROM baud rate.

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
