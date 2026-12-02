#!/usr/bin/env python3
"""fir_dontcare.py CIRCUIT.fir MODULE UNIT PORTS.h OUT.h [CUT_INST ...] (2026-12-01): don't-care rules for a unit's
outputs, derived from Chisel FIRRTL.
A FIRRTL `invalidate` says the designer does not care about a value; firtool then picks whatever is cheapest, and an exact
model would have to reproduce that choice. Here every output leaf of MODULE (its output ports, plus the input ports of
the cut child instances CUT_INST, which are glue outputs) gets a flag "maybe undefined": some path through the when/else
blocks leaves it invalidated or unconnected, or it takes its value from a wire leaf that may be undefined.
Last-connect semantics per branch, when/else merged as "undefined on some path"; registers, nodes of plain expressions,
module inputs and child outputs count as defined.
Rule emitted for each maybe-undefined leaf that has a `valid` sibling on a parent bundle (nearest one): the leaf is not
compared while that valid output is 0. Maybe-undefined leaves without such a valid stay compared (listed).
OUT.h: <UNIT>_dc(ref, care) clears the care flags, <UNIT>_dc_fill(ref, got, care) copies ref into uncared fields (so the
width check does not see an unwritten output). Prints a summary."""
import re, sys
from collections import OrderedDict

circ, top, unit, ports_h, out_h = sys.argv[1:6]; cut = set(sys.argv[6:])
text = open(circ).read()
starts = [(m.start(), m.group(1)) for m in re.finditer(r'^  (?:public )?(?:ext)?module (\w+)', text, re.M)]
def module(n):
    for i, (a, nm) in enumerate(starts):
        if nm == n: return text[a:starts[i + 1][0] if i + 1 < len(starts) else len(text)]
    sys.exit('module %s not found' % n)
strip = lambda s: re.sub(r'\s*@\[[^\]]*\]', '', s)

# ---- FIRRTL types -> leaves (path, flipped) ----
def parse_type(s, i=0):
    s_ = s
    while s_[i] == ' ': i += 1
    if s_[i] == '{':
        i += 1; fields = []
        while True:
            while s_[i] in ' ,': i += 1
            if s_[i] == '}': i += 1; break
            m = re.compile(r'(flip )?(`[^`]+`|\w+) : ').match(s_, i); i = m.end()   # `14`: FIRRTL quoted (numeric) field name
            t, i = parse_type(s_, i); fields.append((m.group(2).strip('`'), bool(m.group(1)), t))
        t = ('bundle', fields)
    else:
        m = re.compile(r'(UInt|SInt|Clock|Reset|AsyncReset|Analog)(<\d+>)?').match(s_, i); i = m.end(); t = ('ground',)
    while i < len(s_) and s_[i] == '[':
        j = s_.index(']', i); t = ('vec', int(s_[i + 1:j]), t); i = j + 1
    return t, i
def leaves(t, path='', flip=False):
    if t[0] == 'ground': yield path, flip
    elif t[0] == 'vec':
        for k in range(t[1]): yield from leaves(t[2], '%s[%d]' % (path, k), flip)
    else:
        for n, f, ft in t[1]: yield from leaves(ft, path + '.' + n, flip ^ f)

body = [strip(l).rstrip() for l in module(top).split('\n')[1:]]
body = [l for l in body if l.strip()]
ind = lambda l: len(l) - len(l.lstrip())
decl_leaves = {}      # name -> list of (suffix, flipped)
kind = {}             # name -> port_in/port_out/wire/reg/node/inst
inst_mod = {}
for l in body:
    m = re.match(r'\s+(input|output) (\w+) : (.*)$', l)
    if m: t, _ = parse_type(m.group(3)); decl_leaves[m.group(2)] = list(leaves(t)); kind[m.group(2)] = 'port_' + m.group(1)[:-3 if m.group(1) == 'output' else -2]; continue
    m = re.match(r'\s+wire (\w+) : (.*)$', l)
    if m: t, _ = parse_type(m.group(2)); decl_leaves[m.group(1)] = list(leaves(t)); kind[m.group(1)] = 'wire'; continue
    m = re.match(r'\s+(reg|regreset) (\w+) :', l)
    if m: kind[m.group(2)] = 'reg'; continue
    m = re.match(r'\s+node (\w+) =', l)
    if m: kind[m.group(1)] = 'node'; continue
    m = re.match(r'\s+inst (\w+) of (\w+)', l)
    if m:
        kind[m.group(1)] = 'inst'; inst_mod[m.group(1)] = m.group(2); lv = []
        for pl in strip(module(m.group(2))).split('\n')[1:]:
            pm = re.match(r'\s+(input|output) (\w+) : (.*)$', pl)
            if pm:
                t, _ = parse_type(pm.group(3))
                for suf, fl in leaves(t): lv.append(('.' + pm.group(2) + suf, (pm.group(1) == 'output') ^ fl))   # True: driven by the child
        decl_leaves[m.group(1)] = lv
# sinks we track: wire leaves, output-port leaves (not flipped), child-input leaves of every instance
def sink_leaves(name):
    k = kind.get(name)
    if k == 'wire': return [name + s for s, f in decl_leaves[name]]
    if k == 'port_out': return [name + s for s, f in decl_leaves[name] if not f]
    if k == 'port_in': return [name + s for s, f in decl_leaves[name] if f]
    if k == 'inst': return [name + s for s, drv in decl_leaves[name] if not drv]
    return []
SINK = set()
for n in kind: SINK.update(sink_leaves(n))

def norm(ref):   # dynamic index -> [*]
    return re.sub(r'\[[^\]\d][^\]]*\]', '[*]', ref)
def expand(ref):   # leaves under a (possibly aggregate, possibly dynamically indexed) reference
    r = norm(ref); base = re.match(r'\w+', r).group(0)
    pat = re.compile('^' + re.escape(r).replace(r'\[\*\]', r'\[\d+\]') + r'(?=$|[.\[])')
    return [x for x in SINK_BY.get(base, []) if pat.match(x)], r
SINK_BY = {}
for x in SINK: SINK_BY.setdefault(re.match(r'\w+', x).group(0), []).append(x)

# ---- per-branch evaluation: state = {leaf: maybe_undef}; unassigned sinks start undefined ----
stmts = body[[i for i, l in enumerate(body) if not re.match(r'\s+(input|output) ', l)][0]:]
def block(i, level):           # statements at indentation `level` starting at i -> list of (stmt, sub-blocks)
    out = []
    while i < len(stmts) and ind(stmts[i]) >= level:
        l = stmts[i]
        if ind(l) > level: i += 1; continue
        if re.match(r'\s+(when .*|else when .*|else)\s*:\s*$', l):
            sub, j = block(i + 1, level + 2); out.append((l.strip(), sub)); i = j; continue
        if re.match(r'\s+else when .*:\s*$', l) is None and re.match(r'\s+else\s*:', l) is None: out.append((l.strip(), None))
        i += 1
    return out, i
prog, _ = block(0, ind(stmts[0]))
FINAL = {}    # wire leaf -> maybe undefined (fixpoint over wires read by connects)
def rhs_undef(rhs, suffix):
    rhs = rhs.strip()
    m = re.match(r'^[A-Za-z_][\w]*(?:\.[\w]+|\[[^\]]+\])*$', rhs)
    if m:
        ref = rhs + suffix; base = re.match(r'\w+', ref).group(0)
        if kind.get(base) == 'wire' or kind.get(base) == 'inst' and False:
            ls, r = expand(ref)
            return any(FINAL.get(x, True) for x in ls) if ls else False
        return False
    # expression: undefined if it reads a maybe-undefined wire leaf directly
    for w in re.findall(r'\b([A-Za-z_]\w*(?:\.\w+|\[\d+\])*)', rhs):
        b = re.match(r'\w+', w).group(0)
        if kind.get(b) == 'wire':
            ls, _ = expand(w)
            if any(FINAL.get(x, True) for x in ls): return True
    return False
def run(blk, st):
    k = 0
    while k < len(blk):
        s, sub = blk[k]
        if sub is not None and s.startswith('when'):
            a = run(sub, dict(st)); b = dict(st); k += 1
            while k < len(blk) and blk[k][1] is not None and blk[k][0].startswith('else'):
                b = run(blk[k][1], b); k += 1     # else / else when: sequential within the not-taken side (else-when nests)
            for x in set(a) | set(b): st[x] = a.get(x, True) or b.get(x, True)
            continue
        m = re.match(r'invalidate (.*)$', s)
        if m:
            for x in expand(m.group(1))[0]: st[x] = True
        m = re.match(r'connect ([^,]+), (.*)$', s)
        if m:
            lhs, rhs = m.group(1).strip(), m.group(2)
            ls, r = expand(lhs); dyn = '[*]' in r
            for x in ls:
                suf = x[len(re.sub(r'\[\*\]', '[0]', r)):] if not dyn else x[len(r.replace('[*]', '[0]')):] if False else None
                # suffix of x below the lhs reference
                pre = re.match('^' + re.escape(r).replace(r'\[\*\]', r'\[\d+\]'), x).group(0); suf = x[len(pre):]
                u = rhs_undef(rhs, suf)
                st[x] = (st.get(x, True) or u) if dyn else u
        k += 1
    return st
for it in range(4):            # wires read wires: iterate to a fixpoint
    st = run(prog, {})
    new = {x: st.get(x, True) for x in SINK}
    if new == FINAL: break
    FINAL = new

# ---- map to the unit's output fields ----
ph = open(ports_h).read()
outs = re.search(r'struct %s_Out \{(.*?)\n\};' % unit, ph, re.S)
out_fields = set(re.findall(r'\b(\w+)(?:\s*\{\})?;', outs.group(1))) if outs else set()
care_fields = set(re.findall(r'bool (\w+) = true;', re.search(r'struct %s_Care \{(.*?)\n\};' % unit, ph, re.S).group(1)))
def svname(leaf):
    b = re.match(r'\w+', leaf).group(0); rest = leaf[len(b):]
    s = re.sub(r'\[(\d+)\]', r'_\1', rest).replace('.', '_')
    return (b + '_' + s.lstrip('_')) if kind.get(b) != 'inst' else (b + '__' + s.lstrip('_'))
out_leaves = [x for x in SINK if kind.get(re.match(r'\w+', x).group(0)) == 'port_out' or (kind.get(re.match(r'\w+', x).group(0)) == 'inst' and re.match(r'\w+', x).group(0) in cut)]
undef = sorted(x for x in out_leaves if FINAL.get(x, True))
rules, unguarded, unknown = OrderedDict(), [], []
for x in undef:
    f = svname(x)
    if f not in care_fields: unknown.append(f); continue
    p = x; v = None
    while True:
        m = re.match(r'^(.*)(\.\w+|\[\d+\])$', p)
        if not m: break
        p = m.group(1); cand = svname(p + '.valid')
        if p + '.valid' != x and cand in care_fields and not x.startswith(p + '.valid'): v = cand; break
    if v: rules.setdefault(v, []).append(f)
    else: unguarded.append(f)
L = ['// generated by scripts/fir_dontcare.py from %s (module %s): outputs the FIRRTL leaves undefined on some path' % (circ.split('/')[-1], top),
     '// (invalidate / no connect) are not compared while the valid of their bundle is 0.', '#pragma once',
     'static inline void %s_dc(const %s_Out& ref, %s_Care& c) {' % (unit, unit, unit)]
for v, fs in rules.items(): L.append('  if (!ref.%s) { %s }' % (v, ' '.join('c.%s = false;' % f for f in fs)))
L += ['}', 'static inline void %s_dc_fill(const %s_Out& ref, %s_Out& got, const %s_Care& c) {' % (unit, unit, unit, unit)]
for v, fs in rules.items():
    for f in fs: L.append('  if (!c.%s) got.%s = ref.%s;' % (f, f, f))
L.append('}')
open(out_h, 'w').write('\n'.join(L) + '\n')
nrel = sum(len(v) for v in rules.values())
print('%s: %d output leaves, %d maybe undefined; %d fields relaxed under %d valids; %d undefined without a valid (still compared); %d not in ports.h (removed by firtool)' %
      (unit, len(out_leaves), len(undef), nrel, len(rules), len(unguarded), len(unknown)))
print('valids:', ', '.join('%s(%d)' % (v, len(f)) for v, f in rules.items()))
if unguarded: print('compared although maybe undefined:', unguarded[:12])
