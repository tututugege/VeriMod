#!/bin/bash
# build the unit check of one model: build_check.sh NAME -> bin/check_NAME (errors in bin/NAME.err)
cd "$(dirname "$0")"; mkdir -p bin
DC=""; [ -f gen/$1_dc.h ] && DC="-DDC_RULES -include gen/$1_dc.h"
FP=""; [ -f fp_soft.ldflags ] && FP=$(cat fp_soft.ldflags)
clang++ -std=c++20 -O2 -I. -DMODEL=$1 -include $1.h $DC unitcheck.cpp $FP -o bin/check_$1 2> bin/$1.err || { echo "BUILD FAILED $1"; exit 1; }
