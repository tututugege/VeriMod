#!/bin/bash
# isolated speed of one model: replays 50k cycles of one trace (SPEED_TEST, default the design's longest trace, named
# in ./speed_test by prep), min of 5 runs, ns/cycle (incl. loading inputs).
# A guide only: in the composed tile a unit's cost can differ; the final decision is a tile-level measurement.
cd "$(dirname "$0")"; DUMP=${DUMP:-$(cd dump 2>/dev/null && pwd -P || (cd ../dump && pwd -P))}; N=$1; mkdir -p bin
FP=""; [ -f fp_soft.ldflags ] && FP=$(cat fp_soft.ldflags)
clang++ -std=c++20 -O3 -march=native -mllvm -inline-threshold=1000 -I. -DMODEL=$N -include $N.h unittime.cpp $FP -o bin/time_$N 2> bin/time_$N.err || { echo "BUILD FAILED"; exit 1; }
i=$(python3 -c "import json,sys;print(json.load(open('units_io.json'))[sys.argv[1]]['instances'][0])" $N)
T=${SPEED_TEST:-$(cat speed_test 2>/dev/null)}; [ -n "$T" ] && [ -d $DUMP/$T ] || T=$(ls $DUMP | head -1)
for k in 1 2 3 4 5; do bin/time_$N $DUMP/$T/$i.uio.zst 50000 2>/dev/null | cut -d' ' -f1; done | sort -n | head -1 | sed "s/^/$N: /; s/$/ ns\/cycle (isolated)/"
