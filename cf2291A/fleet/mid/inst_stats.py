#!/usr/bin/env python3
# inst_stats.py INSTANCE [OUTPUT]: window/precedence statistics, and slack of agents in a given solution
import sys, numpy as np
f = open(sys.argv[1]).read().split()
it = iter(f)
n = int(next(it)); L0 = int(next(it)); B = int(next(it))
Q = np.zeros(n); O = np.zeros(n, dtype=np.int64); pin = np.zeros(n, dtype=np.int64); pout = np.zeros(n, dtype=np.int64)
for i in range(n): Q[i] = float(next(it)); O[i] = int(next(it)); pin[i] = int(next(it)); pout[i] = int(next(it))
S = np.array([float(next(it)) for _ in range(n * n)]).reshape(n, n)
R = np.array([float(next(it)) for _ in range(n * n)]).reshape(n, n)
m = int(next(it)); E = [(int(next(it)) - 1, int(next(it)) - 1) for _ in range(m)]
lo = np.zeros(n, int); hi = np.zeros(n, int)
for i in range(n): lo[i] = int(next(it)); hi[i] = int(next(it))
w = hi - lo + 1
full = (w == n)
print(f"n={n} m={m} m/n={m/n:.2f} full={full.mean():.3f} narrow-width mean={w[~full].mean():.1f} ({w[~full].mean()/n:.3f}N) median={np.median(w[~full]):.0f} pinned(w<=4)={(w<=4).mean():.3f}")
if len(sys.argv) > 2:
    p = [int(x) - 1 for x in open(sys.argv[2]).read().split()]
    pos = np.zeros(n, int); pos[p] = np.arange(1, n + 1)
    sl = pos - lo; sr = hi - pos
    nf = ~full
    print(f"narrow agents: sl==0 {np.mean(sl[nf]==0):.3f} sr==0 {np.mean(sr[nf]==0):.3f} min(sl,sr)<=2 {np.mean(np.minimum(sl,sr)[nf]<=2):.3f} mean min(sl,sr) {np.mean(np.minimum(sl,sr)[nf]):.1f}")
    # smith position deviation
    key = (O + 1e-9) / pin
    rank = np.empty(n, int); rank[np.argsort(key, kind='stable')] = np.arange(1, n + 1)
    print(f"|pos-smithrank| mean: full {np.mean(np.abs(pos-rank)[full]):.1f}  narrow {np.mean(np.abs(pos-rank)[nf]):.1f}")
    # edge stats by type
    ty = lambda i: 'F' if full[i] else 'n'
    from collections import defaultdict
    d = defaultdict(list)
    for k in range(n - 1):
        a, b = p[k], p[k + 1]; d[ty(a) + ty(b)].append((S[a, b], R[a, b]))
    for k in sorted(d): v = np.array(d[k]); print(f"edges {k}: count {len(v)} S/e {v[:,0].mean():.2f} R/e {v[:,1].mean():.4f}")
    # how good are edges relative to each agent's best feasible successor
    rowmax = np.array([np.max(S[i] - 0.0) for i in range(n)])
    print(f"S/e {np.mean([S[p[k],p[k+1]] for k in range(n-1)]):.2f}; mean rowmax S {rowmax.mean():.2f}")
