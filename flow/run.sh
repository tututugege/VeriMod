#!/bin/bash
# VeriMod/flow/run.sh SPEC WS RUN_DIR [WORKERS] -- generate every unit's model: one sealed agent per unit (largest first), after
# each an independent check, on failure one fix round (agent/runner.py). Model endpoint from the environment or from
# ${VERIMOD_ENV:-~/.config/verimod/env}: VERIMOD_API_BASE, VERIMOD_API_KEY, VERIMOD_MODEL; Python with agent/requirements.txt: VERIMOD_PYTHON
# (default VeriMod/.venv/bin/python).
set -e
FLOW=$(cd "$(dirname "$0")" && pwd); VERIMOD=$(dirname $FLOW)
SPEC=$1; WS=$(cd "$2" && pwd); RD=$(mkdir -p "$3" && cd "$3" && pwd); N=${4:-10}
ENVF=${VERIMOD_ENV:-$HOME/.config/verimod/env}; [ -f "$ENVF" ] && { set -a; . "$ENVF"; set +a; }
PY=${VERIMOD_PYTHON:-$VERIMOD/.venv/bin/python}
[ -x "$PY" ] || { echo "no Python for the agents at $PY: python3 -m venv VeriMod/.venv && VeriMod/.venv/bin/pip install -r VeriMod/agent/requirements.txt"; exit 1; }
if [ "${VERIMOD_BACKEND:-miniswe}" != "codex" ]; then
  for k in VERIMOD_API_KEY VERIMOD_MODEL; do [ -n "${!k}" ] || { echo "$k is not set (environment or $ENVF)"; exit 1; }; done
  case "$VERIMOD_MODEL" in gemini/*|gemini-*) ;; *) [ -n "$VERIMOD_API_BASE" ] || { echo "VERIMOD_API_BASE is not set (environment or $ENVF)"; exit 1; } ;; esac
fi
DUMPS=$(python3 $FLOW/spec.py $SPEC "d['dumps']")
"$PY" $VERIMOD/agent/runner.py $WS $RD $DUMPS $N > $RD/run.log 2>&1
tail -1 $RD/progress.txt
python3 - "$RD" <<'EOF'
import json, sys
rs = [json.loads(l) for l in open(sys.argv[1] + '/results.jsonl')]
print('%d units: %d ok (%d first try), %d failing: %s' % (len(rs), sum(r['ok'] for r in rs), sum(r['check1_ok'] for r in rs),
      sum(not r['ok'] for r in rs), ' '.join(r['name'] for r in rs if not r['ok'])))
EOF
