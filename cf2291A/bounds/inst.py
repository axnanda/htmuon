# Shared instance reader for the bounds tools.
import numpy as np, sys

class Inst:
    pass

def read_instance(path):
    with open(path) as f:
        tok = f.read().split()
    it = iter(tok)
    I = Inst()
    n = int(next(it)); I.n = n
    I.L0 = int(next(it)); I.B = int(next(it))
    Q = np.zeros(n); O = np.zeros(n, dtype=np.int64); pin = np.zeros(n, dtype=np.int64); pout = np.zeros(n, dtype=np.int64)
    for i in range(n):
        Q[i] = float(next(it)); O[i] = int(next(it)); pin[i] = int(next(it)); pout[i] = int(next(it))
    I.Q = Q; I.O = O; I.pin = pin; I.pout = pout
    S = np.array([float(next(it)) for _ in range(n * n)]).reshape(n, n)
    R = np.array([float(next(it)) for _ in range(n * n)]).reshape(n, n)
    I.S = S; I.R = R
    m = int(next(it)); I.m = m
    I.prec = [(int(next(it)) - 1, int(next(it)) - 1) for _ in range(m)]
    lo = np.zeros(n, dtype=np.int64); hi = np.zeros(n, dtype=np.int64)
    for i in range(n):
        lo[i] = int(next(it)); hi[i] = int(next(it))
    I.lo = lo; I.hi = hi          # 1-based positions
    I.Qsum = float(Q.sum())
    I.U = I.Qsum + 100.0 * (n - 1)
    I.cconst = int(I.L0 * pin.sum() + (pout * O).sum())
    return I

def read_perm(path):
    with open(path) as f:
        return [int(t) - 1 for t in f.read().split()]

def evaluate(I, perm):
    n = I.n
    G = sum(I.S[perm[k], perm[k + 1]] for k in range(n - 1))
    E = sum(I.R[perm[k], perm[k + 1]] for k in range(n - 1))
    ctx = I.L0; cost = 0
    for a in perm:
        cost += int(I.pin[a]) * ctx + int(I.pout[a]) * int(I.O[a]); ctx += int(I.O[a])
    F = np.log(I.Qsum + G) - cost / I.B - 0.002 * E
    pts = 100.0 * np.exp(F) / I.U
    return G, E, cost, F, pts

def smith_order(I):
    # ascending O/pin (ties arbitrary): unconstrained minimum of the cost term
    n = I.n
    from functools import cmp_to_key
    def cmp(a, b):
        l = int(I.O[a]) * int(I.pin[b]); r = int(I.O[b]) * int(I.pin[a])
        return -1 if l < r else (1 if l > r else 0)
    return sorted(range(n), key=cmp_to_key(cmp))
