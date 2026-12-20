# Known limitations and schematic notes

This document records details that should remain visible to anyone reviewing or attempting to reproduce the archived project.

## Original hardware is not available

The project owner confirms that the physical prototype was completed and the Z80 successfully executed programs loaded by the Arduino. The original parts are no longer available, and no photographs of the completed hardware remain. The repository preserves the sketch and the V3 circuit schematic as a record of the project.

## LCD was planned, not implemented

The V3 schematic includes an LCD connected to the Arduino Mega's I2C pins. The project owner confirmed that the LCD was planned but was not implemented. The firmware contains no LCD initialization or display code.

The firmware defines Arduino pin 20 as `/M1` and pin 21 as `/BUSREQ`. Those are also the Mega's SDA and SCL pins. The LCD connection shown in the schematic would therefore conflict with the firmware pin assignments if both were enabled as drawn.

## Button pin discrepancy

The firmware defines `BUTT` as Arduino Mega pin 18 and configures it as an input. In the archived V3 schematic, the button/LED branch appears to connect to a different Mega pin (the diagram shows a branch from pin 51 through a 220-ohm resistor and LED). The archived materials do not establish which connection matches the physical prototype. Do not use the schematic as a build-ready button wiring instruction without resolving this discrepancy.

## Upper address lines and memory decoding

The firmware's address array contains eleven pins, A0-A10. The schematic shows those lower eleven Z80 address lines connected to the 2 KiB SRAM, but does not show a decoder using Z80 A11-A15 to select a unique 2 KiB address window. A complete CPU-visible memory map cannot be confirmed from the archived files.

## Bus-arbitration helpers are not part of the active flow

`take_bus()` and `release_bus()` are defined and use `/BUSREQ` and `/BUSACK`, but they are not called by `setup()` or the active `loop()` flow. They should be described as helper functions present in the source, not as a confirmed step in program loading.

## RAM diagnostic helper is not called automatically

`read_ram()` is defined as a diagnostic helper, but its call is commented out in `setup()`. Likewise, `read_address_bus()` is defined but is not used by the active I/O handler.

## Clock timing

The sketch toggles the Z80 clock from the main loop and uses `delay_custom()`, which calls `delay(1)`. This is a software-generated clock, not a documented fixed-frequency oscillator. No measured clock-frequency result is included in the archived files.

## Reproduction checklist

Before building a new version, resolve and verify:

- The button's actual Arduino pin and its electrical biasing.
- Whether the LCD is omitted or moved to pins that do not conflict with `/M1` and `/BUSREQ`.
- How Z80 A11-A15 are handled and how the SRAM address window is selected.
- The complete timing and bus-control requirements for the intended Z80 and SRAM parts.
- The physical circuit against the schematic, since the original prototype is no longer available for comparison.
