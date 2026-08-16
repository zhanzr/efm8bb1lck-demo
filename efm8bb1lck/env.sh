#!/bin/sh
# =============================================================================
# efm8bb1lck/env.sh
#
# Shared environment for the EFM8BB1 LCK board, sourced by the app build/flash
# scripts. This repository builds exclusively with SDCC. Adjust the paths
# below to match your machine; every variable can be overridden from your
# environment.
#
# Paths are written in Windows backslash form so they pass through MSYS2 /
# Git-for-Windows argument handling untouched. Run the .sh scripts with an
# MSYS2 bash, e.g.:  C:\msys64\usr\bin\bash.exe app_sdcc/blinky/build.sh
# =============================================================================

# Silicon Labs 8051 SDK (v4.3.1)
: "${SDK:=D:\SiliconLabs\SimplicityStudio\v5\developer\sdks\8051\v4.3.1}"

# SDCC toolchain bin dir
: "${SDCC_BIN:=D:\SDCC\bin}"

# FLASH8051: dedicated 8051 flash CLI. Uses the HID transport, so it is the
# tool that talks to the LCK's on-board HID C2 debugger
# (VID_10C4&PID_8253, device desc "EFM8LCK"). Verified working.
: "${FLASH8051:=D:\SiliconLabs\SimplicityStudio\v5\developer\adapter_packs\c8051\flash8051.exe}"

# DEVICE8051: inspects/detects the on-board 8051 C2 debugger (returns the
# serial number used by FLASH8051).
: "${DEVICE8051:=D:\SiliconLabs\SimplicityStudio\v5\developer\adapter_packs\inspect_c8051\device8051.exe}"

# Target device part name (reference only; flash8051 auto-detects it)
: "${EFM8_PART:=EFM8BB10F8G}"

# On-board debugger serial number. If empty, flash.sh auto-detects it via
# DEVICE8051. Set it only when several kits are connected.
: "${EFM8_SERIAL:=}"

# Keep MSYS2 / Git-for-Windows from mangling native-tool arguments.
# Harmless no-ops on plain Linux.
export MSYS2_ARG_CONV_EXCL='*'
export MSYS_NO_PATHCONV=1
