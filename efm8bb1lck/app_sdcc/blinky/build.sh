#!/bin/sh
# =============================================================================
# app_sdcc/blinky/build.sh  -  build blinky with SDCC 4.6.0
#
# Run with an MSYS2 / Git-for-Windows bash:
#   C:\msys64\usr\bin\bash.exe build.sh
# or simply:  ./build.sh
#
# Output: build/blinky.hex
# =============================================================================
set -e
cd "$(dirname "$0")"

# shellcheck disable=SC1091
. ../../env.sh

OUT=build
rm -rf "$OUT"
mkdir -p "$OUT"

# sdcc needs its own bin dir on PATH to find its helper programs (cc1, sdcpp).
# Convert the Windows path to POSIX form on MSYS2/Git-bash; fall back to the
# raw value on plain Linux.
if command -v cygpath >/dev/null 2>&1; then
  SDCC_BIN_POSIX="$(cygpath -u "$SDCC_BIN")"
else
  SDCC_BIN_POSIX="$SDCC_BIN"
fi
export PATH="$SDCC_BIN_POSIX:$PATH"

cp src/blinky.c "$OUT"/
cd "$OUT"

echo "[1/2] Compiling + linking blinky.c ..."
"$SDCC_BIN\sdcc.exe" -mmcs51 --model-small --iram-size 256 --xram-size 256 --code-size 8192 --std-sdcc99 -I"..\inc" -I"$SDK\Device\EFM8BB1\inc" blinky.c -o blinky.ihx

echo "[2/2] Generating HEX ..."
"$SDCC_BIN\packihx.exe" blinky.ihx > blinky.hex

echo ""
echo "*** Build OK: $OUT/blinky.hex ***"
