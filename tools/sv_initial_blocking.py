#!/usr/bin/env python3
"""sv_initial_blocking.py SRC_DIR OUT_DIR -- copy an SV source tree, rewriting non-blocking assignments inside `initial`
blocks to blocking ones (same value at time 0; yosys-slang rejects NBAs in design initialization). Everything else is
copied unchanged. Prints the number of rewritten assignments per file."""
import re, shutil, sys
from pathlib import Path
src, out = Path(sys.argv[1]), Path(sys.argv[2])
shutil.copytree(src, out, dirs_exist_ok=True, ignore=shutil.ignore_patterns('.*'))
tok = re.compile(r'\b(begin|end|fork|join|join_any|join_none)\b|<=|;')
for f in sorted(list(out.rglob('*.sv')) + list(out.rglob('*.v'))):
    s = f.read_text(errors='replace'); res, i, n = [], 0, 0
    for m in re.finditer(r'\binitial\b', s):
        if m.start() < i: continue
        res.append(s[i:m.end()]); j = m.end(); depth = 0; started = False; paren = 0
        while j < len(s):
            t = tok.search(s, j)
            if not t: j = len(s); break
            seg = s[j:t.start()]; res.append(seg); w = t.group(0)
            if w in ('begin', 'fork'): depth += 1; started = True
            elif w in ('end', 'join', 'join_any', 'join_none'): depth -= 1
            if w == '<=':
                line = s[s.rfind('\n', 0, t.start()) + 1:t.start()]
                if re.search(r'\b(if|while)\s*\(', line) and line.count('(') > line.count(')'): res.append(w)   # a comparison
                else: res.append('='); n += 1
            else: res.append(w)
            j = t.end()
            if (started and depth == 0) or (not started and w == ';'): break
        i = j
    if n: res.append(s[i:]); f.write_text(''.join(res)); print('%s: %d' % (f.relative_to(out), n))
