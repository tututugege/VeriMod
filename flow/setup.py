#!/usr/bin/env python3
"""VeriMod/flow/setup.py SPEC [STAGE ...] -- the design-side pipeline, from the elaborated RTL to everything prep.py needs
(2026-12-01). Every stage runs a generic tool (VeriMod/tools/) and is skipped when its output exists (rerun one by
deleting or moving its output); with no STAGE all stages run in order.

  netlist   yosys-slang hierarchical netlist of the top           -> BUILD/net/netlist.json
  clocks    check: one clock, synchronous reset                   -> BUILD/net/clocks.json
  partition units (subtrees and glue)                             -> BUILD/net/partition.json
  contract  per unit: state group + phases, bit-level deps         -> BUILD/contract/{contract,deps}.json
  glue      each glue unit's own SV, its children cut out          -> BUILD/glue/
  asm       every unit its own Verilator model, run in contract order (the verified reference for the unit traces)
                                                                   -> BUILD/asm/ (asm binary, units_io.json)
  refsim    the RTL test bench, the tile's ports recorded         -> BUILD/refsim/obj/<sim>
  refcyc    completion cycle of every test on the RTL              -> BUILD/ref_cycles.txt
  record    the tile's ports of the dump tests                    -> BUILD/rec/<test>/
  dumps     per unit traces of the dump tests (replay through asm) -> BUILD/dump/<test>/<instance>.uio.zst
  ws        base workspace: unit ports and skeleton frames, RTL files, guide, check frame -> BUILD/ws/
  tasks     one task per unit                                      -> BUILD/tasks.json
  chip      the RTL test bench with the tile replaced by the C++ tile (DPI shim); gate.sh rebuilds only the tile
                                                                   -> BUILD/chip/obj/<sim>
SPEC["rtl"]: dir, top, exclude (file regexes), mems, testbench (a template of the Verilator command that builds the
design's test bench: {obj} {rtl_files} {root} {design}), sim (binary name), iorec_arg. Output: SPEC["build"].
SPEC["tests"]: globs, exclude, run, pass_regex; SPEC["dump_tests"]: test names recorded for the unit traces."""
import json, os, re, shlex, shutil, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent; VERIMOD = HERE.parent; ROOT = VERIMOD.parent; S = VERIMOD / 'tools'
sys.path.insert(0, str(HERE)); import spec as specmod
spec_p = Path(sys.argv[1]).resolve(); spec = specmod.load(spec_p); B = Path(spec['build']); B.mkdir(parents=True, exist_ok=True)
want = sys.argv[2:]
R = spec['rtl']; top = R['top']; rtl = Path(R['dir']); mems = R.get('mems', [])
NET, PART, CON, GLUE, ASM = B / 'net/netlist.json', B / 'net/partition.json', B / 'contract', B / 'glue', B / 'asm'
NAT = spec.get('native', {})   # pure C++ mode: the design top in a C++ harness (native.harness), no Verilator test bench
NETRTL = R.get('unit_rtl') == 'netlist'          # units' Verilog written from the netlist (SV with interfaces) instead of the source files
PRTL = (B / 'rtl_prep') if (R.get('prep') and not NETRTL) else rtl
URTL = B / 'unit_rtl' if NETRTL else PRTL        # where each unit's Verilog is
UMOD = ['--unit-modules=%s' % (URTL / 'unit_modules.json')] if NETRTL else []
UMOD += ['--clocks=%s' % (B / 'net/clocks.json')]   # every clock-carrying port (rtl_clocks.py), e.g. an interface's clk member
def rtl_list(d):   # the design's RTL files: SPEC rtl.files (in order, relative to rtl.dir) or every .sv/.v of the directory
    if R.get('files'): return [str(d / f) for f in R['files']]
    return sorted(str(p) for p in d.iterdir() if p.suffix in ('.sv', '.v') and not p.name.startswith('.'))
def sh(cmd, log, cwd=ROOT):
    print('  $', cmd if isinstance(cmd, str) else ' '.join(map(str, cmd))[:200]); log.parent.mkdir(parents=True, exist_ok=True)
    with open(log, 'w') as f: r = subprocess.run(cmd, shell=isinstance(cmd, str), cwd=cwd, stdout=f, stderr=subprocess.STDOUT)
    if r.returncode: sys.exit('failed (exit %d), see %s' % (r.returncode, log))
def stage(name, out):
    if want and name not in want: return False
    if Path(out).exists(): print('[%s] %s exists, skipped' % (name, out)); return False
    print('[%s]' % name); return True
def tb_cmd(objdir, add=(), drop=(), cflags_add=''):   # the design's own test bench build command (template), retargeted
    t = ' '.join(l for l in open(R['testbench']).read().splitlines() if not l.lstrip().startswith('#'))
    rtl_files = ' '.join(shlex.quote(p) for p in rtl_list(PRTL))
    t = t.replace('{root}', spec['root']).replace('{design}', spec['design_dir']).replace('{obj}', str(objdir)).replace('{rtl_files}', rtl_files).replace('{rtl}', str(PRTL))
    toks = shlex.split(t)
    toks = [t for t in toks if not any(t.endswith(d) for d in drop)] + [str(a) for a in add]
    if cflags_add: i = toks.index('-CFLAGS'); toks[i + 1] += ' ' + cflags_add
    return shlex.join(toks)
# ---- the design-side stages ----
if stage('netlist', NET):
    src = rtl
    if 'initial_blocking' in R.get('prep', []):   # NBAs in initial blocks -> blocking (yosys-slang rejects them), in a copy
        src = B / 'rtl_prep'; sh(['python3', S / 'sv_initial_blocking.py', rtl, src], B / 'net/prep.log')
    if 'syncreset' in R.get('prep', []):          # asynchronous resets -> synchronous (the route's assumption), in the copy
        if src == rtl: src = B / 'rtl_prep'; shutil.copytree(rtl, src, dirs_exist_ok=True, ignore=shutil.ignore_patterns('.*'))
        og = (['--open-gates'] + R['open_gates']) if R.get('open_gates') else []
        sh(['python3', S / 'rtl_syncreset.py', src] + og, B / 'net/syncreset.log')
    files = [f for f in rtl_list(src) if not any(re.search(x, os.path.relpath(f, src)) for x in R.get('exclude', []))]
    args = [a.replace('{rtl}', str(src)) for a in R.get('netlist_args', [])]
    sh(['bash', S / 'rtl_netlist.sh', top, NET] + args + files, B / 'net/netlist.log')
    sh(['python3', S / 'rtl_netlist_names.py', NET], B / 'net/names.log')        # interface members port.x -> port_x
    sh(['python3', S / 'rtl_falseloops.py', NET], B / 'net/falseloops.log')     # cut never-taken mux cycles (listed)
    if NAT.get('cut'): sh(['python3', S / 'rtl_cut_out.py', NET, top] + NAT['cut'] + (['--drop'] + NAT['cut_clocks'] if NAT.get('cut_clocks') else []), B / 'net/cut.log')   # what the harness provides
    if R.get('split_ports'):   # SystemVerilog: one port per struct field / array element (sv_layout.py from the AST), as Chisel's FIRRTL gives them
        sh(['python3', S / 'sv_layout.py', spec_p, B / 'net/layout.json'] + ([R['split_ports']] if isinstance(R['split_ports'], str) else []), B / 'net/layout.log')
        sh(['python3', S / 'rtl_split_ports.py', NET, B / 'net/layout.json', top], B / 'net/split.log')
if stage('clocks', B / 'net/clocks.json'):   # the route's assumptions: one clock, synchronous reset (else: tools/rtl_syncreset.py on a copy of the RTL)
    sh(['python3', S / 'rtl_clocks.py', NET, top, B / 'net/clocks.json'] + ['GATE=' + g for g in R.get('clock_gates', [])], B / 'net/clocks.log')
if stage('partition', PART):
    pargs = [a.replace('{circuit}', spec.get('circuit', '')).replace('{rtl}', str(PRTL)) for a in spec.get('partition_args', [])]
    sh(['python3', S / 'rtl_partition.py', NET, top, '--json', PART] + pargs, B / 'net/partition.txt')
if stage('contract', CON / 'contract.json'): sh(['python3', S / 'rtl_contract.py', NET, PART, CON], B / 'contract.log')
if stage('glue', GLUE):
    if NETRTL: sh(['python3', S / 'rtl_netlist_sv.py', NET, PART, CON / 'contract.json', URTL, GLUE], B / 'glue.log')
    else: sh(['python3', S / 'rtl_glue_sv.py', NET, PART, PRTL, GLUE], B / 'glue.log')
if stage('asm', ASM / 'asm'):
    sh(['python3', S / 'rtl_vlasm.py', NET, CON / 'contract.json', GLUE, URTL, top, ASM] + mems + UMOD, B / 'asm_gen.log')
    sh('bash build.sh', B / 'asm_build.log', cwd=ASM)
REF = B / 'refsim/obj'
def native_ref_main(cls, out):   # frame/native_ref_main.cpp with this design's settings
    lo = ' '.join('t->%s = %d;' % (p, 1 - v) for p, v in NAT['clock_pins'].items()); hi = ' '.join('t->%s = %d;' % (p, v) for p, v in NAT['clock_pins'].items())
    out.write_text('#define TOPCLASS %s\n#define TOPHEADER "%s.h"\n#define HARNESS "%s"\n#define CLOCK_LO %s\n#define CLOCK_HI %s\n#include "%s"\n'
                   % (cls, cls, NAT['harness'], lo, hi, VERIMOD / 'frame/native_ref_main.cpp')); return out
if stage('refsim', REF / R['sim']):
    rec_sv = B / 'refsim' / ('IoRec_%s.sv' % top); rec_sv.parent.mkdir(parents=True, exist_ok=True)
    sh(['python3', S / 'rtl_iorec.py', NET, top, rec_sv, R.get('clock', 'clock')], B / 'refsim/iorec.log')
    if NAT and (NETRTL or NAT.get('cut')):   # the RTL reference: the (cut) design written from the netlist, in Verilator, inside the same C++ harness as the model
        whole = B / 'refsim' / 'design.sv'; sh(['python3', S / 'rtl_netlist_sv.py', '--whole', NET, whole], B / 'refsim/whole.log')
        sh("verilator --cc --exe --build -j 8 -O3 -Wno-fatal --x-assign fast --x-initial fast --top-module %s --prefix Vverimod -Mdir %s -o %s "
           "-CFLAGS '-O2 -std=c++20' %s %s %s" % (top, REF, R['sim'], native_ref_main('Vverimod', B / 'refsim/main.cpp'), whole, rec_sv), B / 'refsim/build.log')
    else: sh(tb_cmd(REF, add=[rec_sv]), B / 'refsim/build.log')
DUMP_TESTS = specmod.dump_test_names(spec)
if stage('refcyc', B / 'ref_cycles.txt'): sh(['python3', HERE / 'run_tests.py', spec_p, REF / R['sim'], B / 'ref_cycles.txt'], B / 'refcyc.log')
if stage('record', B / 'rec'):
    sh(['python3', HERE / 'run_tests.py', spec_p, REF / R['sim'], B / 'rec/tests.txt', '--iorec', B / 'rec', '--only', ','.join(DUMP_TESTS)], B / 'record.log')
if stage('dumps', B / 'dump'):
    from concurrent.futures import ThreadPoolExecutor
    def _dump_one(t):
        d = B / 'dump' / t; d.mkdir(parents=True, exist_ok=True)
        recs = ' '.join(shlex.quote(str(p)) for p in sorted((B / 'rec' / t).glob('*.iorec.io')))
        sh('ASM_DUMP=%s %s %s' % (shlex.quote(str(d)), ASM / 'asm', recs), B / ('dump_%s.log' % t))
    with ThreadPoolExecutor(spec['tests'].get('jobs', 8)) as ex:
        list(ex.map(_dump_one, DUMP_TESTS))
# ---- the workspace every unit's agent starts from ----
W = B / 'ws'
if stage('ws', W):
    for d in ('rtl', 'gen', 'scripts', 'docs', 'scratch', 'bin'): (W / d).mkdir(parents=True, exist_ok=True)
    shutil.copy(ASM / 'units_io.json', W); shutil.copy(CON / 'deps.json', W)
    for f in GLUE.glob('*__glue.sv'): shutil.copy(f, W / 'rtl')
    if mems: shutil.copy(mems[0], W / 'rtl/mems.v')
    D = json.load(open(NET))['modules']; U = json.load(open(W / 'units_io.json')); G = json.load(open(GLUE / 'glue_units.json'))
    base = lambda m: m.split('$')[0]; mod = {base(k): k for k in D}
    DEF, PKG = {}, set()   # module -> the source file defining it; package files
    for f in rtl_list(PRTL):
        t = open(f, errors='replace').read(); r_ = os.path.relpath(f, PRTL)
        for mname in re.findall(r'^\s*module\s+(\w+)', t, re.M): DEF.setdefault(mname, r_)
        if re.search(r'^\s*package\s+\w+', t, re.M): PKG.add(r_)
    def sub(m, acc):
        if base(m) in acc: return
        acc.add(base(m))
        for c in D[m]['cells'].values():
            if c['type'] in D: sub(c['type'], acc)
    files = {}
    for N, x in U.items():
        acc = set()
        if x['kind'] == 'subtree': sub(mod[x['type']], acc)
        else:
            m = mod[x['type']]
            for a in G[x['instances'][0]]['absorbed']: sub(D[m]['cells'][a]['type'], acc)
        if NETRTL: fl = sorted({DEF[a] for a in acc | {x['type']} if a in DEF})   # the original SV files defining them (glue: its parent's too)
        else: fl = sorted(a + '.sv' for a in acc if (PRTL / (a + '.sv')).exists())
        for f in fl: (W / 'rtl' / f).parent.mkdir(parents=True, exist_ok=True); shutil.copy(PRTL / f, W / 'rtl' / f)
        files[N] = ([G[x['instances'][0]]['module'] + '.sv'] if x['kind'] == 'glue' else []) + fl
    if NETRTL:   # packages and include files: every unit's agent may need them
        for f in sorted(PKG | {os.path.relpath(p, rtl) for p in rtl.rglob('*.svh')}): (W / 'rtl' / f).parent.mkdir(parents=True, exist_ok=True); shutil.copy(rtl / f, W / 'rtl' / f)
    json.dump(files, open(W / 'rtl_files.json', 'w'), indent=1)
    for f in (VERIMOD / 'frame').iterdir():
        if f.is_file() and not f.name.startswith(('AGENT_GUIDE', 'test_')): shutil.copy(f, W)
    for f in (VERIMOD / 'frame/scripts').iterdir():
        if f.is_file(): shutil.copy(f, W / 'scripts')
    shutil.copy(VERIMOD / 'frame/AGENT_GUIDE.base.md', W / 'docs/AGENT_GUIDE.md')
    sh(['python3', 'scripts/rtl_skel3.py', 'units_io.json', 'deps.json', '.'], B / 'ws_skel.log', cwd=W)
if stage('tasks', B / 'tasks.json'):
    U = json.load(open(W / 'units_io.json')); F = json.load(open(W / 'rtl_files.json')); tasks = []
    GM = {k: v['module'] for k, v in json.load(open(GLUE / 'glue_units.json')).items()}
    for N, x in sorted(U.items()):
        if not x['out']: continue
        kind = ('a subtree unit: the RTL module %s with everything below it' % x['type']) if x['kind'] == 'subtree' else \
               ('a glue unit: the RTL module %s with its child units cut out (rtl/%s.sv)' % (x['type'], GM[x['instances'][0]]))
        nst = sum(1 for o in x['out'] if o[2] == 'S')
        checks = ['bash check.sh %s' % N, 'python3 scripts/rtl_skel3.py units_io.json deps.json . --check %s' % N,
                  'python3 scripts/lint3.py %s' % N, 'python3 scripts/viewcheck3.py %s' % N]
        text = ('Your working directory is the root of a workspace (all paths below are relative to it). Work only inside it.\n\n'
                'Write the C++ model %s (file %s.h): %s. Instances in the tile: %s.\nIts phases: state%s. Inputs: %d, outputs: %d '
                '(%d state-only). RTL files: %s.\nRead docs/AGENT_GUIDE.md first.\n\nChecks (each must print a line ending in "0 failing"):\n%s\n\n'
                'Run one check at a time. Finish when all report 0 failing.') % (N, N, kind, ', '.join(x['instances']),
                ''.join(', ph_%d' % p for p in x['phases']), len(x['in']), len(x['out']), nst, ' '.join(F[N]), '\n'.join('  ' + c for c in checks))
        tasks.append(dict(name=N, types=[N], rtl_lines=sum(len(open(W / 'rtl' / f).read().splitlines()) for f in F[N] if (W / 'rtl' / f).exists()), text=text, checks=checks))
    json.dump(tasks, open(B / 'tasks.json', 'w'), indent=1); print('  %d tasks' % len(tasks))
# ---- the chip the gate uses: the test bench with the top replaced by a DPI shim around the C++ tile ----
CH = B / 'chip'
if NAT and stage('chip', CH / R['sim']):   # pure C++: compile the harness main around a tile of the empty skeletons (gate.sh builds the real one)
    CH.mkdir(parents=True, exist_ok=True); stub = CH / 'tile_stub'; stub.mkdir(exist_ok=True)
    ALL = ','.join(sorted(json.load(open(W / 'units_io.json'))))
    sh(['python3', S / 'rtl_vlasm.py', NET, CON / 'contract.json', GLUE, URTL, top, stub] + mems + UMOD + ['--models=%s:%s' % (W, ALL), '--compose', '--view'], CH / 'compose.log')
    fp_ld = subprocess.run(['bash', str(VERIMOD / 'frame/fp_soft/ldflags.sh')], capture_output=True, text=True, check=True).stdout.strip() if spec.get('fp_soft') else ''
    sh("clang++ -O2 -std=c++20 -march=native -mllvm -inline-threshold=1000 -I%s -I%s '-DHARNESS=\"%s\"' %s %s -o %s" % (W, stub, NAT['harness'], VERIMOD / 'frame/native_main.cpp', fp_ld, CH / R['sim']), CH / 'build.log')
if not NAT and stage('chip', CH / 'obj' / R['sim']):
    CH.mkdir(parents=True, exist_ok=True); stub = CH / 'tile_stub'; stub.mkdir(exist_ok=True)
    ALL = ','.join(sorted(json.load(open(W / 'units_io.json'))))
    # a first tile from the empty skeletons only to generate and compile the shim; gate.sh composes the real one
    sh(['python3', S / 'rtl_vlasm.py', NET, CON / 'contract.json', GLUE, URTL, top, stub] + mems + UMOD + ['--models=%s:%s' % (W, ALL), '--compose', '--view'], CH / 'compose.log')
    sh(['python3', S / 'rtl_dpishim.py', NET, top, stub / 'tile_view.h', CH, R.get('clock', 'clock')], CH / 'shim.log')
    sh(tb_cmd(CH / 'obj', add=[CH / ('%s_dpi.sv' % top), CH / ('%s_dpi.cpp' % top)], drop=['/%s.sv' % top],
              cflags_add='-O2 -std=c++20 -march=native -mllvm -inline-threshold=1000 -I%s -I%s' % (W, stub)), CH / 'build.log')
SR = NAT.get('speed_ref_testbench')   # the design's own Verilator test bench, as the speed reference (same configuration)
if SR and stage('speedref', B / 'speedref/obj' / SR.get('sim', R['sim'])):
    sh(tb_cmd(B / 'speedref/obj', add=SR.get('add', []), drop=SR.get('drop', [])), B / 'speedref/build.log')
print('done:', B)
