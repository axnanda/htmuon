#!/usr/bin/env python3
"""Decoupled upper bound on points (valid for every feasible order):
F = ln(Q+G) - C/B - 0.002E <= ln(Q+G0) - G0/(Q+G0) + max_pathcover sum w_ij - Cmin/B,  w = S/(Q+G0) - 0.002 R,
path cover = assignment with one dummy node (relaxes Hamiltonicity, windows, precedence); Cmin = Smith order cost
(relaxes windows/precedence). G0 iterated (Dinkelbach). usage: ubound.py INSTANCE..."""
import sys, numpy as np
from scipy.optimize import linear_sum_assignment
sys.path.insert(0, '.')
from charstats import load
for f in sys.argv[1:]:
    n, L0, B, A, S, R, E, W = load(f)
    Q = A[:, 0].sum(); O = A[:, 1].astype(np.int64); pin = A[:, 2].astype(np.int64); pout = A[:, 3].astype(np.int64)
    sm = np.argsort(O / pin, kind='stable'); T = L0 + np.concatenate([[0], np.cumsum(O[sm])[:-1]])
    Cmin = int((pin[sm] * T + pout[sm] * O[sm]).sum())
    G0 = 0.9 * 100 * (n - 1); best = 1e9
    for it in range(8):
        w = np.zeros((n + 1, n + 1)); w[:n, :n] = S / (Q + G0) - 0.002 * R
        np.fill_diagonal(w[:n, :n], -1e6); w[n, n] = -1e6           # dummy node n: path start/end, no self loop
        r, c = linear_sum_assignment(-w); val = w[r, c].sum()
        ub = np.log(Q + G0) - G0 / (Q + G0) + val - Cmin / B; best = min(best, ub)
        mask = (r < n) & (c < n); G1 = S[r[mask], c[mask]].sum()
        if abs(G1 - G0) < 1e-6: break
        G0 = G1
    U = Q + 100 * (n - 1)
    print('%s UB_pts %.4f  (Cmin/B %.4f, AP gain/edge %.2f)' % (f.split('/')[-1][:-4], 100 * np.exp(best) / U, Cmin / B, G0 / (n - 1)))
