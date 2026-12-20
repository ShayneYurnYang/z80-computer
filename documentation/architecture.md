# System architecture

## Overview

The system combines three main devices:

- **Z80 CPU:** executes the program stored in external SRAM.
- **2 KiB SRAM:** stores the Z80 machine-code program and provides memory for the processor.
- **Arduino Mega:** loads the program into SRAM, generates the clock used by the Z80, observes Z80 control signals, and provides the example I/O behavior.

The Arduino and Z80 share the address and data wiring shown in `hardware/z80-circuit-v3.pdf`. The Arduino changes the bus pin directions during the loading process so it can drive the buses while writing the program.

## Functional block diagram

```mermaid
flowchart LR
    A[Arduino Mega\nprogram loader and I/O handler]
    C[Z80 CPU]
    R[2 KiB SRAM]
    B[Button input\nfirmware pin 18]
    S[Serial monitor\n9600 baud]

    A <-->|8-bit data bus| C
    A <-->|11-bit address bus during loading| R
    C <-->|address and data buses| R
    A -->|clock and reset| C
    C -->|/MREQ, /RD, /WR| A
    C -->|/IORQ, /RD, /WR| A
    A -->|/CE, /OE, /WE| R
    B -->|sampled on I/O read| A
    A -->|prints data seen on I/O write| S
```

The diagram is a functional overview, not a replacement for the pin-level schematic. The detailed pin mapping is in [Pin assignments](pin-assignments.md).

## Operating phases

### 1. Initialization and program loading

The Arduino configures the SRAM control pins, configures the Z80 control pins, starts serial communication at 9600 baud, and calls `load_program()`. The loader holds the Z80 in reset, generates four clock cycles, drives the address and data buses, and writes each byte of the active `program[]` array to consecutive SRAM locations beginning at address zero.

### 2. Processor execution

After loading, the Arduino returns its address and data GPIO pins to input mode. In `setup()`, it waits one second and then drives the Z80 reset pin high to release the processor. The Arduino's `loop()` toggles the clock pin and services the Z80 memory and I/O control signals.

### 3. Memory access

The Arduino monitors the Z80's active-low `/MREQ`, `/RD`, and `/WR` signals. It drives the SRAM's active-low `/CE`, `/OE`, and `/WE` control pins accordingly. The code does not implement a separate address decoder for a unique 2 KiB CPU address window; see [Memory map](memory-map.md) and [Known limitations](known-limitations.md).

### 4. I/O demonstration

The active Z80 program polls I/O port `0x67`. On a Z80 I/O read cycle, the Arduino samples its configured button input and drives a one-byte value onto the data bus. On an I/O write cycle, the Arduino reads the data bus and prints the value to the serial monitor.
