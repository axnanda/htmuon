#!/usr/bin/env python3
"""repair.py INST RELAXED_ORDER OUT: list-schedule a feasible order (precedence + windows) that follows RELAXED_ORDER
as closely as deadlines allow (pick the earliest relaxed-order agent whose choice keeps every deadline count satisfiable)."""
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-0/s/487886871918/scratchpad/c15')
from ev import load, score
d = load(sys.argv[1]); n = d['n']
rel = np.array(open(sys.argv[2]).read().split(), dtype=int) - 1
rpos = np.empty(n, int); rpos[rel] = np.arange(n)
lo = d['W'][:,0].copy(); hi = d['W'][:,1].copy()
succ = [[] for _ in range(n)]; pred = [[] for _ in range(n)]
for u, v in d['E']: succ[u].append(v); pred[v].append(u)
# topological order and bound propagation (as the solver does, without the |anc| terms: enough for feasibility here)
deg = [len(pred[i]) for i in range(n)]; topo = [i for i in range(n) if deg[i] == 0]
for t in topo:
    for v in succ[t]:
        deg[v] -= 1
        if deg[v] == 0: topo.append(v)
for v in topo:
    for u in pred[v]: lo[v] = max(lo[v], lo[u] + 1)
for u in reversed(topo):
    for v in succ[u]: hi[u] = min(hi[u], hi[v] - 1)
placed = np.zeros(n, bool); npred = np.array([len(pred[i]) for i in range(n)]); out = []
for k in range(1, n + 1):
    cand = [i for i in range(n) if not placed[i] and npred[i] == 0 and lo[i] <= k]
    if not cand: cand = [i for i in range(n) if not placed[i] and npred[i] == 0]
    rem_hi = np.sort(hi[~placed])
    def safe(x):
        # deadlines after removing x: the j-th smallest deadline (0-based) must be >= k+1+j
        h = rem_hi.tolist(); h.remove(hi[x])
        return all(h[j] >= k + 1 + j for j in range(len(h)))
    urgent = [i for i in cand if hi[i] <= k]
    if urgent: x = min(urgent, key=lambda i: hi[i])
    else:
        x = None
        for i in sorted(cand, key=lambda i: rpos[i]):
            if safe(i): x = i; break
        if x is None: x = min(cand, key=lambda i: hi[i])
    placed[x] = True; out.append(x)
    for v in succ[x]: npred[v] -= 1
o = np.array(out); s = score(d, o)
open(sys.argv[3], 'w').write(' '.join(str(x + 1) for x in o) + '\n')
print('repaired: ln %.5f valid %s  lnQG %.5f C/B %.5f 0.002E %.5f' % (s['ln'], s['ok'], s['lnQG'], s['cb'], s['er']))
