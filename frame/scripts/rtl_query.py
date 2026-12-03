#!/usr/bin/env python3
"""Targeted SystemVerilog & port query tool for VeriMod unit workspaces.
Avoids paging/grepping huge elaborated SV files across many turns.

Usage:
  python3 scripts/rtl_query.py <Unit> summary [--max-lines N]
      Compact structural digest: submodule tree, RAM/ROM macros, collapsed register/reset table, port counts.
  python3 scripts/rtl_query.py <Unit> sig <regex> [--depth 2] [--file FILE.sv] [--max-lines 140]
      Show declarations, reset values, always-block updates, and continuous assigns matching <regex>,
      automatically expanding internal _GEN_*/_T_* helper wires up to --depth levels.
  python3 scripts/rtl_query.py <Unit> ports [regex] [--max-lines 120]
      Show collapsed port list grouped by phase (In_0, In_1, ..., In(late), Out_S, Out_0, ...), with widths & dc tags.
"""
import json, re, sys
from collections import defaultdict
from pathlib import Path

WS = Path(__file__).resolve().parents[1]


def strip_comments(txt):
    txt = re.sub(r'/\*.*?\*/', '', txt, flags=re.S)
    return re.sub(r'//[^\n]*', '', txt)


def unit_sv_files(unit):
    rf = json.loads((WS / 'rtl_files.json').read_text())
    if unit not in rf:
        sys.exit(f'unknown unit {unit!r} (not in rtl_files.json)')
    out = []
    for f in rf[unit]:
        p = WS / 'rtl' / f
        if p.exists() and f.endswith(('.sv', '.v')):
            out.append((f, p))
    return out


def collapse_names(items):
    """Collapse indexed names like foo_0_bar..foo_31_bar (same extra info) into foo_[0..31]_bar (x32)."""
    # Find numeric tokens separated by _ or at end
    groups = defaultdict(list)
    order = []
    for name, meta in items:
        m = re.match(r'^([A-Za-z_]\w*?)_(\d+)(_[A-Za-z]\w*)?$', name)
        if m:
            pat = (m.group(1), m.group(3) or '', meta)
            if pat not in groups:
                order.append(('grp', pat))
            groups[pat].append((int(m.group(2)), name))
        else:
            order.append(('one', (name, meta)))
    out = []
    for kind, key in order:
        if kind == 'one':
            out.append(key)
        else:
            vals = sorted(groups[key], key=lambda x: x[0])
            if len(vals) == 1:
                out.append((vals[0][1], key[2]))
            else:
                idxs = [v[0] for v in vals]
                p0, p1, meta = key
                if idxs == list(range(idxs[0], idxs[-1] + 1)):
                    rng = f'{idxs[0]}..{idxs[-1]}'
                else:
                    rng = f'{idxs[0]}..{idxs[-1]}({len(idxs)})'
                out.append((f'{p0}_[{rng}]{p1}', meta))
    return out


def parse_sv_summary(path):
    raw = path.read_text(errors='replace')
    nlines = raw.count('\n')
    txt = strip_comments(raw)
    # Detect simple RAM/memory module (mem array + small line count)
    mems = re.findall(r'^\s*reg\s*(?:\[(\d+):(\d+)\]\s*)?(\w+)\s*\[(\d+):(\d+)\]\s*;', txt, re.M)
    regs = re.findall(r'^\s*reg\s*(?:\[(\d+):(\d+)\]\s*)?(\w+)\s*;', txt, re.M)
    always_cnt = len(re.findall(r'\balways\s*@', txt))
    # Reset values: scan `if (reset) begin ... end` or single-line `if (reset)\n  r <= v;`
    resets = {}
    for m in re.finditer(r'\bif\s*\(\s*reset\s*\)\s*begin\b(.*?)\bend\b', txt, re.S):
        for rm in re.finditer(r'\b(\w+)\s*<=\s*([^;]+);', m.group(1)):
            resets[rm.group(1)] = ' '.join(rm.group(2).split())
    for m in re.finditer(r'\bif\s*\(\s*reset\s*\)\s+(\w+)\s*<=\s*([^;]+);', txt):
        resets.setdefault(m.group(1), ' '.join(m.group(2).split()))
    # Filter out CIRCT _RANDOM / _GEN noise
    reg_list = []
    for hi, lo, name in regs:
        if name.startswith(('_RANDOM', 'RANDOM')):
            continue
        w = (int(hi) - int(lo) + 1) if hi else 1
        rv = resets.get(name, '-')
        reg_list.append((name, f'w={w} rst={rv}'))
    mem_list = []
    for hi, lo, name, d0, d1 in mems:
        if name.startswith('_RANDOM'):
            continue
        w = (int(hi) - int(lo) + 1) if hi else 1
        depth = abs(int(d1) - int(d0)) + 1
        mem_list.append((name, f'{depth}x{w}b'))
    return nlines, always_cnt, mem_list, collapse_names(reg_list)


def cmd_summary(unit, max_lines=160):
    U = json.loads((WS / 'units_io.json').read_text())[unit]
    svs = unit_sv_files(unit)
    out = []
    # 1. Port & phase summary
    by_in = defaultdict(list)
    for n, w, ph in U['in']:
        by_in[str(ph)].append((n, w))
    by_out = defaultdict(list)
    for n, w, ph in U['out']:
        by_out[str(ph)].append((n, w))
    in_s = ', '.join(f'{k}:{len(by_in[k])}' for k in sorted(by_in, key=lambda x: (x == 'late', x)))
    out_s = ', '.join(f'{k}:{len(by_out[k])}' for k in sorted(by_out, key=lambda x: (x != 'S', x)))
    dc_p = WS / 'gen' / f'{unit}_dc.h'
    dc_cnt = len(re.findall(r'c\.\w+\s*=\s*false', dc_p.read_text())) if dc_p.exists() else 0
    out.append(f'Unit {unit} ({U["kind"]}, type={U["type"]}, phases={U["phases"]})')
    out.append(f'  Inputs ({len(U["in"])}): {in_s} | Outputs ({len(U["out"])}): {out_s} | Relaxed dc fields: {dc_cnt}')

    # 2. IO helper functions available in gen/<Unit>_io.h
    ioh = WS / 'gen' / f'{unit}_io.h'
    if ioh.exists():
        fns = re.findall(r'inline\s+\S+\s+(\w+)\s*\(', ioh.read_text())
        if fns:
            show = ', '.join(fns[:18]) + (f', ... (+{len(fns)-18} more)' if len(fns) > 18 else '')
            out.append(f'  gen/{unit}_io.h helpers ({len(fns)}): {show}')

    # 3. SV file & submodule inventory (top module first, then largest submodules)
    top_names = {U['type'] + '__glue.sv', U['type'] + '.sv'}
    parsed = [(fname, p, parse_sv_summary(p)) for fname, p in svs]
    parsed.sort(key=lambda x: (0 if x[0] in top_names else 1, -x[2][0]))
    out.append(f'  RTL SV files ({len(parsed)}):')
    top_regs = []
    max_files = 16
    for idx, (fname, p, (nlines, alw, mems, cregs)) in enumerate(parsed):
        if idx < max_files:
            mstr = f' mems=[{", ".join(f"{n}:{s}" for n, s in mems[:4])}]' if mems else ''
            out.append(f'    {fname:<34s} {nlines:6d}L  regs={len(cregs):3d}grps  always={alw:2d}{mstr}')
        if fname in top_names:
            top_regs = list(cregs)
        elif idx < 6 and len(cregs) > 0 and len(parsed) <= 8 and len(top_regs) < 60:
            for rname, rmeta in cregs[:10]:
                top_regs.append((f'{fname[:-3]}.{rname}', rmeta))
    if len(parsed) > max_files:
        out.append(f'    ... (+{len(parsed) - max_files} smaller SV files; use rtl_query.py {unit} sig <pat> to query across all)')

    # 4. Collapsed registers & reset values of top module
    if top_regs:
        out.append(f'  Collapsed registers & reset values (rst=- means unreset):')
        for rname, rmeta in top_regs[:max(20, max_lines - len(out) - 4)]:
            out.append(f'    {rname:<44s} {rmeta}')
        if len(top_regs) > max(20, max_lines - len(out) - 4):
            out.append(f'    ... ({len(top_regs)} total register groups; use rtl_query.py {unit} sig <pat> to inspect)')

    print('\n'.join(out[:max_lines]))


def cmd_ports(unit, pat=None, max_lines=120):
    U = json.loads((WS / 'units_io.json').read_text())[unit]
    dc_p = WS / 'gen' / f'{unit}_dc.h'
    dc_set = set(re.findall(r'c\.(\w+)\s*=\s*false', dc_p.read_text())) if dc_p.exists() else set()
    rx = re.compile(pat, re.I) if pat else None

    def show_group(title, lst):
        filt = [(n, f'w={w}' + (' [dc]' if n in dc_set else '')) for n, w in lst if not rx or rx.search(n)]
        if not filt:
            return []
        col = collapse_names(filt)
        lines = [f'=== {title} ({len(filt)} ports -> {len(col)} groups) ===']
        for n, m in col:
            lines.append(f'  {n:<50s} {m}')
        return lines

    out = []
    for ph in [str(p) for p in U['phases']] + ['late']:
        lst = [(n, w) for n, w, p in U['in'] if str(p) == ph]
        out += show_group(f'In_{ph}' if ph != 'late' else 'In (late / ph_next only)', lst)
    for ph in ['S'] + [str(p) for p in U['phases']]:
        lst = [(n, w) for n, w, p in U['out'] if str(p) == ph]
        out += show_group(f'Out_{ph}', lst)
    if len(out) > max_lines:
        print('\n'.join(out[:max_lines]))
        print(f'... ({len(out) - max_lines} more lines; pass a narrower regex or --max-lines)')
    else:
        print('\n'.join(out))


def extract_sig_blocks(fname, raw, rx, depth=2):
    lines = raw.splitlines()
    # Build wire/assign map for transitive _GEN_*/_T_* expansion
    wire_defs = {}
    for idx, l in enumerate(lines, 1):
        cl = re.sub(r'//.*', '', l)
        m = re.match(r'^\s*(?:wire|assign)\s+(?:\[[^\]]+\]\s*)?(\w+)\s*=\s*(.+?);\s*$', cl)
        if m:
            wire_defs[m.group(1)] = (idx, cl.strip())

    hits = []
    matched_names = set()
    # Pass 1: find declarations, continuous assigns, and NBA updates (<=) matching rx
    in_always = False
    cond_stack = []
    for idx, l in enumerate(lines, 1):
        cl = re.sub(r'//.*', '', l).rstrip()
        st = cl.strip()
        if not st:
            continue
        if st.startswith('always'):
            in_always = True
            cond_stack = []
        if in_always:
            # Track simple if/else context
            im = re.match(r'^(else\s+if|if)\s*\((.+)\)', st)
            if im:
                cond_stack.append((idx, st[:110]))
            elif st.startswith('else'):
                cond_stack.append((idx, 'else'))
            elif st.startswith('end') and cond_stack:
                cond_stack.pop()
        if rx.search(st):
            if re.match(r'^(reg|wire|input|output|assign)\b', st) or '<=' in st:
                ctx = ''
                if '<=' in st and cond_stack:
                    ctx = '  // under: ' + ' -> '.join(c for _, c in cond_stack[-3:])
                hits.append((idx, st + ctx))
                # Collect internal _GEN_*/_T_* names on RHS for expansion
                rhs = st.split('=', 1)[1] if '=' in st else st
                for w in re.findall(r'\b(_\w+)\b', rhs):
                    if w in wire_defs and not w.startswith('_RANDOM'):
                        matched_names.add(w)
                if len(hits) >= 80:
                    break

    # Pass 2: expand internal _GEN_*/_T_* helper wires up to `depth` levels
    expanded = []
    seen = set()
    frontier = sorted(matched_names)
    for _ in range(depth):
        nxt = []
        for w in frontier:
            if w in seen or w not in wire_defs:
                continue
            seen.add(w)
            ln, defline = wire_defs[w]
            expanded.append((ln, defline))
            rhs = defline.split('=', 1)[1] if '=' in defline else ''
            for w2 in re.findall(r'\b(_\w+)\b', rhs):
                if w2 in wire_defs and w2 not in seen and not w2.startswith('_RANDOM'):
                    nxt.append(w2)
            if len(expanded) >= 60:
                break
        frontier = nxt
        if len(expanded) >= 60:
            break

    return hits, expanded


def cmd_sig(unit, pat, depth=2, only_file=None, max_lines=140):
    if pat.startswith('^'):
        pat = r'\b' + pat[1:]
    rx = re.compile(pat)
    svs = unit_sv_files(unit)
    out = []
    for fname, p in svs:
        if only_file and only_file not in fname:
            continue
        hits, expanded = extract_sig_blocks(fname, p.read_text(errors='replace'), rx, depth=depth)
        if not hits:
            continue
        out.append(f'=== {fname} ({len(hits)} matches, {len(expanded)} expanded helper wires) ===')
        for ln, s in hits:
            out.append(f'  L{ln}: {s}')
        if expanded:
            out.append('  --- expanded helper wires ---')
            for ln, s in sorted(expanded):
                out.append(f'  L{ln}: {s}')
    if not out:
        print(f'No matches for /{pat}/ in {unit} SV files.')
        return
    if len(out) > max_lines:
        print('\n'.join(out[:max_lines]))
        print(f'... ({len(out) - max_lines} more lines; narrow regex or pass --file / --depth 1 / --max-lines)')
    else:
        print('\n'.join(out))


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    unit, cmd = sys.argv[1], sys.argv[2]
    args = sys.argv[3:]
    def pop_opt(flag, default):
        if flag in args:
            i = args.index(flag); v = args[i + 1]; del args[i:i + 2]; return v
        return default
    max_lines = int(pop_opt('--max-lines', '140'))
    depth = int(pop_opt('--depth', '2'))
    only_file = pop_opt('--file', None)
    if cmd == 'summary':
        cmd_summary(unit, max_lines=max_lines)
    elif cmd == 'ports':
        cmd_ports(unit, args[0] if args else None, max_lines=max_lines)
    elif cmd == 'sig':
        if not args:
            sys.exit('usage: rtl_query.py <Unit> sig <regex>')
        cmd_sig(unit, args[0], depth=depth, only_file=only_file, max_lines=max_lines)
    else:
        # Shorthand: rtl_query.py <Unit> <regex> -> sig
        cmd_sig(unit, cmd, depth=depth, only_file=only_file, max_lines=max_lines)


if __name__ == '__main__':
    main()
