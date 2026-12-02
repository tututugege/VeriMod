#!/usr/bin/env python3
"""rtl_cut_out.py NETLIST.json TOP PATH [PATH ...] -- cut instances out of a design, in place (2026-12-01): each instance
at PATH (relative to TOP, e.g. main.memory.body) is removed and its ports become ports of TOP, routed up through every
module on the way: the instance's output p becomes a top INPUT <path>_<p> (path with '.' -> '_'), its input a top
OUTPUT. Clock inputs (clk, clock) are dropped (the harness clocks everything). Used for what the test harness provides
in C++ (memory loaded with the test program, a DRAM model): the RTL reference and the C++ model then both run with the
same harness around the same remaining design. Modules are per instance in the netlist (Type$path), so only the
modules on the path change."""
import json, re, sys
p = sys.argv[1]; J = json.load(open(p)); D = J['modules']; TOP = sys.argv[2]; args = sys.argv[3:]
CLOCKS = set(args[args.index('--drop') + 1:]) if '--drop' in args else {'clk', 'clock'}   # the cut instances' clock ports
paths = args[:args.index('--drop')] if '--drop' in args else args
nxt = [max(b for m in D.values() for nd in m.get('netnames', {}).values() for b in nd['bits'] if isinstance(b, int)) + 1]
def fresh(n):
    r = list(range(nxt[0], nxt[0] + n)); nxt[0] += n; return r
top = next(k for k in D if k == TOP or k.split('$')[0] == TOP)
for path in paths:
    parts = path.split('.'); chain = [top]   # modules from the top down to the parent of the instance
    for c in parts[:-1]: chain.append(D[chain[-1]]['cells'][c]['type'])
    par = D[chain[-1]]; cell = par['cells'].pop(parts[-1]); cm = D[cell['type']]
    name0 = re.sub(r'\W', '_', path)
    for port, bits in cell['connections'].items():
        if port in CLOCKS or not bits: continue
        d = cm['ports'][port]['direction']; name = '%s_%s' % (name0, port)   # (one '_': Verilator escapes '__')
        if name in D[top]['ports']: sys.exit('port %s exists already' % name)
        # in the parent: the instance's connection becomes a port of the parent (input if the instance drove it)
        par['ports'][name] = {'direction': 'input' if d == 'output' else 'output', 'bits': bits}
        par.setdefault('netnames', {})[name] = {'hide_name': 0, 'bits': bits, 'attributes': {}}
        # up the chain: each ancestor connects the child's new port to a fresh net that is its own new port
        for lvl in range(len(chain) - 1, 0, -1):
            child_cell = parts[lvl - 1]; anc = D[chain[lvl - 1]]; fb = fresh(len(bits))
            c = anc['cells'][child_cell]; c['connections'][name] = fb
            c.setdefault('port_directions', {})[name] = par['ports'][name]['direction']
            anc['ports'][name] = {'direction': par['ports'][name]['direction'], 'bits': fb}
            anc.setdefault('netnames', {})[name] = {'hide_name': 0, 'bits': fb, 'attributes': {}}
    print('cut %s (%s): %d ports to the top' % (path, cell['type'].split('$')[0], sum(1 for q, b in cell['connections'].items() if q not in CLOCKS and b)))
    pre = top.split('$')[-1] + '.' + path   # the cut subtree's modules (one per instance: Type$<top>.<path>...)
    for k in [x for x in D if '$' in x and (x.split('$', 1)[1] == pre or x.split('$', 1)[1].startswith(pre + '.'))]: del D[k]
json.dump(J, open(p, 'w'))
