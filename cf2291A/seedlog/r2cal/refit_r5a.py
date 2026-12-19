#!/usr/bin/env python3
"""refit_r5a.py : budgets (eff, jt = 4) for the first r5 det round (mode 0 = r5, sol_seed_r5a), from every judge reading so far.

r3 mode-0 rate per test (judge seconds per budget unit), exactly as refit_r3b.py: rho3 from the r2 det readings (states 8, 9, 11)
and r3a's (state 13), mean and max; beam tests keep r3a's beam CPU B.
r5 speed factor per test, from the judge itself: the finals best4 (state 16) and best4d (17) ran the same rows on the r5 base as
best3 (14) on the r3 base (r3a's rows also as banked in state 13), so for one row the work is identical:
  s = mean(t_r5 - s0 - Bf) / mean(t_r3 - s0 - Bf)   (Bf = beam CPU when the row runs the beam: test 21's r3a row)
Only completed runs count (verdict exact or origtrunc, whatever the time; wcut/cut/mismatch readings are left out).
One ratio carries about 3.5 % noise (two r5 finals of the same rows differ by sd 4 %), so s is shrunk halfway to a least-squares
line in N (bigger N gains more); test 19 (no r5 det reading) takes the line.
rho5 = rho3 * s;  eff = min((TS - s0 - B) / mean rho5, (TMAX - s0 - B) / max rho5): centre 4.45 s, slowest reading <= 4.50 s.
Variant rows convert with F (rate(v)/rate(v0)): r5a uses v24 on test 15 (F 0.985), as r3b.
"""
import sys, os, json, statistics as S
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed as M, mk_seed_r2 as R
SL = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
W = '/tmp/claude-0/s/426902832024/scratchpad'
F = {(3, 22): 0.844, (10, 23): 1.158, (23, 23): 1.212, (6, 20): 1.0, (19, 20): 1.0, (15, 24): 0.985, (2, 25): 1.0, (14, 25): 1.0}
TS, TMAX, TT = 4.45, 4.50, 4.70
BEAM = (8, 12, 21, 25); PATCHED = (3, 6, 10, 19, 23)


def rho3_fit(st, log, K, rounds, rep):
    """refit_r3b.py's r3 mode-0 rate per test: {test: (mean rho, max rho, B, readings text)}"""
    r3 = {int(k): v for k, v in json.load(open(os.path.join(SL, 'r2cal', 'r3rate.json'))).items()}
    out = {}
    for i, T in sorted(K.items()):
        key = (T['b1'], T['b2']); s0 = M.s0(T['N']); f3 = 1.0
        if i in r3 and i not in BEAM and abs(r3[i]['f'] - 1) > 2 * r3[i]['se']: f3 = r3[i]['f']
        rh, ra = [], None
        for k in (8, 9, 11, 13):
            if (k, i) not in log: continue
            row = [r for r in rounds[k]['rows'] if r[0] == key[0] and r[1] == key[1]][0]
            sc, tms, mb = log[(k, i)]; t = tms / 1000.0; eff = 4.0 * row[4]; v = row[3] % 100
            ok = any(x[3] == 'exact' for x in rep.get((i, rounds[k]['base'], row[2], v, round(row[4], 6)), []))
            tt = t if (t < TT or ok) else 4.80
            fv = F.get((i, v), 1.0) if v else 1.0
            if k == 13:
                if i in BEAM: ra = (tt, eff); continue
                rh.append((tt - s0) / eff * fv)
            else: rh.append((tt - s0) / eff * fv / (f3 if i in PATCHED else 1.0))
        mr, xr = S.mean(rh), max(rh)
        B = max(0.0, ra[0] - s0 - mr * ra[1]) if ra else 0.0
        out[i] = (mr, xr, B)
    return out


def main():
    st = json.load(open(os.path.join(SL, 'seedstate.json'))); log = M.readlog(os.path.join(SL, 'seedlog.tsv'))
    rep = R.replays(st, log)
    K = M.knowledge(dict(rounds=[r for r in st['rounds'] if r['k'] <= 7]), log)
    rounds = {r['k']: r for r in st['rounds']}
    r3 = rho3_fit(st, log, K, rounds, rep)
    # r5/r3 speed ratio per test from the finals on the same rows
    s_raw = {}; desc = {}
    k2t = {(T['b1'], T['b2']): i for i, T in K.items()}
    for row5 in rounds[16]['rows']:
        i = k2t[(row5[0], row5[1])]; s0 = M.s0(K[i]['N'])
        ob, var = R._origin(rounds[16]['base'], row5[3]); key = (i, ob, row5[2], var, round(row5[4], 6))
        rl = {x[0]: x for x in rep.get(key, [])}
        Bf = r3[i][2] if (i in BEAM and row5[3] // 100 in (0, 3)) else 0.0
        t5 = [rl[k][2] for k in (16, 17) if k in rl and rl[k][3] in ('exact', 'origtrunc')]      # completed runs, whatever the time
        t3 = [rl[k][2] for k in (14,) if k in rl and rl[k][3] in ('exact', 'origtrunc')]
        if ob == R.R3TAG and (13, i) in log and log[(13, i)][1] / 1000.0 < R.GUARD_T: t3.append(log[(13, i)][1] / 1000.0)   # the banked r3a reading
        if t5 and t3:
            s_raw[i] = (S.mean(t5) - s0 - Bf) / (S.mean(t3) - s0 - Bf)
            desc[i] = 'r5 %s / r3 %s%s' % ('/'.join('%.3f' % x for x in t5), '/'.join('%.3f' % x for x in t3), ' B %.2f' % Bf if Bf else '')
    xs = [K[i]['N'] for i in s_raw]; ys = [s_raw[i] for i in s_raw]
    mx, my = S.mean(xs), S.mean(ys); b = sum((x - mx) * (y - my) for x, y in zip(xs, ys)) / sum((x - mx) ** 2 for x in xs); a = my - b * mx
    line = lambda N: a + b * N
    out = {}
    L = ['r5/r3 judge speed ratio: line s(N) = %.4f %+.6f N (mean %.3f over %d tests); s = (raw + line) / 2' % (a, b, my, len(s_raw)),
         'test   N  same-row readings (s)                         s_raw   line    s      B     rho3 mean/max   rho5 mean/max   eff_r3b  eff_r5a  pred mean/max']
    effb = {int(k): v for k, v in json.load(open(W + '/refit_r3b.json')).items()} if os.path.exists(W + '/refit_r3b.json') else {}
    for i, T in sorted(K.items()):
        s0 = M.s0(T['N']); mr, xr, B = r3[i]
        s = (s_raw[i] + line(T['N'])) / 2 if i in s_raw else line(T['N'])
        m5, x5 = mr * s, xr * s
        e = max(0.5, min((TS - s0 - B) / m5, (TMAX - s0 - B) / x5))
        out[i] = e
        L.append('%3d %4d  %-44s %s  %.3f  %.3f  %4.2f   %.4f/%.4f   %.4f/%.4f    %s   %.3f    %.2f / %.2f' % (
            i, T['N'], desc.get(i, '-'), ('%.3f' % s_raw[i]) if i in s_raw else '  -  ', line(T['N']), s, B, mr, xr, m5, x5,
            ('%.3f' % effb[i]) if i in effb else '  -  ', e, s0 + B + e * m5, s0 + B + e * x5))
    json.dump(out, open(W + '/refit_r5a.json', 'w'), indent=1)
    open(os.path.join(SL, 'r2cal', 'refit_r5a.log'), 'w').write('\n'.join(L) + '\n'); print('\n'.join(L))


if __name__ == '__main__':
    main()
