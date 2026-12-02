#!/usr/bin/env python3
"""Port recorder for an RTL module (2026-11-25, the clean route): a bind module that, at every rising edge of the
module's clock, writes one line with the values (hex, MSB first) of all its ports, in netlist port order, sampled
before the edge (the values the module saw during that cycle). One file per instance: $IOREC_DIR/<instance path>.io;
the first line is the header "# port width ..." (from the netlist). Reset cycles included.
usage: rtl_iorec.py NETLIST.json MODULE_TYPE OUT.sv [CLOCK=clock]    (then add OUT.sv to the RTL simulation)"""
import json, sys
D = json.load(open(sys.argv[1]))['modules']; T = sys.argv[2]; out = sys.argv[3]; clk = sys.argv[4] if len(sys.argv) > 4 else 'clock'
m = next(k for k in D if k == T or k.split('$')[0] == T)
ports = [(p, len(pd['bits']), pd['direction']) for p, pd in D[m]['ports'].items()]
rec = 'IoRec_%s' % T
L = ['module %s(' % rec, '  input %s,' % clk]
L += ['  input [%d:0] p_%s%s' % (w - 1, p, ',' if i < len(ports) - 1 else '') for i, (p, w, d) in enumerate(ports)]
L += [');', '  integer fd = 0; string dir, path;',
      '  initial begin',
      '    if (!$value$plusargs("iorec=%s", dir)) dir = "";',
      '    if (dir != "") begin',
      '      $sformat(path, "%s/%m.io", dir); fd = $fopen(path, "w");',
      '      $fwrite(fd, "# %s\\n");' % ' '.join('%s %d' % (p, w) for p, w, d in ports),
      '    end',
      '  end',
      '  always @(posedge %s) if (fd != 0) $fwrite(fd, "%s\\n", %s);' % (clk, ' '.join(['%h'] * len(ports)), ', '.join('p_' + p for p, w, d in ports)),
      'endmodule',
      'bind %s %s iorec (.%s(%s), %s);' % (T, rec, clk, clk, ', '.join('.p_%s(%s)' % (p, p) for p, w, d in ports))]
open(out, 'w').write('\n'.join(L) + '\n')
print('%s: %d ports (%d in, %d out), %d bits' % (out, len(ports), sum(d == 'input' for _, _, d in ports), sum(d == 'output' for _, _, d in ports), sum(w for _, w, _ in ports)))
