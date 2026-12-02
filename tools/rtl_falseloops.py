#!/usr/bin/env python3
"""rtl_falseloops.py NETLIST.json -- cut false combinational loops inside modules, in place (2026-12-01).
A front end can lower a loop with `break` (RSD FetchStage: isFlushed[j] in `for ... break`) into $mux cells that feed each
other under mutually exclusive selects: a cycle in the graph that is never taken. Per module, bit-level dependencies
(bitwise cells and mux / pmux per lane, add / sub by carry, any other cell whole; flip-flops, latches and child-instance
outputs are sources), every cycle is cut at a mux DATA input on it (the input is tied to 0) and listed. A cycle with
no mux data input is a real loop: error. The cut is verified downstream (the unit assembly replays the recorded RTL)."""
import json, re, sys
sys.setrecursionlimit(1000000)
p = sys.argv[1]; J = json.load(open(p)); D = J['modules']
BITWISE = {'$and', '$or', '$xor', '$xnor', '$not', '$_AND_', '$_OR_', '$_XOR_', '$_NOT_', '$_MUX_', '$buf', '$_BUF_', '$bweqx', '$bwmux'}
SEQ = re.compile(r'^\$(_?)(s?dff|adff|aldff|dffsr|dffe|sdffe|sdffce|adffe|aldffe|dffsre|dlatch|adlatch|dlatchsr|ff|mem|mem_v2|memwr|memwr_v2|meminit|meminit_v2)')
cuts = []
for mk, M in D.items():
    drv = {}       # bit -> list of (src bit, (cell, port, index) if a mux data edge else None)
    for cn, c in M['cells'].items():
        t = c['type']; con = c['connections']; pdir = c.get('port_directions', {})
        if t in D or SEQ.match(t): continue
        if t == '$memrd' or t == '$memrd_v2':
            if str(c.get('parameters', {}).get('CLK_ENABLE', '0')).strip('0') not in ('', ): continue   # synchronous read
        outs = [k for k, d in pdir.items() if d == 'output']; ins = [k for k, d in pdir.items() if d == 'input']
        if t in ('$mux', '$pmux', '$_MUX_'):
            Y = con.get('Y', []); W = len(Y); A = con.get('A', []); B = con.get('B', []); S = con.get('S', [])
            for i, b in enumerate(Y):
                if not isinstance(b, int): continue
                l = drv.setdefault(b, [])
                l += [(s, None) for s in S if isinstance(s, int)]
                if i < len(A) and isinstance(A[i], int): l.append((A[i], (cn, 'A', i)))
                for j in range(i, len(B), W):
                    if isinstance(B[j], int): l.append((B[j], (cn, 'B', j)))
            continue
        if t in BITWISE:
            for i, b in enumerate(con.get('Y', [])):
                if isinstance(b, int):
                    drv.setdefault(b, []).extend((v[i], None) for k in ins for v in [con[k]] if (k != 'S' and i < len(v) and isinstance(v[i], int)))
                    drv[b].extend((x, None) for x in con.get('S', []) if isinstance(x, int))
            continue
        if t in ('$add', '$sub'):
            A = con.get('A', []); B = con.get('B', [])
            for i, b in enumerate(con.get('Y', [])):
                if isinstance(b, int): drv.setdefault(b, []).extend((x, None) for x in A[:i + 1] + B[:i + 1] if isinstance(x, int))
            continue
        srcs = [(b, None) for k in ins for b in con.get(k, []) if isinstance(b, int)]
        for k in outs:
            for b in con.get(k, []):
                if isinstance(b, int): drv.setdefault(b, []).extend(srcs)
    # iterative DFS; a back edge closes a cycle: cut the nearest mux data edge on it
    while True:
        state = {}; cut = None
        for root in list(drv):
            if root in state: continue
            stack = [(root, iter(drv.get(root, ())))]; path = [root]; edges = [None]; state[root] = 1
            while stack and cut is None:
                b, it = stack[-1]; nxt = next(it, None)
                if nxt is None: state[b] = 2; stack.pop(); path.pop(); edges.pop(); continue
                s, e = nxt
                if state.get(s) == 1:
                    k = path.index(s); cyc_edges = edges[k + 1:] + [e]
                    cand = [x for x in reversed(cyc_edges) if x]
                    if not cand:
                        nm = {x: n for n, nd in M.get('netnames', {}).items() for x in nd['bits'] if isinstance(x, int)}
                        sys.exit('real combinational loop in %s through %s' % (mk, ', '.join(nm.get(x, str(x)) for x in path[k:])))
                    cut = cand[0]
                elif s not in state:
                    state[s] = 1; stack.append((s, iter(drv.get(s, ())))); path.append(s); edges.append(e)
            if cut: break
        if not cut: break
        cn, port, i = cut; c = M['cells'][cn]; old = c['connections'][port][i]; c['connections'][port][i] = '0'
        for b, l in drv.items(): drv[b] = [(s, e) for s, e in l if e != cut]
        nm = next((n for n, nd in M.get('netnames', {}).items() if old in nd['bits']), str(old))
        cuts.append('%s: %s.%s[%d] (%s) tied to 0' % (mk, cn, port, i, nm))
if cuts: json.dump(J, open(p, 'w'))
print('%d false loop edges cut' % len(cuts)); print('\n'.join(cuts))
