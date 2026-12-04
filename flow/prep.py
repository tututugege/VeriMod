#!/usr/bin/env python3
"""VeriMod/flow/prep.py SPEC.json OUT_WS RUN_DIR [--reuse WS] -- prepare one generation run for every unit of a design (2026-12-01).

Input: VeriMod/flow/setup.py's outputs under SPEC["build"] (ws/: units_io.json, deps.json, gen/<U>_ports.h, rtl/, the
base guide) and its Chisel sources. Output: a fresh workspace OUT_WS (one empty skeleton per unit, the frame from
VeriMod/frame, shared headers) and RUN_DIR/tasks.json (one task per unit) for the runner (VeriMod/flow/run.sh).

What every unit's agent gets, the same for all units and designs:
  - shared headers (OUT_WS/model_includes.txt, included by every skeleton): chisel_util.h (chisel3.util, tested),
    <ns>_cfg.h (the configuration: parameter defaults + the elaborated configuration's overrides), <ns>_consts.h,
    <ns>_types.h (bundle types), gen/<unit>_io.h (port group <-> bundle copies) -- scripts: VeriMod/tools/design_lib.py
  - gen/<unit>_dc.h: payload outputs the FIRRTL leaves undefined (invalidate) are not compared while their valid is 0
  - the guide: base guide + the relaxed exactness rule + rules D (configuration constants) and R (readability)
  - the task text: the base task + design facts + the unit's own source files (found through the FIRRTL source
    locators of the unit's modules); modules without available source are named, their SystemVerilog is under rtl/"""
import json, os, re, shutil, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import spec as specmod
HERE = os.path.dirname(os.path.abspath(__file__)); VERIMOD = os.path.dirname(HERE); FRAME = os.path.join(VERIMOD, 'frame'); TOOLS = os.path.join(VERIMOD, 'tools')
spec_p, ws, rd = sys.argv[1:4]
REUSE = sys.argv[sys.argv.index('--reuse') + 1] if '--reuse' in sys.argv else None   # a workspace whose passing models are reused
spec = specmod.load(spec_p); ns = spec['ns']; base = spec['base_ws']
SRC_LIMIT = spec.get('source_chars_in_task', 160000)   # larger source sets: the rest stays on disk under src/

# ---- 1. workspace: base flow outputs + frame, no unit models ----
units = json.load(open(os.path.join(base, 'units_io.json')))
if os.path.exists(ws): sys.exit('%s exists: give a new directory' % ws)
ignore = lambda d, names: [n for n in names if (d == base and (n in ('bin', 'scratch') or (n.endswith('.h') and n[:-2] in units) or not os.path.exists(os.path.join(d, n)) or n.startswith('.')))
                           or n.endswith(('.orig', '.bak', '.gpt', '.cl', '.cg1', '.cg2', '.cg3'))]
shutil.copytree(base, ws, ignore=ignore, symlinks=True)
for d in ('bin', 'scratch', 'src'): os.makedirs(os.path.join(ws, d), exist_ok=True)
for f in os.listdir(FRAME):
    p = os.path.join(FRAME, f)
    if os.path.isfile(p) and not f.startswith(('AGENT_GUIDE', 'test_')): shutil.copy(p, ws)
shutil.copytree(os.path.join(FRAME, 'scripts'), os.path.join(ws, 'scripts'), dirs_exist_ok=True)
os.symlink(os.path.abspath(spec['dumps']), os.path.join(ws, 'dump'))   # the unit traces (check.sh, speed.sh)
# ---- 2. shared headers ----
lib = os.path.join(ws, '.lib')
pairs = sum(([ws, u] for u in units), [])
CHISEL = bool(spec.get('circuit'))
PACKED = spec.get('rtl', {}).get('split_ports') == 'elements'   # SV struct ports kept packed (one per array element)     # Chisel (FIRRTL + Scala) or SystemVerilog (packages, interfaces)
if CHISEL: subprocess.run([sys.executable, os.path.join(TOOLS, 'design_lib.py'), spec_p, lib] + pairs, check=True, stdout=subprocess.DEVNULL)
else: subprocess.run([sys.executable, os.path.join(TOOLS, 'sv_design_lib.py'), spec_p, ws, lib, os.path.join(spec['build'], 'net', 'layout.json')], check=True)
inc = ['chisel_util.h'] if CHISEL else []
if spec.get('fp_soft'):
    shutil.copy(os.path.join(FRAME, 'fp_soft', 'fp_soft.h'), os.path.join(ws, 'fp_soft.h'))
    fp_ld = subprocess.run(['bash', os.path.join(FRAME, 'fp_soft', 'ldflags.sh')], capture_output=True, text=True, check=True).stdout.strip()
    open(os.path.join(ws, 'fp_soft.ldflags'), 'w').write(fp_ld + '\n')
    inc.append('fp_soft.h')
if spec.get('vec_soft'):
    shutil.copy(os.path.join(FRAME, 'vec_soft', 'vec_soft.h'), os.path.join(ws, 'vec_soft.h'))
    inc.append('vec_soft.h')
for f in ('%s_cfg.h' % ns, '%s_consts.h' % ns, '%s_types.h' % ns):
    if os.path.exists(os.path.join(lib, f)): shutil.move(os.path.join(lib, f), os.path.join(ws, f)); inc.append(f)
shutil.rmtree(lib); inc.append('gen/{unit}_io.h')
open(os.path.join(ws, 'model_includes.txt'), 'w').write('\n'.join(inc) + '\n')
# ---- 3. relaxed payloads: outputs the FIRRTL leaves undefined (invalidate / no connect) on some path are not compared
#         while their bundle's valid is 0 (VeriMod/tools/fir_dontcare.py; sound by construction: only what the design says it does
#         not care about). A unit's cut children (glue units) are the top module's instances outside the unit. ----
nrel = {}
rtl_files = json.load(open(os.path.join(ws, 'rtl_files.json')))
circ_txt = open(spec['circuit']).read() if CHISEL else ''
def _run_dc(u):
    top = units[u]['type']; own = {re.sub(r'__glue$', '', f[:-3]) for f in rtl_files[u] if f.endswith('.sv')}
    a = re.search(r'\n  (?:public )?module %s :' % re.escape(top), circ_txt)
    cut = []
    if a:
        b = circ_txt.find('\n  module ', a.end()); body = circ_txt[a.end(): b if b > 0 else len(circ_txt)]
        cut = [i for i, m in re.findall(r'^\s+inst (\w+) of (\w+)', body, re.M) if m not in own]
    out = os.path.join(ws, 'gen', '%s_dc.h' % u)
    r = subprocess.run([sys.executable, os.path.join(TOOLS, 'fir_dontcare.py'), spec['circuit'], top, u, os.path.join(ws, 'gen', '%s_ports.h' % u), out] + cut,
                       capture_output=True, text=True) if CHISEL else subprocess.CompletedProcess([], 1, '', '')
    m = re.search(r'(\d+) fields relaxed', r.stdout)
    if r.returncode or not m:   # no FIRRTL module (or a failure): nothing relaxed, everything compared
        open(out, 'w').write('#pragma once\nstatic inline void %s_dc(const %s_Out&, %s_Care&) {}\nstatic inline void %s_dc_fill(const %s_Out&, %s_Out&, const %s_Care&) {}\n' % ((u,) * 7))
        return u, 0
    return u, int(m.group(1))
if CHISEL:
    from concurrent.futures import ThreadPoolExecutor
    with ThreadPoolExecutor(min(8, max(1, len(units)))) as _ex:
        for _u, _n in _ex.map(_run_dc, units): nrel[_u] = _n
else:
    for _u in units:
        _, nrel[_u] = _run_dc(_u)
if not CHISEL and PACKED and spec['rtl'].get('relax_dontcare', True):   # SystemVerilog: payload bits the RTL leaves undefined ('x),
    r = subprocess.run([sys.executable, os.path.join(TOOLS, 'sv_dontcare.py'), spec_p, ws], capture_output=True, text=True)   # valid-gated
    if r.returncode: sys.exit('sv_dontcare.py failed:\n' + r.stderr[-2000:])
    for m in re.finditer(r'^(\w+)\s+(\d+) ports relaxed', r.stdout, re.M): nrel[m.group(1)] = int(m.group(2))
    print(r.stdout.strip().splitlines()[-1])
# ---- 4. skeletons + structural summaries (scripts/rtl_query.py) ----
subprocess.run([sys.executable, 'scripts/rtl_skel3.py', 'units_io.json', 'deps.json', '.'], cwd=ws, check=True, stdout=subprocess.DEVNULL)
summaries = {}
def _run_summary(u):
    r = subprocess.run([sys.executable, 'scripts/rtl_query.py', u, 'summary', '--max-lines', '90'], cwd=ws, capture_output=True, text=True)
    txt = r.stdout.strip() if r.returncode == 0 else ''
    if txt: open(os.path.join(ws, 'gen', '%s_summary.txt' % u), 'w').write(txt + '\n')
    return u, txt
from concurrent.futures import ThreadPoolExecutor as _TP
with _TP(min(8, max(1, len(units)))) as _ex:
    for _u, _s in _ex.map(_run_summary, sorted(units)): summaries[_u] = _s
# ---- 5. guide ----
g = open(os.path.join(FRAME, 'AGENT_GUIDE.base.md')).read()
_tests = specmod.dump_test_names(spec)
g = (g.replace('{DESIGN}', spec.get('name', ns)).replace('{TOP}', spec.get('rtl', {}).get('top', 'design'))
      .replace('{RTL_KIND}', 'CIRCT output of the Chisel source' if CHISEL else 'the design\'s own SystemVerilog source')
      .replace('{TESTS}', (', '.join(_tests[:12]) + (f' (+{len(_tests)-12} more in dump/)' if len(_tests) > 12 else '')) or 'see dump/')
      .replace('{SHORT_TEST}', _tests[0] if _tests else '<test>'))
_avail = [t for t in _tests if os.path.isdir(os.path.join(spec['dumps'], t))]
open(os.path.join(ws, 'speed_test'), 'w').write((spec.get('speed_test') or (max(_avail, key=lambda t: sum(os.path.getsize(os.path.join(spec['dumps'], t, f)) for f in os.listdir(os.path.join(spec['dumps'], t)))) if _avail else '')) + '\n')
old = re.search(r'Every output is compared on every cycle, including payloads.*?Leave the care region empty\.', g, re.S)
if old:
    g = g.replace(old.group(0), ('Every output is compared on every cycle, with one exception: payload outputs the design leaves undefined (%s)\n'
                  'are not compared while their valid is 0 (gen/<Name>_dc.h lists them); then you may leave them unwritten.\n'
                  'Everything else must match, including stale values the RTL keeps in registers. Leave the care region empty.') % ('FIRRTL `invalidate`' if CHISEL else "'x in the RTL"))
knames = re.findall(r'constexpr \w+ (%s\w+) =' % ('k' if CHISEL else ''), open(os.path.join(ws, '%s_cfg.h' % ns)).read()) if '%s_cfg.h' % ns in inc else []
if not CHISEL: knames = [k for k in knames if re.search(r'(ENTRY_NUM|_WIDTH)$', k)] or knames
types = re.findall(r'^struct (\w+)', open(os.path.join(ws, '%s_types.h' % ns)).read(), re.M) if '%s_types.h' % ns in inc else []
R = ['', '### Configuration parameters (rule D)',
     '`%s_cfg.h` holds the configuration of the whole design under the source names (%s, ...). Write every configurable' % (ns, ', '.join('`%s_cfg::%s`' % (ns, k) for k in knames[:5])),
     'quantity with them, never as a literal: entry counts, loop bounds, masks, wrap-around, bitmask types',
     '(`%s_cfg::uint_for_t<N>`); widths %s. The model must stay correct if a parameter' % (ns, 'derived with `chisel::log2ceil(...)`' if CHISEL else 'from the package parameters'),
     'changes (the port structs are regenerated for a new configuration). Literals are fine for fixed encodings.',
     '', '### Readability (rule R)', 'The model is read by people next to its source. All of this is free at run time:',
     '- A short comment at the top of the HELPERS region: the source class(es) modeled and what each phase computes.',
     '- Source names for registers, per-cycle wires and helpers; one helper per source section, in source order, with its',
     '  source line (`// <file>:<line> <what>`).',
     '- Declare every helper with `LLMCPP_HELPER` in place of `static` (always inlined; large helpers left as calls cost ~15% per cycle).',
     '- Use the shared headers listed in model_includes.txt instead of hand-written copies, bit tricks or magic numbers:',
     ('  chisel_util.h (`chisel::PriorityEncoder<N>`, `PriorityEncoderOH`, `OHToUInt`, `PopCount`, `for_each_set`, `bit`, ...)' +
      ((', %s_types.h (%s)' % (ns, ', '.join('`%s::%s`' % (ns, t) for t in types))) if types else '') + ',') if CHISEL else
     '  %s_types.h: the packages\' structs with plain fields, unions as raw bits with member views (e.g. %s),' % (ns, ', '.join('`%s::%s`' % (ns, t) for t in types[-6:])),
     '  gen/<Name>_io.h (`<Name>_io::load_<port group>(in, v)` / `store_<port group>(out, v)`), %s_consts.h.' % ns if CHISEL else
     ('  gen/<Name>_io.h: `<port>_t` = the %s::pk view of each packed struct port (`T::<field>(v)`, `T::set_<field>(v, x)`);' % ns
      if PACKED else '  gen/<Name>_io.h: whole-struct copies over the per-field ports (`<Name>_io::load_<port>(in[, i])`, `store_<port>(out, [i,] x)`);'),
     ('  keep pipeline registers as the packed value the RTL stores (a few words to copy) and read fields where used.' if PACKED else
      '  read and write single fields directly where only a few are used, and keep per-cycle state as plain fields.') if not CHISEL else '',
     '- Say what is deliberate, e.g. a payload left unwritten while its valid is 0.',
     '- Speed rules A-C still hold: per-entry flags as bitmasks, a whole struct copied only where the RTL stores one.']
if spec.get('fp_soft'):
    R += ['', '### Floating-point arithmetic (`fp_soft.h`)',
          '`fp_soft.h` (Spike-backed Berkeley SoftFloat 3, namespace `llmcpp_fp`) is pre-included and linked automatically. For IEEE-754',
          'f16/f32/f64 ops (FMA, add/sub/mul/div/sqrt, min/max, Zfa minm/maxm/round/roundnx/fli, RVV rsqrte7/recip7, quiet/signaling',
          'comparisons, f16/f32/f64 <-> i8..u64 conversions including `kRM_ROD=6`, NaN-boxing helpers) and HardFloat recoded formats',
          '(`f32_to_rec33`, `rec33_to_f32`, `f64_to_rec65`, `rec65_to_f64`), call `llmcpp_fp::*` directly instead of re-implementing',
          'mantissa/rounding bit logic; every op returns exact 5-bit RISC-V `fflags`.']
if spec.get('vec_soft'):
    R += ['', '### Vector arithmetic (`vec_soft.h`)',
          '`vec_soft.h` (Spike-derived header-only RVV 1.0 + Zvbb primitives, namespace `llmcpp_vec`) is pre-included automatically.',
          'For vector element-level arithmetic (`vsadd`/`vsaddu`/`vssub`/`vssubu`, `vaadd`/`vaaddu`/`vasub`/`vasubu`, `vsmul`,',
          '`vssrl`/`vssra`, `vnclip`/`vnclipu` with exact `vxrm` rounding and `sat`, `vmulh`/`vmulhu`/`vmulhsu`, `vdiv`/`vdivu`/`vrem`/`vremu`,',
          '`vadc_carry`/`vsbc_borrow`, Zvbb `vrol`/`vror`/`vclz`/`vctz`/`vcpop`/`vbrev`/`vbrev8`/`vrev8`/`vclmul`/`vclmulh`, and',
          '`get_elem`/`set_elem`/`sext`/`zext`), call `llmcpp_vec::*` directly instead of re-implementing saturating/rounding bit logic.']
g = g.replace('\n## Tools and checks', '\n'.join(R) + '\n\n## Tools and checks', 1)
open(os.path.join(ws, 'docs', 'AGENT_GUIDE.md'), 'w').write(g)
# ---- 6. sources per unit (FIRRTL source locators of the unit's modules) ----
circ = open(spec['circuit']).read() if CHISEL else ''
loc = {m.group(1): m.group(2) for m in re.finditer(r'^  (?:public )?(?:ext)?module (\w+) : @\[([^ \]]+)', circ, re.M)}
def fetch(path):          # source path as in the locator -> (ws_rel, text), or None
    pn = path.lstrip('/')
    for name, s in spec.get('sources', {}).items():
        pr = s['prefix'].lstrip('/')
        if pn.startswith(pr):
            rel = pn[len(pr):].lstrip('/')
            ws_rel = os.path.join(name, rel) if (os.path.isabs(path) or os.path.isabs(s['prefix'])) else path
            if 'dir' in s:
                p = os.path.join(s['dir'], rel); return (ws_rel, open(p).read()) if os.path.exists(p) else None
            r = subprocess.run(['git', '-C', s['git'], 'show', 'HEAD:' + s.get('git_prefix', '') + rel], capture_output=True, text=True)
            return (ws_rel, r.stdout) if r.returncode == 0 else None
    return None
rtl_files = json.load(open(os.path.join(ws, 'rtl_files.json')))
cfg_text = open(os.path.join(ws, '%s_cfg.h' % ns)).read() if knames else ''
tasks_in = {t['name']: t for t in json.load(open(spec['base_tasks']))}
tasks, report = [], []
for u in sorted(units):
    mods = [re.sub(r'__glue$', '', f[:-3]) for f in rtl_files[u] if f.endswith('.sv') and not f.endswith('_pkg.sv')] if CHISEL else []
    files, nosrc = [], []
    for m in mods:
        l = loc.get(m)
        if l is None: nosrc.append(m); continue
        if l not in files: files.append(l)
    have, missing = [], []
    for f in files:
        res = fetch(f)
        if res is None: missing.append(f); continue
        wf, t = res
        dst = os.path.join(ws, 'src', wf); os.makedirs(os.path.dirname(dst), exist_ok=True); open(dst, 'w').write(t); have.append((wf, t))
    if not CHISEL:   # SystemVerilog: the source is the design's own files defining the unit's modules (under rtl/)
        have = [('rtl/' + f, open(os.path.join(ws, 'rtl', f)).read()) for f in rtl_files[u] if os.path.exists(os.path.join(ws, 'rtl', f)) and '__glue' not in f]
    inlined, ondisk, n = [], [], 0
    for f, t in have:            # the unit's own files first (rtl_files order), up to the limit
        if n + len(t) <= SRC_LIMIT: inlined.append((f, t)); n += len(t)
        else: ondisk.append(f)
    if u not in tasks_in: continue   # (no outputs of its own: the empty skeleton is the whole model)
    t = dict(tasks_in[u])
    facts = ['', 'Design facts (VeriMod/flow/prep.py):',
             '- Configuration of the whole design: %s_cfg.h (%s).' % (ns, ', '.join('%s = %s' % kv for kv in [(k, v) for k, v in re.findall(r'constexpr \w+ (\w+) = (-?\w+);', cfg_text) if k in knames][:12]) + ', ...') if knames else None,
             ('- Port names: source path io.a.b(2).c is the C++ port field io_a_b_2_c; a cut child x has glue ports x__<port>. A field\n'
              '  the source uses but missing from gen/%s_ports.h was removed by the compiler (constant or unused in this design):\n'
              '  grep the SystemVerilog under rtl/ for how the logic uses it.' % u) if CHISEL else
             ('- Port names: interface member port.x is port_x, array element i port_x_<i> (a cut child c: c__port_x...). A struct-\n'
              '  typed port is ONE packed value (uint64_t up to 64 bits, llmcpp::u128 / llmcpp::BV<W> wider): read a field with\n'
              '  %s_io::<port>_t::<field path>(in.<port>_<i>) and write one with set_<field path>(out.<port>_<i>, x) (one shift\n'
              '  and mask; nested names joined by _, union members as paths); move a whole struct by assigning the packed value.\n'
              '  A field missing from gen/%s_ports.h is constant or unused in this design.' % (u, u)) if PACKED else
             ('- Port names: one port per field. Interface member port.x is port_x, its struct field f port_x_f, array element i\n'
              '  port_x_<i>_f (a cut child c: c__port_x...); a union stays one field (rsd_types.h views: x.member()). gen/%s_io.h\n'
              '  has load_<port>(in[, i]) / store_<port>(out, [i,] x) for whole structs. A field missing from gen/%s_ports.h is\n'
              '  constant or unused in this design.' % (u, u)),
             '- Payload bits the design leaves undefined are not compared while their valid is 0 (gen/%s_dc.h).' % u if nrel.get(u) else None,
             '- Shared headers included by your skeleton: %s (guide rules D and R).' % ', '.join(i.replace('{unit}', u) for i in inc)]
    if ondisk: facts.append('- More source of this unit (on disk, grep it): %s.' % ', '.join((('src/' + f) if CHISEL else f) for f in ondisk))
    if missing or nosrc: facts.append('- No source available for: %s: query their SystemVerilog via `python3 scripts/rtl_query.py %s sig <pat>`.' %
                                      (', '.join([os.path.basename(f) for f in missing] + nosrc), u))
    facts.append('- Tools: `python3 scripts/rtl_query.py %s ports [regex] | sig <regex>`, `python3 scripts/diff_cycle.py %s [TEST]`, and batch `scripts/fill_region3.py`. Always name scratch files `scratch/%s_*.txt`.' % (u, u, u))
    facts.append('- Modeling style: understand the circuit and write a concise, fast behavioral C++ model from the Scala/Chisel source — NEVER copy or transcribe expanded SV `_GEN_*` chains.')
    text = t['text'].rstrip() + '\n' + '\n'.join(x for x in facts if x) + '\n'
    if summaries.get(u):
        text += '\nStructural digest (gen/%s_summary.txt — modules, RAMs, collapsed registers & resets):\n```\n%s\n```\n' % (u, summaries[u])
    if inlined: text += '\nYour unit\'s source (also under %s):\n' % ('src/' if CHISEL else 'rtl/') + ''.join('\n=== %s ===\n```%s\n%s\n```\n' % (f, 'scala' if CHISEL else 'systemverilog', s) for f, s in inlined)
    else: text += '\nNo source file is available for this unit: write it from its SystemVerilog under rtl/.\n'
    t['text'] = text; tasks.append(t)
    report.append('%-46s src %d files %6d chars inline%s%s, relaxed %d' % (u, len(inlined), n, (', %d on disk' % len(ondisk)) if ondisk else '',
                  (', no source: %d' % (len(missing) + len(nosrc))) if missing or nosrc else '', nrel.get(u, 0)))
os.makedirs(rd, exist_ok=True)
if REUSE:   # --reuse WS: a unit with the same name, ports, widths and phases there keeps its model (no task); the gate rechecks it
    old = json.load(open(os.path.join(REUSE, 'units_io.json'))); key = lambda x: {k: v for k, v in x.items() if k != 'instances'}
    same = sorted(u for u in units if u in old and key(old[u]) == key(units[u]) and os.path.exists(os.path.join(REUSE, u + '.h')))
    for u in same: shutil.copy(os.path.join(REUSE, u + '.h'), os.path.join(ws, u + '.h'))
    tasks = [t for t in tasks if t['name'] not in same]
    open(os.path.join(rd, 'reused.txt'), 'w').write('\n'.join(same) + '\n')
    report.append('reused from %s: %d models; new tasks: %s' % (REUSE, len(same), ', '.join(t['name'] for t in tasks)))
json.dump(tasks, open(os.path.join(rd, 'tasks.json'), 'w'), indent=1)
open(os.path.join(rd, 'prep_report.txt'), 'w').write('\n'.join(report) + '\n')
# Protect framework, checker, generated headers, RTL and source files as read-only (matches macOS sandbox.py on Linux).
_ro_files = ['unitcheck.cpp', 'unittime.cpp', 'check.sh', 'build_check.sh', 'speed.sh', 'llmcpp3_rt.h', 'llmcpp_darr.h',
             'units_io.json', 'deps.json', 'model_includes.txt', 'rtl_files.json', 'speed_test'] + [i for i in inc if not i.startswith('gen/')]
def _mkro(p):
    if os.path.isfile(p) and not os.path.islink(p): os.chmod(p, os.stat(p).st_mode & ~0o222)
for _f in _ro_files: _mkro(os.path.join(ws, _f))
for _d in ('scripts', 'gen', 'docs', 'rtl', 'src'):
    for _r, _, _fs in os.walk(os.path.join(ws, _d)):
        for _f in _fs: _mkro(os.path.join(_r, _f))
print('\n'.join(report)); print('%s: %d units, headers %s; tasks -> %s/tasks.json' % (ws, len(units), ' '.join(inc), rd))
