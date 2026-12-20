# Memory map and address wiring

## SRAM capacity

The project uses 2 KiB (2048 bytes) of SRAM, as confirmed by the project owner. The firmware header identifies the memory device as a DS2016. The supplied schematic labels the device generically as `RAM`.

A 2 KiB memory device requires eleven address bits:

- A0 is the least-significant address bit.
- A10 is the most-significant address bit used by this SRAM.
- The address range within the SRAM is `0x000` through `0x7FF`.

## Address space used by the current loader

The active `program[]` array contains 14 bytes. `load_program()` writes it sequentially beginning at address zero.

| SRAM address | Contents |
|---|---|
| `0x0000`-`0x000D` | 14-byte active Z80 demonstration program |
| `0x000E`-`0x07FF` | Not written by the current `program[]` loader |

The loader iterates from `0` to `sizeof(program) - 1`, writes the current loop index to the address bus, and writes the corresponding byte to the data bus.

## Important address-decoding limitation

The firmware exposes only eleven address lines in its `A[]` array. The supplied schematic connects Z80 A0-A10 to the SRAM's A0-A10 pins, but does not show how Z80 A11-A15 are used to select a unique 2 KiB window. The Arduino's active I/O handler also does not call `read_address_bus()` to decode an I/O address.

For that reason, this repository documents the **SRAM's local address range** (`0x000`-`0x7FF`) and the **loader's write range** (`0x0000`-`0x000D`), but does not claim a fully decoded 64 KiB Z80 memory map. The precise CPU-visible address behavior cannot be established from the supplied code and schematic alone.
