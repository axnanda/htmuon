#!/usr/bin/env python3
"""Decompose headroom: 100*[ln P_best - mean ln P_4.6] = gain term 100*dln(Q+G) + cost term -100*dC/B + risk term -0.2*dE.
Also chain statistics (runs of consecutive edges whose successor is in the top-5 of its row by w = S/(Q+G)-0.002R).
usage: decomp.py BASE.csv LONG.csv... (instances read from inst/<name>.txt)"""
import sys, csv, collections, numpy as np
sys.path.insert(0, '.')
from charstats import load
base = collections.defaultdict(list); best = {}
for r in csv.reader(open(sys.argv[1])): base[r[0]].append(r)
for f in [sys.argv[1]] + sys.argv[2:]:
    for r in csv.reader(open(f)):
        if r[0] not in best or float(r[2]) > float(best[r[0]][2]): best[r[0]] = r
def terms(inst, r):
    n, L0, B, A, S, R, E, W = inst; Q = A[:, 0].sum()
    G, Ee, C = float(r[4]), float(r[5]), int(r[3])
    o = np.array([int(x) for x in r[6].split()]) - 1
    w = S / (Q + G) - 0.002 * R; np.fill_diagonal(w, -1e9)
    top5 = (w[o[:-1]] > w[o[:-1], o[1:]][:, None]).sum(1) < 5
    runs = []; cur = 0
    for t in top5:
        if t: cur += 1
        else:
            if cur: runs.append(cur)
            cur = 0
    if cur: runs.append(cur)
    runs = np.array(runs) if runs else np.array([0])
    return np.log(Q + G), C / B, 0.002 * Ee, runs.mean(), (runs[runs >= 5].sum()) / (n - 1)
print('| test | headroom % | gain term | cost term | risk term | mean top5-chain 4.6s/best | edges in top5-chains>=5, 4.6s/best |')
print('|---|---|---|---|---|---|---|')
for t in sorted(base):
    inst = load('inst/%s.txt' % t)
    tb = [terms(inst, r) for r in base[t]]; m = np.mean(tb, axis=0); b = terms(inst, best[t])
    g, c, rk = 100 * (b[0] - m[0]), -100 * (b[1] - m[1]), -100 * (b[2] - m[2])
    print('| %s | %+.2f | %+.2f | %+.2f | %+.2f | %.2f / %.2f | %.3f / %.3f |' % (t[1:], g + c + rk, g, c, rk, m[3], b[3], m[4], b[4]))
