#!/usr/bin/env python3
"""Feasible order whose positions follow the time-averaged positions of a dump window.
usage: avg2order.py INSTANCE DUMP ELA ELB OUT   (greedy: deadline first, else smallest average; precedence-safe)"""
import sys, heapq, numpy as np
inst, dump, a, b, out = sys.argv[1], sys.argv[2], float(sys.argv[3]), float(sys.argv[4]), sys.argv[5]
t = open(inst).read().split(); n = int(t[0]); p = 3 + 4 * n + 2 * n * n; m = int(t[p]); p += 1
E = [(int(t[p + 2 * k]) - 1, int(t[p + 2 * k + 1]) - 1) for k in range(m)]; p += 2 * m
lo = [int(t[p + 2 * i]) for i in range(n)]; hi = [int(t[p + 2 * i + 1]) for i in range(n)]
L = [l.split() for l in open(dump)]; el = np.array([float(l[0]) for l in L]); P = np.array([[int(v) for v in l[1:]] for l in L], float)
avg = P[(el >= a) & (el < b)].mean(0)
succ = [[] for _ in range(n)]; indeg = [0] * n
for u, v in E: succ[u].append(v); indeg[v] += 1
avail = [i for i in range(n) if indeg[i] == 0]; order = []; placed = [False] * n
for k in range(1, n + 1):
    cand = [i for i in avail if lo[i] <= k]
    if not cand: cand = avail[:]
    urgent = [i for i in cand if hi[i] <= k + 2]
    x = min(urgent, key=lambda i: (hi[i], avg[i])) if urgent else min(cand, key=lambda i: avg[i])
    avail.remove(x); order.append(x); placed[x] = True
    for v in succ[x]:
        indeg[v] -= 1
        if indeg[v] == 0: avail.append(v)
ok = all(lo[x] <= k + 1 <= hi[x] for k, x in enumerate(order))
open(out, 'w').write(' '.join(str(x + 1) for x in order) + '\n')
r = np.empty(n); r[np.argsort(avg, kind='stable')] = np.arange(n); pos = np.empty(n); pos[order] = np.arange(n)
print('windows ok' if ok else 'WINDOW VIOLATION', 'mean |order pos - avg rank| %.2f' % np.abs(pos - r).mean())
