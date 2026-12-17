#!/usr/bin/env python3
"""heldall.py TAG:arm,arm TAG:arm ...: per-instance choice among ALL listed alternatives (gain vs each screen's own base),
selection on 3 seeds, score on the other 3, both folds."""
import sys, math, collections
W = '/tmp/claude-0/s/487886871918/scratchpad/c15'
alts = []
G = collections.defaultdict(dict)  # (inst, seed) -> {tag:arm: gain}
for spec in sys.argv[1:]:
    tag, arms = spec.split(':'); arms = arms.split(',')
    rows = collections.defaultdict(dict)
    for l in open('%s/out/pair/%s/results.tsv' % (W, tag)):
        f = l.rstrip('\n').split('\t'); rows[(f[0], f[1])][f[2]] = float(f[3])
    for k, v in rows.items():
        for a in arms:
            if 'base' in v and a in v and v['base'] > 0 and v[a] > 0: G[k]['%s:%s' % (tag, a)] = 100 * math.log(v[a] / v['base'])
    alts += ['%s:%s' % (tag, a) for a in arms]
inst = sorted({k[0] for k in G}); seeds = sorted({k[1] for k in G}); h = len(seeds) // 2
folds = [(seeds[:h], seeds[h:]), (seeds[h:], seeds[:h])]
fam = collections.defaultdict(list); picks = collections.Counter()
for i in inst:
    ho = []
    for sel, test in folds:
        best, bv = None, 0.0
        for a in alts:
            x = [G[(i, s)][a] for s in sel if a in G[(i, s)]]
            if x and sum(x) / len(x) > bv: best, bv = a, sum(x) / len(x)
        picks[best or 'default'] += 1
        ho += [0.0 if best is None else G[(i, s)].get(best, 0.0) for s in test]
    m = sum(ho) / len(ho); fam[i[:3]].append(m); fam['ALL'].append(m)
for k in sorted(fam):
    x = fam[k]; m = sum(x) / len(x); se = (sum((y - m) ** 2 for y in x) / (len(x) - 1)) ** .5 / len(x) ** .5
    print('%-4s best-of-%d per-instance held-out %+.3f +- %.3f (n=%d)' % (k, len(alts), m, se, len(x)))
print('picks:', dict(picks))
