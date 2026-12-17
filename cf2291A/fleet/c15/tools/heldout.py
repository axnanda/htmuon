#!/usr/bin/env python3
"""heldout.py TAG GROUPS: per-instance held-out gain of a per-instance knob choice.
GROUPS like "A1M=base,a1lo,a1hi THB=base,thb". For each instance: seeds split in two halves (sorted seed order: first half /
second half, and the swap). On the selection half pick the setting with the best mean 100 ln(arm/base) (base = 0); on the
held-out half report the mean 100 ln(chosen/base) of the same jobs. Also: in-sample best (oracle) and family-level choice
(selection on the family's pooled selection halves), and the per-setting family means for reference."""
import sys, math, collections
W = '/tmp/claude-0/s/487886871918/scratchpad/c15'
tag = sys.argv[1]; groups = []
for g in sys.argv[2:]:
    k, v = g.split('='); groups.append((k, v.split(',')))
rows = collections.defaultdict(dict)
for l in open('%s/out/pair/%s/results.tsv' % (W, tag)):
    f = l.rstrip('\n').split('\t'); rows[(f[0], f[1])][f[2]] = float(f[3])
inst = sorted({k[0] for k in rows}); seeds = sorted({k[1] for k in rows})
def gain(i, s, arm):
    v = rows.get((i, s), {})
    if 'base' not in v or arm not in v or v['base'] <= 0 or v[arm] <= 0: return None
    return 100 * math.log(v[arm] / v['base'])
def ms(x):
    x = [y for y in x if y is not None]
    if not x: return float('nan'), float('nan'), 0
    m = sum(x) / len(x); se = (sum((y - m) ** 2 for y in x) / (len(x) - 1)) ** .5 / len(x) ** .5 if len(x) > 1 else float('nan')
    return m, se, len(x)
half = len(seeds) // 2; folds = [(seeds[:half], seeds[half:]), (seeds[half:], seeds[:half])]
print('tag %s: %d instances x %d seeds' % (tag, len(inst), len(seeds)))
for knob, arms in groups:
    alts = [a for a in arms if a != 'base']
    fam_ho = collections.defaultdict(list); fam_fl = collections.defaultdict(list); per_inst = []
    for i in inst:
        fam = i[:3]; ho = []
        for sel, test in folds:
            best, bestv = 'base', 0.0
            for a in alts:
                m, _, n = ms([gain(i, s, a) for s in sel])
                if n and m > bestv: best, bestv = a, m
            hv = [0.0 if best == 'base' else gain(i, s, best) for s in test]
            ho += [x for x in hv if x is not None]
        m, se, n = ms(ho); per_inst.append((i, m)); fam_ho[fam].append(m); fam_ho['ALL'].append(m)
    # family-level choice
    fams = sorted({i[:3] for i in inst})
    for fam in fams:
        for sel, test in folds:
            best, bestv = 'base', 0.0
            for a in alts:
                m, _, n = ms([gain(i, s, a) for i in inst if i[:3] == fam for s in sel])
                if n and m > bestv: best, bestv = a, m
            for i in inst:
                if i[:3] != fam: continue
                v = [0.0 if best == 'base' else gain(i, s, best) for s in test]
                v = [x for x in v if x is not None]
                if v: fam_fl[fam].append(sum(v) / len(v)); fam_fl['ALL'].append(sum(v) / len(v))
    print('\n== knob %s  settings %s' % (knob, ','.join(arms)))
    for fam in fams + ['ALL']:
        m, se, n = ms(fam_ho[fam]); m2, se2, n2 = ms(fam_fl[fam])
        means = ' '.join('%s %+.3f' % (a, ms([gain(i, s, a) for i in inst if fam == 'ALL' or i[:3] == fam for s in seeds])[0]) for a in alts)
        print('  %-4s per-instance held-out %+.3f +- %.3f (n=%d) | family-choice held-out %+.3f +- %.3f | full-sample means: %s' % (fam, m, se, n, m2, se2, means))
    print('  per instance held-out: ' + ' '.join('%s %+.2f' % (i.replace('_s', ':'), m) for i, m in per_inst))
