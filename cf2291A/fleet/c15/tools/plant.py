#!/usr/bin/env python3
"""plant.py INST ORDER OUT [seed]: same instance (Q,O,pin,pout,S,R,L0,B) but precedence pairs and windows regenerated
with the pv3 recipe (pairs mode span 1.0, same M; 80% full windows, u2 extents w=0.1N) along ORDER instead of the hidden
order. ORDER is then feasible for OUT (precedence and windows), so OUT has a known good solution."""
import sys, numpy as np
src, ordf, out = sys.argv[1:4]; seed = int(sys.argv[4]) if len(sys.argv) > 4 else 1
t = open(src).read().split(); n = int(t[0]); it = 3 + 4*n + 2*n*n
m = int(t[it]); oldW = t[it+1+2*m:it+1+2*m+2*n]
full_frac = np.mean([(oldW[2*i] == '1' and oldW[2*i+1] == str(n)) for i in range(n)])
hp = np.array(open(ordf).read().split(), dtype=int) - 1
assert len(hp) == n and len(set(hp.tolist())) == n
rng = np.random.default_rng(seed*7919 + n)
pos = np.empty(n, int); pos[hp] = np.arange(n)
E = set(); tries = 0
while len(E) < m and tries < m*50:
    tries += 1; x = int(rng.integers(0, n)); d = int(rng.integers(1, n+1)); y = x + d
    if y < n: E.add((int(hp[x]), int(hp[y])))
w = 0.1*n
l = np.ones(n, int); r = np.full(n, n)
isfull = rng.uniform(0, 1, n) < full_frac
for i in range(n):
    if not isfull[i]:
        l[i] = max(1, pos[i]+1-int(rng.uniform(0, w+1))); r[i] = min(n, pos[i]+1+int(rng.uniform(0, w+1)))
with open(out, 'w') as f:
    f.write(' '.join(t[:3]) + '\n')
    for i in range(n): f.write(' '.join(t[3+4*i:7+4*i]) + '\n')
    b = 3 + 4*n
    for i in range(2*n): f.write(' '.join(t[b+n*i:b+n*i+n]) + '\n')
    f.write('%d\n' % len(E))
    for u, v in sorted(E): f.write('%d %d\n' % (u+1, v+1))
    for i in range(n): f.write('%d %d\n' % (l[i], r[i]))
print(out, 'M', len(E), 'full', np.mean((l == 1) & (r == n)))
