#!/usr/bin/env python3
"""ana_int.py TSV... : instance x knob interaction analysis (base arm = 'base' in every job).
Per family and setting: (i) family mean effect (100 ln(arm/base), mean ± se over jobs); per-instance means;
(ii) Q = sum_i (m_i - m)^2 / se_i^2 (chi2 with k-1 dof under 'no interaction'), p-value;
(iii) per knob (its settings + default): split-half held-out gain: per instance choose the best on seeds half A
(default counts as 0), score it on half B, and the reverse; average over both directions and instances.
(iv) the same over ALL settings at once ('table' choice).
Seeds: halves are the lower and upper half of the seeds present."""
import sys, math, collections, itertools
rows = collections.defaultdict(dict)   # (inst, seed, batch) -> {arm: pts}
for fn in sys.argv[1:]:
    tag = fn.split('/')[-1].rsplit('.', 1)[0]
    for l in open(fn):
        x = l.rstrip('\n').split('\t')
        if len(x) < 4: continue
        rows[(x[0], int(x[1]), tag)][x[2]] = float(x[3])
G = collections.defaultdict(lambda: collections.defaultdict(dict))   # fam -> setting -> inst -> {seed: gain}
for (inst, sd, tag), d in rows.items():
    if 'base' not in d or d['base'] <= 0: continue
    for a, p in d.items():
        if a == 'base' or p <= 0: continue
        G[inst[:3]][a].setdefault(inst, {})[sd] = 100 * math.log(p / d['base'])
def ms(v):
    n = len(v); m = sum(v) / n
    return m, (math.sqrt(sum((a - m) ** 2 for a in v) / (n - 1) / n) if n > 1 else float('nan'))
def chi2_sf(q, k):  # survival function of chi2 with k dof (series for small k)
    if k <= 0: return float('nan')
    # regularized upper incomplete gamma Q(k/2, q/2) via continued fraction / series
    a, x = k / 2.0, q / 2.0
    if x <= 0: return 1.0
    if x < a + 1:
        s = 1.0 / a; t = s; n = 1
        while n < 500:
            t *= x / (a + n); s += t; n += 1
            if abs(t) < 1e-12 * abs(s): break
        return 1.0 - s * math.exp(-x + a * math.log(x) - math.lgamma(a))
    b = x + 1 - a; c = 1e300; d = 1 / b; h = d
    for i in range(1, 500):
        an = -i * (i - a); b += 2; d = an * d + b; d = 1e-300 if abs(d) < 1e-300 else d
        c = b + an / c; c = 1e-300 if abs(c) < 1e-300 else c; d = 1 / d; dl = d * c; h *= dl
        if abs(dl - 1) < 1e-12: break
    return math.exp(-x + a * math.log(x) - math.lgamma(a)) * h
POOL = []
KNOB = lambda s: ''.join(ch for ch in s if not ch.isdigit())   # setting -> knob family (ia08, ia125 -> ia)
for fam in sorted(G):
    S = G[fam]
    insts = sorted({i for a in S for i in S[a]})
    seeds = sorted({sd for a in S for i in S[a] for sd in S[a][i]})
    hA, hB = set(seeds[:len(seeds) // 2]), set(seeds[len(seeds) // 2:])
    print("=== family %s: %d instances, seeds %s" % (fam, len(insts), seeds))
    print("  %-7s %-17s %-44s %-14s %s" % ("setting", "family mean", "per-instance mean (se)", "Q (p)", "best-inst"))
    Qtot = 0.0; dftot = 0
    for a in sorted(S):
        allg = [g for i in S[a] for g in S[a][i].values()]
        m, s = ms(allg)
        per = []; Q = 0
        for i in insts:
            v = list(S[a].get(i, {}).values())
            if len(v) >= 2: per.append((i,) + ms(v))
        if len(per) >= 2:
            mbar = sum(p[1] / p[2] ** 2 for p in per) / sum(1 / p[2] ** 2 for p in per)
            Q = sum((p[1] - mbar) ** 2 / p[2] ** 2 for p in per); pv = chi2_sf(Q, len(per) - 1)
        else: pv = float('nan')
        print("  %-7s %+.3f ± %.3f   %-44s Q %5.1f (%.3f)" % (a, m, s, " ".join("%+.2f(%.2f)" % (p[1], p[2]) for p in per), Q, pv))
        if len(per) >= 2: Qtot += Q; dftot += len(per) - 1
    def heldout(sets):
        res = []
        for i in insts:
            hv = []
            for X, Y in ((hA, hB), (hB, hA)):
                best, bg = None, 0.0
                for a in sets:
                    v = [g for sd, g in S[a].get(i, {}).items() if sd in X]
                    if v and sum(v) / len(v) > bg: best, bg = a, sum(v) / len(v)
                if best is None: hv.append(0.0)
                else:
                    v = [g for sd, g in S[best].get(i, {}).items() if sd in Y]
                    hv.append(sum(v) / len(v) if v else 0.0)
            res.append(sum(hv) / 2)
        return res
    print("  split-half held-out gain per instance (choose best on one half incl. default, score on the other, both directions):")
    for k in sorted({KNOB(a) for a in S}):
        sets = [a for a in S if KNOB(a) == k]
        h = heldout(sets); m, s = ms(h)
        print("    knob %-5s %-22s held-out %+.3f ± %.3f   per inst %s" % (k, ",".join(sets), m, s, " ".join("%+.2f" % x for x in h)))
    h = heldout(list(S)); m, s = ms(h)
    print("    ALL settings (%d): held-out %+.3f ± %.3f   per inst %s" % (len(S), m, s, " ".join("%+.2f" % x for x in h)))
    print("  interaction, pooled over settings: Q %.1f on %d dof (expected %d), p %.3f" % (Qtot, dftot, dftot, chi2_sf(Qtot, dftot)))
    POOL.append((Qtot, dftot))

if POOL:
    q = sum(a for a, b in POOL); d = sum(b for a, b in POOL)
    print("ALL families: pooled interaction Q %.1f on %d dof, p %.3f" % (q, d, chi2_sf(q, d)))
