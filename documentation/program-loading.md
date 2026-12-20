# Program-loading sequence

The Arduino Mega loads the active Z80 byte array into SRAM before releasing the Z80 from reset.

## Startup sequence

In `setup()`, the sketch:

1. Configures SRAM `/CE`, `/OE`, and `/WE` as outputs and drives them HIGH (inactive).
2. Configures the Z80 control pins and initializes the clock, wait, reset, and bus-request signals.
3. Starts USB serial communication at 9600 baud.
4. Configures Arduino pin 18 as the button input.
5. Drives the clock HIGH and calls `load_program()`.
6. Waits one second, prints `end load`, and drives `RESET` HIGH to release the Z80.

## `load_program()` operation

The function follows this sequence:

1. Drive Z80 `RESET` LOW.
2. Generate four clock cycles. The source comment notes a three-cycle reset requirement; the implementation uses four cycles.
3. Configure the Arduino address and data bus pins as outputs.
4. Iterate over the active `program[]` array.
5. For each byte, place the loop index on the address bus and the program byte on the data bus.
6. Drive SRAM `/CE` and `/WE` LOW to perform a write.
7. After the delay, return `/WE` and `/CE` HIGH.
8. After all bytes have been written, return the Arduino address and data pins to input mode.

The function does not release Z80 reset itself. `setup()` drives reset HIGH after a one-second delay.

## Current program bytes

The active program in `firmware/z80.ino` is:

```text
06 00    LD B,0
DB 67    IN A,(0x67)
FE 00    CP 0x00
28 04    JR Z,+4
04       INC B
78       LD A,B
D3 67    OUT (0x67),A
18 F4    JR -12
```

The branch at `0x0006` returns to the loop when the input is zero. A nonzero input increments B, copies B to A, outputs A, and then returns to the input instruction.

## Timing note

`delay_custom()` calls Arduino `delay(1)`. It is used between clock transitions and SRAM control transitions. The resulting clock and bus timing should not be described as a precision clock frequency based only on this source; it depends on the rest of the loop and GPIO operations as well.
