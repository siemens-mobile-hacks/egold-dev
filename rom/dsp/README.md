# PMB7850 DSP Mask ROM 1203

The ROM comes from a Siemens C60. Two dumps are identical.

| File | DSP address | Words | SHA-256 |
|---|---|---:|---|
| `1203-program-rom.bin` | `P:1000`–`P:FFFF` | 61440 | `736ece25891fad222448a6f87a92d519e4ee12cb96ec16da35367aaa44247dff` |
| `1203-data-rom.bin` | `D:4000`–`D:CFFF` | 36864 | `f00567f7ce5b1400ea65d83c0fd74fe5562e8528a4a135ec27f34d532db05aa1` |

The words are little-endian. `1203.txt` is the listing of the program ROM from `teak-disassembler`.
The listing also shows tables and other data of the program ROM as instructions.

The `dsp-rom-dump` test prints both ROMs as Intel HEX, the program ROM first. The dump takes about 110 seconds:

```sh
./unit/run.sh dsp-rom-dump -d /dev/ttyUSB0 | grep -a '^:' > /tmp/rom.hex
sed '/^:00000001FF/q' /tmp/rom.hex > /tmp/program-rom.hex
sed '1,/^:00000001FF/d' /tmp/rom.hex > /tmp/data-rom.hex
objcopy -I ihex -O binary /tmp/program-rom.hex /tmp/program-rom.bin
objcopy -I ihex -O binary /tmp/data-rom.hex /tmp/data-rom.bin
```
