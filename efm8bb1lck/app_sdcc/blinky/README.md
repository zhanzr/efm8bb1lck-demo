# blinky

Blinks LED0 (P1.4, active low) at ~5 Hz using a Timer2 interrupt. SYSCLK is
the default 24.5 MHz HFOSC / 8 = 3.0625 MHz; Timer2 runs at SYSCLK/12 with a
16-bit auto-reload that fires at ~10 Hz, toggling the LED each interrupt.

The source lives in `src/`, plus a patched copy of the SDK's `si_toolchain.h`
in `inc/` (see toolchain notes). `build.sh` produces `build/blinky.hex` and
`flash.sh` programs it onto the board.

## Build

```
C:\msys64\usr\bin\bash.exe build.sh
```

Runs `sdcc -> packihx` and produces `build/blinky.hex`.

## Flash

```
C:\msys64\usr\bin\bash.exe flash.sh
```

Auto-detects the on-board C2 debugger and flashes via `flash8051.exe`.
See the [board README](../../README.md#flashing-over-c2) for details.

## Toolchain notes (SDCC)

* **Watchdog:** the CIP-51 watchdog is enabled by default after reset. SDCC's
  crt0 startup has no `SiLabs_Startup()` hook, so the watchdog is disabled at
  the very top of `main()` with the `0xDE/0xAD` key sequence.
* **`inc/si_toolchain.h`:** the SDK's `si_toolchain.h` has an SDCC macro bug -
  `SI_SFR16` has unbalanced parentheses and fails to compile. This copy fixes
  it to `__at (((address+1U)<<8) | address)`. The SDK's
  `si8051Base\stdint.h/stdbool.h` are intentionally left off the include path
  so SDCC uses its own C99 headers.
* **PATH:** `build.sh` prepends the SDCC `bin` dir (converted to POSIX form
  with `cygpath`) so sdcc can find its helper programs `cc1`/`sdcpp`.
* **Memory:** built with `--iram-size 256 --xram-size 256 --code-size 8192`
  matching the EFM8BB10F8G (512 B SRAM, 8 KB flash).
