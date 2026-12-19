#!/usr/bin/env python3
"""roundvalue.py [FINALK] : what is one more det round worth, test by test, and where would a different use of the slot pay?

Draws = judge readings of det runs in ROUND files (finals only replay), grouped by (base, mode-0 variant). Draws read at >= 4.70 s
that no final cleared are left out (possibly truncated).
  sd_i   : pooled within-group sd of test i's draws (groups = base x variant; v5, r2, r3, r5 bases), df-corrected;
  m5_i   : mean of the r5 mode-0 v0 draws (rounds 18, 23) ...
  m23_i  : ... and of every r2/r3/r5 mode-0 v0 draw (r3 = r2 + patches, r5 = r3 + throughput, so the same algorithm family);
  best_i : the worst reading of the row final FINALK holds (the value a new draw has to beat);
  EI_i   = E[max(best, X)] - best for X ~ N(m, sd) = sd * (phi(z) - z * (1 - Phi(z))), z = (best - m) / sd.
Also: per test, the means of the other code paths that a row could run in an r5 round (v5 mode 1, r2 mode 2) from their own
draws, and the variants with draws.
"""
import sys, os, json, math, statistics as S, collections
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed as M, mk_seed_r2 as R
SL = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
FK = int(sys.argv[1]) if len(sys.argv) > 1 else 24
st = json.load(open(SL + '/seedstate.json')); log = M.readlog(SL + '/seedlog.tsv'); rep = R.replays(st, log)
K = M.knowledge(st, log); rounds = {r['k']: r for r in st['rounds']}
k2t = {(T['b1'], T['b2'] if T['b2'] is not None else -1): i for i, T in K.items()}
NAME = {R.V5TAG: 'v5', R.R2TAG: 'r2', R.R3TAG: 'r3', R.R5TAG: 'r5'}
Phi = lambda z: 0.5 * (1 + math.erf(z / 2 ** 0.5)); phi = lambda z: math.exp(-z * z / 2) / (2 * math.pi) ** 0.5
def ei(best, m, sd):
    if sd <= 0: return 0.0
    z = (best - m) / sd; return sd * (phi(z) - z * (1 - Phi(z)))
draws = collections.defaultdict(list)       # (test) -> [(base, var, score, k)]
for k, rd in rounds.items():
    if rd.get('final') or rd.get('base') not in NAME: continue
    for r in rd['rows']:
        i = k2t.get((r[0], r[1]))
        if i is None or (k, i) not in log: continue
        sc, ms, mb = log[(k, i)]; t = ms / 1000.0; var = r[3] % 100
        cleared = any(x[3] in ('exact', 'origtrunc') for x in rep.get((i, rd['base'], r[2], var, round(r[4], 6)), []))
        if t >= 4.70 and not cleared: continue
        draws[i].append((NAME[rd['base']], var, sc, k))
F = rounds[FK]; best = {}
for r in F['rows']:
    i = k2t[(r[0], r[1])]; ob, var = R._origin(F['base'], r[3])
    rl = rep.get((i, ob, r[2], var, round(r[4], 6)), [])
    bk = [x for x in K[i]['res'] if x['base'] == ob and x['seed'] == r[2] and x['var'] == var and abs(x['mul'] - r[4]) < 1e-6 * max(1, r[4])]
    vals = [bk[0]['score']] + [x[1] for x in rl if x[3] != 'wcut'] if bk else [x[1] for x in rl]
    best[i] = min(vals) if vals else None
rows = []; tot5 = tot23 = 0.0; L = []
L.append('test  n   sd(pooled)  r5 v0 draws            m5       m(r2,r3,r5 v0)  best(final %d)  z5     EI5     EI23    other paths (mean, n)' % FK)
for i in sorted(draws):
    d = draws[i]; g = collections.defaultdict(list)
    for b, v, sc, k in d: g[(b, v)].append(sc)
    ss = sum((x - S.mean(v)) ** 2 for v in g.values() for x in v); dfree = len(d) - len(g)
    sd = (ss / dfree) ** 0.5 if dfree > 0 else 0.0
    r5 = g.get(('r5', 0), []); m5 = S.mean(r5) if r5 else float('nan')
    fam = [x for (b, v), xs in g.items() if b in ('r2', 'r3', 'r5') and v == 0 for x in xs]; m23 = S.mean(fam)
    e5 = ei(best[i], m5, sd) if r5 else 0.0; e23 = ei(best[i], m23, sd); tot5 += e5; tot23 += e23
    oth = ' '.join('%s/v%d %.3f(%d)' % (b, v, S.mean(xs), len(xs)) for (b, v), xs in sorted(g.items()) if (b, v) != ('r5', 0))
    L.append('%3d  %2d  %7.4f    %-22s %8.4f  %8.4f        %8.4f       %+5.2f  %.4f  %.4f   %s' % (i, len(d), sd, ' '.join('%.4f' % x for x in r5), m5, m23, best[i],
             (best[i] - m5) / sd if sd > 0 and r5 else float('nan'), e5, e23, oth))
L.append('sum of EI of one more plain r5 round: %.4f points (r5 draws as mean), %.4f points (r2/r3/r5 v0 draws as mean)' % (tot5, tot23))
L.append('realised: r5a (state 18) +%.4f over best5, r5b (state 23) +%.4f over best6' % (
    sum(max(0.0, log[(18, i)][0] - log[(20, i)][0]) for i in range(1, 26)), sum(max(0.0, log[(23, i)][0] - log[(22, i)][0]) for i in range(1, 26))))
print('\n'.join(L)); open(SL + '/r2cal/roundvalue.log', 'w').write('\n'.join(L) + '\n')
