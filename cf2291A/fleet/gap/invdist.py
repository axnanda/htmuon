#!/usr/bin/env python3
"""Cost excess over the Smith order, split by position distance of the inverted pair:
excess = sum over pairs i before j with O_i pin_j > O_j pin_i of (O_i pin_j - O_j pin_i)   (exactly C - C_smith)
usage: invdist.py INSTANCE CSV[:tag]..."""
import sys, csv, numpy as np
sys.path.insert(0, '.')
from charstats import load
inst = load(sys.argv[1]); n, L0, B, A, S, R, E, W = inst; name = sys.argv[1].split('/')[-1][:-4]
O = A[:, 1]; pin = A[:, 2]
bins = [1, 2, 5, 10, 20, 50, 100, 1000]
print('%-10s %8s ' % ('solution', 'excess/B') + ' '.join('d<=%-4d' % b for b in bins))
for spec in sys.argv[2:]:
    f, _, tag = spec.partition(':')
    for r in csv.reader(open(f)):
        if r[0] != name: continue
        o = np.array([int(x) for x in r[6].split()]) - 1; pos = np.empty(n, int); pos[o] = np.arange(n)
        a = O[o][:, None] * pin[o][None, :] - O[o][None, :] * pin[o][:, None]   # [k,l]: agent at k before agent at l
        iu = np.triu_indices(n, 1); ex = np.maximum(a[iu], 0); d = iu[1] - iu[0]
        tot = ex.sum(); cum = [ex[d <= b].sum() / B for b in bins]
        print('%-10s %8.4f ' % ((tag or f) + '/' + r[1], tot / B) + ' '.join('%6.4f' % c for c in cum))
