#!/usr/bin/env python3
import sys, math, collections, os
W = os.path.dirname(os.path.abspath(__file__))
rows = collections.defaultdict(list)
for ln in open(os.path.join(W, "hr_results.txt")):
    x = ln.split()
    if len(x) < 16 or x[5] != "yes": continue
    inst, tl, sd = x[0], float(x[1]), int(x[2])
    C, B, G, E, P = int(x[7]), int(x[9]), float(x[11]), float(x[13]), float(x[15])
    rows[(inst, tl)].append((P, G, E, C, B))
def Qsum(inst):
    t = open(os.path.join(W, "inst", inst + ".txt")).read().split()
    n = int(t[0]); return sum(float(t[3 + 4 * i]) for i in range(n))
types = dict(l.split()[:2:1] and (l.split()[0], l.split()[2]) for l in open(os.path.join(W, "types.txt")))
print("%-8s %-4s %7s | %-34s | %-34s" % ("inst", "type", "P4.75", "60 s: gain [S E C]", "300 s: gain [S E C]"))
agg = collections.defaultdict(list)
for inst in sorted({k[0] for k in rows}):
    Q = Qsum(inst)
    b = rows[(inst, 4.75)]
    if not b: continue
    lb = [100 * math.log(r[0]) for r in b]; sb = [100 * math.log(Q + r[1]) for r in b]
    eb = [-0.2 * r[2] for r in b]; cb = [-100 * r[3] / r[4] for r in b]
    m = lambda v: sum(v) / len(v)
    sdv = math.sqrt(sum((v - m(lb)) ** 2 for v in lb) / max(1, len(lb) - 1))
    out = "%-8s %-4s %7.3f sd%.3f |" % (inst, types.get(inst, "?"), m([r[0] for r in b]), sdv)
    for tl in (60.0, 300.0):
        r = rows.get((inst, tl))
        if not r: out += " %-34s |" % "-"; continue
        r = r[0]
        g = 100 * math.log(r[0]) - m(lb); s = 100 * math.log(Q + r[1]) - m(sb); e = -0.2 * r[2] - m(eb); c = -100 * r[3] / r[4] - m(cb)
        out += " %+.3f [S %+.3f E %+.3f C %+.3f] |" % (g, s, e, c)
        agg[(inst[:3], tl)].append((g, s, e, c)); agg[(inst[:3] + "t" + types.get(inst, "?"), tl)].append((g, s, e, c))
    print(out)
for k in sorted(agg):
    v = agg[k]; n = len(v)
    mm = [sum(x[i] for x in v) / n for i in range(4)]
    print("%-8s TL %5.0f n=%d gain %+.3f [S %+.3f E %+.3f C %+.3f]" % (k[0], k[1], n, *mm))
