#!/usr/bin/env python3
"""ana4.py TSV: ref.py-style report for arms base/cand/base2/cand2, by family x type and total."""
import sys, math, collections
t = {l.split()[0]: l.split()[2] for l in open('/tmp/claude-0/s/223411086695/scratchpad/c06/types.txt')}
rows = collections.defaultdict(dict)
for l in open(sys.argv[1]):
    x = l.rstrip('\n').split('\t')
    rows[(x[0], x[1])][x[2]] = (float(x[3]), float(x[8]))
def ms(v):
    n = len(v); m = sum(v) / n
    return m, (math.sqrt(sum((a - m) ** 2 for a in v) / (n - 1) / n) if n > 1 else float('nan'))
G = collections.defaultdict(lambda: collections.defaultdict(list))
inval = collections.Counter(); umax = collections.Counter()
for (inst, sd), d in rows.items():
    if len(d) < 4: continue
    for a, (p, u) in d.items():
        inval[a] += p <= 0; umax[a] = max(umax[a], u)
    p = {a: d[a][0] for a in d}
    if min(p.values()) <= 0: continue
    L = {a: 100 * math.log(p[a]) for a in p}
    ty = t.get(inst[:-4], '?'); k = inst[:3] + ('W' if ty == '1' else 'A' if ty == '2' else '?')
    for key in (k, 'TOTAL'):
        G[key]['g'].append(L['cand'] - L['base']); G[key]['g2'].append((L['cand'] + L['cand2'] - L['base'] - L['base2']) / 2)
        G[key]['fb'].append(L['base2'] - L['base']); G[key]['fc'].append(L['cand2'] - L['cand'])
print("%-8s %3s  %-17s %-17s %-17s %-17s" % ("set", "n", "gain cand-base", "gain 2+2 arms", "floor base2-base", "floor cand2-cand"))
for k in sorted(G, key=lambda s: (s == 'TOTAL', s)):
    g = G[k]
    print("%-8s %3d  %+.3f ± %.3f    %+.3f ± %.3f    %+.3f ± %.3f    %+.3f ± %.3f" % ((k, len(g['g'])) + ms(g['g']) + ms(g['g2']) + ms(g['fb']) + ms(g['fc'])))
m, s = ms(G['TOTAL']['g'])
print("total gain %+.3f%% = %.1f se; wins %d/%d" % (m, m / s, sum(1 for x in G['TOTAL']['g'] if x > 0), len(G['TOTAL']['g'])))
print("invalid:", dict(inval), " max user CPU:", {a: round(v, 2) for a, v in umax.items()})
