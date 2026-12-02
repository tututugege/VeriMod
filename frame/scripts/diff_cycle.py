#!/usr/bin/env python3
"""First-mismatch cycle inspector for VeriMod unit workspaces.
Eliminates hand-written C++ debug harnesses: automatically runs check_<Unit>, locates the first
failing cycle C, and prints:
  1. Active (non-zero) inputs at cycle C-1 (which drove the clock edge into C) and at cycle C.
  2. Every mismatched output at cycle C (RTL ref vs model, plus phase & width).

Usage:
  python3 scripts/diff_cycle.py <Unit> [TEST] [--cycle N] [--inst IDX] [--max-in 60]
"""
import json, re, struct, subprocess, sys
from pathlib import Path

WS = Path(__file__).resolve().parents[1]


def unpack_words(words, spec):
    """Unpack list of (name, width, phase) from uint32 word array -> [(name, width, phase, hex_str, is_nonzero)]."""
    pos = 0
    res = []
    for name, w, ph in spec:
        nw = (w + 31) // 32
        chunk = words[pos:pos + nw]
        pos += nw
        val = 0
        for i, wd in enumerate(chunk):
            val |= int(wd) << (32 * i)
        if val == 0:
            res.append((name, w, ph, '0', False))
        else:
            res.append((name, w, ph, f'0x{val:x}', True))
    return res


def read_cycles(zst_path, target_cycles):
    """Stream zst dump and return {cyc: (in_words, out_words)} for requested cycles."""
    need = set(c for c in target_cycles if c >= 0)
    if not need:
        return {}
    max_c = max(need)
    p = subprocess.Popen(['zstd', '-dc', str(zst_path)], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
    hdr = p.stdout.read(12)
    if len(hdr) < 12:
        p.terminate(); return {}
    magic, nin, nout = struct.unpack('<3I', hdr)
    if magic != 0x334f4955:
        p.terminate(); sys.exit(f'{zst_path}: bad uio magic')
    rec_bytes = (nin + nout) * 4
    out = {}
    cyc = 0
    while cyc <= max_c:
        raw = p.stdout.read(rec_bytes)
        if len(raw) < rec_bytes:
            break
        if cyc in need:
            ws = struct.unpack(f'<{nin + nout}I', raw)
            out[cyc] = (ws[:nin], ws[nin:])
        cyc += 1
    p.terminate()
    p.wait()
    return out


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    unit = sys.argv[1]
    args = sys.argv[2:]
    def pop_opt(flag, default):
        if flag in args:
            i = args.index(flag); v = args[i + 1]; del args[i:i + 2]; return v
        return default
    force_cyc = pop_opt('--cycle', None)
    inst_idx = int(pop_opt('--inst', '0'))
    max_in = int(pop_opt('--max-in', '60'))
    test = args[0] if args else None

    U = json.loads((WS / 'units_io.json').read_text())[unit]
    inst = U['instances'][inst_idx]
    dump_dir = WS / 'dump'
    if test is None:
        tests = sorted(p.name for p in dump_dir.iterdir() if p.is_dir() and (p / f'{inst}.uio.zst').exists())
        if not tests:
            sys.exit(f'no dump found for {inst} in {dump_dir}')
        test = tests[0]
    zst = dump_dir / test / f'{inst}.uio.zst'
    if not zst.exists():
        sys.exit(f'missing dump: {zst}')

    # Ensure check_<Unit> binary is fresh
    chk_bin = WS / 'bin' / f'check_{unit}'
    if not chk_bin.exists() or chk_bin.stat().st_mtime < (WS / f'{unit}.h').stat().st_mtime:
        r = subprocess.run(['bash', 'build_check.sh', unit], cwd=WS, capture_output=True, text=True)
        if r.returncode != 0:
            print(r.stdout + r.stderr)
            sys.exit(1)

    # Run checker up to force_cyc+1 (or full) and parse first mismatch cycle & ports
    cmd = [str(chk_bin), str(zst)] + ([str(int(force_cyc) + 1)] if force_cyc is not None else [])
    r = subprocess.run(cmd, cwd=WS, capture_output=True, text=True)
    out_txt = r.stdout + r.stderr
    m_first = re.search(r'first at (-?\d+)', out_txt)
    first_cyc = int(force_cyc) if force_cyc is not None else (int(m_first.group(1)) if m_first else -1)
    if first_cyc < 0:
        print(f'{unit} on {test} ({inst}): 0 mismatches (PASS)')
        return

    # Collect all mismatch lines at first_cyc
    mm_lines = []
    for l in out_txt.splitlines():
        if l.startswith(f'cycle {first_cyc}:') or l.startswith(f'  cycle {first_cyc}:'):
            mm_lines.append(l.strip())

    print(f'=== {unit} ({inst}) on {test} | first mismatch cycle = {first_cyc} ===')
    if mm_lines:
        print(f'Mismatched outputs at cycle {first_cyc} ({len(mm_lines)} shown):')
        out_ph = {n: (w, ph) for n, w, ph in U['out']}
        for l in mm_lines[:40]:
            pm = re.search(r'\.(\w+)\s+ref\s+(\S+)\s+model\s+(\S+)', l)
            if pm and pm.group(1) in out_ph:
                w, ph = out_ph[pm.group(1)]
                print(f'  [{ph}] {pm.group(1):<42s} w={w:<3d} ref={pm.group(2)}  model={pm.group(3)}')
            else:
                print('  ' + l)
    else:
        print('(summary) ' + out_txt.strip().splitlines()[-1])

    # Read cycle C-1 and cycle C from the .uio.zst dump
    data = read_cycles(zst, [first_cyc - 1, first_cyc])
    for c, label in [(first_cyc - 1, f'cycle {first_cyc - 1} (prev edge -> state at {first_cyc})'),
                     (first_cyc, f'cycle {first_cyc} (combinational inputs)')]:
        if c not in data:
            continue
        in_w, out_w = data[c]
        ins = unpack_words(in_w, U['in'])
        nz = [(n, w, ph, hx) for n, w, ph, hx, is_nz in ins if is_nz]
        print(f'\nNon-zero inputs at {label} ({len(nz)}/{len(ins)}):')
        for n, w, ph, hx in nz[:max_in]:
            print(f'  [{str(ph):<4s}] {n:<46s} w={w:<3d} = {hx}')
        if len(nz) > max_in:
            print(f'  ... (+{len(nz) - max_in} more non-zero inputs; pass --max-in N)')


if __name__ == '__main__':
    main()
