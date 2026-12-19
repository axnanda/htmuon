#!/usr/bin/env python3
"""roundvalue_mc.py : (1) expected gain of the next 1..5 plain r5 rounds (Monte Carlo per test, X ~ N(m5, sd) from roundvalue.log);
(2) one round with 'best of two half-length det runs per test' instead of one full-length run: half the budget costs 0.22 % of
the score (judge time curve, +0.22 % per doubling, SPEED.md) and is assumed to keep the same sd."""
import os, random, statistics as S, math
SL = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
T = {}
for l in open(SL + '/r2cal/roundvalue.log'):
    f = l.split()
    if f and f[0].isdigit() and len(f) > 8:
        i = int(f[0]); sd = float(f[2]); m5 = [x for x in f[3:] if '.' in x]   # r5 draws, then m5, m23, best ...
        try:
            vals = [float(x) for x in f[3:12] if x.replace('.', '', 1).replace('+', '').replace('-', '').isdigit()]
        except ValueError: continue
        T[i] = dict(sd=sd, line=f)
# robust parse from fixed columns at the end: ... m5 m23 best z5 EI5 EI23 then 'other paths'
for i, d in T.items():
    f = d['line']; k = [j for j, x in enumerate(f) if x.startswith('+') or x.startswith('-') or x == 'nan'][0]   # z5 column
    d['best'] = float(f[k - 1]); d['m23'] = float(f[k - 2]); d['m5'] = float(f[k - 3]) if f[k - 3] != 'nan' else float(f[k - 2])
random.seed(1); N = 20000
cum = [0.0] * 5
for i, d in T.items():
    if d['sd'] <= 0: continue
    acc = [0.0] * 5
    for _ in range(N):
        b = d['best']
        for r in range(5):
            x = random.gauss(d['m5'], d['sd']); nb = max(b, x); acc[r] += nb - d['best']; b = nb
    for r in range(5): cum[r] += acc[r] / N
print('expected cumulative gain over the current best after 1..5 more plain r5 rounds: ' + '  '.join('%d: %.3f' % (r + 1, cum[r]) for r in range(5)))
print('marginal gain per round: ' + '  '.join('%.3f' % (cum[r] - (cum[r - 1] if r else 0)) for r in range(5)))
e1 = e2 = 0.0
for i, d in T.items():
    if d['sd'] <= 0: continue
    sh = 0.0022 * d['m5']; a1 = a2 = 0.0
    for _ in range(N):
        a1 += max(0.0, random.gauss(d['m5'], d['sd']) - d['best'])
        a2 += max(0.0, max(random.gauss(d['m5'] - sh, d['sd']), random.gauss(d['m5'] - sh, d['sd'])) - d['best'])
    e1 += a1 / N; e2 += a2 / N
print('one round, one full-length run per test: EI %.4f;  best of two half-length runs per test: EI %.4f' % (e1, e2))
