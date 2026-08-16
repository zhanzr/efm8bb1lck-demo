# crc_bench

Benchmarks the EFM8BB1's on-chip hardware CRC unit (CRC0) against a software
bitwise implementation of the **same** CRC-16/CCITT (polynomial 0x1021,
initial value 0x0000, MSB-first). Both implementations produce the same
result, so the only difference is speed - which is what the LED reports.

The board has no serial output, so the result is shown with the LED:

| Condition | LED |
|-----------|-----|
| Hardware CRC computing | ON |
| Software CRC computing | OFF |
| Hardware is faster | blink **4 Hz** for 10 s |
| otherwise | blink **1 Hz** for 10 s |
| CRC mismatch (bug) | solid ON |

The benchmark (timing + 10 s blink) loops forever.

## Build

```
C:\msys64\usr\bin\bash.exe build.sh
```

Runs `sdcc -> packihx` and produces `build/crc_bench.hex`.

## Flash

```
C:\msys64\usr\bin\bash.exe flash.sh
```

Auto-detects the on-board C2 debugger and flashes via `flash8051.exe`.
See the [board README](../../README.md#flashing-over-c2) for details.

## How it works

* A 128-byte test buffer in flash is CRC'd 16 times per timed run.
* Timer2 runs as a free-running 16-bit counter at SYSCLK/12; elapsed ticks
  around each run are compared (`hw_ticks` vs `sw_ticks`).
* The hardware CRC0 is fed byte-by-byte through `CRC0IN`; the software version
  uses the same shift-register model in C.
* `blink_led()` reconfigures Timer2 to a 125 ms interrupt that toggles the
  LED once per tick (4 Hz) or once per four ticks (1 Hz) for 10 seconds.

On this part the hardware CRC is roughly an order of magnitude faster, so the
expected result is a **4 Hz** blink. See the source `src/crc_bench.c`.
