#!/bin/bash
# Build (if needed) and print linker flags for Berkeley SoftFloat 3 wrapper (VeriMod/frame/fp_soft).
set -euo pipefail
DIR=$(cd "$(dirname "$0")" && pwd)
ROOT=$(cd "$DIR/../../.." && pwd)
SPIKE_PREFIX=${SPIKE_HOME:-${SPIKE_PREFIX:-$ROOT/tools/spike}}
OBJ="$DIR/fp_soft.o"
if [ ! -f "$OBJ" ] || [ "$DIR/fp_soft.cpp" -nt "$OBJ" ] || [ "$DIR/fp_soft.h" -nt "$OBJ" ]; then
  clang++ -std=c++20 -O3 -fPIC -I"$DIR" \
    -I"$SPIKE_PREFIX/include/softfloat" \
    -I"$SPIKE_PREFIX/include/berkeley-softfloat-3/source/include" \
    -c "$DIR/fp_soft.cpp" -o "$OBJ"
fi
echo "$OBJ -L$SPIKE_PREFIX/lib -Wl,-rpath,$SPIKE_PREFIX/lib -lsoftfloat"
