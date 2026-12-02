#!/usr/bin/env python3
"""sv_layout.py SPEC OUT.json [fields|elements] -- the field layout of every module port of a SystemVerilog design (2026-12-01), from the
elaborated AST: {module: {port (netlist name): {"type": typedef of the element or null, "dims": [n, ...] (unpacked, outer
first), "width": bits, "leaves": [[suffix, lsb, width, C++ path, kind], ...]}}} for every port with more than one leaf
or a union (structs split per member, arrays per element, unions kept whole). Input of rtl_split_ports.py (one netlist
port per leaf: <port><suffix>) and of sv_design_lib.py (whole-struct load_ / store_ helpers over those ports)."""
import json, sys
sys.path.insert(0, __import__('os').path.dirname(__import__('os').path.abspath(__file__)))
import sv_ast
from sv_ast import *
sv_ast.LEAF_MODE = sys.argv[3] if len(sys.argv) > 3 else 'fields'   # elements: one port per array element, packed (the old SV route's form)
out = {}
for mname, mod in MBN.items():
    ports = {}
    for pn, a in port_members(mod):
        lv = leaves(a)
        if len(lv) < 2 and not any(k.startswith(('union:', 'packed:')) for *_, k in lv): continue
        dims, n_ = [], BY.get(a)
        while n_ is not None and n_['type'] == 'REFDTYPE' and BY.get(n_.get('refDTypep'), {}).get('type') == 'UNPACKARRAYDTYPE': n_ = BY[n_['refDTypep']]
        e = a
        while n_ is not None and n_['type'] == 'UNPACKARRAYDTYPE':
            a_, b_ = rng(n_['declRange']); dims.append(abs(a_ - b_) + 1); e = n_['refDTypep']; n_ = BY.get(e)
        en = deref(e)
        ports[pn] = {'type': tname(e) if en is not None and en['type'] in ('STRUCTDTYPE', 'UNIONDTYPE') else None, 'dims': dims, 'width': width(a),
                     'leaves': [list(x) for x in lv]}
    if ports: out[mname] = ports
json.dump(out, open(sys.argv[2], 'w'), indent=0)
print('%d modules, %d ports split into %d field ports' % (len(out), sum(len(v) for v in out.values()), sum(len(p['leaves']) for v in out.values() for p in v.values())))
