#!/usr/bin/env python3
"""AP-patched start order: assignment over legal arcs (inversion-charged weights, G0 given), Karp patching of cycles by best
2-exchange, then a window/precedence-feasible order following the patched path (deadline first, else path rank).
usage: apstart.py INSTANCE G0 OUT"""
import sys, numpy as np, runpy
from scipy.optimize import linear_sum_assignment
f, G0, out = sys.argv[1], float(sys.argv[2]), sys.argv[3]
sys.argv = ['apbound.py', f, str(G0)]
ns = {}
src = open('apbound.py').read().split("U = Q + 100.0")[0]          # reuse parsing / closure / legality code
exec(src, ns)
n, S, R, legal, start_ok, end_ok, inv, Q = ns['n'], ns['S'], ns['R'], ns['legal'], ns['start_ok'], ns['end_ok'], ns['inv'], ns['Q']
lo, hi, reach, succ = ns['lo'], ns['hi'], ns['reach'], ns['succ']
NEG = -1e6; w = np.full((n + 1, n + 1), NEG); core = S / (Q + G0) - 0.002 * R - inv
w[:n, :n] = np.where(legal, core, NEG); w[n, :n] = np.where(start_ok, 0, NEG); w[:n, n] = np.where(end_ok, 0, NEG)
wq = np.where(w > NEG / 2, w, -1.0)            # for patching, allow illegal arcs at a penalty (repair fixes legality)
r, c = linear_sum_assignment(-w); nxt = np.empty(n + 1, int); nxt[r] = c
def cycles(nxt):
    seen = np.zeros(n + 1, bool); cyc = []
    for s in range(n + 1):
        if seen[s]: continue
        cur = []; x = s
        while not seen[x]: seen[x] = True; cur.append(x); x = nxt[x]
        cyc.append(cur)
    return cyc
cyc = cycles(nxt)
while len(cyc) > 1:
    cyc.sort(key=len); A = np.array(cyc[0]); best = None
    others = np.array([x for cc in cyc[1:] for x in cc])
    for a in A:                                  # replace a->nxt[a], b->nxt[b] by a->nxt[b], b->nxt[a]
        gain = wq[a, nxt[others]] + wq[others, nxt[a]] - wq[a, nxt[a]] - wq[others, nxt[others]]
        k = int(np.argmax(gain))
        if best is None or gain[k] > best[0]: best = (gain[k], a, others[k])
    _, a, b = best; nxt[a], nxt[b] = nxt[b], nxt[a]; cyc = cycles(nxt)
path = []; x = nxt[n]
while x != n: path.append(x); x = nxt[x]
# cut the patched path into chains at the weakest 30% arcs and order the chains by Smith block ratio (sum O / sum pin)
O = ns['O']; pin = ns['pin']
arcw = np.array([core[path[k], path[k + 1]] for k in range(n - 1)])
cut = set(np.argsort(arcw)[:int(0.3 * (n - 1))].tolist()); chains = [[path[0]]]
for k in range(n - 1):
    if k in cut: chains.append([])
    chains[-1].append(path[k + 1])
chains.sort(key=lambda ch: sum(int(O[x]) for x in ch) / max(1, sum(int(pin[x]) for x in ch)))
path = [x for ch in chains for x in ch]
rank = np.empty(n); rank[path] = np.arange(n)
indeg = np.zeros(n, int)
for u in range(n):
    for v in succ[u]: indeg[v] += 1
avail = [i for i in range(n) if indeg[i] == 0]; order = []
for k in range(1, n + 1):
    cand = [i for i in avail if lo[i] <= k] or avail[:]
    urg = [i for i in cand if hi[i] <= k + 2]
    x = min(urg, key=lambda i: (hi[i], rank[i])) if urg else min(cand, key=lambda i: rank[i])
    avail.remove(x); order.append(x)
    for v in succ[x]:
        indeg[v] -= 1
        if indeg[v] == 0: avail.append(v)
pos = np.empty(n); pos[order] = np.arange(n)
open(out, 'w').write(' '.join(str(x + 1) for x in order) + '\n')
print('cycles patched; mean |pos - path rank| %.1f' % np.abs(pos - rank).mean())
