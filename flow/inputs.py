#!/usr/bin/env python3
"""VeriMod/flow/inputs.py SPEC [--lock] -- every input a design's reproduction depends on, with a content hash: the elaborated
RTL and FIRRTL, the test-bench template and the files it names, the Scala sources (directory hash or git commit), the
test programs, and the tool versions (verilator, yosys + slang plugin, clang). --lock writes designs/<name>/inputs.lock;
without it the current inputs are compared with the lock (exit 1 on a difference or a missing input)."""
import glob, hashlib, json, os, re, shlex, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import spec as specmod
d = specmod.load(sys.argv[1]); lock_p = os.path.join(d['design_dir'], 'inputs.lock'); R = d['root']; RP = d['repo']
def rl(p):
    ap = os.path.abspath(p)
    if ap == RP or ap.startswith(RP + os.sep): return os.path.relpath(ap, RP)
    return os.path.relpath(ap, R)
def h_file(p):
    x = hashlib.sha256()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): x.update(b)
    return x.hexdigest()[:16]
def h_files(ps):
    x = hashlib.sha256()
    for p in sorted(ps): x.update(rl(p).encode() + h_file(p).encode())
    return '%d files %s' % (len(ps), x.hexdigest()[:16])
def h_dir(p, pat=('.sv', '.v', '.scala')):
    return h_files([os.path.join(a, f) for a, _, fs in os.walk(p) for f in fs if f.endswith(pat) and not f.startswith('.')])
def ver(cmd):
    try: return subprocess.run(cmd, shell=True, capture_output=True, text=True).stdout.strip().splitlines()[0]
    except Exception: return 'missing'
inp = {}
def add(k, f, *a):
    try: inp[k] = f(*a)
    except Exception as e: inp[k] = 'MISSING (%s)' % type(e).__name__
add('rtl ' + rl(d['rtl']['dir']), h_dir, d['rtl']['dir'], ('.sv', '.v'))
for k in ('circuit',):
    if k in d: add('%s %s' % (k, rl(d[k])), h_file, d[k])
tb = open(d['rtl']['testbench']).read()
add('testbench ' + rl(d['rtl']['testbench']), h_file, d['rtl']['testbench'])
for t in re.findall(r'\{(?:root|repo|design)\}[^\s\'"]+', tb):
    p = t.replace('{root}', R).replace('{repo}', RP).replace('{design}', d['design_dir'])
    if os.path.isfile(p): add('testbench file ' + rl(p), h_file, p)
for f in d.get('config', {}).get('files', []) + d.get('consts', []): add('scala ' + rl(f), h_file, f)
for n, s in d.get('sources', {}).items():
    if 'git' in s: add('source %s git %s' % (n, rl(s['git'])), lambda g: subprocess.run(['git', '-C', g, 'rev-parse', 'HEAD'], capture_output=True, text=True, check=True).stdout.strip(), s['git'])
    elif 'dir' in s: add('source %s %s' % (n, rl(s['dir'])), h_dir, s['dir'])
progs, _ = specmod.resolve_tests(d)
add('tests', h_files, [os.path.join(a, f) for p in progs for a, _, fs in (os.walk(p) if os.path.isdir(p) else [(os.path.dirname(p), None, [os.path.basename(p)])]) for f in fs if not f.startswith('.')])
inp['tool verilator'] = ver('verilator --version'); inp['tool yosys'] = ver('yosys -V'); inp['tool clang'] = ver('clang++ --version')
so = os.environ.get('YOSYS_SLANG')
if so: add('tool yosys-slang plugin', h_file, so)
else: inp['tool yosys-slang plugin'] = ver('yosys -p "help read_slang" 2>&1 | grep -m1 -i slang || yosys -m slang -p "help read_slang" 2>&1 | grep -m1 -i slang')
if '--lock' in sys.argv:
    json.dump(inp, open(lock_p, 'w'), indent=1); print('wrote %s (%d inputs)' % (lock_p, len(inp))); sys.exit(0)
old = json.load(open(lock_p)) if os.path.exists(lock_p) else {}
bad = [k for k in set(old) | set(inp) if old.get(k) != inp.get(k) and not k.startswith('tool ')]
tools = [k for k in old if k.startswith('tool ') and old[k] != inp.get(k)]
for k in sorted(bad): print('DIFF %s: lock %s, now %s' % (k, old.get(k), inp.get(k)))
for k in tools: print('tool version differs (warning): %s: lock %s, now %s' % (k, old[k], inp[k]))
print('inputs: %d checked, %d differ from the lock' % (len(inp), len(bad))); sys.exit(1 if bad else 0)
