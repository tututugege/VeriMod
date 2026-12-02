#!/usr/bin/env python3
"""VeriMod/flow/speed_tasks.py WS RUN_IN RUN_OUT [UNIT ...] [--slowest N] -- tasks for a speed round (2026-12-01).
For each unit (given, or the N with the largest isolated ns/cycle from `bash speed.sh`): the unit's original task text +
its current isolated speed and the instruction to make the existing, passing model faster without changing behavior
or breaking the guide's rules. The runner's independent check (all checks, all traces) still decides; the gate follows.
Writes RUN_OUT/tasks.json and RUN_OUT/speed_before.txt."""
import json, os, re, subprocess, sys
ws, rin, rout = sys.argv[1:4]; args = sys.argv[4:]
n = int(args[args.index('--slowest') + 1]) if '--slowest' in args else None
units = [a for a in args if not a.startswith('--') and not a.isdigit()]
tasks = {t['name']: t for t in json.load(open(os.path.join(rin, 'tasks.json')))}
def speed(u):
    r = subprocess.run(['bash', 'speed.sh', u], cwd=ws, capture_output=True, text=True)
    m = re.search(r'([\d.]+) ns/cycle', r.stdout); return float(m.group(1)) if m else None
if not units:
    sp = {u: speed(u) for u in tasks}
    units = sorted((u for u in sp if sp[u]), key=lambda u: -sp[u])[:n or 5]
else: sp = {u: speed(u) for u in units}
os.makedirs(rout, exist_ok=True)
out = []
for u in units:
    t = dict(tasks[u])
    t['text'] = t['text'] + ('\n\nSPEED ROUND. Your model %s.h already passes every check. Make it faster: `bash speed.sh %s` measures '
        'the isolated cost, now %.1f ns/cycle; aim for a clear reduction. Keep the behavior exactly (every check must still report '
        '0 failing on the full traces) and keep the guide\'s rules (speed rules A-C, rule D, rule R). Measure, change one thing at a '
        'time, measure again; profile by reasoning about what runs every cycle: whole-struct copies (a load_/store_ helper of '
        'gen/%s_io.h copies every field: read or write only the fields used, keep pipeline state as the fields that are read), '
        'loops over all entries, work for idle entries, Tmp size, helpers not inlined. Finish when no clear win is left.\n' % (u, u, sp[u], u))
    out.append(t)
json.dump(out, open(os.path.join(rout, 'tasks.json'), 'w'), indent=1)
open(os.path.join(rout, 'speed_before.txt'), 'w').write(''.join('%s %.1f\n' % (u, sp[u]) for u in units))
print('speed round: %s' % ', '.join('%s (%.1f ns)' % (u, sp[u]) for u in units))
