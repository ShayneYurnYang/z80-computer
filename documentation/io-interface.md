# I/O interface

## Demonstration protocol

The active Z80 program uses I/O port `0x67`:

- `IN A,(0x67)` reads an input byte.
- `OUT (0x67),A` writes a byte.

The Arduino Mega implements the data transfer by observing `/IORQ`, `/RD`, and `/WR` in `loop()`.

## I/O read from the Z80's perspective

When `/IORQ` is LOW and `/RD` is LOW, the Arduino:

1. Reads its button input (`BUTT`, defined as Arduino pin 18).
2. Changes the Arduino data bus pins to outputs.
3. Places either `0x01` or `0x00` on the data bus, depending on whether `digitalRead(BUTT)` is HIGH or LOW.

The Z80 receives that byte as the result of its `IN` instruction.

## I/O write from the Z80's perspective

When `/IORQ` is LOW and `/WR` is LOW, the Arduino:

1. Reads the eight data bus pins.
2. Prints the resulting integer to the serial monitor using `Serial.println()`.

Serial communication is initialized at 9600 baud.

## Behavior of the active Z80 program

The program initializes register B to zero and repeatedly reads the input. If the input is zero, it branches directly back to the input instruction. If the input is nonzero, it increments B, copies the new B value into A, and writes A to the output port.

This is level-based polling, not button-edge detection. If the input remains HIGH over repeated polls, the program can increment B repeatedly.

## Port-address decoding limitation

Although the Z80 test program uses port `0x67`, the Arduino's active I/O handler checks `/IORQ`, `/RD`, and `/WR` but does not inspect the address bus. The helper `read_address_bus()` exists in the sketch, but it is not called by the active I/O handler. Therefore, the firmware shown here does not restrict the input/output behavior to port `0x67`; it responds to I/O cycles generally.
