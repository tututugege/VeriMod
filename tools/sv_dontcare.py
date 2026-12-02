#!/usr/bin/env python3
"""sv_dontcare.py SPEC WS -- don't-care rules for a netlist-based (SystemVerilog) design (2026-12-01), the counterpart of
fir_dontcare.py (Chisel): writes WS/gen/<U>_dc.h for every unit.
1. Maybe-undefined bits: local combinational forward reachability within each unit (before 'x -> 0) from explicit 'x
   constants on combinational cell inputs (e.g. mux / pmux defaults) -- through combinational logic (bitwise cells and
   muxes lane by lane, any other comb cell whole) and uncut internal child submodules. Registers, memories and cut unit
   boundaries count as defined (matching fir_dontcare.py; avoids relaxing downstream stages whose RTL unconditionally
   passes stale register/RAM values that a consumer like DCache may read without valid-gating).
2. Rule: a unit output that is a packed struct with a top-level `valid` member (SPEC rtl.split_ports "elements") is not
   compared in its maybe-undefined payload bits while its valid is 0: <U>_dc_fill copies those bits from the reference.
   Ports without a valid stay fully compared. Sound only where the design does not read an invalid payload; the gate's
   whole-chip cycle comparison catches a rule that is not.
Prints per unit the relaxed ports and bit counts."""
import collections, json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ws = sys.argv[2]; sys.argv = sys.argv[:2]
from sv_ast import *   # spec d, AST helpers (MBN, deref, ...)
B = d['build']; D = json.load(open(os.path.join(B, 'net/netlist.json')))['modules']
L = json.load(open(os.path.join(B, 'net/layout.json'))); U = json.load(open(os.path.join(ws, 'units_io.json')))
gp = os.path.join(B, 'glue/glue_units.json'); G = json.load(open(gp)) if os.path.exists(gp) else {}
top = d['rtl']['top']
mod_of_path = {k.split('$', 1)[1]: k for k in D if '$' in k}
def module(path): return mod_of_path.get(path) or next(k for k in D if k == path or k.split('$')[0] == path)
unit_mods = {module(inst) for x in U.values() for inst in x['instances']}
# ---- 1. maybe-undefined bits (local combinational within each unit, matching fir_dontcare.py) ----
LANE = {'$and', '$or', '$xor', '$xnor', '$not', '$mux', '$pmux', '$_AND_', '$_OR_', '$_XOR_', '$_NOT_', '$_MUX_', '$buf', '$pos', '$bwmux'}
SEQ_PREFIX = ('$dff', '$sdff', '$adff', '$dffe', '$sdffe', '$adffe', '$aldff', '$aldffe', '$dlatch', '$_DFF', '$_SDFF', '$_DFFE', '$_SDFFE', '$_DLATCH', '$mem')
succ = collections.defaultdict(list); src = set()
def node(k, b): return (k, b)
for k, M in D.items():
    for cn, c in M['cells'].items():
        t = c['type']; con = c['connections']; pd = c.get('port_directions', {})
        if t in D:   # child instance: propagate only into/out of uncut internal submodules within the same unit
            if t in unit_mods: continue
            cp = D[t]['ports']
            for p, bits in con.items():
                if p not in cp: continue
                for i, b in enumerate(bits):
                    if i >= len(cp[p]['bits']) or not isinstance(cp[p]['bits'][i], int): continue
                    cb = node(t, cp[p]['bits'][i])
                    if cp[p]['direction'] == 'input':
                        if b == 'x': src.add(cb)
                        elif isinstance(b, int): succ[node(k, b)].append(cb)
                    elif isinstance(b, int): succ[cb].append(node(k, b))
            continue
        if t.startswith(SEQ_PREFIX):   # registers & memories count as defined (no cross-cycle / RAM-init 'x propagation)
            continue
        ins = [p for p, x in pd.items() if x == 'input']; outs = [p for p, x in pd.items() if x == 'output']
        if t in LANE:
            Y = con.get('Y', []); W = len(Y)
            for p in ins:
                bits = con[p]
                for i, b in enumerate(bits):
                    targets = [Y[j] for j in range(len(Y))] if p == 'S' else ([Y[i % W]] if W else [])
                    for y in targets:
                        if not isinstance(y, int): continue
                        if b == 'x': src.add(node(k, y))
                        elif isinstance(b, int): succ[node(k, b)].append(node(k, y))
            continue
        hub = ('cell', k, cn)   # whole cell: any undefined input -> every output bit
        for p in ins:
            for b in con.get(p, []):
                if b == 'x': src.add(hub)
                elif isinstance(b, int): succ[node(k, b)].append(hub)
        for p in outs:
            for b in con.get(p, []):
                if isinstance(b, int): succ[hub].append(node(k, b))
X = set(src); todo = list(src)
while todo:
    n = todo.pop()
    for s in succ.get(n, ()):
        if s not in X: X.add(s); todo.append(s)
print('%d undefined sources, %d maybe-undefined nodes' % (len(src), len(X)))
# ---- 2. rules ----
cname = lambda loc: re.sub(r'[\[\]]', '_', loc.replace('.', '__'))
VALID = {}   # struct typedef -> lsb of its top-level valid member
for p in PKGS:
    for s in p.get('stmtsp', []):
        if s['type'] == 'TYPEDEF':
            n_ = deref(s['addr'])
            if n_ is not None and n_['type'] == 'STRUCTDTYPE':
                for m in n_.get('membersp', []):
                    if m['name'] == 'valid' and width(m['addr']) == 1: VALID[s['name']] = int(m.get('lsb', 0))
def port_type(modname, port):   # typedef of a packed struct port (layout: kind packed:T), or None
    for pn, e in L.get(modname, {}).items():
        for suf, lsb, w, cp, kind in e['leaves']:
            if pn + suf == port and kind.startswith('packed:'): return kind.split(':', 1)[1]
    return None
def ctype(w): return 'u' if w <= 64 else 'u128' if w <= 128 else 'bv'
def mask_expr(bits, w, cf):   # C++ statements: got.F = (got.F & ~M) | (ref.F & M) for the bit positions `bits`
    k = ctype(w)
    if k == 'u':
        m = sum(1 << b for b in bits); return 'got.%s = (got.%s & ~%#xull) | (ref.%s & %#xull);' % (cf, cf, m, cf, m)
    if k == 'u128':
        lo = sum(1 << b for b in bits if b < 64); hi = sum(1 << (b - 64) for b in bits if b >= 64)
        return '{ llmcpp::u128 m = ((llmcpp::u128)%#xull << 64) | %#xull; got.%s = (got.%s & ~m) | (ref.%s & m); }' % (hi, lo, cf, cf, cf)
    ws_ = collections.defaultdict(int)
    for b in bits: ws_[b >> 6] |= 1 << (b & 63)
    return ' '.join('got.%s.w[%d] = (got.%s.w[%d] & ~%#xull) | (ref.%s.w[%d] & %#xull);' % (cf, i, cf, i, m, cf, i, m) for i, m in sorted(ws_.items()))
def valid_expr(v, w, cf):
    k = ctype(w)
    if k == 'u': return '((ref.%s >> %d) & 1)' % (cf, v)
    if k == 'u128': return '((uint64_t)(ref.%s >> %d) & 1)' % (cf, v)
    return '((ref.%s.w[%d] >> %d) & 1)' % (cf, v >> 6, v & 63)
tot_bits = 0; nrel = 0
for N, x in sorted(U.items()):
    path = x['instances'][0]; k = module(path); M = D[k]; rules = []
    for loc, w, ph in x['out']:
        if '.' in loc:   # a glue unit's cut-child input: the parent's connection bits
            cn, cp = loc.rsplit('.', 1); c = M['cells'].get(cn)
            if not c: continue
            bits = c['connections'].get(cp, []); T = port_type(c['type'].split('$')[0], cp)
        else:
            if loc not in M['ports']: continue
            bits = M['ports'][loc]['bits']; T = port_type(k.split('$')[0], loc)
        if T not in VALID or len(bits) != w: continue
        v = VALID[T]
        mb = [i for i, b in enumerate(bits) if i != v and isinstance(b, int) and node(k, b) in X]
        if not mb: continue
        cf = cname(loc); rules.append('  if (!%s) { %s }   // %s: %d payload bits while valid == 0' % (valid_expr(v, w, cf), mask_expr(mb, w, cf), T, len(mb)))
        tot_bits += len(mb)
    open(os.path.join(ws, 'gen', '%s_dc.h' % N), 'w').write('\n'.join([
        '// generated by VeriMod/tools/sv_dontcare.py: payload bits that may be undefined (\'x in the RTL, reached through logic,',
        '// registers and memories) are not compared while the struct\'s valid is 0 (copied from the reference)', '#pragma once',
        'static inline void %s_dc(const %s_Out&, %s_Care&) {}' % (N, N, N),
        'static inline void %s_dc_fill(const %s_Out& ref, %s_Out& got, const %s_Care&) {' % (N, N, N, N)] + rules + ['}']) + '\n')
    if rules: nrel += 1; print('%-34s %d ports relaxed' % (N, len(rules)))
print('%d of %d units with relaxed ports, %d payload bits' % (nrel, len(U), tot_bits))
