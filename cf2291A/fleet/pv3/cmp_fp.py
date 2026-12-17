#!/usr/bin/env python3
"""cmp_fp.py FP_A.tsv FP_B.tsv [names=v2.1,v3] : per-test fit quality of two stand-in sets (an_lin.py out= files).
Columns per set: common-mode level d (inverse-variance weighted over lineage elements, judge - stand-in, %), its z,
level chi2 (all elements), gain 1.0->4.6 judge vs stand-in (z), pattern chi2 (gain, mv1-g4, v5-g4, v5short, d1-g4)."""
import sys, csv, math, collections
def load(p):
    R = collections.defaultdict(dict)
    for r in csv.DictReader(open(p), delimiter='\t'): R[int(r['test'])][r['elem']] = {k: float(v) for k, v in r.items() if k not in ('test', 'elem')}
    return R
def summ(R, t):
    lv = {e: v for e, v in R[t].items() if not e.startswith('P:')}; pt = {e[2:]: v for e, v in R[t].items() if e.startswith('P:')}
    w = [1 / v['sd'] ** 2 for v in lv.values()]; cm = sum(wi * v['d'] for wi, v in zip(w, lv.values())) / sum(w)
    # z of the common mode: elements share the instance offset, so use the smallest single-element sd as its sd (conservative)
    zc = cm / min(v['sd'] for v in lv.values())
    chil = sum(v['z'] ** 2 for v in lv.values()); chip = sum(v['z'] ** 2 for v in pt.values())
    g = pt.get('gain')
    return cm, zc, chil, len(lv), g, chip, len(pt)
A = load(sys.argv[1]); B = load(sys.argv[2])
kv = dict(a.split('=', 1) for a in sys.argv[3:]); na, nb = kv.get('names', 'v2.1,v3').split(',')
print('| test | %s level d%% (z) | %s chi2 lvl | %s gain J/S (z) | %s chi2 pat | %s level d%% (z) | %s chi2 lvl | %s gain J/S (z) | %s chi2 pat |' % ((na,) * 4 + (nb,) * 4))
print('|---|---|---|---|---|---|---|---|---|')
tot = collections.Counter()
for t in range(1, 26):
    cells = []
    for X, n in ((A, na), (B, nb)):
        cm, zc, chil, nl, g, chip, npt = summ(X, t)
        cells += ['%+.2f (%+.1f)' % (cm, zc), '%.1f/%d' % (chil, nl), ('%.2f/%.2f (%+.1f)' % (g['judge'], g['standin'], g['z'])) if g else '-', '%.1f/%d' % (chip, npt)]
        tot[n + 'l'] += chil; tot[n + 'nl'] += nl; tot[n + 'p'] += chip; tot[n + 'np'] += npt
        if g: tot[n + 'g'] += g['z'] ** 2; tot[n + 'ng'] += 1; tot[n + 'gs'] += g['standin']; tot[n + 'gj'] += g['judge']; tot[n + 'gz'] += g['z']
    print('| %d | ' % t + ' | '.join(cells) + ' |')
for n in (na, nb):
    print('%s: level chi2 %.1f/%d, pattern chi2 %.1f/%d, gain chi2 %.1f/%d, mean gain judge %.3f stand-in %.3f, sum z(gain) %+.1f (pooled z %+.1f)' % (
        n, tot[n + 'l'], tot[n + 'nl'], tot[n + 'p'], tot[n + 'np'], tot[n + 'g'], tot[n + 'ng'], tot[n + 'gj'] / tot[n + 'ng'], tot[n + 'gs'] / tot[n + 'ng'],
        tot[n + 'gz'], tot[n + 'gz'] / math.sqrt(tot[n + 'ng'])))
