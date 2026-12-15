#!/usr/bin/env python3
"""Zero-S edges and edge statistics of solutions. usage: zeroedges.py INSTANCE CSV[:tag]..."""
import sys, csv, numpy as np
sys.path.insert(0, '../gap')
from charstats import load
inst = load(sys.argv[1]); n, L0, B, A, S, R, E, W = inst; name = sys.argv[1].split('/')[-1][:-4]
nz = S > 0; dens = nz.sum() / (n * n - n)
Rz = R[~nz & ~np.eye(n, dtype=bool)].mean(); Rnz = R[nz].mean()
print('%s: n=%d nonzero-S density %.3f, mean R on zero-S pairs %.3f, on nonzero %.3f, nonzero succ/agent %.1f' % (name, n, dens, Rz, Rnz, nz.sum(1).mean()))
print('%-12s %9s %6s %6s %7s %7s %7s %7s %6s' % ('solution', 'pts', 'zeroE', 'S/e', 'S|nz', 'R/e', 'R|nz', 'R|zero', 'C/B'))
for spec in sys.argv[2:]:
    f, _, tag = spec.partition(':')
    for r in csv.reader(open(f)):
        if r[0] != name: continue
        o = np.array([int(x) for x in r[6].split()]) - 1; s = S[o[:-1], o[1:]]; rr = R[o[:-1], o[1:]]; z = s == 0
        print('%-12s %9.4f %6d %6.2f %7.2f %7.4f %7.4f %7s %6.4f' % ((tag or f) + '/' + r[1], float(r[2]), z.sum(), s.mean(), s[~z].mean(), rr.mean(), rr[~z].mean(), '%.4f' % rr[z].mean() if z.any() else '-', int(r[3]) / B))
