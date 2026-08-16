# eight_bit_prj

8-bit microcontroller projects, organized by **board**. Each board folder holds
its own apps, built exclusively with **SDCC**. All build/flash automation is
plain POSIX `sh`, so it runs under MSYS2/Git-Bash on Windows or any Unix shell.

Each board folder carries a `README.md` (board description and flashing
instructions), an `env.sh` (toolchain/SDK paths shared by that board's
scripts), and app folders under `app_<toolchain>/`. To add a new board, copy a
board folder and adjust `env.sh`, `README.md` and any board-specific pins in
the app sources.

## Boards

| Board              | MCU                 | Apps |
|--------------------|---------------------|------|
| [efm8bb1lck](efm8bb1lck/) | EFM8BB10F8G (8051) | app_sdcc/blinky, app_sdcc/crc_bench |

## Toolchains & prerequisites

* [SDCC](https://sdcc.sourceforge.net/) 4.6.0
* [Silicon Labs Simplicity Studio 5](https://www.silabs.com/developers/simplicity-studio)
  * 8051 SDK v4.3.1
  * 8051 flash CLI tools (`flash8051`, `device8051`, in `developer/adapter_packs/`)

Paths to all of the above are configured in each board's `env.sh` and can be
overridden with environment variables.

## Running the `.sh` scripts

The scripts are plain POSIX `sh`. On Windows run them with **MSYS2** (preferred)
or the Git-for-Windows bash bundled with Simplicity Studio:

```
C:\msys64\usr\bin\bash.exe <board>/app_sdcc/blinky/build.sh
```

or from inside a bash shell: `./build.sh`. On Linux/macOS just run them
directly (adjust the paths in `env.sh`).

## Build & flash quick reference

```
# build an app (blinky, crc_bench, ...)
<board>/app_sdcc/<app>/build.sh         # -> build/<app>.hex

# flash it over the on-board C2 debugger
<board>/app_sdcc/<app>/flash.sh
```

See the board `README.md` for flashing details.
