#!/usr/bin/env python3
"""VeriMod/flow/speed_compare.py SPEC MODEL_BIN REF_BIN [--groups g1,g2] [--runs N] -- benchmark the design's speed_group
(or the longest test when speed_group is unset) on the C++ model and on a fair Verilator reference build, whole-process
wall time (best of N runs, default 3), reporting per-program cycles, kHz, speedup and geometric mean.
REF_BIN should be the design's own Verilator test bench built from source (SPEC native.speed_ref or refsim)."""
import math, os, re, subprocess, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import spec as specmod
d = specmod.load(sys.argv[1]); model_bin, ref_bin = sys.argv[2], sys.argv[3]; T = d['tests']
runs = int(sys.argv[sys.argv.index('--runs') + 1]) if '--runs' in sys.argv else int(os.environ.get('SPEED_RUNS', '3'))
cli_groups = sys.argv[sys.argv.index('--groups') + 1].split(',') if '--groups' in sys.argv else None
ref = dict(l.split() for l in open(d['chip']['ref_cycles']) if len(l.split()) == 2 and l.split()[1].isdigit()) if os.path.exists(d['chip']['ref_cycles']) else {}
sg = cli_groups or T.get('speed_group')
if sg:
    progs, _ = specmod.resolve_tests(d, groups=sg)
else:
    all_progs, _ = specmod.resolve_tests(d)
    if ref:
        longest = max((k for k in ref if any(os.path.basename(p) == k for p in all_progs)), key=lambda k: int(ref[k]), default=None)
        progs = [p for p in all_progs if os.path.basename(p) == longest] if longest else all_progs[:1]
    else:
        progs = all_progs[:1]
sub = lambda s: s.replace('{root}', d['root']).replace('{repo}', d['repo']).replace('{design}', d['design_dir'])
def run_one(b, prog):
    best, cyc = None, None
    cmd = sub(T['run']).format(sim=b, prog=prog, extra='')
    for _ in range(runs):
        t0 = time.perf_counter()
        r = subprocess.run(cmd, shell=True, capture_output=True, text=True, cwd=d['root'])
        dt = time.perf_counter() - t0
        if best is None or dt < best: best = dt
        m = re.search(T['pass_regex'], r.stdout + r.stderr)
        if m: cyc = m.group(1)
    return best, cyc

rows = []
for prog in progs:
    name = os.path.basename(prog)
    (sm, cm), (sr, cr) = run_one(model_bin, prog), run_one(ref_bin, prog)
    n = int(cm) if (cm and cm.isdigit()) else int(ref.get(name, 0))
    ratio = sr / sm if sm > 0 else 0.0
    rows.append((name, n, sm, cm, sr, cr, ratio))

if len(rows) == 1:
    name, n, sm, cm, sr, cr, ratio = rows[0]
    print('%s (%d cycles), whole process: C++ model %.2f s (%.1f kHz, cycles %s), Verilator %s %.2f s (%.1f kHz, cycles %s): C++ is %.2fx %s' %
          (name, n, sm, (n / sm / 1e3) if sm else 0, cm, os.path.basename(ref_bin), sr, (n / sr / 1e3) if sr else 0, cr,
           ratio if ratio >= 1 else (1.0 / ratio if ratio else 0), 'faster' if ratio >= 1 else 'slower'))
else:
    print('%-26s %10s %10s %10s %10s %10s %8s %s' % ('benchmark', 'cycles', 'veril(s)', 'veril(kHz)', 'cpp(s)', 'cpp(kHz)', 'speedup', 'exact'))
    for name, n, sm, cm, sr, cr, ratio in rows:
        vk = (n / sr / 1e3) if sr else 0.0; ck = (n / sm / 1e3) if sm else 0.0
        ex = 'OK' if (cm is not None and cm == cr) else 'DIFF(%s/%s)' % (cm, cr)
        print('%-26s %10d %10.3f %10.1f %10.3f %10.1f %7.2fx %s' % (name, n, sr, vk, sm, ck, ratio, ex))
    valid = [r[6] for r in rows if r[6] > 0]
    if valid:
        gm = math.exp(sum(math.log(x) for x in valid) / len(valid))
        print('geomean (%d benchmarks, best of %d, ref %s): %.2fx faster' % (len(valid), runs, os.path.basename(ref_bin), gm))
