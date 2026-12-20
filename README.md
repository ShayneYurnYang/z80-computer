# Z80-Based Computer

A completed 8-bit computer project built around a Zilog Z80 CPU, 2 KiB of external SRAM, and an Arduino Mega used for program loading and basic I/O handling.

## Project status

**Completed prototype; original hardware is no longer available.** The project owner confirms that the Z80 successfully executed programs loaded by the Arduino Mega. The original firmware and circuit documentation have been preserved, but no photographs of the completed hardware remain.

This repository is therefore a technical record of the implementation, not a claim that the archived schematic is a fully verified, build-ready reproduction package. See [Known limitations and schematic notes](documentation/known-limitations.md) before attempting to recreate the circuit.

## What it does

- Uses a Z80 8-bit microprocessor with 2 KiB of external SRAM.
- Uses an Arduino Mega to write a byte array into SRAM while the Z80 is held in reset.
- Generates the Z80 clock from an Arduino GPIO pin in the firmware.
- Monitors Z80 memory and I/O control signals and controls the SRAM's active-low chip-enable, output-enable, and write-enable signals.
- Demonstrates input and output through Z80 I/O instructions using port `0x67` in the example program.

## Hardware

| Component | Role | Evidence |
|---|---|---|
| Zilog Z80 CPU | Executes the stored machine code | Circuit schematic and firmware |
| DS2016 SRAM, 2 KiB | Stores program bytes and data | Firmware header comment and project-owner confirmation |
| Arduino Mega | Loads SRAM, generates clock, and handles the example I/O interface | `firmware/z80.ino` |
| Push button | Example input read by the Arduino during a Z80 I/O read cycle | Firmware defines input pin 18; see schematic discrepancy below |
| LCD | Appears in the archived schematic, but was not implemented | Project-owner confirmation |

The archived schematic is [Z80 Circuit V3](hardware/z80-circuit-v3.pdf).

## System architecture

The Arduino Mega is connected to the Z80 and SRAM through shared address and data wiring. During program loading, the Arduino drives the address and data buses and asserts the SRAM write controls. During normal execution, the Z80 drives memory and I/O control signals; the Arduino responds to those signals and controls the SRAM enable lines.

See [System architecture](documentation/architecture.md), [Pin assignments](documentation/pin-assignments.md), and [Memory map](documentation/memory-map.md).

## Demonstration program

The active byte array in `firmware/z80.ino` is 14 bytes long. It is loaded starting at SRAM address `0x0000` and performs this loop:

1. Set register `B` to zero.
2. Read an input byte using `IN A,(0x67)`.
3. Compare the input with zero.
4. If the input is nonzero, increment `B` and copy the updated value into `A`.
5. Write `A` using `OUT (0x67),A`.
6. Repeat the input check.

The Arduino supplies the input byte during an I/O read cycle and prints the byte it sees on the data bus during an I/O write cycle. The current sketch does not inspect the address bus to verify that the I/O port is specifically `0x67`; the example program uses `0x67`, but the Arduino handler responds to I/O read/write cycles generally. See [I/O interface](documentation/io-interface.md).

## Repository contents

```text
z80-computer/
├── README.md
├── firmware/
│   └── z80.ino
├── hardware/
│   └── z80-circuit-v3.pdf
└── documentation/
    ├── architecture.md
    ├── io-interface.md
    ├── known-limitations.md
    ├── memory-map.md
    ├── pin-assignments.md
    └── program-loading.md
```

## Reproduction notes

The original hardware is no longer available, and the archived schematic contains unresolved differences from the firmware pin definitions. The documentation records those differences rather than silently guessing which revision was physically assembled. A new build should reconcile the button and LCD connections, confirm the upper Z80 address-line handling, and validate the wiring before power is applied.

## License

No license is currently specified. Unless a license is added, the repository should be treated as available for viewing but not automatically licensed for reuse.
