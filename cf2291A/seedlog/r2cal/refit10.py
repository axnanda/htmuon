#!/usr/bin/env python3
# refit10.py : r2 budgets for the next round from the judge readings of rounds 8 and 9.
# rho = (t - s0)/eff (judge seconds per budget unit, plain v0 rate). Readings of variant rows are converted to the v0 rate with the
# measured factors (rate(v)/rate(v0)): rho_v0 = rho_v * f. A guard-truncated reading (t >= 4.745) counts as 4.80.
# eff_new = min((T* - s0)/mean(rho), (TMAX - s0)/max(rho)): centre at T* = 4.45 s, slowest reading scaled to <= TMAX = 4.50 s.
import sys, json, statistics as S
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog'); import mk_seed as M
SL = '/home/user/htmuon/cf2291A/seedlog'
st = json.load(open(SL + '/seedstate.json')); log = M.readlog(SL + '/seedlog.tsv')
F = {(3, 22): 0.844, (10, 23): 1.158, (23, 23): 1.212, (6, 20): 1.0, (19, 20): 1.0, (15, 24): 0.985}   # (15, 24): coordinator's gate, v24 costs +1.5 +- 0.6 % CPU on row 15
TT = 4.70   # a judge reading at or above this may be guard-truncated (round 1: guard-level readings of 4718 and 4734 ms); it counts as 4.80
TS, TMAX = 4.45, 4.50
K = M.knowledge(dict(rounds=[r for r in st['rounds'] if r['k'] <= 7]), log)
rounds = {r['k']: r for r in st['rounds']}
out = {}
print('test   N  readings (round: eff t var)                     mean_rho  max_rho  eff_new  pred_mean  pred_max')
for i, T in sorted(K.items()):
    key = (T['b1'], T['b2']); s0 = M.s0(T['N']); rh = []; desc = []
    for k in (8, 9):
        row = [r for r in rounds[k]['rows'] if r[0] == key[0] and r[1] == key[1]][0]
        sc, tms, mb = log[(k, i)]; t = tms / 1000.0; eff = 4.0 * row[4]; v = row[3]
        tt = 4.80 if t >= TT else t
        rho = (tt - s0) / eff * (F.get((i, v), 1.0) if v else 1.0)
        rh.append(rho); desc.append('r%d: %.3f %.3f%s v%d' % (k, eff, t, 'T' if t >= 4.745 else '', v))
    mr = S.mean(rh); xr = max(rh)
    e = min((TS - s0) / mr, (TMAX - s0) / xr)
    out[i] = e
    print('%3d %4d  %-46s %.4f   %.4f   %.3f    %.2f      %.2f' % (i, T['N'], '  '.join(desc), mr, xr, e, s0 + e * mr, s0 + e * xr))
json.dump(out, open('/tmp/claude-0/s/426902832024/scratchpad/refit10.json', 'w'))
