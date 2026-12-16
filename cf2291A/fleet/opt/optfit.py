#!/usr/bin/env python3
"""opt (1): per-instance table of mean points at 4.6 / 8.8 / 300 / 3600 s, pool best, recombination (rec300) vs chained control
(chain300); best-known; asymptote fit P(t) = Pinf - a*t^-b on the means (4 time points, per instance).  usage: optfit.py"""
import csv, collections, math, os, sys
import numpy as np
from scipy.optimize import curve_fit
def load(fn):
    d = collections.defaultdict(list)
    if os.path.exists(fn):
        for r in csv.reader(open(fn)):
            if len(r) >= 3: d[os.path.basename(r[0]).replace('.txt', '')].append(float(r[2]))
    return d
B46, B88, P300, L3600, REC, CHN = (load(x) for x in ['base46.csv', 'base88.csv', 'pool300.csv', 'long3600.csv', 'rec300.csv', 'chain300.csv'])
for k, v in load('long3600_10.csv').items(): L3600[k] += v
insts = sorted(set(B88) | set(L3600) | set(P300))
m = lambda v: sum(v) / len(v) if v else float('nan')
print('%-10s %9s %9s %9s %9s %9s %9s %9s %9s | %s' % ('inst', '4.6s', '8.8s', 'pool300m', 'pool300x', '3600s', 'rec300', 'chain300', 'bestknown', 'gaps vs 8.8s mean, %'))
tot = collections.defaultdict(float)
for i in insts:
    allv = B46[i] + B88[i] + P300[i] + L3600[i] + REC[i] + CHN[i]; bk = max(allv) if allv else float('nan'); b = m(B88[i])
    row = [m(B46[i]), b, m(P300[i]), max(P300[i]) if P300[i] else float('nan'), m(L3600[i]), max(REC[i]) if REC[i] else float('nan'), max(CHN[i]) if CHN[i] else float('nan'), bk]
    g = lambda x: 100 * (x / b - 1)
    print('%-10s ' % i + ' '.join('%9.4f' % x for x in row) + ' | 300m %+.3f 300x %+.3f 1h %+.3f rec %+.3f chain %+.3f BK %+.3f' % tuple(g(x) for x in row[2:]))
    # fit on means
    ts, ps = [], []
    for t, d in [(4.6, B46), (8.8, B88), (300, P300), (3600, L3600)]:
        if d[i]: ts.append(t); ps.append(m(d[i]))
    if len(ts) >= 4:
        try:
            f = lambda t, P, a, bb: P - a * np.power(t, -bb)
            (P, a, bb), _ = curve_fit(f, np.array(ts), np.array(ps), p0=[ps[-1] * 1.003, ps[-1] * 0.01, 0.3], maxfev=20000)
            print('%-10s fit P(t)=Pinf-a*t^-b: Pinf %.4f (%+.3f%% vs 8.8s, %+.3f%% vs BK) b %.3f' % ('', P, 100 * (P / b - 1), 100 * (P / bk - 1), bb))
        except Exception as e: print('fit failed', e)
