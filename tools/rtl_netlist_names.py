#!/usr/bin/env python3
"""rtl_netlist_names.py NETLIST.json -- make every module port name a plain identifier, in place (2026-12-01). SV
interface members come out of yosys-slang as `port.member`, arrays of them as `x[3].y`: every character outside
[A-Za-z0-9_] becomes `_` (a clash with an existing port is an error). Cell connections of instances are renamed with
their module's ports. Designs without such names are left byte-identical."""
import json, re, sys
p = sys.argv[1]; J = json.load(open(p)); D = J['modules']
fix = lambda n: re.sub(r'\W', '_', n).strip('_') if re.search(r'\W', n) else n
ren = {}
for k, m in D.items():
    r = {n: fix(n) for n in m['ports'] if fix(n) != n}
    if not r: continue
    new = [r.get(n, n) for n in m['ports']]
    if len(set(new)) != len(new): sys.exit('%s: port names clash after renaming' % k)
    m['ports'] = {r.get(n, n): v for n, v in m['ports'].items()}
    for n, nn in r.items():   # the port's net keeps its old name as an alias too
        if n in m.get('netnames', {}) and nn not in m['netnames']: m['netnames'][nn] = m['netnames'][n]
    ren[k] = r
if ren:
    for m in D.values():
        for c in m['cells'].values():
            r = ren.get(c['type'])
            if r:
                c['connections'] = {r.get(n, n): v for n, v in c['connections'].items()}
                if 'port_directions' in c: c['port_directions'] = {r.get(n, n): v for n, v in c['port_directions'].items()}
    json.dump(J, open(p, 'w'))
print('%d modules with renamed ports, %d ports renamed' % (len(ren), sum(len(r) for r in ren.values())))
