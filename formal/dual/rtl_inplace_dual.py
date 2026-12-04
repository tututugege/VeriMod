#!/usr/bin/env python3
"""rtl_inplace_dual.py WS OUT.json [TYPE ...]: plan in-place next state for dual-mode skeleton-v3 models.

Extends r2m/tools/rtl_inplace.py with:
  1. Recognition of llmcpp::Sram<...> and llmcpp::SmallTab<...> (in addition to DArr<...>) so
     large dual-mode SRAMs use O(nw) dirty-index sync instead of whole-array memcpy.
  2. Codex H1 soundness hardening in LLVM IR interval analysis (`irange` and `gep`): fixed-width
     integer operations (`trunc`, `sext`, `zext`, `add`, `sub`, `mul`, `shl`, `lshr`, `and`, `udiv`)
     explicitly check bit-width wraparound and conservatively widen to None whenever wraparound or
     sign-bit ambiguity is possible.
  3. Exclusion of Sram fast-mode metadata (`dirty_idx`, `nd`) alongside DArr (`dirty`, `sum`) in
     `dirty_words()`.

Writes OUT.json:
  {TYPE: {"refresh": [[off, len], ...], "darr": [field, ...], "qsize": N, "read": n, "write": n,
          "both": n, "all_read": bool, "all_write": bool, "dirty": [[off, len], ...]}}
TYPEs default to WS/models.txt."""
import itertools, json, os, re, subprocess, sys, tempfile
from pathlib import Path

MERGE = int(os.environ.get('INPLACE_MERGE', '16'))
STRUCTS = {}   # named LLVM struct types of the current module: name -> body text


def layout(W, CXX, types):
    """{type: (qsize, [(field, off, size, dims_or_none)])} from clang's AST field list + offsetof/sizeof."""
    src = ['#include <cstddef>', '#include <cstdio>'] + ['#include "%s.h"' % t for t in types] + ['int main() {']
    for t in types:
        r = subprocess.run(['clang++', '-std=c++20', '-fsyntax-only', '-I', str(W), '-Xclang', '-ast-dump=json', '-Xclang',
                            '-ast-dump-filter', '-Xclang', t + '::Q', '-x', 'c++', '-'], input='#include "%s.h"\n' % t,
                           capture_output=True, text=True)
        fields = None; dec = json.JSONDecoder(); s = r.stdout; i = 0
        while fields is None:
            i = s.find('{', i)
            if i < 0: break
            try: o, j = dec.raw_decode(s, i)
            except ValueError: i += 1; continue
            if o.get('kind') == 'CXXRecordDecl' and o.get('name') == 'Q' and o.get('completeDefinition'):
                fields = [(f['name'], f['type']['qualType']) for f in o.get('inner', []) if f.get('kind') == 'FieldDecl']
            i = j
        if fields is None: sys.exit('%s: no Q in the AST' % t)
        src.append('  std::printf("T %s %%zu\\n", sizeof(%s::Q));' % (t, t))
        for n, ty in fields:
            m_da = re.match(r'^(?:llmcpp::)?(?:DArr|Sram|SmallTab)<.*>((?:\s*\[\d+\])*)$', ty.strip())
            dims = [int(x) for x in re.findall(r'\[(\d+)\]', m_da.group(1))] if m_da else []
            if m_da:
                idx0 = ''.join('[0]' for _ in dims)
                vs = 'sizeof(((%s::Q*)nullptr)->%s%s.%s)' % (t, n, idx0, 'a.v' if 'SmallTab<' in ty else 'v')
                dtag = ('A' + 'x'.join(str(x) for x in dims)) if dims else 'S'
            else:
                vs = '(size_t)0'
                dtag = '0'
            src.append('  std::printf("F %s %%zu %%zu %s %%zu\\n", offsetof(%s::Q, %s), sizeof(%s::Q::%s), %s);' % (n, dtag, t, n, t, n, vs))
    src.append('}')
    d = tempfile.mkdtemp(); open(d + '/lay.cpp', 'w').write('\n'.join(src))
    subprocess.run(CXX[:2] + ['-Wno-invalid-offsetof', '-I', str(W), d + '/lay.cpp', '-o', d + '/lay'], check=True)
    res, cur = {}, None
    for ln in subprocess.run([d + '/lay'], capture_output=True, text=True, check=True).stdout.split('\n'):
        p = ln.split()
        if not p: continue
        if p[0] == 'T': cur = p[1]; res[cur] = (int(p[2]), [])
        else:
            dtag = p[4]
            dims = None if dtag == '0' else ([] if dtag == 'S' else [int(x) for x in dtag[1:].split('x')])
            res[cur][1].append((p[1], int(p[2]), int(p[3]), dims))
            res[cur + '/v'] = res.get(cur + '/v', []) + [(p[1], int(p[2]), int(p[3]), int(p[5]))]
    return res


# ---- LLVM IR -------------------------------------------------------------------------------------------------------
DEF = re.compile(r'^define [^@]*@("?[^"(]+"?)\((.*)\)[^{]*\{$')
def functions(ll):
    F, cur, body = {}, None, []
    STRUCTS.clear()
    for ln in ll.split('\n'):
        ts = re.match(r'^(%[-\w."]+|%"[^"]+") = type (.*)$', ln)
        if ts: STRUCTS[ts.group(1)] = ts.group(2).strip(); continue
        m = DEF.match(ln)
        if m: cur = m.group(1).strip('"'); params = re.findall(r'(%[-\w.]+)(?=,|$)', m.group(2).replace(' ', ',')); body = []; continue
        if cur is not None:
            if ln == '}': F[cur] = (params, body); cur = None
            else: body.append(ln.strip())
    return F


def split_top(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '([{<': depth += 1
        if ch in ')]}>': depth -= 1
        if ch == ',' and depth == 0: out.append(cur.strip()); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur.strip())
    return out


def talign(t):
    t = t.strip()
    if t.startswith('%'): t = STRUCTS.get(t, '')
    m = re.fullmatch(r'i(\d+)', t)
    if m: return min(16 if int(m.group(1)) > 64 else max(1, 1 << ((int(m.group(1)) + 7) // 8 - 1).bit_length()), 16)
    if t in ('ptr', 'double'): return 8
    if t == 'float': return 4
    m = re.fullmatch(r'\[(\d+) x (.+)\]', t)
    if m: return talign(m.group(2))
    m = re.fullmatch(r'<(\d+) x (.+)>', t)
    if m: return min(tsize(t), 16)
    if t.startswith('<{'): return 1
    if t.startswith('{'): return max([talign(x) for x in split_top(t[1:-1])] + [1])
    return 8


def struct_offsets(t):   # -> ([(offset, type)], size) of a literal or named struct type
    t = t.strip()
    if t.startswith('%'): t = STRUCTS[t]
    packed = t.startswith('<{'); body = t[2:-2] if packed else t[1:-1]; off, res = 0, []
    for x in split_top(body):
        a = 1 if packed else talign(x); off = (off + a - 1) // a * a; res.append((off, x)); off += tsize(x)
    a = 1 if packed else talign(t); return res, (off + a - 1) // a * a


def tsize(t):
    t = t.strip()
    if t.startswith('%') or t.startswith('{') or t.startswith('<{'):
        try: return struct_offsets(t)[1]
        except KeyError: return None
    m = re.fullmatch(r'i(\d+)', t)
    if m: b = (int(m.group(1)) + 7) // 8; a = talign(t); return (b + a - 1) // a * a
    if t in ('ptr',): return 8
    if t == 'float': return 4
    if t == 'double': return 8
    if t == 'half' or t == 'bfloat': return 2
    if t in ('fp128', 'x86_fp80'): return 16
    m = re.fullmatch(r'<(\d+) x (.+)>', t)
    if m: return int(m.group(1)) * tsize(m.group(2))
    m = re.fullmatch(r'\[(\d+) x (.+)\]', t)
    if m:
        e = tsize(m.group(2)); return None if e is None else int(m.group(1)) * e
    return None


class Conservative(Exception): pass


def _fits_signed(r, w):
    if r is None or w < 1: return False
    smin = -(1 << (w - 1))
    smax = (1 << (w - 1)) - 1
    return smin <= r[0] and r[1] <= smax


def _fits_nonneg_signed(r, w):
    """Exact in BOTH signed and unsigned iW interpretations (top bit is 0)."""
    if r is None or w < 2: return False
    return 0 <= r[0] and r[1] <= ((1 << (w - 1)) - 1)


def analyze(F, qsize, fields):
    """-> (run, R, W, flags, flow): byte sets read from root 'o' and written to root 'd'."""
    R, Wr = set(), set(); flags = {'o': False, 'd': False}
    def field_of(off):
        for n, fo, fs, _ in fields:
            if fo <= off < fo + fs: return fo, fo + fs
        return 0, qsize
    EV = {}   # run key -> (body, events) or None
    def access(p, size, kind, ev=None, i=None):
        root, lo, hi, cap = p
        if size is None: lo2, hi2 = field_of(lo)
        else: lo2, hi2 = lo, min(hi + size, cap)
        rng = range(max(lo2, 0), min(hi2, qsize))
        if ev is not None and len(rng): ev.append((i, kind, root, ((1 << (rng.stop - rng.start)) - 1) << rng.start))
        if kind == 'r' and root == 'o': R.update(rng)
        if kind == 'w':
            if root == 'd': Wr.update(rng)
            else: raise Conservative('write through o')
    def everything(root):
        flags[root] = True
    seen = set()
    def run(fname, bind, depth):
        key = (fname, tuple(sorted(bind.items())))
        if key in seen: return
        seen.add(key)
        if depth > 12 or fname not in F:
            for p in bind.values(): everything(p[0])
            EV[key] = None; return
        params, body = F[fname]
        V = {params[i]: p for i, p in bind.items()}
        IV, POISON = {}, set()   # integer SSA value -> (lo, hi) guaranteed non-wrapping in its IR width
        def ival(x):
            x = x.strip()
            if re.fullmatch(r'-?\d+', x): return (int(x), int(x))
            if x in POISON: return None
            if x in ('true',): return (1, 1)
            if x in ('false', 'null', 'zeroinitializer'): return (0, 0)
            return IV.get(x)
        def irange(dst, rhs):   # sound bit-width-aware interval of an integer instruction, or None
            m = re.match(r'(zext|sext|trunc)(?: nneg| nuw| nsw)* i(\d+) (\S+) to i(\d+)', rhs)
            if m:
                op, src_w, val_s, dst_w = m.group(1), int(m.group(2)), m.group(3), int(m.group(4))
                r = ival(val_s)
                if op == 'zext':
                    if r is not None and 0 <= r[0] and r[1] < (1 << src_w):
                        return r if _fits_signed(r, dst_w) else None
                    # Any i(src_w) zero-extended to a strictly wider i(dst_w) fits in [0, 2^src_w - 1]
                    return (0, (1 << src_w) - 1) if src_w < dst_w else None
                if op == 'sext':
                    if r is not None and _fits_signed(r, src_w):
                        return r if _fits_signed(r, dst_w) else None
                    return None
                # trunc i(src_w) -> i(dst_w): only sound without wrap if value already fits in [0, 2^(dst_w-1)-1]
                if r is not None and _fits_nonneg_signed(r, dst_w):
                    return r
                return None
            m = re.match(r'select i1 \S+, i(\d+) (\S+), i\d+ (\S+)$', rhs)
            if m:
                w = int(m.group(1))
                a, b = ival(m.group(2)), ival(m.group(3))
                if a and b and _fits_signed(a, w) and _fits_signed(b, w):
                    return (min(a[0], b[0]), max(a[1], b[1]))
                return None
            m = re.match(r'phi i(\d+) (.*)$', rhs)
            if m:
                w = int(m.group(1))
                vs = [ival(v) for v in re.findall(r'\[ (\S+), ', m.group(2))]
                if vs and all(v is not None and _fits_signed(v, w) for v in vs):
                    return (min(v[0] for v in vs), max(v[1] for v in vs))
                return None
            m = re.match(r'(add|or disjoint|sub|mul|shl|and|lshr|udiv|urem)(?: nuw| nsw| exact)* i(\d+) (\S+), (\S+)$', rhs)
            if m:
                op, w = m.group(1), int(m.group(2))
                a, b = ival(m.group(3).rstrip(',')), ival(m.group(4))
                if op == 'and' and b and b[0] == b[1] and 0 <= b[0] and _fits_nonneg_signed(b, w):
                    return (0, b[0])
                if op == 'urem' and b and b[0] == b[1] and b[0] > 0 and _fits_nonneg_signed((0, b[0] - 1), w):
                    return (0, b[0] - 1)
                if not (a and b): return None
                # Soundness guard (Codex H1): both operands and mathematical result must fit without wrapping iW!
                if op in ('add', 'or disjoint'):
                    if not (_fits_signed(a, w) and _fits_signed(b, w)): return None
                    res = (a[0] + b[0], a[1] + b[1])
                    return res if _fits_signed(res, w) else None
                if op == 'sub':
                    if not (_fits_signed(a, w) and _fits_signed(b, w)): return None
                    res = (a[0] - b[1], a[1] - b[0])
                    return res if _fits_signed(res, w) else None
                if op == 'mul':
                    if not (_fits_nonneg_signed(a, w) and _fits_nonneg_signed(b, w)): return None
                    res = (a[0] * b[0], a[1] * b[1])
                    return res if _fits_nonneg_signed(res, w) else None
                if op == 'shl':
                    if b[0] == b[1] and 0 <= b[0] < w and _fits_nonneg_signed(a, w):
                        res = (a[0] << b[0], a[1] << b[0])
                        return res if _fits_nonneg_signed(res, w) else None
                    return None
                if op == 'lshr':
                    if b[0] == b[1] and 0 <= b[0] < w and _fits_nonneg_signed(a, w):
                        return (a[0] >> b[0], a[1] >> b[0])
                    return None
                if op == 'udiv':
                    if b[0] == b[1] and b[0] > 0 and _fits_nonneg_signed(a, w) and _fits_nonneg_signed(b, w):
                        return (a[0] // b[0], a[1] // b[0])
                    return None
            return None
        whole = lambda root: (root, 0, qsize - 1, qsize)
        def gep(root, lo, hi, cap, ty, idx):
            """offset range of a GEP: (lo, hi, cap) or None = anywhere in the object"""
            pairs = [(a, b) for a, b in (x.split()[-2:] for x in split_top(idx))]
            ty = ty.strip(); first = True
            for itype, v in pairs:
                r = ival(v)
                im = re.fullmatch(r'i(\d+)', itype.strip())
                if im and r is not None and not _fits_signed(r, int(im.group(1))):
                    r = None
                if first:
                    es = tsize(ty)
                    if es is None: return None
                    if r is None:   # pointer arithmetic over ty with an unknown index
                        if ty == 'i8': return None
                        fo, fe = field_of(lo); return (fo, fe - 1, fe)   # (C++: stays in the array it points into)
                    lo, hi = lo + r[0] * es, hi + r[1] * es; first = False; continue
                m = re.fullmatch(r'\[(\d+) x (.+)\]', ty)
                if m:
                    n, e = int(m.group(1)), m.group(2); es = tsize(e)
                    if es is None: return None
                    r = r or (0, n - 1); lo, hi = lo + r[0] * es, hi + r[1] * es; ty = e; continue
                if ty.startswith('%') or ty.startswith('{') or ty.startswith('<{'):
                    if r is None or r[0] != r[1]: return None
                    offs, _ = struct_offsets(ty); o, ty = offs[r[0]]; lo, hi = lo + o, hi + o; continue
                return None
            return (lo, hi, cap)
        for it in range(40):   # fixed point over phis (widened to the whole object if it does not settle)
            before = (dict(V), dict(IV))
            for ln in body:
                m = re.match(r'(%[-\w.]+) = (.*)$', ln)
                if not m: continue
                dst, rhs = m.groups()
                if not rhs.startswith('getelementptr') and not rhs.startswith('phi ptr') and not re.match(r'select i1 \S+, ptr', rhs):
                    r = None if dst in POISON else irange(dst, rhs)
                    if r is not None: IV[dst] = r if dst not in IV else (min(IV[dst][0], r[0]), max(IV[dst][1], r[1]))
                    continue
                g = re.match(r'getelementptr (?:inbounds |nuw |nusw |inrange\(\S+\) )*(.+?), ptr (%[-\w.]+)((?:, .*)?)$', rhs)
                if g:
                    ty, base, idx = g.groups()
                    if base not in V: continue
                    root, lo, hi, cap = V[base]
                    r = gep(root, lo, hi, cap, ty, idx.lstrip(', '))
                    new = (root,) + r if r else whole(root)
                    V[dst] = new if dst not in V else join(V[dst], new)
                    continue
                ph = re.match(r'phi ptr (.*)$', rhs)
                sl = re.match(r'select i1 \S+, ptr (%[-\w.]+), ptr (%[-\w.]+)', rhs)
                srcs = re.findall(r'\[ (%[-\w.]+), ', ph.group(1)) if ph else list(sl.groups()) if sl else []
                tracked = [V[s] for s in srcs if s in V]
                if tracked:
                    j = tracked[0]
                    for t in tracked[1:]: j = join(j, t)
                    V[dst] = j if dst not in V else join(V[dst], j)
            if (V, IV) == before: break
            if it >= 30:   # (an induction variable: widen -- pointers to the whole object, integers to unknown)
                for k in V:
                    if V[k] != before[0].get(k): V[k] = whole(V[k][0])
                for k in list(IV):
                    if IV[k] != before[1].get(k): POISON.add(k); del IV[k]
        else:
            raise Conservative('no fixed point')
        ev = []; EV[key] = (body, ev)
        for i, ln in enumerate(body):
            uses = [u for u in re.findall(r'%[-\w.]+', ln) if u in V]
            m = re.match(r'(%[-\w.]+) = (.*)$', ln); rhs = m.group(2) if m else ln
            if m and m.group(1) in V and (rhs.startswith('getelementptr') or rhs.startswith('phi ptr') or rhs.startswith('select')):
                continue
            if m: uses = [u for u in uses if u != m.group(1)]
            if not uses: continue
            ld = re.match(r'load (?:volatile )?(.+?), ptr (%[-\w.]+)', rhs)
            if ld and ld.group(2) in V and len(uses) == 1:
                access(V[ld.group(2)], tsize(ld.group(1)), 'r', ev, i); continue
            st = re.match(r'store (?:volatile )?(.+?) (\S+), ptr (%[-\w.]+)', rhs)
            if st and st.group(3) in V and st.group(2) not in V:
                access(V[st.group(3)], tsize(st.group(1)), 'w', ev, i); continue
            if rhs.startswith('icmp') or rhs.startswith('call void @llvm.lifetime') or rhs.startswith('call void @llvm.assume') \
               or rhs.startswith('tail call void @llvm.assume') or 'llvm.prefetch' in rhs:
                continue
            cm = re.search(r'call [^@]*@("?[^"(]+"?)\((.*)\)', rhs)
            if cm:
                callee = cm.group(1).strip('"'); args = split_args(cm.group(2))
                if callee.startswith('llvm.memcpy') or callee.startswith('llvm.memmove'):
                    dst, src, ln_ = arg_val(args[0]), arg_val(args[1]), arg_val(args[2])
                    n = int(ln_) if re.fullmatch(r'\d+', ln_) else None
                    if src in V: access(V[src], n, 'r', ev, i)
                    if dst in V: access(V[dst], n, 'w', ev, i)
                    continue
                if callee.startswith('llvm.memset'):
                    dst, ln_ = arg_val(args[0]), arg_val(args[2]); n = int(ln_) if re.fullmatch(r'\d+', ln_) else None
                    if dst in V: access(V[dst], n, 'w', ev, i)
                    continue
                b = {k: V[arg_val(a)] for k, a in enumerate(args) if arg_val(a) in V}
                run(callee, b, depth + 1); ev.append((i, 'call', (callee, tuple(sorted(b.items())))))
                continue
            for u in uses: everything(V[u][0]); ev.append((i, 'all', V[u][0]))   # anything else: the pointer escapes
    MEMO = {}
    def flow(key, entry):
        """order-sensitive pass (merge test): -> (written-on-exit mask, hazard mask, unknown)."""
        if (key, entry) in MEMO: return MEMO[(key, entry)]
        MEMO[(key, entry)] = (entry, 0, True)   # (recursion guard: unknown)
        if EV.get(key) is None: return (entry, 0, True)
        body, ev = EV[key]
        starts, labels = [0], {}
        for i, ln in enumerate(body):
            m = re.match(r'^([-\w.]+):', ln)
            if m and i: starts.append(i)
            if m: labels[m.group(1)] = len(starts) - 1
        nb = len(starts); bounds = [(starts[k], starts[k + 1] if k + 1 < nb else len(body)) for k in range(nb)]
        succ, rets = [], set()
        for k, (a, b) in enumerate(bounds):
            sl = []
            for ln in body[a:b]:
                if re.match(r'(br|switch|i\d+ -?\d+, label|indirectbr) ', ln) or ln.startswith('switch'):
                    sl += [labels[x] for x in re.findall(r'label %([-\w.]+)', ln) if x in labels]
                if ln.startswith('ret ') or ln == 'ret void': rets.add(k)
            succ.append(sl)
        byblock = [[] for _ in range(nb)]; line_block = []
        for k, (a, b) in enumerate(bounds): line_block += [k] * (b - a)
        for e in ev: byblock[line_block[e[0]]].append(e)
        IN = [None] * nb; IN[0] = entry; work = [0]; hz = 0; unk = False; out_exit = entry
        while work:
            k = work.pop(); cur = IN[k]
            for e in byblock[k]:
                if e[1] == 'all': unk = True
                elif e[1] == 'call':
                    ex, h, u = flow(e[2], cur); hz |= h; unk |= u; cur |= ex
                elif e[1] == 'r' and e[2] == 'o':
                    if e[3] & cur and os.environ.get('INPLACE_DEBUG'): print('  hazard %s @ %s: %s' % (key[0][:40], body[e[0]][:110], [b for b in range(qsize) if (e[3] & cur) >> b & 1][:6]), file=sys.stderr)
                    hz |= e[3] & cur
                elif e[1] == 'w' and e[2] == 'd': cur |= e[3]
            if k in rets: out_exit |= cur
            for n in succ[k]:
                nv = cur if IN[n] is None else IN[n] | cur
                if nv != IN[n]: IN[n] = nv; work.append(n)
        MEMO[(key, entry)] = (out_exit, hz, unk); return MEMO[(key, entry)]
    return run, R, Wr, flags, flow


def join(a, b):
    if a[0] != b[0]: raise Conservative('o and d joined')
    return (a[0], min(a[1], b[1]), max(a[2], b[2]), max(a[3], b[3]))


def split_args(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '([{<': depth += 1
        if ch in ')]}>': depth -= 1
        if ch == ',' and depth == 0: out.append(cur.strip()); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur.strip())
    return out


def arg_val(a): return a.split()[-1]


def dirty_words(W, t):
    """[[off, len]] of non-state metadata in Q (DArr dirty/sum + Sram dirty_idx/nd)."""
    d = tempfile.mkdtemp(); open(d + '/l.cpp', 'w').write('#include "%s.h"\nint x_ = sizeof(%s::Q);\n' % (t, t))
    r = subprocess.run(['clang++', '-std=c++20', '-fsyntax-only', '-I', str(W), '-Xclang', '-fdump-record-layouts', d + '/l.cpp'],
                       capture_output=True, text=True).stdout
    out, on = [], False
    for ln in r.split('\n'):
        if 'Dumping AST Record Layout' in ln: on = False
        if re.search(r'\| struct %s::Q$' % re.escape(t), ln): on = True
        if not on: continue
        m = re.match(r'\s*(\d+) \|\s+(?:mutable )?uint64_t\[(\d+)\] (?:dirty|sum)$', ln)
        if m: out.append([int(m.group(1)), 8 * int(m.group(2))]); continue
        m2 = re.match(r'\s*(\d+) \|\s+(?:mutable )?uint32_t\[(\d+)\] dirty_idx$', ln)
        if m2: out.append([int(m2.group(1)), 4 * int(m2.group(2))]); continue
        m3 = re.match(r'\s*(\d+) \|\s+(?:mutable )?uint8_t nd$', ln)
        if m3: out.append([int(m3.group(1)), 1]); continue
    return out


def plan(W, CXX, t, lay):
    qsize, fields = lay[t]
    d = tempfile.mkdtemp()
    open(d + '/p.cpp', 'w').write('#include "%s.h"\nusing M = %s;\nextern "C" void probe(const M::In& in, const M::Q& o, const M::Tmp& t, M::D& d) '
                                  '{ M::ph_next(in, o, t, d); }\n' % (t, t))
    subprocess.run(CXX + ['-S', '-emit-llvm', d + '/p.cpp', '-o', d + '/p.ll'], check=True)
    F = functions(open(d + '/p.ll').read())
    res = {'qsize': qsize, 'merge': False, 'hazard': -1}
    try:
        run, R, Wr, flags, flow = analyze(F, qsize, fields)
        b0 = {1: ('o', 0, 0, qsize), 3: ('d', 0, 0, qsize)}
        run('probe', b0, 0)
        _, hz, unk = flow(('probe', tuple(sorted(b0.items()))), 0)
        res.update(merge=not unk and hz == 0 and not flags['o'] and not flags['d'], hazard=bin(hz).count('1'), order_unknown=unk)
    except Conservative as e:
        res.update(all_read=True, all_write=True, why=str(e)); R, Wr, flags = set(), set(), {'o': True, 'd': True}
    allr, allw = flags['o'], flags['d']
    Rs = set(range(qsize)) if allr else R; Ws = set(range(qsize)) if allw else Wr
    both = Rs & Ws
    darr = []
    for n, fo, fs, dims in fields:
        if dims is not None and any(b in both for b in range(fo, fo + fs)):
            if not dims: darr.append(n)
            else:
                for idxs in itertools.product(*(range(k) for k in dims)):
                    darr.append(n + ''.join('[%d]' % i for i in idxs))
    darr_bytes = set(b for n, fo, fs, dims in fields if dims is not None for b in range(fo, fo + fs))
    rest = sorted(both - darr_bytes); iv = []
    for b in rest:   # (a gap is copied too when it is short and holds no DArr bytes)
        if iv and b - (iv[-1][0] + iv[-1][1]) <= MERGE and not darr_bytes & set(range(iv[-1][0] + iv[-1][1], b)):
            iv[-1][1] = b + 1 - iv[-1][0]
        else: iv.append([b, 1])
    res['dirty'] = dirty_words(W, t)
    res.update(refresh=iv, darr=darr, read=len(Rs), write=len(Ws), both=len(both), all_read=allr, all_write=allw,
               refresh_bytes=sum(l for _, l in iv))
    return res


def main():
    W = Path(sys.argv[1]).resolve(); OUT = Path(sys.argv[2])
    TYPES = sys.argv[3:] or (W / 'models.txt').read_text().split()
    CXX = ['clang++', '-std=c++20', '-O3', '-march=native', '-I', str(W)]
    lay = layout(W, CXX, TYPES)
    P = {t: plan(W, CXX, t, lay) for t in TYPES}
    json.dump(P, open(OUT, 'w'), indent=1)
    for t in sorted(P, key=lambda t: -P[t]['refresh_bytes']):
        p = P[t]
        copied = p['qsize'] - sum(fs for _, _, fs, dims in lay[t][1] if dims is not None)
        print('%-44s Q %6d  scalar %5d  read %5d  write %5d  refresh %5d bytes in %3d intervals  darr %s%s' % (
            t, p['qsize'], copied, p['read'], p['write'], p['refresh_bytes'], len(p['refresh']), ','.join(p['darr']) or '-',
            ('  ALL-READ' if p['all_read'] else '') + ('  ALL-WRITE' if p['all_write'] else '') + ('  (%s)' % p['why'] if 'why' in p else '')
            + ('  MERGE' if p['merge'] else '  hazard %d bytes%s' % (p['hazard'], ' (order unknown)' if p.get('order_unknown') else ''))))


if __name__ == '__main__':
    main()
