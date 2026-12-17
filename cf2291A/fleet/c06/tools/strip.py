#!/usr/bin/env python3
"""strip.py IN OUT [nowin] [noprec] [budget=X]: drop windows and/or precedence (and optionally scale B)."""
import sys
t = open(sys.argv[1]).read().split(); it = iter(t)
N = int(next(it)); L0 = next(it); B = int(next(it))
flags = sys.argv[3:]
for f in flags:
    if f.startswith("budget="): B = int(B * float(f[7:]))
agents = [[next(it) for _ in range(4)] for _ in range(N)]
S = [next(it) for _ in range(N * N)]; R = [next(it) for _ in range(N * N)]
M = int(next(it)); E = [(next(it), next(it)) for _ in range(M)]
W = [(next(it), next(it)) for _ in range(N)]
if "nowin" in flags: W = [("1", str(N))] * N
if "noprec" in flags: E = []
with open(sys.argv[2], "w") as f:
    f.write("%d %s %d\n" % (N, L0, B))
    for a in agents: f.write(" ".join(a) + "\n")
    for i in range(N): f.write(" ".join(S[i * N:(i + 1) * N]) + "\n")
    for i in range(N): f.write(" ".join(R[i * N:(i + 1) * N]) + "\n")
    f.write("%d\n" % len(E))
    for u, v in E: f.write("%s %s\n" % (u, v))
    for l, r in W: f.write("%s %s\n" % (l, r))
