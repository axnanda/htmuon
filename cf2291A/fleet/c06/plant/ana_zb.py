#!/usr/bin/env python3
"""ana_zb.py: zero-build experiment. (a) planted p10/p23: hard 4.75 s / soft@17M iterations (soft share 0.4) / hard 95 s vs pi*;
(b) natural p10/p23 s1-s4: soft and hard@95 vs hard@4.75 (same file and seed), 100 ln ratio; (c) natural: spread over
8 seeds at 4.75 s (sd of 100 ln P, best - mean)."""
import math, collections, os
D = '/tmp/claude-0/s/223411086695/scratchpad/c06'
pi = {l.split()[0]: float(l.split()[2]) for l in open(D + '/plant/pistar.log') if len(l.split()) >= 3}
R = collections.defaultdict(dict); T = collections.defaultdict(list)
for l in open(D + '/zb/res.txt'):
    x = l.split()
    if len(x) < 5: continue
    kind, tag, sd, p, wall = x[0], x[1], int(x[2]), float(x[3]), float(x[4])
    R[(tag, sd)][kind] = p; T[kind].append(wall)
# planted hard 4.75 from Task A
for l in open(D + '/plant/res475.txt'):
    x = l.split()
    if '_k' in x[0]: R[('P_' + x[0], int(x[2]))].setdefault('h475', float(x[3]))
def ms(v):
    n = len(v); m = sum(v) / n
    return m, (math.sqrt(sum((a - m) ** 2 for a in v) / (n - 1) / n) if n > 1 else float('nan'))
print("wall s per run:", {k: round(sum(v) / len(v), 1) for k, v in T.items()})
print("(a) planted, 100 ln(P/P(pi*)), 2 plantings x 2 seeds")
for b in ('p10_s1', 'p23_s1'):
    out = "  %s" % b
    for kind in ('h475', 'soft', 'h95'):
        v = [100 * math.log(d[kind] / pi[b]) for (tag, sd), d in R.items() if tag.startswith('P_' + b) and kind in d and d[kind] > 0]
        if v: m, s = ms(v); out += "  %s %+.3f ± %.3f (n%d)" % (kind, m, s, len(v))
    print(out)
print("(b) natural, 100 ln(X / hard 4.75 s), same file and seed")
for fam in ('p10', 'p23', 'all'):
    out = "  %s" % fam
    for kind in ('soft', 'h95'):
        v = [100 * math.log(d[kind] / d['h475']) for (tag, sd), d in R.items() if tag.startswith('N_') and (fam == 'all' or tag[2:5] == fam)
             and kind in d and 'h475' in d and d[kind] > 0 and d['h475'] > 0]
        if v: m, s = ms(v); out += "  %s %+.3f ± %.3f (n%d)" % (kind, m, s, len(v))
    print(out)
print("(c) natural, 8 seeds at 4.75 s: sd of 100 ln P, best - mean (%)")
agg = collections.defaultdict(list)
for f in sorted({tag for (tag, sd) in R if tag.startswith('N_')}):
    v = [100 * math.log(R[(f, sd)]['h475']) for sd in range(1, 9) if 'h475' in R.get((f, sd), {}) and R[(f, sd)]['h475'] > 0]
    if len(v) < 2: continue
    m = sum(v) / len(v); sd = math.sqrt(sum((a - m) ** 2 for a in v) / (len(v) - 1))
    print("  %s n=%d mean pts %.3f sd %.3f %% best-mean %.3f %%" % (f[2:], len(v), math.exp(m / 100), sd, max(v) - m))
    agg[f[2:5]].append((sd, max(v) - m))
for k, v in agg.items():
    print("  %s average: sd %.3f %%, best-mean %.3f %%" % (k, sum(a for a, b in v) / len(v), sum(b for a, b in v) / len(v)))
