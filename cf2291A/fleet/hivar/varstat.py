#!/usr/bin/env python3
"""varstat.py RES.txt... : per (bin, instance) group: n, mean points, sd (abs and % of mean), min, max; tags BIN_INST_SEED"""
import sys, math, collections
g = collections.defaultdict(list)
for fn in sys.argv[1:]:
    for l in open(fn):
        t = l.split()
        if len(t) < 2: continue
        tag, pts = t[0], float(t[1])
        k = tag.rsplit('_', 1)[0]
        g[k].append(pts)
def st(v):
    n = len(v); m = sum(v) / n; sd = (sum((x - m) ** 2 for x in v) / max(1, n - 1)) ** .5
    return n, m, sd
print(f"{'group':22s} {'n':>3s} {'mean':>9s} {'sd':>7s} {'sd%':>6s} {'min':>8s} {'max':>8s} {'max-mean%':>9s}")
for k in sorted(g, key=lambda k: (k.split('_', 1)[1], k)):
    v = g[k]; n, m, sd = st(v)
    print(f"{k:22s} {n:3d} {m:9.4f} {sd:7.4f} {100*sd/m:6.3f} {min(v):8.4f} {max(v):8.4f} {100*(max(v)-m)/m:9.3f}")
