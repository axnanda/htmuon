#!/usr/bin/env python3
# whatif.py IN OUTDIR : writes IN variants: _noP (M=0), _fullW (all windows [1,N]), _free (both), _bigB (B*1000)
import sys, os
src, od = sys.argv[1], sys.argv[2]
tok = open(src).read().split()
n = int(tok[0]); L0 = tok[1]; B = int(tok[2])
i = 3
agents = tok[i:i + 4 * n]; i += 4 * n
S = tok[i:i + n * n]; i += n * n
R = tok[i:i + n * n]; i += n * n
m = int(tok[i]); i += 1
E = tok[i:i + 2 * m]; i += 2 * m
W = tok[i:i + 2 * n]; i += 2 * n
base = os.path.join(od, os.path.basename(src)[:-4])
def write(name, B_, E_, W_):
    with open(base + name + ".txt", "w") as f:
        f.write("%d %s %d\n" % (n, L0, B_))
        for k in range(n): f.write(" ".join(agents[4 * k:4 * k + 4]) + "\n")
        for k in range(n): f.write(" ".join(S[k * n:(k + 1) * n]) + "\n")
        for k in range(n): f.write(" ".join(R[k * n:(k + 1) * n]) + "\n")
        f.write("%d\n" % (len(E_) // 2))
        for k in range(len(E_) // 2): f.write("%s %s\n" % (E_[2 * k], E_[2 * k + 1]))
        for k in range(n): f.write("%s %s\n" % (W_[2 * k], W_[2 * k + 1]))
fullW = []
for k in range(n): fullW += ["1", str(n)]
write("_noP", B, [], W)
write("_fullW", B, E, fullW)
write("_free", B, [], fullW)
write("_bigB", B * 1000, E, W)
