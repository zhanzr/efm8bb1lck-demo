# EFM8BB1 LCK

![EFM8BB1 LCK board](board_0.jpg)

Low-cost 8-bit development board with the **EFM8BB10F8G** (Busy Bee family)
on board.

## Target MCU

| Feature  | Value |
|----------|-------------------------------|
| Core     | CIP-51, 8051 instruction set |
| Flash    | 8 KB                         |
| SRAM     | 512 B (256 B IRAM + 256 B XRAM) |
| Speed    | up to 25 MHz (default SYSCLK 24.5 MHz / 8) |

## On-board resources

| Resource        | Signal | Notes |
|-----------------|--------|-------|
| LED0            | P1.4   | active low |
| Button0         | P0.2   | active low (pressed = 0) |
| UART0 TX/RX     | P0.4/P0.5 | routable via crossbar (see below) |
| C2 debugger     | C2CK/C2D | on-board, USB powered; **no virtual COM port** |

> **UART note:** the on-board C2 debugger does not expose a virtual COM port,
> so `printf` over UART0 (P0.4/P0.5) is not visible on the PC. Use an external
> USB-UART adapter on P0.4/P0.5 if you need serial output.

## Toolchain environment

Shared paths live in [`env.sh`](env.sh) (SDK, SDCC, plus the 8051 flash tools
`flash8051` / `device8051`). Override any path with an environment variable,
e.g.:

```
SDK=D:\my\sdk .\app_sdcc\blinky\build.sh
```

## Building an app

```
C:\msys64\usr\bin\bash.exe app_sdcc/blinky/build.sh
```

Produces `build/blinky.hex`.

## Flashing over C2

The LCK's on-board debugger is a **USB-HID C2 debugger** (VID 0x10C4, PID
0x8253, device description `EFM8LCK`, no virtual COM port). It is reached by
Silicon Labs' dedicated 8051 CLI tools, **not** by Simplicity Commander (whose
J-Link backend cannot enumerate it).

Connect the board via USB and confirm it is seen:

```
device8051.exe -slist     # -> device (LCK0061211) { ... SerialNo = LCK0061211 ... }
```

Then flash a hex:

```
flash8051.exe -sn <SERIAL> -tif c2 -upload <file.hex>
# e.g. flash8051 -sn LCK0061211 -tif c2 -upload app_sdcc/blinky/build/blinky.hex
```

The app folder ships a `flash.sh` that auto-detects the serial and flashes its
own `build/blinky.hex`:

```
./app_sdcc/blinky/flash.sh
```

If several kits are connected, set `EFM8_SERIAL` in `env.sh` to the board's
serial number (from `device8051 -slist`).

## Apps

| App    | SDCC |
|--------|------|
| [blinky](app_sdcc/blinky/) - 5 Hz LED blink on P1.4 via Timer2 | |
| [crc_bench](app_sdcc/crc_bench/) - hardware CRC0 vs software CRC-16 benchmark | |
