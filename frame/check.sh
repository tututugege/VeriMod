#!/bin/bash
# unit check of one model on every instance of its type: check.sh NAME [TESTS (default: all dumps)] [MAX_CYCLES]
# -> per instance and test one line; last line "NAME: n runs, k failing"
cd "$(dirname "$0")"; DUMP=${DUMP:-$(cd dump 2>/dev/null && pwd -P || (cd ../dump && pwd -P))}; N=$1; T=${2:-$(ls $DUMP | tr '\n' ' ')}; MAX=${3:-}
./build_check.sh $N || exit 1
insts=$(python3 -c "import json,sys;print(' '.join(json.load(open('units_io.json'))[sys.argv[1]]['instances']))" $N)
JOBS=${CHECK_JOBS:-8}
TMP=$(mktemp)
trap 'rm -f "$TMP"' EXIT
for t in $T; do for i in $insts; do echo "$t $i"; done; done | \
  xargs -P "$JOBS" -n 2 bash -c 'r=$(bin/check_'"$N"' "'"$DUMP"'/$1/$2.uio.zst" '"$MAX"' | tail -1); printf "  %s %s: %s\n" "$1" "$2" "$r"' _ | sort > "$TMP"
cat "$TMP"
n=$(wc -l < "$TMP" | tr -d ' ')
bad=$(grep -cv " 0 failing$" "$TMP" || true)
echo "$N: $n runs, $bad failing"
[ "$bad" = 0 ]
