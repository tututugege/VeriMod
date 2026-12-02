#!/usr/bin/env python3
"""VeriMod/flow/run_tests.py SPEC SIM OUT.txt [--iorec DIR] [--groups g1,g2|all] [--only t1,t2] -- run tests of SPEC["tests"]
on a simulator binary in parallel; one line per test: "<name> <completion cycle>" (NONE when the pass pattern is not found).
With --iorec DIR the tile's port recorder (SPEC["rtl"]["iorec_arg"]) writes DIR/<test>/ (the dump stage's input)."""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import spec as specmod
spec = specmod.load(sys.argv[1]); sim, out = sys.argv[2], sys.argv[3]
iorec = sys.argv[sys.argv.index('--iorec') + 1] if '--iorec' in sys.argv else None
only = sys.argv[sys.argv.index('--only') + 1].split(',') if '--only' in sys.argv else None
groups = sys.argv[sys.argv.index('--groups') + 1].split(',') if '--groups' in sys.argv else None
T = spec['tests']; sub = lambda x: x.replace('{root}', spec['root']).replace('{design}', spec['design_dir'])
progs, _ = specmod.resolve_tests(spec, groups=groups, only=only)
def one(p):
    n = os.path.basename(p); extra = ''
    if iorec: d = os.path.join(iorec, n); os.makedirs(d, exist_ok=True); extra = spec['rtl']['iorec_arg'].format(dir=d)
    cmd = sub(T['run']).format(sim=sim, prog=p, extra=extra)
    r = subprocess.run(cmd, shell=True, capture_output=True, text=True, cwd=spec['root'], timeout=T.get('timeout', 7200))
    m = re.search(T['pass_regex'], r.stdout + r.stderr)
    return '%s %s' % (n, m.group(1) if m else 'NONE')
with ThreadPoolExecutor(T.get('jobs', 8)) as ex: lines = list(ex.map(one, progs))
open(out, 'w').write('\n'.join(sorted(lines)) + '\n')
print('%d tests, %d with a completion cycle' % (len(lines), sum(not l.endswith('NONE') for l in lines)))
