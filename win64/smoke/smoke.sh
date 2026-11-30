#!/usr/bin/env bash
# Build smoke.cpp with the MXE cross toolchain and run it under wine.
set -euo pipefail
T="${MXE_TARGET:-x86_64-w64-mingw32.shared}"
out="${1:-/tmp/smoke}"
mkdir -p "$out"
"$T-g++" -std=gnu++17 -O1 /opt/smoke/smoke.cpp -o "$out/smoke.exe" \
  $("$T-pkg-config" --cflags --libs Qt5Core libpcre) -ldl -liconv -lpthread
file "$out/smoke.exe"
wine "$out/smoke.exe"
