#!/usr/bin/env python3
"""headroom.py RES.tsv : gain per instance of TL tags vs T4.75 with term decomposition (S, risk, cost)"""
import sys, math, collections
rows = [l.rstrip("\n").split("\t") for l in open(sys.argv[1]) if l.strip()]
Qs = {}
def qsum(inst):
    if inst not in Qs:
        t = open("/tmp/claude-0/s/498143886067/scratchpad/inst/" + inst).read().split()
        n = int(t[0]); Qs[inst] = sum(float(t[3 + 4 * i]) for i in range(n))
    return Qs[inst]
d = collections.defaultdict(dict)
for tag, inst, seed, pts, c, b, g, r, user, wall, rc in rows:
    d[inst][tag] = (float(pts), int(c), int(b), float(g), float(r))
tags = sorted({t for v in d.values() for t in v if t != "T4.75"}, key=lambda s: float(s[1:]))
print("%-12s %8s  " % ("inst", "pts4.75") + "  ".join("%-34s" % ("%s: gain (S, risk, cost)" % t) for t in tags))
for inst in sorted(d):
    if "T4.75" not in d[inst]: continue
    p0, c0, b0, g0, r0 = d[inst]["T4.75"]; q = qsum(inst)
    s = "%-12s %8.3f  " % (inst, p0)
    for t in tags:
        if t not in d[inst]: s += "%-34s  " % "-"; continue
        p, c, b, g, r = d[inst][t]
        tot = 100 * math.log(p / p0); sg = 100 * (math.log(q + g) - math.log(q + g0)); rk = -0.2 * (r - r0); co = -100 * (c - c0) / b
        s += "%+.3f (%+.3f %+.3f %+.3f)        " % (tot, sg, rk, co)
    print(s)
