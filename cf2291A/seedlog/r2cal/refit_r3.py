#!/usr/bin/env python3
# refit_r3.py : budgets (eff, jt = 4) for the first r3 det round (mode 0, beam option A: K fixed 9000), from
#  - the judge readings of rounds 8 and 9 (r2 rate per budget unit, as refit10.py: rho = (t - s0)/eff, variant readings converted
#    to the plain rate, a truncated reading counted as 4.80 s);
#  - r3rate.json (r2cal/r3rate.py): per test the SA-rate factor f = rate(r3 mode 0)/rate(r2) from simultaneous pairs, and the
#    beam's local CPU at K 9000.
# Tests that r3 does not change (r3mode check: mode 0 output == mode 2 output) keep the r2 refit budget. A changed test gets
# eff_r2 * f, where f counts only when it is more than 2 se away from 1. A beam test (8 12 21 25) gets
#   eff = min((T* - s0 - beam_j)/(mean rho/f), (TMAX - s0 - beam_j)/(max rho/f)),  beam_j = KAPPA * local max beam CPU,
# because the beam's cost does not scale with maxIt. T* = 4.45, TMAX = 4.50 as in refit10; KAPPA = 1.08 (local -> judge, upper).
import sys, json, statistics as S
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog'); import mk_seed as M
SL = '/home/user/htmuon/cf2291A/seedlog'; W = '/tmp/claude-0/s/426902832024/scratchpad'
st = json.load(open(SL + '/seedstate.json')); log = M.readlog(SL + '/seedlog.tsv')
F = {(3, 22): 0.844, (10, 23): 1.158, (23, 23): 1.212, (6, 20): 1.0, (19, 20): 1.0, (15, 24): 0.985}   # (15, 24): coordinator's gate, v24 costs +1.5 +- 0.6 % CPU on row 15
TT = 4.70   # a judge reading at or above this may be guard-truncated (round 1: guard-level readings of 4718 and 4734 ms); it counts as 4.80
TS, TMAX, KAPPA = 4.45, 4.50, 1.08
R3 = {int(k): v for k, v in json.load(open(sys.argv[1] if len(sys.argv) > 1 else W + '/r3rate.json')).items()}
BEAM = (8, 12, 21, 25)
K = M.knowledge(dict(rounds=[r for r in st['rounds'] if r['k'] <= 7]), log)
rounds = {r['k']: r for r in st['rounds']}
out = {}
print('test   N   f_r3 (se)       used  beam_loc beam_j  eff_r2  eff_r3  pred_mean pred_max')
for i, T in sorted(K.items()):
    key = (T['b1'], T['b2']); s0 = M.s0(T['N']); rh = []
    for k in (8, 9):
        row = [r for r in rounds[k]['rows'] if r[0] == key[0] and r[1] == key[1]][0]
        sc, tms, mb = log[(k, i)]; t = tms / 1000.0; eff = 4.0 * row[4]; v = row[3]
        tt = 4.80 if t >= TT else t
        rh.append((tt - s0) / eff * (F.get((i, v), 1.0) if v else 1.0))
    mr, xr = S.mean(rh), max(rh)
    e2 = min((TS - s0) / mr, (TMAX - s0) / xr)
    f, se, bl = 1.0, 0.0, 0.0
    if i in R3:
        f0, se = R3[i]['f'], R3[i]['se']; f = f0 if abs(f0 - 1) > 2 * se else 1.0; bl = R3[i]['beam_max']
    bj = KAPPA * bl if i in BEAM else 0.0
    e3 = min((TS - s0 - bj) / (mr / f), (TMAX - s0 - bj) / (xr / f))
    out[i] = e3   # full precision: nextv rounds mul once, so an unchanged test gets exactly the r2 refit's mul (r3a's rows 13/17
                  # differ from r2c in the 6th digit because this used to round eff first)
    print('%3d %4d  %s  %.3f  %s  %.3f   %.3f   %.2f      %.2f' % (i, T['N'], ('%.3f (%.3f)' % (R3[i]['f'], se)) if i in R3 else '   -         ',
          f, ('%.3f    %.3f' % (bl, bj)) if i in BEAM else '  -        -  ', e2, e3, s0 + e3 * mr / f + bj, s0 + e3 * xr / f + bj))
json.dump(out, open(W + '/refit_r3.json', 'w'), indent=1)
