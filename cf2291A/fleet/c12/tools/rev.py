#!/usr/bin/env python3
"""rev.py INST OUT_INST [ORDER OUT_ORDER]: reversed instance (O<->pin, S^T, R^T, edges reversed, windows mirrored)."""
import sys
t = open(sys.argv[1]).read().split(); it = iter(t)
N = int(next(it)); L0 = int(next(it)); B = next(it)
rows = [[next(it) for _ in range(4)] for _ in range(N)]
S = [[next(it) for _ in range(N)] for _ in range(N)]
R = [[next(it) for _ in range(N)] for _ in range(N)]
M = int(next(it)); E = [(next(it), next(it)) for _ in range(M)]
W = [(int(next(it)), int(next(it))) for _ in range(N)]
with open(sys.argv[2], 'w') as f:
    f.write("%d %d %s\n" % (N, L0, B))
    for q, o, pi, po in rows: f.write("%s %s %s %s\n" % (q, pi, o, po))   # O' = pin, pin' = O (pout kept: constant-only term changes)
    for j in range(N): f.write(" ".join(S[i][j] for i in range(N)) + "\n")
    for j in range(N): f.write(" ".join(R[i][j] for i in range(N)) + "\n")
    f.write("%d\n" % M)
    for u, v in E: f.write("%s %s\n" % (v, u))
    for l, r in W: f.write("%d %d\n" % (N + 1 - r, N + 1 - l))
if len(sys.argv) > 4:
    o = open(sys.argv[3]).read().split()
    open(sys.argv[4], 'w').write(" ".join(reversed(o)) + "\n")
