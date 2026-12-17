#!/usr/bin/env python3
"""refit_r3b.py : budgets (eff, jt = 4) for the next r3 det round (mode 0, beam option A), from every judge reading so far.

rho = (t - s0 - B) / eff per reading (judge seconds per budget unit at the plain rate of the code the round will run):
  - 16 tests r3 does not change: r2 det readings (states 8, 9, 11) and r3 det readings (state 13) are one code path;
  - patched non-beam tests (3 6 10 19 23): r3a's reading directly, r2 readings divided by the r3/r2 rate factor (r3rate.json,
    used where it is > 2 se from 1);
  - beam tests (8 12 21 25): the SA rate from the r2 readings (factor ~1); the beam's judge CPU B is read off r3a's reading:
    B = t_r3a - s0 - mean_rho * eff_r3a (>= 0).
  Variant readings are converted to the plain rate with F (rate(v)/rate(v0)). A reading >= TT (4.70 s, possibly guard-truncated)
  counts as 4.80 s unless a final reproduced the run (then its own time is kept).
eff = min((T* - s0 - B) / mean rho, (TMAX - s0 - B) / max rho): centre 4.45 s, slowest reading scaled to <= 4.50 s.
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


def main():
    st = json.load(open(os.path.join(SL, 'seedstate.json'))); log = M.readlog(os.path.join(SL, 'seedlog.tsv'))
    r3 = {int(k): v for k, v in json.load(open(os.path.join(SL, 'r2cal', 'r3rate.json'))).items()}
    rep = R.replays(st, log)
    K = M.knowledge(dict(rounds=[r for r in st['rounds'] if r['k'] <= 7]), log)
    rounds = {r['k']: r for r in st['rounds']}
    out = {}; L = ['test   N  readings used (state: eff t var)                                         B_judge  mean_rho  max_rho  eff_new  pred mean/max']
    for i, T in sorted(K.items()):
        key = (T['b1'], T['b2']); s0 = M.s0(T['N'])
        f3 = 1.0
        if i in r3 and i not in BEAM and abs(r3[i]['f'] - 1) > 2 * r3[i]['se']: f3 = r3[i]['f']
        rh, desc, ra = [], [], None
        for k in (8, 9, 11, 13):
            if (k, i) not in log: continue
            row = [r for r in rounds[k]['rows'] if r[0] == key[0] and r[1] == key[1]][0]
            sc, tms, mb = log[(k, i)]; t = tms / 1000.0; eff = 4.0 * row[4]; v = row[3] % 100
            ok = any(x[3] == 'exact' for x in rep.get((i, rounds[k]['base'], row[2], v, round(row[4], 6)), []))
            tt = t if (t < TT or ok) else 4.80
            fv = F.get((i, v), 1.0) if v else 1.0
            if k == 13:                       # r3 det (mode 0)
                if i in BEAM: ra = (tt, eff); desc.append('s13: %.3f %.3f%s v%d (beam total)' % (eff, t, 'T' if tt == 4.80 else '', v)); continue
                rh.append((tt - s0) / eff * fv)
            else:                             # r2 det: same code on unchanged tests, rate-converted on patched ones
                rh.append((tt - s0) / eff * fv / (f3 if i in PATCHED else 1.0))
            desc.append('s%d: %.3f %.3f%s v%d' % (k, eff, t, 'T' if tt == 4.80 else '', v))
        mr, xr = S.mean(rh), max(rh)
        B = max(0.0, ra[0] - s0 - mr * ra[1]) if ra else 0.0
        e = max(0.5, min((TS - s0 - B) / mr, (TMAX - s0 - B) / xr))
        out[i] = e
        L.append('%3d %4d  %-74s %5.2f   %.4f   %.4f   %.3f    %.2f / %.2f' % (i, T['N'], '  '.join(desc), B, mr, xr, e, s0 + B + e * mr, s0 + B + e * xr))
    json.dump(out, open(W + '/refit_r3b.json', 'w'), indent=1)
    open(os.path.join(SL, 'r2cal', 'refit_r3b.log'), 'w').write('\n'.join(L) + '\n'); print('\n'.join(L))


if __name__ == '__main__':
    main()
