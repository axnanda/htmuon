#!/usr/bin/env python3
# summ.py TAG... : one line per non-reference arm: tag arm n mean se (ALL), p10, p23
import sys, json, math, os
W = os.path.dirname(os.path.abspath(__file__))
def mse(x):
    n = len(x); m = sum(x) / n
    return (m, math.sqrt(sum((v - m) ** 2 for v in x) / (n - 1) / n)) if n > 1 else (m, float("nan"))
for tag in sys.argv[1:]:
    p = os.path.join(W, "runs", tag, "res.jsonl")
    if not os.path.exists(p): continue
    rows = [json.loads(l) for l in open(p)]
    names = [k for k in rows[0] if k not in ("inst", "seed")]
    for a in names[1:]:
        out = []
        for fam in ("ALL", "p10", "p23"):
            g = [100 * math.log(r[a][0] / r[names[0]][0]) for r in rows if (fam == "ALL" or r["inst"][:3] == fam) and r[a][4] and r[names[0]][4]]
            m, s = mse(g); out.append("%+.3f ± %.3f" % (m, s))
        print("| %s | %s | %d | %s | %s | %s |" % (tag, a, len(rows), out[0], out[1], out[2]))
