#!/bin/bash
# VeriMod/flow/check_units.sh WS DUMPS OUT.txt -- every unit's four checks (unit trace check, frame, lint, view), 8 in parallel;
# one line per unit "OK|FAIL unit | results"; prints the count. Used by gate.sh on a workspace with a pristine frame.
WS=$(cd "$1" && pwd); export DUMP=$(cd "$2" && pwd); OUT=$3
one() { cd "$WS"; r=$(bash check.sh $1 2>&1 | tail -1); f=$(python3 scripts/rtl_skel3.py units_io.json deps.json . --check $1 2>&1 | tail -1)
        l=$(python3 scripts/lint3.py $1 2>&1 | tail -1); v=$(python3 scripts/viewcheck3.py $1 2>&1 | tail -1)
        ok=OK; for x in "$r" "$f" "$l" "$v"; do case "$x" in *" 0 failing") ;; *) ok=FAIL;; esac; done; echo "$ok $1 | $r | $f | $l | $v"; }
export -f one; export WS
python3 -c "import json,sys; print('\n'.join(sorted(json.load(open(sys.argv[1])))))" "$WS/units_io.json" | xargs -P 8 -I{} bash -c 'one {}' | sort > "$OUT"
echo "unit checks: $(grep -c '^OK' "$OUT")/$(wc -l < "$OUT") ok"
