#!/usr/bin/env python3
"""VeriMod/flow/spec.py -- load a design spec (designs/<name>/spec.json). Strings may use {root} (workspace parent holding
rtl/ and build/), {repo} (this VeriMod repository), and {design} (the spec's directory). Fills in the paths
flow/setup.py produces under SPEC["build"].
As a command: spec.py SPEC 'EXPR' prints eval(EXPR) with d = the loaded spec (for the shell scripts)."""
import glob, json, os, re, sys
REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))   # VeriMod repo root (VeriMod/flow/spec.py)
ROOT = os.path.dirname(REPO)                                         # workspace parent (holds rtl/, build/, runs/)
def load(p):
    p = os.path.abspath(p); design = os.path.dirname(p)
    def sub(v):
        if isinstance(v, str): return v.replace('{root}', ROOT).replace('{repo}', REPO).replace('{design}', design)
        if isinstance(v, list): return [sub(x) for x in v]
        if isinstance(v, dict): return {k: sub(x) for k, x in v.items()}
        return v
    raw = json.load(open(p))
    while 'extends' in raw:   # {"extends": "spec.json", ...}: the other spec with these keys merged in (dicts merged, the rest replaced)
        base = json.load(open(os.path.join(design, raw.pop('extends'))))
        def merge(a, b_):
            for k, v in b_.items(): a[k] = merge(dict(a[k]), v) if isinstance(v, dict) and isinstance(a.get(k), dict) else v
            return a
        raw = merge(base, raw)
    d = {k: (v if k in ('tests',) else sub(v)) for k, v in raw.items()}    # test commands keep their own {placeholders}
    d['root'] = ROOT; d['repo'] = REPO; d['design_dir'] = design; d['spec_path'] = p
    B = d['build']; R = d['rtl']
    d.setdefault('base_ws', os.path.join(B, 'ws')); d.setdefault('base_tasks', os.path.join(B, 'tasks.json'))
    d.setdefault('dumps', os.path.join(B, 'dump'))
    net = R.get('unit_rtl') == 'netlist'   # units' Verilog written from the netlist (setup.py)
    d.setdefault('compose', dict(netlist=os.path.join(B, 'net/netlist.json'), contract=os.path.join(B, 'contract/contract.json'),
                                 glue_dir=os.path.join(B, 'glue'), rtl_dir=os.path.join(B, 'unit_rtl') if net else R['dir'], top=R['top'], mems=R.get('mems', []),
                                 extra=(['--unit-modules=' + os.path.join(B, 'unit_rtl/unit_modules.json')] if net else []) + ['--clocks=' + os.path.join(B, 'net/clocks.json')]))
    if d.get('native', {}).get('speed_ref_testbench') and not d['native'].get('speed_ref'):   # setup.py's speedref stage
        d['native']['speed_ref'] = os.path.join(B, 'speedref/obj', d['native']['speed_ref_testbench'].get('sim', R['sim']))
    d.setdefault('chip', dict(obj=os.path.join(B, 'chip/obj'), sim=R['sim'], ref_cycles=os.path.join(B, 'ref_cycles.txt'),
                              replace_includes=[os.path.join(B, 'ws'), os.path.join(B, 'chip/tile_stub')]))
    return d

def resolve_tests(d, groups=None, only=None):
    """Resolve test paths and group membership for SPEC['tests'].
    Supports both legacy flat tests.globs and grouped tests.groups (+ gate_groups / speed_group).
    groups: None or ['all'] -> all defined groups; list of group names -> only those groups.
    Returns (progs, prog_group) where prog_group maps basename(path) -> group name."""
    T = d['tests']; R = d['root']; RP = d['repo']; D = d['design_dir']
    sub = lambda s: s.replace('{root}', R).replace('{repo}', RP).replace('{design}', D)
    gdef = T.get('groups')
    if not gdef:
        gdef = {'default': {'globs': T.get('globs', []), 'exclude': T.get('exclude', [])}}
    if groups is None or groups == ['all'] or groups == 'all':
        want = list(gdef.keys())
    else:
        want = [groups] if isinstance(groups, str) else list(groups)
        unknown = [g for g in want if g not in gdef]
        if unknown: raise SystemExit('unknown test group(s): %s (available: %s)' % (', '.join(unknown), ', '.join(gdef)))
    global_excl = T.get('exclude', [])
    progs, prog_group, seen = [], {}, set()
    for gname in want:
        gd = gdef[gname]
        globs_ = gd['globs'] if isinstance(gd, dict) else gd
        excl = global_excl + (gd.get('exclude', []) if isinstance(gd, dict) else [])
        for g in globs_:
            pat = sub(g)
            if not os.path.isabs(pat): pat = os.path.join(R, pat)
            for p in sorted(glob.glob(pat)):
                if any(re.search(x, p) for x in excl): continue
                if p not in seen:
                    seen.add(p); progs.append(p); prog_group[os.path.basename(p)] = gname
    if only:
        oset = set(only)
        progs = [p for p in progs if os.path.basename(p) in oset]
        prog_group = {k: v for k, v in prog_group.items() if k in oset}
    return sorted(progs), prog_group

def dump_test_names(d):
    """Test basenames to record & dump for unit checks: SPEC['dump_tests'] if given, else SPEC['tests']['dump_groups'] (default ['gate'])."""
    if d.get('dump_tests'):
        return list(d['dump_tests'])
    dg = d.get('tests', {}).get('dump_groups') or (['gate'] if 'gate' in d.get('tests', {}).get('groups', {}) else None)
    progs, _ = resolve_tests(d, groups=dg)
    return [os.path.basename(p) for p in progs]

if __name__ == '__main__':
    d = load(sys.argv[1]); print(eval(sys.argv[2]))
