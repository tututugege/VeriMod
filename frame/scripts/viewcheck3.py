#!/usr/bin/env python3
"""The model compiles as the composed tile builds it: in the tile, inputs are not copied. Each In_k is a VIEW, an empty
struct whose static reference members name the producers' output fields. So a model must read inputs only as
`in.<field>` (or through helpers taking `const In_k&`): no pointers to members, no taking the size or address of an
input struct, no copying In as a value. This compiles the model against such views (dummy wires).
usage: viewcheck3.py NAME   -> "NAME view: ok, 0 failing" / "... 1 failing" with the compiler's errors"""
import os
import json, re, subprocess, sys
from pathlib import Path
ws = Path(__file__).resolve().parents[1]; N = sys.argv[1]
x = json.load(open(ws / 'units_io.json'))[N]
def ctype(w): return 'uint8_t' if w <= 8 else 'uint16_t' if w <= 16 else 'uint32_t' if w <= 32 else 'uint64_t' if w <= 64 else 'llmcpp::u128' if w <= 128 else 'llmcpp::BV<%d>' % w
L = ['#include "llmcpp3_rt.h"', '#include "gen/%s_ports.h"' % N] + ['#include "%s"' % l.strip().replace('{unit}', N) for l in (open('model_includes.txt') if os.path.exists('model_includes.txt') else []) if l.strip()] + ['namespace vchk {']   # shared headers: model_includes.txt ({unit} = the unit's name)
L += ['inline %s w_%s{};' % (ctype(w), n) for n, w, _ in x['in']]
prev = None
def fields(lst): return ['  static inline const %s& %s = w_%s;' % (ctype(w), n, n) for n, w, _ in lst]
for p in x['phases']:
    L += ['struct In_%d%s {' % (p, ' : %s' % prev if prev else '')] + fields([f for f in x['in'] if f[2] == p]) + ['};']; prev = 'In_%d' % p
L += ['struct In%s {' % (' : %s' % prev if prev else '')] + fields([f for f in x['in'] if f[2] == 'late']) + ['};', '}']
src = (ws / (N + '.h')).read_text(); body = src[src.index('struct %s {' % N):]
body = re.sub(r'\b%s_In(_\d+)?\b' % re.escape(N), lambda m: 'vchk::In%s' % (m.group(1) or ''), body)
body = re.sub(r'\b%s\b(?!_)' % re.escape(N), N + '__view', body)
L += [body, 'int main() { static %s__view m; m.cycle(); m.seq(); return 0; }' % N]
f = ws / 'scratch' / ('viewcheck_%s.cpp' % N); f.parent.mkdir(exist_ok=True); f.write_text('\n'.join(L) + '\n')
r = subprocess.run(['clang++', '-std=c++20', '-fsyntax-only', '-I', str(ws), str(f)], capture_output=True, text=True)
if r.returncode:
    errs = [l for l in r.stderr.splitlines() if 'error:' in l][:10]
    for e in errs: print(e.replace(str(f), 'view(%s.h)' % N))
    print('%s view: does not compile as the tile builds it (inputs are views: read them only as in.<field>), 1 failing' % N); sys.exit(1)
print('%s view: ok, 0 failing' % N)
