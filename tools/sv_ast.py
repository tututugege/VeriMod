#!/usr/bin/env python3
"""sv_ast.py -- the elaborated design as Verilator's JSON AST (--json-only over SPEC rtl.files with the netlist defines and
include dirs) and helpers over it: deref, width, tname (typedef name), port_members (a module's ports with interface
members expanded, named as the netlist names them), leaves (a packed / unpacked type -> its leaf fields). Imported by
sv_design_lib.py and sv_layout.py: `from sv_ast import *` after setting sys.argv[1] = SPEC."""
import json, os, re, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'flow')); import spec as specmod
d = specmod.load(sys.argv[1]); ns = d['ns']; R = d['rtl']
rtl = R['dir']; files = [os.path.join(rtl, f) for f in R['files']] if R.get('files') else sorted(
    os.path.join(rtl, f) for f in os.listdir(rtl) if f.endswith(('.sv', '.v')) and not f.startswith('.'))
files = [f for f in files if not any(re.search(x, os.path.relpath(f, rtl)) for x in R.get('exclude', []))]
na = [a.replace('{rtl}', rtl) for a in R.get('netlist_args', [])]
defs = ['+define+' + na[i + 1] for i, a in enumerate(na) if a == '-D'] + ['+incdir+' + na[i + 1] for i, a in enumerate(na) if a == '-I']
tmp = tempfile.mkdtemp(); ast_p = os.path.join(tmp, 'ast.json')
r = subprocess.run(['verilator', '--json-only', '--top-module', R['top'], '-Wno-fatal', '--Mdir', tmp, '--json-only-output', ast_p] + defs + files,
                   capture_output=True, text=True, cwd=rtl)
if r.returncode: sys.exit('verilator --json-only failed:\n' + r.stderr[-3000:])
A = json.load(open(ast_p)); BY = {}
def walk(n):
    if isinstance(n, dict):
        if 'addr' in n: BY[n['addr']] = n
        for v in n.values(): walk(v)
    elif isinstance(n, list):
        for x in n: walk(x)
walk(A)
MODS = A['modulesp']; PKGS = [m for m in MODS if m['type'] == 'PACKAGE' and m['name'] not in ('$unit', 'std')]
def deref(a):
    n = BY.get(a)
    while n is not None and n['type'] in ('REFDTYPE', 'TYPEDEF', 'ENUMDTYPE', 'MEMBERDTYPE', 'PARAMTYPEDTYPE'):
        nx = n.get('refDTypep') if n.get('refDTypep') not in (None, 'UNLINKED') else n.get('dtypep') if n.get('dtypep') not in (None, n['addr']) else None
        if nx is None or nx == n['addr']: break
        n = BY.get(nx)
    return n
rng = lambda r: (lambda a, b: (a, b))(*map(int, r.strip('[]').split(':')))
WM = {}
def width(a):
    n = deref(a)
    if n is None: return None
    if n['addr'] in WM: return WM[n['addr']]
    t = n['type']; w = None
    if t == 'BASICDTYPE': w = (abs(rng(n['range'])[0] - rng(n['range'])[1]) + 1) if n.get('range') else {'int': 32, 'integer': 32, 'byte': 8, 'shortint': 16, 'longint': 64}.get(n.get('keyword'), 1)
    elif t in ('STRUCTDTYPE', 'UNIONDTYPE'):
        ws_ = [width(m['addr']) for m in n.get('membersp', [])]; w = None if None in ws_ else (sum(ws_) if t == 'STRUCTDTYPE' else max(ws_))
    elif t in ('PACKARRAYDTYPE', 'UNPACKARRAYDTYPE'):
        e = width(n['refDTypep']); a_, b_ = rng(n['declRange']); w = None if e is None else e * (abs(a_ - b_) + 1)
    WM[n['addr']] = w; return w
def tname(a):   # the typedef name a dtype refers to (through REFDTYPEs), or None
    n = BY.get(a); seen = 0
    while n is not None and seen < 20:
        seen += 1
        if n['type'] == 'REFDTYPE' and n.get('name'): return n['name']
        if n['type'] == 'TYPEDEF': return n['name']
        if n['type'] in ('MEMBERDTYPE',): n = BY.get(n.get('childDTypep', [{}])[0].get('addr') if n.get('childDTypep') else n.get('refDTypep')); continue
        break
    return None
CXX_KW = {'default', 'register', 'new', 'delete', 'class', 'union', 'int', 'char', 'short', 'long', 'float', 'double', 'this', 'operator', 'template',
          'typename', 'private', 'public', 'protected', 'friend', 'virtual', 'inline', 'switch', 'case', 'break', 'continue', 'return', 'do', 'for',
          'while', 'if', 'else', 'goto', 'enum', 'struct', 'signed', 'unsigned', 'void', 'bool', 'true', 'false', 'auto', 'static', 'const', 'volatile',
          'extern', 'typedef', 'sizeof', 'namespace', 'using', 'try', 'catch', 'throw', 'export', 'mutable', 'explicit', 'and', 'or', 'not', 'xor', 'bitand', 'bitor'}
cx = lambda n: n + '_' if n in CXX_KW else n
ctype = lambda w: 'uint8_t' if w <= 8 else 'uint16_t' if w <= 16 else 'uint32_t' if w <= 32 else 'uint64_t' if w <= 64 else 'llmcpp::u128' if w <= 128 else 'llmcpp::BV<%d>' % w
MBN = {}
for m in MODS:
    if m['type'] == 'MODULE': MBN.setdefault(m.get('origName', m['name']), m)
safe = lambda n: re.sub(r'\W', '_', n).strip('_')   # as tools/rtl_netlist_names.py names ports
def port_members(mod):   # [(netlist port name, dtype addr)] of a module's ports, interface members expanded
    res = []
    for s in mod.get('stmtsp', []):
        if s['type'] != 'VAR': continue
        if s.get('varType') == 'IFACEREF':
            dt = BY.get(s['dtypep'])
            while dt is not None and dt['type'] == 'REFDTYPE': dt = BY.get(dt.get('refDTypep'))
            if dt is None or dt.get('cellName'): continue
            ifm = BY.get(dt.get('ifacep')); mpn = BY.get(dt.get('modportp'), {}).get('name') if dt.get('modportp') else None
            if ifm is None: continue
            vars_ = {v['name']: v for v in ifm.get('stmtsp', []) if v['type'] == 'VAR'}
            mp = next((x for x in ifm.get('stmtsp', []) if x['type'] == 'MODPORT' and x['name'] == mpn), None)
            for mv in (mp.get('varsp', []) if mp else []):
                if mv['name'] in vars_: res.append((safe('%s.%s' % (s['name'], mv['name'])), vars_[mv['name']]['dtypep']))
        elif s.get('direction', 'NONE') != 'NONE': res.append((s['name'], s['dtypep']))
    return res
LEAF_MODE = 'fields'   # 'fields': structs per member, arrays per element; 'elements': arrays per element, each element packed whole
def leaves(a, base=0, name='', cpath=''):
    """leaf fields of the value of dtype a at bit `base`: [(name suffix, lsb, width, C++ path, kind)], kind: 'u' (unsigned)
    or 'union:<typedef>'. Structs split per member, arrays per element (left-most element in the MSBs), unions whole."""
    n = deref(a)
    if n is None: return []
    t = n['type']
    if LEAF_MODE == 'elements' and t in ('STRUCTDTYPE', 'UNIONDTYPE'): return [(name, base, width(n['addr']), cpath, 'packed:' + (tname(a) or ''))]
    if t == 'STRUCTDTYPE':
        out = []
        for m in n.get('membersp', []): out += leaves(m['addr'], base + int(m.get('lsb', 0)), name + '_' + m['name'], cpath + '.' + cx(m['name']))
        return out
    if t == 'UNIONDTYPE': return [(name, base, width(n['addr']), cpath, 'union:' + (tname(a) or ''))]
    if t in ('UNPACKARRAYDTYPE', 'PACKARRAYDTYPE'):
        e = n['refDTypep']; ew = width(e); a_, b_ = rng(n['declRange']); cnt = abs(a_ - b_) + 1; en = deref(e)
        if t == 'PACKARRAYDTYPE' and (en is None or en['type'] not in ('STRUCTDTYPE', 'UNIONDTYPE')): return [(name, base, width(n['addr']), cpath, 'u')]
        out = []
        idx = list(range(a_, b_ + 1)) if a_ <= b_ else list(range(a_, b_ - 1, -1))   # left to right
        for pos, k in enumerate(idx): out += leaves(e, base + (cnt - 1 - pos) * ew, '%s_%d' % (name, k), '%s[%d]' % (cpath, k - min(a_, b_)))
        return out
    return [(name, base, width(n['addr']) or 1, cpath, 'u')]
