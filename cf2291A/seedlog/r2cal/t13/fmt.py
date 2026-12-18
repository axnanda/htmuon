#!/usr/bin/env python3
# fmt.py IN OUT MODE [seed] : rewrite S and R of an instance with a value format that stresses exactness.
# int: S integers (no '.'), R 3 dec | d1: S,R 1 decimal | d2: 2 decimals | ext: 15% S=100, 15% S=0.001, 10% R=1, 10% R=0.001
# tie: S multiples of 5, R multiples of .05 | cancel: R = round(S/100 +- 0.002) (S-R near-cancel) | crlf: CRLF + tabs, same values
# zero: 30% S=0 and R=0 pairs | rq: R in {0,1} only
import sys, numpy as np
inp, out, mode = sys.argv[1], sys.argv[2], sys.argv[3]; rng = np.random.default_rng(int(sys.argv[4]) if len(sys.argv) > 4 else 5)
t = open(inp).read().split(); n = int(t[0]); hdr = t[:3]; agents = t[3:3 + 4 * n]; k = 3 + 4 * n
S = np.array(t[k:k + n * n], dtype=float).reshape(n, n); R = np.array(t[k + n * n:k + 2 * n * n], dtype=float).reshape(n, n); rest = t[k + 2 * n * n:]
dS, dR = 3, 3
if mode == 'int': S = np.round(S); dS = 0
elif mode == 'd1': S = np.round(S, 1); R = np.round(R, 1); dS = dR = 1
elif mode == 'd2': S = np.round(S, 2); R = np.round(R, 2); dS = dR = 2
elif mode == 'ext':
    u = rng.uniform(size=(n, n)); S = np.where(u < .15, 100.0, np.where(u < .30, 0.001, S))
    v = rng.uniform(size=(n, n)); R = np.where(v < .10, 1.0, np.where(v < .20, 0.001, R))
elif mode == 'tie': S = np.round(S / 5) * 5; R = np.round(R / .05) * .05; dS = 0; dR = 2
elif mode == 'cancel': R = np.clip(np.round(S / 100 + rng.uniform(-.002, .002, (n, n)), 3), 0, 1)
elif mode == 'zero': z = rng.uniform(size=(n, n)) < .3; S = np.where(z, 0.0, S); R = np.where(z, 0.0, R)
elif mode == 'rq': R = (R > 0.5).astype(float); dR = 0
elif mode == 'crlf': pass
np.fill_diagonal(S, 0); np.fill_diagonal(R, 0)
def f(x, d): return ('%d' % round(x)) if d == 0 else ('%.*f' % (d, x))
nl = '\r\n' if mode == 'crlf' else '\n'; sp = '\t' if mode == 'crlf' else ' '
with open(out, 'w', newline='') as o:
    o.write(' '.join(hdr) + nl)
    for i in range(n): o.write(sp.join(agents[4 * i:4 * i + 4]) + nl)
    for i in range(n): o.write(sp.join(f(x, dS) for x in S[i]) + nl)
    for i in range(n): o.write(sp.join(f(x, dR) for x in R[i]) + nl)
    m = int(rest[0]); o.write(rest[0] + nl)
    for i in range(m): o.write(rest[1 + 2 * i] + sp + rest[2 + 2 * i] + nl)
    w = rest[1 + 2 * m:]
    for i in range(n): o.write(w[2 * i] + sp + w[2 * i + 1] + nl)
