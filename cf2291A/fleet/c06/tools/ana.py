#!/usr/bin/env python3
"""ana.py TAG.tsv [BASEARM] [--by fam|inst] : paired gains 100 ln(arm/base) per family and total, with se;
also decomposes the log-gain into terms: dlnQG (pairing S), -dE*0.002*100 (risk), -dCost/B*100 (cost)."""
import sys, math, collections
f = sys.argv[1]; base = sys.argv[2] if len(sys.argv) > 2 and not sys.argv[2].startswith("--") else None
by = "fam"
if "--by" in sys.argv: by = sys.argv[sys.argv.index("--by") + 1]
rows = collections.defaultdict(dict)
order = []
for ln in open(f):
    x = ln.rstrip("\n").split("\t")
    if len(x) < 11: continue
    inst, sd, arm, pts, G, E, C, B, user, wall, rc = x
    rows[(inst, int(sd))][arm] = (float(pts), float(G), float(E), int(C), int(B), float(user))
    if arm not in order: order.append(arm)
if base is None: base = order[0]
# need Q for decomposition: ln(Q+G) - C/B - 0.002E ; points = 100 (Q+G)/U exp(...) -> ln(Q+G) = ln(pts/100) + C/B + 0.002E + lnU
def ms(v):
    n = len(v)
    if n == 0: return float('nan'), float('nan')
    m = sum(v) / n
    if n < 2: return m, float('nan')
    return m, math.sqrt(sum((x - m) ** 2 for x in v) / (n - 1) / n)
def key(inst):
    return inst[:3] if by == "fam" else inst
for arm in order:
    if arm == base: continue
    grp = collections.defaultdict(lambda: collections.defaultdict(list))
    inval = 0
    for (inst, sd), d in rows.items():
        if arm not in d or base not in d: continue
        a, b = d[arm], d[base]
        if a[0] <= 0: inval += 1; continue
        if b[0] <= 0: continue
        g = 100 * math.log(a[0] / b[0])
        dE = -0.2 * (a[2] - b[2]); dC = -100 * (a[3] - b[3]) / a[4]
        dS = g - dE - dC
        for k in (key(inst), "TOTAL"):
            grp[k]["g"].append(g); grp[k]["S"].append(dS); grp[k]["E"].append(dE); grp[k]["C"].append(dC)
            grp[k]["pa"].append(a[0]); grp[k]["pb"].append(b[0]); grp[k]["u"].append(a[5])
    print("== %s vs %s  (invalid %d)" % (arm, base, inval))
    for k in sorted(grp, key=lambda s: (s == "TOTAL", s)):
        G = grp[k]
        m, s = ms(G["g"]); mS, sS = ms(G["S"]); mE, sE = ms(G["E"]); mC, sC = ms(G["C"])
        print("  %-14s n=%3d gain %+.3f ± %.3f  [S %+.3f ± %.3f  E %+.3f ± %.3f  C %+.3f ± %.3f]  pts %.3f->%.3f  maxu %.2f" % (
            k, len(G["g"]), m, s, mS, sS, mE, sE, mC, sC, sum(G["pb"]) / len(G["pb"]), sum(G["pa"]) / len(G["pa"]), max(G["u"])))
