#!/usr/bin/env python3
# rooms.py INST OUT_A OUT_B : compare room membership (segments between pinned agents l=r) of two solutions
import sys
tok = open(sys.argv[1]).read().split(); n = int(tok[0])
i = 3 + 4 * n + 2 * n * n; m = int(tok[i]); i += 1 + 2 * m
lo = [int(tok[i + 2 * k]) for k in range(n)]; hi = [int(tok[i + 2 * k + 1]) for k in range(n)]
pins = sorted(lo[k] for k in range(n) if lo[k] == hi[k])
def room(pos):
    r = 0
    for P in pins:
        if pos > P: r += 1
    return r
A = [int(x) - 1 for x in open(sys.argv[2]).read().split()]; B = [int(x) - 1 for x in open(sys.argv[3]).read().split()]
pa = {a: k + 1 for k, a in enumerate(A)}; pb = {a: k + 1 for k, a in enumerate(B)}
same = sum(1 for a in range(n) if lo[a] != hi[a] and room(pa[a]) == room(pb[a])); tot = sum(1 for a in range(n) if lo[a] != hi[a])
ea = set(zip(A[:-1], A[1:])); eb = set(zip(B[:-1], B[1:]))
print(f"pins {len(pins)}; agents in same room {same}/{tot} = {same/tot:.3f}; shared edges {len(ea&eb)}/{n-1} = {len(ea&eb)/(n-1):.3f}")
