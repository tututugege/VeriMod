#!/bin/bash
# Run a shard of XiangShan Rob formal slices on an EDA compute node.
# Usage: run_shard.sh <shard_file> <res_dir> <jobs>
set -u
SHARD="$1"
RES="$2"
JOBS="${3:-24}"
BASE="/nfs_global/S/houruyao/xs_rob_formal"
ESBMC="/nfs_global/S/houruyao/tools/esbmc"
mkdir -p "$RES"
{
  sha256sum "$ESBMC" "$BASE/run_shard.sh" 2>/dev/null || true
  find "$BASE/out" -type f | sort | xargs sha256sum 2>/dev/null || true
  while read -r sl; do
    [ -z "$sl" ] && continue
    sha256sum "$BASE/slices/$sl/miter_${sl}.cpp" 2>/dev/null || true
    [ -f "$BASE/slices/$sl/rtl_Rob_${sl}.h" ] && sha256sum "$BASE/slices/$sl/rtl_Rob_${sl}.h"
  done < "$SHARD"
} > "$RES/manifest_$(hostname).sha256"

run_one() {
  local sl="$1"
  local log="$RES/${sl}.log"
  local tsv="$RES/${sl}.tsv"
  local t0 t1 wall rc verdict gen rem prop
  t0=$(date +%s%3N)
  (
    ulimit -v 33554432
    timeout 300 "$ESBMC" \
      --std c++20 -DLLMCPP_FORMAL_MODE -DLLMCPP_FORMAL_ESBMC \
      -I "$BASE/out" -I "$BASE/slices/$sl" \
      --bitwuzla --no-pointer-check --no-bounds-check --no-div-by-zero-check --no-align-check \
      --unwind 35 \
      "$BASE/slices/$sl/miter_${sl}.cpp"
  ) > "$log" 2>&1
  rc=$?
  t1=$(date +%s%3N)
  wall=$(awk "BEGIN{printf \"%.2f\", ($t1 - $t0)/1000.0}")
  if [ "$rc" -eq 0 ] && grep -q "VERIFICATION SUCCESSFUL" "$log"; then
    verdict="PASS"
  elif [ "$rc" -eq 124 ]; then
    verdict="TIMEOUT"
  elif grep -q "Out of memory\|bad_alloc" "$log"; then
    verdict="OOM"
  elif grep -q "PARSING ERROR\|CONVERSION ERROR" "$log"; then
    verdict="ERR"
  elif grep -q "VERIFICATION FAILED" "$log"; then
    verdict="FAIL"
  else
    verdict="RC_${rc}"
  fi
  gen=$(grep -m1 "Generated .* VCC" "$log" | sed -E 's/.*Generated ([0-9]+) VCC.*/\1/' || echo 0)
  rem=$(grep -m1 "remaining after simplification" "$log" | sed -E 's/.* ([0-9]+) remaining.*/\1/' || echo 0)
  prop=$(grep -A 2 "Violated property:" "$log" | tail -n 1 | tr '\t' ' ' | sed 's/^ *//' || true)
  printf "%s\t%s\t%s\t%s\t%s\t%s\t%s\n" "$sl" "$verdict" "$wall" "${gen:-0}" "${rem:-0}" "$rc" "$prop" > "$tsv"
}
export -f run_one
export RES BASE ESBMC

cat "$SHARD" | xargs -P "$JOBS" -I {} bash -c 'run_one "$@"' _ {}
{
  while read -r sl; do
    [ -z "$sl" ] && continue
    sha256sum "$RES/${sl}.log" "$RES/${sl}.tsv" 2>/dev/null || true
  done < "$SHARD"
} > "$RES/manifest_$(hostname)_outputs.sha256"
echo "SHARD_DONE $(hostname) $(wc -l < "$SHARD")" > "$RES/done_$(hostname).flag"
