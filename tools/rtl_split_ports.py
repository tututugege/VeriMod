#!/usr/bin/env python3
"""rtl_split_ports.py NETLIST.json LAYOUT.json TOP -- one netlist port per field (2026-12-01), in place: every port of a
module below TOP that LAYOUT (sv_layout.py) splits becomes one port per leaf field, <port><suffix> (struct members,
array elements; unions stay whole), and every instance connection to it is split the same way. The design keeps its
bits, so every tool after this sees plain scalar ports, as a Chisel design's FIRRTL gives them. TOP's own ports stay
(the test bench connects them by name). A port whose layout does not cover its bits exactly is left whole (listed)."""
import json, sys
p = sys.argv[1]; J = json.load(open(p)); D = J['modules']; L = json.load(open(sys.argv[2])); TOP = sys.argv[3]
split, skipped = {}, []
for k, m in D.items():
    if k == TOP or k.split('$')[0] == TOP and '$' not in k: continue
    lay = L.get(k.split('$')[0], {})
    if not lay: continue
    new, sp = {}, {}
    for pn, pd in m['ports'].items():
        x = lay.get(pn)
        if x:
            lv = x['leaves']; cover = sorted((lsb, w) for _, lsb, w, *_ in lv)
            ok = sum(w for _, w in cover) == len(pd['bits']) and all(cover[i][0] + cover[i][1] == cover[i + 1][0] for i in range(len(cover) - 1)) and cover[0][0] == 0
            names = [pn + suf for suf, *_ in lv]
            if ok and not (set(names) & (set(m['ports']) - {pn})):
                for (suf, lsb, w, *_), nm in zip(lv, names):
                    new[nm] = {'direction': pd['direction'], 'bits': pd['bits'][lsb:lsb + w]}
                    m.setdefault('netnames', {}).setdefault(nm, {'hide_name': 0, 'bits': pd['bits'][lsb:lsb + w], 'attributes': {}})
                sp[pn] = [(nm, lsb, w) for (suf, lsb, w, *_), nm in zip(lv, names)]; continue
            skipped.append('%s.%s' % (k, pn))
        new[pn] = pd
    if sp: m['ports'] = new; split[k] = sp
for m in D.values():
    for c in m['cells'].values():
        sp = split.get(c['type'])
        if not sp: continue
        con, pdirs = {}, {}
        for pn, bits in c['connections'].items():
            if pn in sp:
                for nm, lsb, w in sp[pn]: con[nm] = bits[lsb:lsb + w]; pdirs[nm] = c.get('port_directions', {}).get(pn)
            else: con[pn] = bits; pdirs[pn] = c.get('port_directions', {}).get(pn)
        c['connections'] = con
        if 'port_directions' in c: c['port_directions'] = {a: b for a, b in pdirs.items() if b}
json.dump(J, open(p, 'w'))
print('%d modules, %d ports split into %d field ports; left whole: %d %s' % (len(split), sum(len(v) for v in split.values()),
      sum(len(x) for v in split.values() for x in v.values()), len(skipped), ' '.join(skipped[:8])))
