#!/bin/sh
# =============================================================================
# app_sdcc/crc_bench/flash.sh  -  flash build/crc_bench.hex to the EFM8BB1
# LCK over the on-board HID C2 debugger, using the dedicated 8051 flash CLI
# (flash8051.exe). The debugger serial is auto-detected via device8051.exe.
#
# Requires build.sh to have been run first, and the board connected via USB.
# =============================================================================
set -e
cd "$(dirname "$0")"

# shellcheck disable=SC1091
. ../../env.sh

# Fail the pipeline if flash8051 itself fails (bash/MSYS2; no-op elsewhere)
set -o pipefail 2>/dev/null || true

HEX="build/crc_bench.hex"
if [ ! -f "$HEX" ]; then
  echo "ERROR: $HEX not found - run ./build.sh first"
  exit 1
fi

# Auto-detect the on-board C2 debugger serial if not set in env.sh
if [ -z "$EFM8_SERIAL" ]; then
  echo "Detecting EFM8LCK debugger ..."
  EFM8_SERIAL="$("$DEVICE8051" -slist 2>&1 | sed -n 's/^  SerialNo = \(.*\)$/\1/p' | head -n1)"
  if [ -z "$EFM8_SERIAL" ]; then
    echo "ERROR: no EFM8LCK debugger detected - is the board connected via USB?"
    echo "       (or set EFM8_SERIAL in env.sh)"
    exit 1
  fi
  echo "  found serial: $EFM8_SERIAL"
fi

echo "Flashing $HEX to $EFM8_PART over C2 (serial $EFM8_SERIAL) ..."
# One-line progress bar: strip CRs, then turn every LF into a CR so each
# progress update overwrites the previous line. `echo` adds the final LF.
"$FLASH8051" -sn "$EFM8_SERIAL" -tif c2 -upload "$HEX" 2>&1 \
  | tr -d '\r' | tr '\n' '\r'
echo
