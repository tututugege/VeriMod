#!/usr/bin/env python3
"""SV of every glue unit of a partition (2026-11-25, the clean route): the parent module's own logic, with each
non-absorbed child instance cut out. A child's output becomes a glue INPUT port <child>__<port> (assigned to the wire
the instance drove), a child's input a glue OUTPUT port <child>__<port> (assigned the expression the instance read).
Absorbed children stay instances. Clock ports of cut children are dropped (the harness clocks every unit). The module
is renamed <Type>__glue. Widths come from the netlist. Works on CIRCT output ("Type name (\n .port (expr), ...\n );").
Writes OUT/<Type>__glue.sv and OUT/glue_units.json {unit path: {module, type, new_in: {port: width}, new_out: {...}}}.
usage: rtl_glue_sv.py NETLIST.json PARTITION.json RTL_DIR OUT_DIR"""
import json, re, sys
from pathlib import Path
D = json.load(open(sys.argv[1]))['modules']; P = json.load(open(sys.argv[2])); rtl = Path(sys.argv[3]); out = Path(sys.argv[4]); out.mkdir(parents=True, exist_ok=True)
mod_of_path = {k.split('$', 1)[1]: k for k in D if '$' in k}
def module(path): return mod_of_path.get(path) or next(k for k in D if k == path or k.split('$')[0] == path)
CLOCKS = {'clock', 'clk'}
info = {}
for u in P:
    if u['kind'] != 'glue': continue
    path = u['path']; m = module(path); T = m.split('$')[0]; M = D[m]
    absorbed = set(u.get('absorbed', [])); cut = {cn: c['type'] for cn, c in M['cells'].items() if c['type'] in D and cn not in absorbed}
    src = (rtl / (T + '.sv')).read_text()
    # Parse ClockGate cells in this glue: Q wire -> combinational gate enable "(TE) | (E)" (ClockGate latches TE|E while CK==0).
    cg_en = {}
    for cgm in re.finditer(r'^\s*ClockGate\s+\w+\s*\(', src, re.M):
        i, depth = cgm.end(), 1
        while depth: depth += (src[i] == '(') - (src[i] == ')'); i += 1
        cbody = re.sub(r'//[^\n]*', '', src[cgm.end():i - 1])
        cconns = {}
        for pm in re.finditer(r'\.(\w+)\s*\(', cbody):
            k, d = pm.end(), 1
            while d: d += (cbody[k] == '(') - (cbody[k] == ')'); k += 1
            cconns[pm.group(1)] = re.sub(r'/\*.*?\*/', '', cbody[pm.end():k - 1], flags=re.S).strip()
        q, te, ge = cconns.get('Q', ''), cconns.get('TE', ''), cconns.get('E', '')
        if q and (te or ge):
            cg_en[q] = '((%s) | (%s))' % (te, ge) if (te and ge) else '(%s)' % (te or ge)
    new_in, new_out, assigns, clock_gates = {}, {}, [], {}
    for cn, ct in cut.items():
        mm = re.search(r'^  (\w+)\s*(?:#\s*\((?:[^()]|\([^()]*\))*\)\s*)?%s\s*\(' % re.escape(cn), src, re.M)   # (with or without #(parameters))
        if not mm: sys.exit('%s: instance %s not found in %s.sv' % (path, cn, T))
        i, depth = mm.end(), 1
        while depth: depth += (src[i] == '(') - (src[i] == ')'); i += 1
        j = src.index(';', i) + 1
        body = re.sub(r'//[^\n]*', '', src[mm.end():i - 1])
        cports = D[ct]['ports']; conns = {}
        for pm in re.finditer(r'\.(\w+)\s*\(', body):
            k, d = pm.end(), 1
            while d: d += (body[k] == '(') - (body[k] == ')'); k += 1
            conns[pm.group(1)] = re.sub(r'/\*.*?\*/', '', body[pm.end():k - 1], flags=re.S).strip()   # ('/* unused */': not connected)
        for p, e in conns.items():
            if not e or (p in CLOCKS and cports[p]['direction'] != 'output' and e in CLOCKS): continue   # (a cut child's clock INPUT is the harness's; a clock it OUTPUTS, e.g. a clock source's, feeds this glue; a GATED clock (2026-11-26, XiangShan ClockGate inside the glue) stays an output + exposes combinational <child>__<p>_en)
            name = '%s__%s' % (cn, p); w = len(cports[p]['bits'])
            if cports[p]['direction'] == 'output': new_in[name] = w; assigns.append('  assign %s = %s;' % (e, name))
            else:
                new_out[name] = w; assigns.append('  assign %s = %s;' % (name, e))
                if p in CLOCKS and e in cg_en:
                    en_name = '%s__%s_en' % (cn, p)
                    new_out[en_name] = 1; assigns.append('  assign %s = %s;' % (en_name, cg_en[e]))
                    clock_gates[cn] = en_name
        src = src[:mm.start()] + '  // (%s %s: cut out, a unit of its own)\n' % (ct.split('$')[0], cn) + src[j:]
    # header: rename, add ports before the header's closing ");"
    hm = re.search(r'^module %s\(' % re.escape(T), src, re.M)
    k, d = hm.end(), 1
    while d: d += (src[k] == '(') - (src[k] == ')'); k += 1
    decl = lambda dirn, n, w: '  %-6s %s%s' % (dirn, '[%d:0] ' % (w - 1) if w > 1 else '', n)
    extra = [decl('input', n, w) for n, w in new_in.items()] + [decl('output', n, w) for n, w in new_out.items()]
    head = src[hm.start():k - 1].rstrip()
    head = head.replace('module %s(' % T, 'module %s__glue(' % T, 1)
    if extra:   # the comma goes before a trailing comment of the last original port
        lines = head.split('\n'); last = lines[-1]; c = last.find('//')
        lines[-1] = (last[:c].rstrip() + ',\t' + last[c:]) if c >= 0 else last + ','
        head = '\n'.join(lines) + '\n' + ',\n'.join(extra)
    head += '\n'
    body_end = src.rindex('endmodule')
    src = src[:hm.start()] + head + src[k - 1:body_end] + '\n'.join(assigns) + '\n' + src[body_end:]
    (out / ('%s__glue.sv' % T)).write_text(src)
    info[path] = dict(module='%s__glue' % T, type=T, absorbed=sorted(absorbed), new_in=new_in, new_out=new_out, **({'clock_gates': clock_gates} if clock_gates else {}))
json.dump(info, open(out / 'glue_units.json', 'w'), indent=1)
for p, x in info.items(): print('%-30s %-28s cut %d children: +%d in, +%d out' % (p, x['module'], len(x['new_in']) and len({n.split('__')[0] for n in list(x['new_in']) + list(x['new_out'])}), len(x['new_in']), len(x['new_out'])))
