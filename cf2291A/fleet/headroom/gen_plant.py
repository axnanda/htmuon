#!/usr/bin/env python3
"""Planted instances (loose test structure, N=500): iid S~U(0,100), R~U(0,1), Q~U(0,100); a hidden near-Smith order whose
consecutive edges get S~U(100-a,100), R~U(0,b); 80% full windows (others +-0.1N around hidden), M ~ N precedence pairs
consistent with the hidden order, B = cost(hidden)/kappa.  The hidden order is written to OUT.opt; its score is a hard
lower bound on the optimum.   usage: gen_plant.py OUT n a b kappa seed [smithnoise]"""
import sys, numpy as np
out, n, a, b, kappa, seed = sys.argv[1], int(sys.argv[2]), float(sys.argv[3]), float(sys.argv[4]), float(sys.argv[5]), int(sys.argv[6])
sn = float(sys.argv[7]) if len(sys.argv) > 7 else 0.05
rng = np.random.default_rng(seed)
L0 = int(rng.integers(1, 200001)); Q = rng.uniform(0, 100, n)
O = rng.integers(0, 50001, n); pin = rng.integers(1, 10001, n); pout = rng.integers(1, 10001, n)
S = rng.uniform(0, 100, (n, n)); R = rng.uniform(0, 1, (n, n))
key = np.log((O + 1e-9) / pin); hid = np.argsort(key + sn * rng.normal(size=n), kind='stable')
for k in range(n - 1):
    u, v = hid[k], hid[k + 1]; S[u, v] = rng.uniform(100 - a, 100); R[u, v] = rng.uniform(0, b)
np.fill_diagonal(S, 0); np.fill_diagonal(R, 0)
pos = np.empty(n, int); pos[hid] = np.arange(n)
E = set(); M = n
while len(E) < M:
    x = int(rng.integers(0, n)); d = int(rng.integers(1, n)); y = x + d
    if y < n: E.add((int(hid[x]), int(hid[y])))
lo = np.ones(n, int); hi = np.full(n, n); w = 0.1 * n
for i in range(n):
    if rng.uniform() >= 0.8: lo[i] = max(1, pos[i] + 1 - int(rng.uniform(0, w + 1))); hi[i] = min(n, pos[i] + 1 + int(rng.uniform(0, w + 1)))
c = 0; T = L0
for x in hid: c += int(pin[x]) * T + int(pout[x]) * int(O[x]); T += int(O[x])
B = int(c / kappa)
with open(out, 'w') as f:
    f.write('%d %d %d\n' % (n, L0, B))
    for i in range(n): f.write('%.3f %d %d %d\n' % (Q[i], O[i], pin[i], pout[i]))
    np.savetxt(f, S, fmt='%.3f'); np.savetxt(f, R, fmt='%.3f')
    f.write('%d\n' % len(E))
    for u, v in sorted(E): f.write('%d %d\n' % (u + 1, v + 1))
    for i in range(n): f.write('%d %d\n' % (lo[i], hi[i]))
open(out[:-4] + '.opt', 'w').write(' '.join(str(x + 1) for x in hid) + '\n')
