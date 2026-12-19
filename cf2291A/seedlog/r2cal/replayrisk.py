#!/usr/bin/env python3
"""replayrisk.py FINALK... : replay-time risk of new det rows on the judge.
(a) same det run, same base, different uploads: pooled sd of ln(reading) over best4's 24 rows in the r5 finals 16, 17, 19, 20
    (completed readings only);
(b) a run's reading in its ROUND file vs its replays in a FINAL on the same base: ln(t_final / t_round) over r2 rounds 8, 9, 11 ->
    best2 (10) and r3a (13) -> best3 (14) (completed readings, round reading < 4.70 s): mean and sd;
then for each new row (a run banked in round K on this base, never replayed): the replay reading ~ lognormal(ln t_round + mean_b,
sd_b); P(reading >= 4.745 s = guard level) and the 90/97.5 % quantiles."""
import sys, os, json, math, statistics as S
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed as M, mk_seed_r2 as R
SL = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
st = json.load(open(SL + '/seedstate.json')); log = M.readlog(SL + '/seedlog.tsv'); rep = R.replays(st, log)
dev = []
for key, rl in rep.items():
    t = [x[2] for x in rl if x[0] in (16, 17, 19, 20) and x[3] in ('exact', 'origtrunc')]
    if len(t) >= 2:
        m = S.mean(math.log(v) for v in t); dev.extend((math.log(v) - m) * math.sqrt(len(t) / (len(t) - 1)) for v in t)
sa = (sum(d * d for d in dev) / len(dev)) ** 0.5
rf = []
rounds = {r['k']: r for r in st['rounds']}
for key, rl in rep.items():
    i, ob, sd, var, mul = key
    for F, rk in ((10, (8, 9, 11)), (14, (13,))):
        tf = [x[2] for x in rl if x[0] == F and x[3] in ('exact', 'origtrunc')]
        if not tf: continue
        for k in rk:
            if (k, i) not in log or rounds[k]['base'] != ob: continue
            row = [r for r in rounds[k]['rows'] if r[2] == sd and r[3] % 100 == var and abs(r[4] - mul) < 1e-6]
            if not row: continue
            tr = log[(k, i)][1] / 1000.0
            if tr < 4.70: rf.append(math.log(tf[0] / tr))
mb, sb = S.mean(rf), S.stdev(rf)
print('(a) same run, same base, across r5 finals: sd of ln(reading) %.4f (n %d readings)' % (sa, len(dev)))
print('(b) round reading -> final replay on the same base: ln ratio mean %+.4f (x%.3f), sd %.4f (n %d pairs)' % (mb, math.exp(mb), sb, len(rf)))
Phi = lambda z: 0.5 * (1 + math.erf(z / 2 ** 0.5))
for K in [int(a) for a in sys.argv[1:]] or [22]:
    F = rounds[K]; Kn = M.knowledge(st, log); k2t = {(T['b1'], T['b2'] if T['b2'] is not None else -1): i for i, T in Kn.items()}
    print('final state %d: new rows (banked in a round on this base, no final replay yet)' % K)
    print('test  round  t_round  median replay  P(>=4.745 s)  q90    q97.5')
    for r in F['rows']:
        i = k2t[(r[0], r[1])]; ob, var = R._origin(F['base'], r[3])
        if ob != F['base']: continue
        k = [rd['k'] for rd in st['rounds'] if not rd.get('final') and rd.get('base') == ob and any(x[:5] == r[:5] for x in rd['rows'])]
        if not k or rep.get((i, ob, r[2], var, round(r[4], 6))): continue
        tr = log[(k[0], i)][1] / 1000.0; mu = math.log(tr) + mb
        p = 1 - Phi((math.log(4.745) - mu) / sb)
        print('%3d   %3d    %.3f     %.3f          %5.1f %%     %.3f  %.3f' % (i, k[0], tr, math.exp(mu), 100 * p, math.exp(mu + 1.2816 * sb), math.exp(mu + 1.96 * sb)))
