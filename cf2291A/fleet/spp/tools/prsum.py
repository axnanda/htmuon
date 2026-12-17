#!/usr/bin/env python3
# prsum.py file.pr ... : one line per run: iterations, loop share by branch, per-iteration cycles by outcome
import sys, re, os
for f in sys.argv[1:]:
    d = {}; sub = {}
    for l in open(f):
        if l.startswith('PR total'):
            t = l.split(); tot = float(t[2]); it = float(t[4]); setup = float(t[6]); fin = float(t[8])
        elif l.startswith('PRSUB'):
            t = l.split(); sub[t[1]] = float(t[5])
        elif l.startswith('PR '):
            m = re.match(r'PR (\S+)\s+n\s+(\d+) \(\s*([\d.]+)%\) cyc\s+([\d.]+)%\s+avg\s+([\d.]+) \| o0 n\s+(\d+) avg\s+([\d.]+) \| o1 n\s+(\d+) avg\s+([\d.]+) \| o2 n\s+(\d+) avg\s+([\d.]+)', l)
            if m: d[m.group(1)] = [float(x) for x in m.groups()[1:]]
    b = os.path.basename(f).replace('.pr', '')
    fi = d.get('fastIns', [0] * 10); sw = d.get('swapHB', [0] * 10); ct = d.get('controller', [0] * 10)
    me = sum(d[k][2] for k in d if k.startswith('metro'))
    print(f"{b:8s} it {it/1e6:5.1f}M cyc/it {tot/it:5.0f} | fastIns {fi[2]:4.1f}% o0 {fi[4]:4.0f}x{fi[5]:5.0f} o1 {fi[6]:4.0f}x{fi[7]:5.0f} mv {fi[8]/it*100:4.2f}%x{fi[9]:5.0f}"
          f" | swHB {sw[2]:4.1f}% o0 {sw[5]:5.0f} o1 {sw[7]:5.0f} mv {sw[9]:5.0f} | metro {me:4.1f}% | ctl {ct[2]:4.1f}% hH {100*sub.get('hH',0)/tot:4.1f} rbV {100*sub.get('rebuildV',0)/tot:4.1f} clk {100*sub.get('now',0)/tot:3.1f}"
          f" | setup {setup/2.1e6:4.0f}ms final {fin/2.1e6:5.0f}ms")
