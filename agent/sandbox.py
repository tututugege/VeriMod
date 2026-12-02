#!/usr/bin/env python3
"""VeriMod/agent/sandbox.py WS RUN_DIR PYTHON_PREFIX [READABLE ...] > profile.sb -- macOS sandbox-exec profile for one unit agent:
it reads only its workspace, its run directory, the agent runtime (VeriMod/agent, the workflow, the Python environment) and
the given extra paths (the unit traces); the rest of the repository, ~/.claude and /tmp are unreadable. No download
tools. The checker, the generated headers, the scripts and the inputs are read-only."""
import os, sys
from pathlib import Path
VERIMOD = Path(__file__).resolve().parents[1]; ROOT = str(VERIMOD.parent); HOME = os.path.expanduser('~')
ws, rd, py = sys.argv[1:4]; extra = [os.path.realpath(p) for p in sys.argv[4:]]
anc = {ROOT}
for p in [ws, rd] + extra:
    p = os.path.dirname(p)
    while p.startswith(ROOT) and p != ROOT: anc.add(p); p = os.path.dirname(p)
print('(version 1)\n(allow default)')
print('(deny file-read-data (subpath "%s") (subpath "%s/.claude") (subpath "/private/tmp"))' % (ROOT, HOME))
print('(allow file-read-data %s)' % ' '.join('(literal "%s")' % a for a in sorted(anc)))      # directory entries only
print('(allow file-read-data %s)' % ' '.join('(subpath "%s")' % d for d in [ws, rd, str(VERIMOD / 'agent'), py] + extra))   # (agent/ holds the workflow)
print('(deny process-exec %s)' % ' '.join('(literal "%s")' % b for b in ['/usr/bin/curl', '/usr/bin/wget', '/opt/homebrew/bin/wget', '/opt/homebrew/bin/curl', '/usr/bin/git', '/opt/homebrew/bin/git']))
mi = os.path.join(ws, 'model_includes.txt')
shared = [l.strip() for l in open(mi) if l.strip() and not l.startswith('gen/')] + ['model_includes.txt'] if os.path.exists(mi) else []
frame = ['unitcheck.cpp', 'unittime.cpp', 'check.sh', 'build_check.sh', 'speed.sh', 'llmcpp3_rt.h', 'llmcpp_darr.h', 'units_io.json', 'deps.json']
print('(deny file-write* %s)' % ' '.join(['(literal "%s/%s")' % (ws, f) for f in shared + frame] + ['(subpath "%s/%s")' % (ws, d) for d in ('scripts', 'gen', 'docs', 'rtl', 'src')]))
