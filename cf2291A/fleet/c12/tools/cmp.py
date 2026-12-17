#!/usr/bin/env python3
"""cmp.py ORD_A ORD_B: shared edges, position displacement, and where they differ."""
import sys
a = [int(x) for x in open(sys.argv[1]).read().split()]
b = [int(x) for x in open(sys.argv[2]).read().split()]
n = len(a)
ea = set(zip(a, a[1:])); eb = set(zip(b, b[1:]))
pa = {x: i for i, x in enumerate(a)}; pb = {x: i for i, x in enumerate(b)}
d = [abs(pa[x] - pb[x]) for x in a]
diffpos = [i for i in range(n) if a[i] != b[i]]
# segments of difference
segs = []
i = 0
while i < n:
    if a[i] != b[i]:
        j = i
        while j < n and set(a[i:j + 1]) != set(b[i:j + 1]): j += 1
        segs.append((i, j)); i = j + 1
    else: i += 1
L = [j - i + 1 for i, j in segs]
print("n %d shared edges %d/%d (%.1f%%) mean |dpos| %.2f max %d  differing positions %d  blocks(same set) %d  block len max %d mean %.1f" % (
    n, len(ea & eb), n - 1, 100 * len(ea & eb) / (n - 1), sum(d) / n, max(d), len(diffpos), len(segs), max(L) if L else 0, sum(L) / len(L) if L else 0))
