#!/usr/bin/env python3
"""rtl_netlist_sv.py NETLIST.json PARTITION.json CONTRACT.json OUT_RTL OUT_GLUE -- every unit's Verilog written from the
netlist by yosys (2026-12-01; undefined bits ('x) become 0 first, so every Verilog written from the netlist -- the
reference, the unit models, the traces -- resolves don't-cares the same way, whatever its structure), for designs whose source is not one module per file (e.g. SystemVerilog with interfaces,
where a unit's ports are interface members). Module names: <type>_<instance path>, sanitized (one module per instance,
as in the netlist). A subtree unit -> OUT_RTL/<module>.sv (its module and everything below it); a glue unit -> the
parent's own logic with its unit children cut out: a child's output becomes an input port <child>__<port>, a child's
input an output port, OUT_GLUE/<module>__glue.sv; OUT_GLUE/glue_units.json as rtl_glue_sv.py writes it, plus `locs`
(port -> contract local name) and OUT_RTL/unit_modules.json {unit path: module} for rtl_vlasm.py --unit-modules."""
import copy, json, os, re, subprocess, sys, tempfile
if sys.argv[1] == '--whole':   # rtl_netlist_sv.py --whole NETLIST.json OUT.sv: every module of the netlist in one file (a whole-design reference)
    sys.argv = [sys.argv[0], sys.argv[2], None, None, '/dev/null', '/dev/null', sys.argv[3]]
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
WHOLE = len(sys.argv) > 6
J = json.load(open(sys.argv[1])); D = J['modules']
if not WHOLE:
    P = json.load(open(sys.argv[2])); C = json.load(open(sys.argv[3]))
    ortl, oglue = Path(sys.argv[4]), Path(sys.argv[5]); ortl.mkdir(parents=True, exist_ok=True); oglue.mkdir(parents=True, exist_ok=True)
safe = lambda s: re.sub(r'_+', '_', re.sub(r'\W', '_', s)).strip('_')
mod_of_path = {k.split('$', 1)[1]: k for k in D if '$' in k}
def module(path): return mod_of_path.get(path) or next(k for k in D if k == path or k.split('$')[0] == path)
NAME = {k: safe(k.split('$')[0] + ('_' + k.split('$', 1)[1] if '$' in k else '')) for k in D}
assert len(set(NAME.values())) == len(NAME), 'module names clash after sanitizing'
def subtree(k, acc):
    if k in acc: return
    acc.add(k)
    for c in D[k]['cells'].values():
        if c['type'] in D: subtree(c['type'], acc)
def emit(mods, out):   # mods: {key: module json} -> Verilog with renamed modules
    j = {'creator': 'rtl_netlist_sv.py', 'modules': {}}
    for k, m in mods.items():
        m = copy.deepcopy(m)
        for c in m['cells'].values():
            if c['type'] in D: c['type'] = NAME[c['type']]
        j['modules'][NAME.get(k, k)] = m
    with tempfile.NamedTemporaryFile('w', suffix='.json', delete=False) as f: json.dump(j, f)
    r = subprocess.run(['yosys', '-q', '-p', ('read_json %s; setundef -%s; techmap t:$bwmux t:$bweqx t:$bmux t:$demux; opt_clean; write_verilog -noattr -noparallelcase %s' % (f.name, os.environ.get('VERIMOD_XVALUE', 'zero'), out))], capture_output=True, text=True)
    Path(f.name).unlink()
    if r.returncode: sys.exit('yosys failed on %s:\n%s' % (out, r.stderr[-2000:]))
if WHOLE: emit(D, sys.argv[6]); print('%d modules -> %s' % (len(D), sys.argv[6])); sys.exit(0)
units = {u['path']: u for u in P}; umods = {}; ginfo = {}; jobs = []
nxt = [max(b for m in D.values() for nd in m.get('netnames', {}).values() for b in nd['bits'] if isinstance(b, int)) + 1]
def fresh(n):
    r = list(range(nxt[0], nxt[0] + n)); nxt[0] += n; return r
for path, u in units.items():
    if u['kind'] == 'external': continue
    k = module(path)
    if u['kind'] == 'subtree':
        acc = set(); subtree(k, acc); umods[path] = NAME[k]
        jobs.append(({x: D[x] for x in acc}, ortl / (NAME[k] + '.sv'))); continue
    absorbed = set(u.get('absorbed', [])); M = copy.deepcopy(D[k]); new_in, new_out, locs = {}, {}, {}; acc = set()
    for cn, c in list(M['cells'].items()):
        if c['type'] not in D: continue
        if cn in absorbed: subtree(c['type'], acc); continue
        dirs = {p: pd['direction'] for p, pd in D[c['type']]['ports'].items()}
        for p, bits in c['connections'].items():
            if not bits: continue
            name = '%s__%s' % (safe(cn), p); fb = fresh(len(bits))
            if dirs[p] == 'output':
                if not any(isinstance(b, int) for b in bits): continue
                M['ports'][name] = {'direction': 'input', 'bits': fb}; new_in[name] = len(bits)
                M['cells']['$verimod_in$' + name] = {'hide_name': 1, 'type': '$pos', 'parameters': {'A_SIGNED': 0, 'A_WIDTH': len(bits), 'Y_WIDTH': len(bits)},
                    'attributes': {}, 'port_directions': {'A': 'input', 'Y': 'output'}, 'connections': {'A': fb, 'Y': bits}}
            else:
                M['ports'][name] = {'direction': 'output', 'bits': fb}; new_out[name] = len(bits)
                M['cells']['$verimod_out$' + name] = {'hide_name': 1, 'type': '$pos', 'parameters': {'A_SIGNED': 0, 'A_WIDTH': len(bits), 'Y_WIDTH': len(bits)},
                    'attributes': {}, 'port_directions': {'A': 'input', 'Y': 'output'}, 'connections': {'A': bits, 'Y': fb}}
            locs[name] = '%s.%s' % (cn, p)
        del M['cells'][cn]
    gname = NAME[k] + '__glue'
    mods = {x: D[x] for x in acc}; mods[gname] = M
    jobs.append((mods, oglue / (gname + '.sv')))
    ginfo[path] = dict(module=gname, type=k.split('$')[0], absorbed=sorted(absorbed), new_in=new_in, new_out=new_out, locs=locs)
with ThreadPoolExecutor(8) as ex: list(ex.map(lambda a: emit(*a), jobs))
json.dump(ginfo, open(oglue / 'glue_units.json', 'w'), indent=1); json.dump(umods, open(ortl / 'unit_modules.json', 'w'), indent=1)
print('%d subtree units -> %s, %d glue units -> %s' % (len(umods), ortl, len(ginfo), oglue))
