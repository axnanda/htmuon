#!/usr/bin/env python3
"""Assignment upper bounds on points for an instance (valid for every feasible order).
F = ln(Q+G) - C/B - 0.002E <= ln(Q+G0) - G0/(Q+G0) + max_pathcover sum_arcs w'(a,b) - Csmith/B
  B0: w' = S/(Q+G0) - 0.002R                       (decoupled)
  B1: w' = S/(Q+G0) - 0.002R - inv(a,b)/B,  inv = max(0, O_a pin_b - O_b pin_a): an adjacent a->b pair that is inverted
      w.r.t. Smith forces that much excess cost (C - Csmith = sum over all inverted pairs >= sum over adjacent ones).
Arcs restricted to pairs that can legally be adjacent (tightened windows, precedence incl. no agent forced between),
dummy node = path start/end. G0 iterated from the achieved G.   usage: apbound.py INSTANCE G_achieved"""
import sys, numpy as np
from scipy.optimize import linear_sum_assignment
f = sys.argv[1]; Gach = float(sys.argv[2])
t = open(f).read().split(); n = int(t[0]); L0 = int(t[1]); B = int(t[2]); p = 3
A = np.array(t[p:p + 4 * n], float).reshape(n, 4); p += 4 * n
S = np.array(t[p:p + n * n], float).reshape(n, n); p += n * n; R = np.array(t[p:p + n * n], float).reshape(n, n); p += n * n
m = int(t[p]); p += 1; E = np.array(t[p:p + 2 * m], int).reshape(m, 2) - 1 if m else np.zeros((0, 2), int); p += 2 * m
W = np.array(t[p:p + 2 * n], int).reshape(n, 2); lo = W[:, 0].copy(); hi = W[:, 1].copy()
Q = A[:, 0].sum(); O = A[:, 1].astype(np.int64); pin = A[:, 2].astype(np.int64); pout = A[:, 3].astype(np.int64)
# transitive closure (reach[u][v]: u must precede v) via topological order
succ = [[] for _ in range(n)]; indeg = np.zeros(n, int)
for u, v in E: succ[u].append(v); indeg[v] += 1
topo = [i for i in range(n) if indeg[i] == 0]; k = 0; deg = indeg.copy()
while k < len(topo):
    for v in succ[topo[k]]:
        deg[v] -= 1
        if deg[v] == 0: topo.append(v)
    k += 1
reach = np.zeros((n, n), bool)
for u in reversed(topo):
    for v in succ[u]: reach[u] |= reach[v]; reach[u, v] = True
anc = reach.T
lo = np.maximum(lo, anc.sum(1) + 1); hi = np.minimum(hi, n - reach.sum(1))
for u in topo:
    for v in succ[u]: lo[v] = max(lo[v], lo[u] + 1)
for u in reversed(topo):
    for v in succ[u]: hi[u] = min(hi[u], hi[v] - 1)
# legal adjacency a->b
legal = np.ones((n, n), bool); np.fill_diagonal(legal, False)
legal &= ~reach.T                                   # b must not precede a
between = (reach.astype(np.int32) @ reach.astype(np.int32)) > 0   # exists c: a<c<b
legal &= ~between
legal &= (hi[:, None] + 1 >= lo[None, :]) & (lo[:, None] + 1 <= hi[None, :])
start_ok = (lo == 1) & (anc.sum(1) == 0); end_ok = (hi == n) & (reach.sum(1) == 0)
sm = np.argsort(O / pin, kind='stable'); T = L0 + np.concatenate([[0], np.cumsum(O[sm])[:-1]]); Cs = int((pin[sm] * T + pout[sm] * O[sm]).sum())
inv = np.maximum(0, O[:, None].astype(float) * pin[None, :] - O[None, :].astype(float) * pin[:, None]) / B
U = Q + 100.0 * (n - 1); NEG = -1e6
def bound(charge):
    best = 1e30; G0 = Gach
    for it in range(10):
        w = np.full((n + 1, n + 1), NEG); core = S / (Q + G0) - 0.002 * R - (inv if charge else 0)
        w[:n, :n] = np.where(legal, core, NEG); w[n, :n] = np.where(start_ok, 0, NEG); w[:n, n] = np.where(end_ok, 0, NEG)
        r, c = linear_sum_assignment(-w); val = w[r, c].sum()
        if val < NEG / 2: return float('nan')
        ub = np.log(Q + G0) - G0 / (Q + G0) + val - Cs / B; best = min(best, ub)
        mk = (r < n) & (c < n); G1 = S[r[mk], c[mk]].sum()
        if abs(G1 - G0) < 1e-6: break
        G0 = G1
    return 100 * np.exp(best) / U
b0, b1 = bound(False), bound(True)
print('%s B0 %.4f B1 %.4f legalArcs/agent %.0f Csmith/B %.4f' % (f.split('/')[-1][:-4], b0, b1, legal.sum() / n, Cs / B))
