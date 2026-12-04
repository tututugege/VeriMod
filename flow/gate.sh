#!/bin/bash
# VeriMod/flow/gate.sh SPEC WS RUN_DIR [--groups g1,g2|all] [--speed-groups g1,g2] -- after a run: is the generated design right, and how fast?
#  1. every unit's four checks again, with the frame files taken fresh from VeriMod/frame (not the agents' copies)
#  2. the zero-copy composed tile from all unit models (rtl_vlasm.py --compose --view)
#  3. the closed-loop chip on the selected gate_groups: PASS and completion cycle identical to the RTL chip -> RUN_DIR/gate.txt
#  4. speed comparison on speed_group (both native and DPI modes) -> RUN_DIR/speed.txt
set -e
FLOW=$(cd "$(dirname "$0")" && pwd); VERIMOD=$(dirname $FLOW); ROOT=$VERIMOD/..
SPEC=$(cd "$(dirname "$1")" && pwd)/$(basename "$1"); WS=$(cd "$2" && pwd); RD=$(mkdir -p "$3" && cd "$3" && pwd); shift 3
GATE_GRPS=${GATE_GROUPS:-}; SGROUPS=${SPEED_GROUPS:-}
while [ $# -gt 0 ]; do
  case "$1" in
    --groups) GATE_GRPS="$2"; shift 2 ;;
    --speed-groups) SGROUPS="$2"; shift 2 ;;
    *) shift ;;
  esac
done
J() { python3 $FLOW/spec.py $SPEC "$1"; }
if [ -z "$GATE_GRPS" ]; then
  GATE_GRPS=$(J "','.join(d['tests'].get('gate_groups', []))")
fi
GARG=(); [ -n "$GATE_GRPS" ] && GARG=(--groups "$GATE_GRPS")
SGARG=(); [ -n "$SGROUPS" ] && SGARG=(--groups "$SGROUPS")
# 1. unit checks with a pristine frame
V=$RD/verify_ws
if [ -e $V ] && [ "$GATE_RESUME" = 1 ]; then echo "resuming with the existing $V and unit checks"; else
[ -e $V ] && { echo "$V exists (GATE_RESUME=1 reuses it)"; exit 1; }
cp -R $WS $V; chmod -R u+w $V; mv $V/bin $RD/verify_bin_agents; mkdir $V/bin
for f in $VERIMOD/frame/*; do [ -f $f ] && case $(basename $f) in AGENT_GUIDE*|test_*) ;; *) cp $f $V/ ;; esac; done
for f in $VERIMOD/frame/scripts/*; do [ -f "$f" ] && cp "$f" $V/scripts/; done
[ -f $V/fp_soft.h ] && [ -f $VERIMOD/frame/fp_soft/fp_soft.h ] && cp $VERIMOD/frame/fp_soft/fp_soft.h $V/
[ -f $V/vec_soft.h ] && [ -f $VERIMOD/frame/vec_soft/vec_soft.h ] && cp $VERIMOD/frame/vec_soft/vec_soft.h $V/
bash $FLOW/check_units.sh $V $(J "d['dumps']") $RD/unit_checks.txt
fi
# 2. composed tile
UNITS=$(python3 -c "import json; print(' '.join(sorted(json.load(open('$V/units_io.json')))))")
MODELS=$(echo $UNITS | tr ' ' ',')
[ -e $RD/tile ] && mv $RD/tile $RD/tile_prev_$(date +%s)
# in-place next state (tools/rtl_inplace.py, from the models' compiled code): no per-cycle q = d copy; a unit whose
# ph_next never reads a register after writing it updates q directly, the others refresh only the bytes they both read
# and write (VERIMOD_NO_INPLACE=1: the plain q/d frame)
IP=""; [ "$VERIMOD_NO_INPLACE" = 1 ] || { python3 $VERIMOD/tools/rtl_inplace.py $V $RD/inplace.json $UNITS > $RD/inplace.log 2>&1 && IP=--inplace-plan=$RD/inplace.json || { echo "inplace plan failed (plain q/d)"; tail -3 $RD/inplace.log; }; }
IS_NATIVE=$(J "bool(d.get('native'))")
PROFDATA=""
if [ "$IS_NATIVE" = True ] && [ "${VERIMOD_PGO:-0}" != 0 ]; then
  for cand in llvm-profdata llvm-profdata-18 llvm-profdata-19 llvm-profdata-17; do
    command -v "$cand" >/dev/null 2>&1 && { PROFDATA="$cand"; break; }
  done
  [ -z "$PROFDATA" ] && command -v xcrun >/dev/null 2>&1 && xcrun -f llvm-profdata >/dev/null 2>&1 && PROFDATA="$(xcrun -f llvm-profdata)"
fi
NOAI=""; [ -n "$PROFDATA" ] && NOAI="--no-always-inline"
python3 $VERIMOD/tools/rtl_vlasm.py $(J "d['compose']['netlist']") $(J "d['compose']['contract']") $(J "d['compose']['glue_dir']") \
  $(J "d['compose']['rtl_dir']") $(J "d['compose']['top']") $RD/tile $(J "' '.join(d['compose']['mems'] + d['compose']['extra'])") \
  --models=$V:$MODELS --compose --view $IP $NOAI | tail -1
SIM=$(J "d['chip']['sim']"); TOP=$(J "d['compose']['top']")
FP_LDFLAGS=""
if [ "$(J "bool(d.get('fp_soft'))")" = True ]; then
  FP_LDFLAGS=$(bash $VERIMOD/frame/fp_soft/ldflags.sh)
fi
if [ "$IS_NATIVE" = True ]; then
# 3'. pure C++: the composed tile in the design's C++ harness (no Verilator), selected gate_groups vs RTL reference cycles,
#     and speed comparison on speed_group. When llvm-profdata is available (VERIMOD_PGO=1, default), trains PGO on short
#     gate tests to keep hot code compact for 32-64KB L1I caches.
H=$(J "d['native']['harness']")
PGO_OK=0
if [ -n "$PROFDATA" ]; then
  if clang++ -O3 -std=c++20 -march=native -mllvm -inline-threshold=600 -fprofile-instr-generate="$RD/pgo_%p.profraw" \
       -I$V -I$RD/tile "-DHARNESS=\"$H\"" $VERIMOD/frame/native_main.cpp $FP_LDFLAGS -o $RD/native_pgo_gen > $RD/native_build.log 2>&1; then
    PGO_TRAINS=$(python3 - $SPEC "$GATE_GRPS" <<'PY'
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(sys.argv[1])) + '/../../flow')
import spec as specmod
d = specmod.load(sys.argv[1])
gs = [x for x in sys.argv[2].split(',') if x] or None
progs, _ = specmod.resolve_tests(d, groups=gs)
# Pick up to 3 representative gate tests (preferring C-* if present) for fast (<1s) PGO training
c_progs = [p for p in progs if os.path.basename(p).startswith('C-')]
pick = (c_progs[:3] if c_progs else progs[:3])
print(','.join(os.path.basename(p) for p in pick))
PY
)
    if [ -n "$PGO_TRAINS" ] && python3 $FLOW/run_tests.py $SPEC $RD/native_pgo_gen $RD/pgo_train.txt --only "$PGO_TRAINS" >> $RD/native_build.log 2>&1 \
       && "$PROFDATA" merge -o $RD/pgo.profdata $RD/pgo_*.profraw >> $RD/native_build.log 2>&1 \
       && clang++ -O3 -std=c++20 -march=native -mllvm -inline-threshold=600 -fprofile-instr-use=$RD/pgo.profdata \
            -I$V -I$RD/tile "-DHARNESS=\"$H\"" $VERIMOD/frame/native_main.cpp $FP_LDFLAGS -o $RD/native >> $RD/native_build.log 2>&1; then
      PGO_OK=1
      echo "native build: PGO enabled (trained on $PGO_TRAINS)"
    fi
    rm -f $RD/native_pgo_gen $RD/pgo_*.profraw $RD/pgo.profdata $RD/pgo_train.txt
  fi
fi
if [ "$PGO_OK" = 0 ]; then
  [ -n "$NOAI" ] && python3 $VERIMOD/tools/rtl_vlasm.py $(J "d['compose']['netlist']") $(J "d['compose']['contract']") $(J "d['compose']['glue_dir']") \
    $(J "d['compose']['rtl_dir']") $(J "d['compose']['top']") $RD/tile $(J "' '.join(d['compose']['mems'] + d['compose']['extra'])") \
    --models=$V:$MODELS --compose --view $IP > /dev/null
  clang++ -O3 -std=c++20 -march=native -mllvm -inline-threshold=1000 -I$V -I$RD/tile "-DHARNESS=\"$H\"" $VERIMOD/frame/native_main.cpp $FP_LDFLAGS -o $RD/native > $RD/native_build.log 2>&1 || { tail -20 $RD/native_build.log; exit 1; }
fi
python3 $FLOW/run_tests.py $SPEC $RD/native $RD/chip_cycles.txt "${GARG[@]}" || true
SREF=$(J "d['native'].get('speed_ref') or d['build'] + '/refsim/obj/' + d['chip']['sim']")
[ -x "$SREF" ] && python3 $FLOW/speed_compare.py $SPEC $RD/native "$SREF" "${SGARG[@]}" > $RD/speed.txt 2>&1 || true
else
# 3. closed-loop chip: the existing chip build with the tile and workspace include paths replaced, the tile object rebuilt
OBJ=$RD/chip_obj; [ -e $OBJ ] && mv $OBJ $RD/chip_obj_prev_$(date +%s); cp -R $(J "d['chip']['obj']") $OBJ
OLDWS=$(J "d['chip']['replace_includes'][0]"); OLDTILE=$(J "d['chip']['replace_includes'][1]")
perl -pi -e "s#-I\Q$OLDWS\E([ '])#-I$V\$1#; s#-I\Q$OLDTILE\E([ '])#-I$RD/tile\$1#" $OBJ/$SIM.mk
grep -q "$RD/tile" $OBJ/$SIM.mk || { echo "chip include path not replaced"; exit 1; }
make -C $OBJ -f $SIM.mk -B ${TOP}_dpi.o > $RD/chip_build.log 2>&1 && make -C $OBJ -f $SIM.mk $SIM >> $RD/chip_build.log 2>&1 || { tail -20 $RD/chip_build.log; exit 1; }
python3 $FLOW/run_tests.py $SPEC $OBJ/$SIM $RD/chip_cycles.txt "${GARG[@]}" || true
SREF=$(J "d.get('speed_ref') or d['build'] + '/refsim/obj/' + d['chip']['sim']")
[ -x "$SREF" ] && python3 $FLOW/speed_compare.py $SPEC $OBJ/$SIM "$SREF" "${SGARG[@]}" > $RD/speed.txt 2>&1 || true
fi
python3 - $SPEC $(J "d['chip']['ref_cycles']") $RD/chip_cycles.txt "$GATE_GRPS" > $RD/gate.txt <<'EOF'
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(sys.argv[1])) + '/../../flow')
import spec as specmod
d = specmod.load(sys.argv[1])
ref_all = dict(l.split() for l in open(sys.argv[2]) if len(l.split()) == 2)
got = dict(l.split() for l in open(sys.argv[3]) if len(l.split()) == 2)
gs = [x for x in sys.argv[4].split(',') if x] or None
progs, pgrp = specmod.resolve_tests(d, groups=gs)
names = [os.path.basename(p) for p in progs]
ref = {n: ref_all[n] for n in names if n in ref_all}
if not ref: ref = ref_all
same = [t for t in ref if got.get(t) == ref[t]]
diff = [(t, ref[t], got.get(t)) for t in sorted(ref) if got.get(t) != ref[t]]
print('chip gate: %d/%d tests PASS with the RTL completion cycle' % (len(same), len(ref)))
if len(set(pgrp.values())) > 1 or list(set(pgrp.values())) != ['default']:
    by_g = {}
    for t in ref: by_g.setdefault(pgrp.get(t, 'default'), []).append(t)
    for g, ts in by_g.items():
        ok = sum(1 for t in ts if got.get(t) == ref[t])
        print('  [%-12s] %d/%d PASS' % (g, ok, len(ts)))
for t, r, g in diff: print('  DIFF %s (%s): RTL %s, C++ tile %s' % (t, pgrp.get(t, 'default'), r, g))
EOF
cat $RD/gate.txt; [ -s $RD/speed.txt ] && cat $RD/speed.txt
