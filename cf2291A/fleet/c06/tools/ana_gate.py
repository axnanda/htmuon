#!/usr/bin/env python3
"""ana_gate.py TSV LABEL=cand:base[+cand2:base2] ... : per family (06/19 split by community type) paired gains.
Each LABEL averages its pairs within a job (simultaneous arms), then mean ± se over jobs; per-instance means listed.
Also prints invalid counts and max user CPU per arm."""
import sys, math, collections
t = {l.split()[0]: l.split()[2] for l in open('/tmp/claude-0/s/223411086695/scratchpad/c06/types.txt')}
rows = collections.defaultdict(dict)
for l in open(sys.argv[1]):
    x = l.rstrip('\n').split('\t')
    if len(x) < 10: continue
    rows[(x[0], int(x[1]))][x[2]] = (float(x[3]), float(x[8]))
specs = []
for s in sys.argv[2:]:
    lab, pr = s.split('=', 1)
    specs.append((lab, [tuple(p.split(':')) for p in pr.split('+')]))
def ms(v):
    n = len(v); m = sum(v) / n
    return m, (math.sqrt(sum((a - m) ** 2 for a in v) / (n - 1) / n) if n > 1 else float('nan'))
G = collections.defaultdict(lambda: collections.defaultdict(list)); I = collections.defaultdict(lambda: collections.defaultdict(list))
inval = collections.Counter(); umax = collections.Counter()
for (inst, sd), d in rows.items():
    for a, (p, u) in d.items():
        inval[a] += p <= 0; umax[a] = max(umax[a], u)
    fam = inst[:3]; ty = t.get(inst[:-4], '')
    keys = [fam] + ([fam + ('W' if ty == '1' else 'A')] if ty else []) + ['ALL']
    for lab, prs in specs:
        if not all(c in d and b in d and d[c][0] > 0 and d[b][0] > 0 for c, b in prs): continue
        g = sum(100 * math.log(d[c][0] / d[b][0]) for c, b in prs) / len(prs)
        for k in keys: G[k][lab].append(g)
        I[inst][lab].append(g)
labs = [l for l, _ in specs]
print("%-6s %4s  " % ("set", "jobs") + "  ".join("%-20s" % l for l in labs))
for k in sorted(G, key=lambda s: (s == 'ALL', s)):
    n = len(G[k][labs[0]])
    print("%-6s %4d  " % (k, n) + "  ".join("%+.3f ± %.3f (%+.1f)" % (ms(G[k][l]) + (ms(G[k][l])[0] / ms(G[k][l])[1] if ms(G[k][l])[1] > 0 else 0,)) if len(G[k][l]) > 1 else "%-20s" % "-" for l in labs))
print("per instance (mean over seeds):")
for inst in sorted(I):
    print("  %-12s %s %s" % (inst, t.get(inst[:-4], ' '), "  ".join("%s %+.3f" % (l, sum(I[inst][l]) / len(I[inst][l])) for l in labs if I[inst][l])))
print("invalid:", dict(inval), " max user CPU:", {a: round(v, 2) for a, v in umax.items()})
