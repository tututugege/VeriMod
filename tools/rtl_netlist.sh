#!/bin/bash
# Hierarchical word-level netlist for tools/rtl_partition.py, any SystemVerilog design, via yosys + yosys-slang
# (one module per instance, named Type$path).  usage: rtl_netlist.sh TOP OUT.json FILE.sv... [-D DEFINE ...]
set -eo pipefail
TOP=$1; OUT=$2; shift 2
M=()
if [ -n "$YOSYS_SLANG" ]; then M=(-m "$YOSYS_SLANG")
elif ! yosys -q -p "help read_slang" >/dev/null 2>&1; then M=(-m slang); fi
YS=$(mktemp /tmp/verimod_netlist_XXXXXX.ys)
trap 'rm -f "$YS"' EXIT
printf 'read_slang --keep-hierarchy --top %s' "$TOP" > "$YS"
for a in "$@"; do printf ' %s' "$a" >> "$YS"; done
printf '\nhierarchy -top %s\nproc\nopt_clean\nwrite_json %s\n' "$TOP" "$OUT" >> "$YS"
yosys "${M[@]}" -q -s "$YS"
