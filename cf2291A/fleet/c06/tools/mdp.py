#!/usr/bin/env python3
"""mdp.py INST ORDER [OUT]: community merge DP. Split the order into the two communities' subsequences (kept as is) and
re-interleave them optimally: DP over (i, j, last) with exact cost, windows and cross-community precedence; objective
linearised: S/(Q+G0) - 0.002 R - cost/B. Prints old/new exact score."""
import sys, math, numpy as np
sys.setrecursionlimit(10000)
def load(fn):
    t = open(fn).read().split(); it = iter(t)
    N = int(next(it)); L0 = int(next(it)); B = int(next(it))
    Q = np.zeros(N); O = np.zeros(N, np.int64); pin = np.zeros(N, np.int64); pout = np.zeros(N, np.int64)
    for i in range(N):
        Q[i] = float(next(it)); O[i] = int(next(it)); pin[i] = int(next(it)); pout[i] = int(next(it))
    S = np.array([float(next(it)) for _ in range(N * N)]).reshape(N, N)
    R = np.array([float(next(it)) for _ in range(N * N)]).reshape(N, N)
    M = int(next(it)); E = [(int(next(it)) - 1, int(next(it)) - 1) for _ in range(M)]
    lo = np.zeros(N, int); hi = np.zeros(N, int)
    for i in range(N): lo[i] = int(next(it)); hi[i] = int(next(it))
    return dict(N=N, L0=L0, B=B, Q=Q, O=O, pin=pin, pout=pout, S=S, R=R, E=E, lo=lo, hi=hi)
def evaluate(d, o):
    N = d['N']; pos = np.empty(N, int); pos[o] = np.arange(1, N + 1)
    ok = all(pos[u] < pos[v] for u, v in d['E']) and all(d['lo'][x] <= pos[x] <= d['hi'][x] for x in range(N))
    G = d['S'][o[:-1], o[1:]].sum(); Er = d['R'][o[:-1], o[1:]].sum()
    Oo = d['O'][o]; T = d['L0'] + np.cumsum(Oo) - Oo
    C = int((d['pin'][o] * T).sum() + (d['pout'][o] * Oo).sum())
    f = math.log(d['Q'].sum() + G) - C / d['B'] - 0.002 * Er
    return ok and C <= d['B'], f, G, Er, C
def communities(d):
    S = d['S']; N = d['N']; A = S + S.T; np.fill_diagonal(A, 0)
    Ac = A - A.mean(0, keepdims=True) - A.mean(1, keepdims=True) + A.mean()
    w, V = np.linalg.eigh(Ac); v = V[:, -1] if abs(w[-1]) >= abs(w[0]) else V[:, 0]
    return (v > 0).astype(int)
def merge_dp(d, o, c, G0):
    N = d['N']; S = d['S']; R = d['R']; O = d['O']; pin = d['pin']; B = d['B']; L0 = d['L0']
    den = d['Q'].sum() + G0
    Vm = S / den - 0.002 * R
    a = [x for x in o if c[x] == 0]; b = [x for x in o if c[x] == 1]
    nA, nB = len(a), len(b)
    ia = {x: k for k, x in enumerate(a)}; ib = {x: k for k, x in enumerate(b)}
    needB = np.zeros(nA, int); needA = np.zeros(nB, int)   # need j >= needB[i] before placing a[i]
    for u, v in d['E']:
        if c[u] == 1 and c[v] == 0: needB[ia[v]] = max(needB[ia[v]], ib[u] + 1)
        if c[u] == 0 and c[v] == 1: needA[ib[v]] = max(needA[ib[v]], ia[u] + 1)
    PA = np.concatenate([[0], np.cumsum(O[a])]); PB = np.concatenate([[0], np.cumsum(O[b])])
    NEG = -1e18
    F = np.full((nA + 1, nB + 1, 2), NEG); P = np.zeros((nA + 1, nB + 1, 2), np.int8)
    lo = d['lo']; hi = d['hi']
    # initial placements
    for i in range(nA + 1):
        for j in range(nB + 1):
            for cc in (0, 1):
                if i + j == 0: continue
                if cc == 0:
                    if i == 0: continue
                    x = a[i - 1]; pos = i + j
                    if not (lo[x] <= pos <= hi[x]) or needB[i - 1] > j: continue
                    cst = pin[x] * (L0 + PA[i - 1] + PB[j]) / B
                    if i + j == 1: F[i, j, 0] = -cst; continue
                    best = NEG; arg = 0
                    if i - 1 >= 1 and F[i - 1, j, 0] > NEG: v0 = F[i - 1, j, 0] + Vm[a[i - 2], x]; best, arg = (v0, 0) if v0 > best else (best, arg)
                    if j >= 1 and F[i - 1, j, 1] > NEG: v1 = F[i - 1, j, 1] + Vm[b[j - 1], x]; best, arg = (v1, 1) if v1 > best else (best, arg)
                    if best > NEG: F[i, j, 0] = best - cst; P[i, j, 0] = arg
                else:
                    if j == 0: continue
                    x = b[j - 1]; pos = i + j
                    if not (lo[x] <= pos <= hi[x]) or needA[j - 1] > i: continue
                    cst = pin[x] * (L0 + PA[i] + PB[j - 1]) / B
                    if i + j == 1: F[i, j, 1] = -cst; continue
                    best = NEG; arg = 0
                    if i >= 1 and F[i, j - 1, 0] > NEG: v0 = F[i, j - 1, 0] + Vm[a[i - 1], x]; best, arg = (v0, 0) if v0 > best else (best, arg)
                    if j - 1 >= 1 and F[i, j - 1, 1] > NEG: v1 = F[i, j - 1, 1] + Vm[b[j - 2], x]; best, arg = (v1, 1) if v1 > best else (best, arg)
                    if best > NEG: F[i, j, 1] = best - cst; P[i, j, 1] = arg
    cc = 0 if F[nA, nB, 0] >= F[nA, nB, 1] else 1
    i, j = nA, nB; out = []
    while i + j > 0:
        if cc == 0: out.append(a[i - 1]); pc = P[i, j, 0]; i -= 1
        else: out.append(b[j - 1]); pc = P[i, j, 1]; j -= 1
        cc = pc
    return np.array(out[::-1])
if __name__ == "__main__":
    d = load(sys.argv[1]); o = np.array([int(x) - 1 for x in open(sys.argv[2]).read().split()])
    c = communities(d)
    ok0, f0, G0, E0, C0 = evaluate(d, o)
    o2 = merge_dp(d, o, c, G0)
    ok1, f1, G1, E1, C1 = evaluate(d, o2)
    k0 = int((c[o[1:]] != c[o[:-1]]).sum()); k1 = int((c[o2[1:]] != c[o2[:-1]]).sum())
    print("%s: old ok=%d f=%.6f G=%.1f E=%.2f C/B=%.5f K=%d | new ok=%d f=%.6f G=%.1f E=%.2f C/B=%.5f K=%d | gain %+.4f%%" % (
        sys.argv[2].split('/')[-1], ok0, f0, G0, E0, C0 / d['B'], k0, ok1, f1, G1, E1, C1 / d['B'], k1, 100 * (f1 - f0)))
    if len(sys.argv) > 3: open(sys.argv[3], "w").write(" ".join(str(x + 1) for x in o2) + "\n")
