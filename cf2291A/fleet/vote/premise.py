#!/usr/bin/env python3
"""Premise check: does the time-averaged position during a 4.6 s run predict the long-run (best-known) coarse
placement better than the final 4.6 s order does?  usage: premise.py DUMPDIR tests..."""
import sys, numpy as np
D = sys.argv[1]; tests = sys.argv[2:]
WINS = [(0.1, 0.3), (0.2, 0.5), (0.3, 0.6), (0.4, 0.7), (0.5, 0.8), (0.6, 0.9), (0.7, 0.97)]
def metrics(x, ref, n):
    """x: estimated positions (0-based, any reals) -> rank them into a permutation first"""
    r = np.empty(n); r[np.argsort(x, kind='stable')] = np.arange(n)
    d = np.abs(r - ref); dec = (np.floor(r * 10 / n) == np.floor(ref * 10 / n)).mean()
    return d.mean(), dec, (d <= 15).mean()
rows = []
for t in tests:
    ref_order = [int(v) - 1 for v in open('fleet/gap/runs/best_t%s.txt' % t).read().split()]
    n = len(ref_order); ref = np.empty(n); ref[ref_order] = np.arange(n)
    finals = []; res = {}
    for s in (1, 2):
        L = [l.split() for l in open('%s/d_%s_%d.dump' % (D, t, s))]
        el = np.array([float(l[0]) for l in L]); P = np.array([[int(v) for v in l[1:]] for l in L], float) - 1
        fin = np.empty(n); o = [int(v) - 1 for v in open('%s/d_%s_%d.out' % (D, t, s)).read().split()]; fin[o] = np.arange(n); finals.append(fin)
        res.setdefault('final', []).append(metrics(fin, ref, n))
        for a, b in WINS:
            m = (el >= a) & (el < b); res.setdefault('avg%.1f-%.2f' % (a, b), []).append(metrics(P[m].mean(0), ref, n))
    res['mean of 2 finals'] = [metrics(np.mean(finals, 0), ref, n)]
    rows.append((t, n, {k: np.mean(v, axis=0) for k, v in res.items()}))
keys = list(rows[0][2].keys())
print('%-18s' % 'estimator' + ''.join('   t%s (MAE/dec/±15)  ' % t for t, _, _ in rows))
for k in keys:
    print('%-18s' % k + ''.join('  %5.1f %5.3f %5.3f   ' % tuple(r[2][k]) for r in rows))
print('\nmean over tests:')
for k in keys:
    v = np.mean([r[2][k] for r in rows], axis=0); print('  %-18s MAE %5.1f  decile-agree %.3f  within±15 %.3f' % (k, v[0], v[1], v[2]))
