#!/usr/bin/env python3
# variant_inst.py IN OUT mode : mode=costonly (S=R=0) | nocost (B*=1000) | norisk (R=0) | nogain(S=0)
import sys
IN, OUT, mode = sys.argv[1:4]
tok = open(IN).read().split()
n = int(tok[0]); i = 3
hdr = tok[:3]
if mode == 'nocost': hdr[2] = str(int(hdr[2]) * 1000)
agents = tok[3:3 + 4 * n]; i = 3 + 4 * n
S = tok[i:i + n * n]; i += n * n
R = tok[i:i + n * n]; i += n * n
rest = tok[i:]
if mode in ('costonly', 'nogain'): S = ['0'] * (n * n)
if mode in ('costonly', 'norisk'): R = ['0'] * (n * n)
with open(OUT, 'w') as f:
    f.write(' '.join(hdr) + '\n')
    for k in range(n): f.write(' '.join(agents[4 * k:4 * k + 4]) + '\n')
    for k in range(n): f.write(' '.join(S[k * n:(k + 1) * n]) + '\n')
    for k in range(n): f.write(' '.join(R[k * n:(k + 1) * n]) + '\n')
    m = int(rest[0]); f.write(rest[0] + '\n')
    for k in range(m): f.write(rest[1 + 2 * k] + ' ' + rest[2 + 2 * k] + '\n')
    off = 1 + 2 * m
    for k in range(n): f.write(rest[off + 2 * k] + ' ' + rest[off + 2 * k + 1] + '\n')
