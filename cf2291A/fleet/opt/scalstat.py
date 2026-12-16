#!/usr/bin/env python3
"""Bracket table from runs/scal: per N and variant, mean over instances of
 lower = (BK - short)/short  (BK = best of all annealer runs; short = mean of the k=45000 runs)
 upper = (UB - short)/short  (UB = lagt3 bound)   and  UB vs BK.   usage: scalstat.py [runs/scal]"""
import sys, collections, os
D = sys.argv[1] if len(sys.argv) > 1 else 'runs/scal'
R = collections.defaultdict(lambda: collections.defaultdict(list)); UB = {}
for l in open(os.path.join(D, 'runs.txt')):
    N, s, v, k, sd, p = l.split(); R[(int(N), s, v)][k].append(float(p))
if os.path.exists(os.path.join(D, 'bounds.txt')):
    for l in open(os.path.join(D, 'bounds.txt')):
        t = l.split()
        if len(t) >= 5: UB[(int(t[0]), t[1], t[2])] = float(t[4])
agg = collections.defaultdict(list)
print('%-4s %-2s %-5s %9s %9s %9s %9s | %8s %8s %8s %8s' % ('N', 's', 'var', 'short', 'long', 'BK', 'UB', 'long-sh%', 'BK-sh%', 'UB-sh%', 'UB-BK%'))
for key in sorted(R):
    d = R[key]; sh = sum(d['k45000']) / len(d['k45000']) if d['k45000'] else float('nan')
    lg = sum(d['k450000']) / len(d['k450000']) if d['k450000'] else float('nan')
    bk = max(x for v in d.values() for x in v); ub = UB.get(key, float('nan'))
    g = lambda a, b: 100 * (a / b - 1)
    print('%-4d %-2s %-5s %9.4f %9.4f %9.4f %9.4f | %8.3f %8.3f %8.3f %8.3f' % (key[0], key[1], key[2], sh, lg, bk, ub, g(lg, sh), g(bk, sh), g(ub, sh), g(ub, bk)))
    agg[(key[0], key[2])].append((g(lg, sh), g(bk, sh), g(ub, sh), g(ub, bk)))
print('\nmeans by N / variant: long-short, BK-short (lower bound on gap), UB-short (upper bound on gap), UB-BK')
for k in sorted(agg):
    v = agg[k]; m = [sum(x[i] for x in v) / len(v) for i in range(4)]
    print('N=%-4d %-5s n=%d  %+.3f  %+.3f  %+.3f  %+.3f' % (k[0], k[1], len(v), *m))
