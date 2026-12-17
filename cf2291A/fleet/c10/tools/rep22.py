#!/usr/bin/env python3
"""rep22.py TAG : 2+2 report (arms base,cand,base2,cand2), per family and ALL; also floors."""
import sys, json, math, os
W = os.path.dirname(os.path.abspath(__file__))
rows = [json.loads(l) for l in open(os.path.join(W, "runs", sys.argv[1], "res.jsonl"))]
def mse(x):
    n = len(x); m = sum(x) / n
    return (m, math.sqrt(sum((v - m) ** 2 for v in x) / (n - 1) / n)) if n > 1 else (m, float("nan"))
inv = {a: sum(1 for r in rows if r[a][4] == 0) for a in ("base", "cand", "base2", "cand2")}
print("tag %s: %d jobs, invalid %s" % (sys.argv[1], len(rows), inv))
for fam in sorted(set(r["inst"][:3] for r in rows)) + ["ALL"]:
    rr = [r for r in rows if (fam == "ALL" or r["inst"][:3] == fam) and all(r[a][4] for a in ("base", "cand", "base2", "cand2"))]
    L = lambda r, a: 100 * math.log(r[a][0])
    g1 = [L(r, "cand") - L(r, "base") for r in rr]
    g22 = [(L(r, "cand") + L(r, "cand2") - L(r, "base") - L(r, "base2")) / 2 for r in rr]
    fb = [L(r, "base2") - L(r, "base") for r in rr]; fc = [L(r, "cand2") - L(r, "cand") for r in rr]
    comp = lambda k, s: mse([s * ((r["cand"][k] + r["cand2"][k]) - (r["base"][k] + r["base2"][k])) / 2 for r in rr])[0]
    print("%-4s n=%3d cand-base %+.3f±%.3f | 2+2 %+.3f±%.3f [lnG %+.3f E %+.3f C %+.3f] | floors %+.3f±%.3f %+.3f±%.3f | wins %d/%d" % (
        fam, len(rr), *mse(g1), *mse(g22), comp(1, 100), comp(2, -0.2), comp(3, -100), *mse(fb), *mse(fc), sum(1 for x in g22 if x > 0), len(rr)))
