#!/usr/bin/env python3
"""mkplant.py UNC_INST ORDER OUT SEED : windows/pins/precedence with p03 statistics planted around ORDER (1-based agent ids)"""
import sys, numpy as np
unc, ordf, out, seed = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
t = open(unc).read().split('\n'); n = int(t[0].split()[0])
order = np.array([int(x) - 1 for x in open(ordf).read().split()]); assert len(order) == n
pos = np.empty(n, int); pos[order] = np.arange(n)
rng = np.random.default_rng(seed)
w = 0.1 * n
isfull = rng.uniform(0, 1, n) < 0.25
nonfull = np.flatnonzero(~isfull)
npin = int(round(0.0333 * n))
pinned = set(rng.choice(nonfull, size=npin, replace=False).tolist())
lo = np.ones(n, int); hi = np.full(n, n)
for i in range(n):
    if not isfull[i]:
        if i in pinned: lo[i] = hi[i] = pos[i] + 1
        else:
            lo[i] = max(1, pos[i] + 1 - int(rng.uniform(0, w + 1))); hi[i] = min(n, pos[i] + 1 + int(rng.uniform(0, w + 1)))
E = set(); M = 469 if n == 500 else int(round(469 / 500 * n)); tries = 0
while len(E) < M and tries < M * 50:
    tries += 1; x = int(rng.integers(0, n)); d = int(rng.integers(1, n + 1)); y = x + d
    if y < n: E.add((int(order[x]), int(order[y])))
with open(out, 'w') as f:
    f.write('\n'.join(t[:1 + 3 * n]) + '\n')
    f.write('%d\n' % len(E))
    for u, v in sorted(E): f.write('%d %d\n' % (u + 1, v + 1))
    for i in range(n): f.write('%d %d\n' % (lo[i], hi[i]))
print(out, 'full', isfull.sum(), 'pinned', len(pinned), 'M', len(E), 'mean nonfull width', np.mean((hi - lo + 1)[~isfull]))
