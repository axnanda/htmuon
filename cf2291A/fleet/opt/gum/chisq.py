#!/usr/bin/env python3
"""Exactness of the threshold-first Gumbel sampler: per anchor, chi-square of old (sampleHB) and new (Gumbel) destination
histograms against the exact heat-bath distribution (double precision), and old vs new (two-sample). Bins with expected
count < 5 are pooled. usage: chisq.py gt_*.err"""
import sys, collections
from scipy.stats import chi2
tot = collections.Counter(); fails = []
for fn in sys.argv[1:]:
    A = collections.defaultdict(list); meta = {}
    for l in open(fn):
        t = l.split()
        if t[0] == 'GT': meta[int(t[2])] = l.strip()
        elif t[0] == 'GTB': A[int(t[1])].append((int(t[3]), int(t[4]), float(t[5])))
    for a in sorted(A):
        rows = A[a]; N = 1_000_000
        def pool(rows, keyexp):
            big = [r for r in rows if keyexp(r) >= 5]; small = [r for r in rows if keyexp(r) < 5]
            out = [(r[0], r[1], r[2]) for r in big]
            if small: out.append((sum(r[0] for r in small), sum(r[1] for r in small), sum(r[2] for r in small)))
            return out
        P = pool(rows, lambda r: r[2] * N)
        def gof(idx):
            x = sum((r[idx] - N * r[2]) ** 2 / (N * r[2]) for r in P if r[2] > 0); df = len(P) - 1
            return x, df, chi2.sf(x, df) if df > 0 else 1.0
        xo, df, po = gof(0); xn, _, pn = gof(1)
        P2 = [r for r in rows if r[0] + r[1] > 0]; x2 = sum((r[0] - r[1]) ** 2 / (r[0] + r[1]) for r in P2); df2 = len(P2) - 1; p2 = chi2.sf(x2, df2) if df2 > 0 else 1.0
        stay = rows[-1]; ok = 'slotsOK 1' in meta[a]
        print('%s a%-2d nc %3d bins %2d | old-vs-exact p %.3f | new-vs-exact p %.3f | old-vs-new p %.3f | P(stay) exact %.5f old %.5f new %.5f | slots %s' % (
            fn.split('_')[-1].split('.')[0], a, len(rows) - 1, len(P), po, pn, p2, stay[2], stay[0] / N, stay[1] / N, 'OK' if ok else 'BAD'))
        tot['n'] += 1; tot['old_fail'] += po < 0.001; tot['new_fail'] += pn < 0.001; tot['diff_fail'] += p2 < 0.001; tot['slots_bad'] += not ok
        if pn < 0.001 or p2 < 0.001: fails.append((fn, a))
print(dict(tot)); print('anchors failing at p<0.001 (new vs exact or old vs new):', fails)
