#!/usr/bin/env python3
"""inspect.py INST [OUT ...]: community structure of S and how an output order uses it."""
import sys, numpy as np
def load(fn):
    t = open(fn).read().split()
    it = iter(t)
    N = int(next(it)); L0 = int(next(it)); B = int(next(it))
    Q = np.zeros(N); O = np.zeros(N, np.int64); pin = np.zeros(N, np.int64); pout = np.zeros(N, np.int64)
    for i in range(N):
        Q[i] = float(next(it)); O[i] = int(next(it)); pin[i] = int(next(it)); pout[i] = int(next(it))
    S = np.array([float(next(it)) for _ in range(N * N)]).reshape(N, N)
    R = np.array([float(next(it)) for _ in range(N * N)]).reshape(N, N)
    M = int(next(it)); E = [(int(next(it)) - 1, int(next(it)) - 1) for _ in range(M)]
    lr = [(int(next(it)), int(next(it))) for _ in range(N)]
    return dict(N=N, L0=L0, B=B, Q=Q, O=O, pin=pin, pout=pout, S=S, R=R, E=E, lr=lr)
d = load(sys.argv[1]); N = d['N']; S = d['S']
A = S + S.T
np.fill_diagonal(A, 0)
Ac = A - A.mean(0, keepdims=True) - A.mean(1, keepdims=True) + A.mean()
w, V = np.linalg.eigh(Ac)
v = V[:, -1]; v2 = V[:, 0]
lam_top, lam_bot = w[-1], w[0]
# choose the eigenvector with the largest |eigenvalue|
if abs(lam_bot) > abs(lam_top): v = v2
c = (v > 0).astype(int)
off = ~np.eye(N, dtype=bool)
same = (c[:, None] == c[None, :]) & off
diff = (c[:, None] != c[None, :])
print("N=%d sizes %d/%d  eig top %.1f bottom %.1f  meanS within %.2f between %.2f  corr(Sij,Sji) %.3f" % (
    N, c.sum(), N - c.sum(), lam_top, lam_bot, S[same].mean(), S[diff].mean(),
    np.corrcoef(S[np.triu_indices(N, 1)], S.T[np.triu_indices(N, 1)])[0, 1]))
# eigen gap and margin of the split
print("  |v| min %.4f  quantiles %s" % (np.abs(v).min(), np.round(np.quantile(np.abs(v), [0.01, 0.05, 0.5]), 4)))
# best possible per-row S within vs between
for fn in sys.argv[2:]:
    o = [int(x) - 1 for x in open(fn).read().split()]
    cc = c[o]
    cross = int((cc[1:] != cc[:-1]).sum())
    runs = cross + 1
    sarc = S[o[:-1], o[1:]]
    print("  %s: crossings %d  mean S/arc %.2f  S on cross arcs %.2f  on within arcs %.2f  G=%.1f" % (
        fn.split('/')[-1], cross, sarc.mean(), sarc[cc[1:] != cc[:-1]].mean() if cross else float('nan'),
        sarc[cc[1:] == cc[:-1]].mean(), sarc.sum()))
    # run length distribution
    rl = []; k = 1
    for i in range(1, N):
        if cc[i] == cc[i - 1]: k += 1
        else: rl.append(k); k = 1
    rl.append(k)
    print("    run lengths: mean %.2f median %d max %d  #runs %d" % (np.mean(rl), int(np.median(rl)), max(rl), len(rl)))
