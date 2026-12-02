#!/usr/bin/env python3
"""Make every reset synchronous (2026-11-25): the route assumes one clock and synchronous reset (rtl_clocks.py checks).
An async-reset flip-flop, `always @(posedge CLK or posedge RST)` (or negedge), becomes `always @(posedge CLK)`: the
body (`if (RST) ... else ...`) is unchanged, so the flop takes its reset value at the next edge instead of at once.
That differs only in the cycle a reset is asserted; a harness that holds reset from cycle 0 for several cycles (and the
RTL reference runs this same rewritten RTL) sees no difference after reset. The original of each changed file is kept
as FILE.preasync. usage: rtl_syncreset.py RTL_DIR [--open-gates TYPE:EN ...]
--open-gates (2026-11-26, XiangShan): flops behind a clock gate get no reset edge while the gate is closed, which async
reset never needed; so every instance of gate TYPE in a module with a `reset` port gets its enable EN or'ed with reset
(the gate is open during reset; nothing changes after it). Gates in modules without `reset` are listed."""
import re, shutil, sys
from pathlib import Path
pat = re.compile(r'(always(?:_ff)?)\s*@\(\s*(posedge|negedge)\s+(\w+)\s+or\s+(?:posedge|negedge)\s+\w+\s*\)')   # (always_ff too, 2026-12-01: RSD)
n = 0
for f in sorted(Path(sys.argv[1]).rglob('*.sv')) + sorted(Path(sys.argv[1]).rglob('*.v')):   # (subdirectories too)
    src = f.read_text(errors='replace'); new, k = pat.subn(r'\1 @(\2 \3)', src)
    if not k: continue
    if not Path(str(f) + '.preasync').exists(): shutil.copy(f, str(f) + '.preasync')
    f.write_text(new); n += 1; print('%s: %d always blocks' % (f.name, k))
print('%d files rewritten' % n)
if '--open-gates' in sys.argv:
    gates = [g.split(':') for g in sys.argv[sys.argv.index('--open-gates') + 1:]]; ng, noreset = 0, []
    for f in sorted(Path(sys.argv[1]).glob('*.sv')):
        src = f.read_text(); new = src
        for typ, en in gates:
            for m in reversed(list(re.finditer(r'^  %s\s+(\w+)\s*\(' % re.escape(typ), new, re.M))):
                hm = re.search(r'^module \w+\s*\((.*?)\);', new, re.M | re.S)
                if not re.search(r'\binput\s+(wire\s+)?reset\b', hm.group(1)) and not re.search(r'^\s*reset\b', hm.group(1), re.M): noreset.append('%s:%s' % (f.name, m.group(1))); continue
                i, d = m.end(), 1
                while d: d += (new[i] == '(') - (new[i] == ')'); i += 1
                body = new[m.end():i - 1]
                pm = re.search(r'\.%s\s*\(' % en, body)
                if not pm or 'open during reset' in body: continue
                k, dd = pm.end(), 1
                while dd: dd += (body[k] == '(') - (body[k] == ')'); k += 1
                body = body[:pm.end()] + '(' + body[pm.end():k - 1] + ') | reset /* open during reset */' + body[k - 1:]
                new = new[:m.end()] + body + new[i - 1:]; ng += 1
        if new != src:
            if not Path(str(f) + '.preasync').exists(): shutil.copy(f, str(f) + '.preasync')
            f.write_text(new)
    print('%d clock gates opened during reset; in modules without reset: %s' % (ng, ' '.join(noreset[:20]) or 'none'))
