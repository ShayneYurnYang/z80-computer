# Pin assignments

This table is transcribed from the `#define` values and bus arrays in `firmware/z80.ino`. Signal names beginning with `/` are active-low signals.

## Shared data bus

| Bus bit | Arduino Mega pin | Firmware definition |
|---|---:|---|
| D0 | 2 | `D[0]` |
| D1 | 3 | `D[1]` |
| D2 | 4 | `D[2]` |
| D3 | 5 | `D[3]` |
| D4 | 6 | `D[4]` |
| D5 | 7 | `D[5]` |
| D6 | 8 | `D[6]` |
| D7 | 9 | `D[7]` |

## Address bus used by the loader

| Address bit | Arduino Mega pin | Firmware definition |
|---|---:|---|
| A0 | 49 | `A[0]` |
| A1 | 47 | `A[1]` |
| A2 | 45 | `A[2]` |
| A3 | 43 | `A[3]` |
| A4 | 41 | `A[4]` |
| A5 | 39 | `A[5]` |
| A6 | 37 | `A[6]` |
| A7 | 35 | `A[7]` |
| A8 | 33 | `A[8]` |
| A9 | 31 | `A[9]` |
| A10 | 29 | `A[10]` |

The `A[]` array contains eleven lines. The supplied schematic shows the Z80's A0-A10 lines connected to the SRAM's A0-A10 inputs. It does not show Z80 A11-A15 connected to an address decoder or to the SRAM.

## Z80 control signals connected to the Arduino

| Signal | Arduino Mega pin | Arduino direction in `setup()` | Purpose in the sketch |
|---|---:|---|---|
| `/IORQ` | 11 | Input | Detects an I/O request |
| `/MREQ` | 12 | Input | Detects a memory request |
| `CLK` | 13 | Output | Software-generated Z80 clock |
| `/RD` | 14 | Input | Detects a read cycle |
| `/WR` | 15 | Input | Detects a write cycle |
| `/BUSACK` | 16 | Input | Read by the bus-arbitration helper functions |
| `/WAIT` | 17 | Output | Initialized HIGH; no later active control logic in the main loop |
| `RESET` | 19 | Output | Held LOW during loading, then driven HIGH |
| `/M1` | 20 | Input | Configured but not used by the active main loop |
| `/BUSREQ` | 21 | Output | Initialized HIGH; used by helper functions that are not called in the active flow |

## SRAM control signals

| SRAM signal | Arduino Mega pin | Active level | Purpose |
|---|---:|---|---|
| `/CE` | 23 | LOW | Chip enable |
| `/OE` | 25 | LOW | Output enable |
| `/WE` | 27 | LOW | Write enable |

The sketch initializes all three SRAM controls HIGH and asserts them LOW as required by its loading and memory-cycle code.

## Other Arduino connections

| Function | Arduino Mega pin | Notes |
|---|---:|---|
| Button input | 18 | Configured as `INPUT`; sampled during Z80 I/O reads |
| Serial output | USB serial | `Serial.begin(9600)`; I/O write data is printed as a decimal value |

## Cross-check before recreating the circuit

The archived schematic includes an LCD connected to the Mega's I2C pins (SDA/SCL, pins 20/21), while the firmware assigns pins 20 and 21 to `/M1` and `/BUSREQ`. The project owner confirmed that the LCD was planned but not implemented. The button/LED branch in the schematic also appears to use a different Mega pin from the firmware's `BUTT` definition (pin 18). See [Known limitations and schematic notes](known-limitations.md).
