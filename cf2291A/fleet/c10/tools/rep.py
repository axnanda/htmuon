#!/usr/bin/env python3
"""rep.py TAG [REF] : report from runs/TAG/res.jsonl; arm REF (default first) is the reference."""
import sys, json, math, os
W = os.path.dirname(os.path.abspath(__file__))
rows = [json.loads(l) for l in open(os.path.join(W, "runs", sys.argv[1], "res.jsonl"))]
names = [k for k in rows[0] if k not in ("inst", "seed")]
ref = sys.argv[2] if len(sys.argv) > 2 else names[0]
def mse(x):
    n = len(x); m = sum(x) / n
    if n < 2: return m, float("nan")
    return m, math.sqrt(sum((v - m) ** 2 for v in x) / (n - 1) / n)
inval = {a: sum(1 for r in rows if r[a][4] == 0) for a in names}
print("tag %s: %d jobs, arms %s, ref %s, invalid %s" % (sys.argv[1], len(rows), names, ref, inval))
fams = sorted(set(r["inst"][:3] for r in rows))
for a in names:
    if a == ref: continue
    out = []
    for fam in fams + ["ALL"]:
        rr = [r for r in rows if (fam == "ALL" or r["inst"][:3] == fam) and r[a][4] and r[ref][4]]
        g = [100 * math.log(r[a][0] / r[ref][0]) for r in rr]
        dG = [100 * (r[a][1] - r[ref][1]) for r in rr]; dE = [-0.2 * (r[a][2] - r[ref][2]) for r in rr]; dC = [-100 * (r[a][3] - r[ref][3]) for r in rr]
        m, s = mse(g)
        out.append("%s n=%d %+.3f±%.3f [lnG %+.3f E %+.3f C %+.3f]" % (fam, len(g), m, s, mse(dG)[0], mse(dE)[0], mse(dC)[0]))
    print("%-8s vs %s: " % (a, ref) + " | ".join(out))
pts = {a: sum(r[a][0] for r in rows) / len(rows) for a in names}
print("mean pts: " + " ".join("%s %.4f" % (a, pts[a]) for a in names))
