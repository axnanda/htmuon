#!/usr/bin/env python3
"""refit_r5c.py : budgets (eff, jt = 4) for the third r5 det round (sol_seed_r5c: mode 0, all v0), from judge readings of r5 code.
(refit_r5b.py generalised: every r5 round so far, and r5 mode-0 rows replayed in finals.)

Per test, readings of the r5 mode-0 rate (judge seconds per budget unit, round-file speed):
  - the r5 round files r5a (18) and r5b (23): rho = (t - s0 - B) / eff * F(variant)  (r5a's test 15 ran v24: F 0.985 -> v0);
  - r5 mode-0 rows (runs of those rounds) replayed in the r5 finals: same code, so any test (beam CPU B subtracted);
  - the r5 finals 16, 17, 19, 20, 22 where the row runs the same code path as mode 0: mode-3 rows (r3 compat) and mode-2 rows
    (r2 mode) on tests that r3 and r4/lg1 leave unchanged (not in PATCHED, BEAM, or the r4/lg1 families 3, 17, 18); a final
    replays 1.5 % faster than the round file read the same run (replayrisk.py (b): 14 pairs), so rho_round = rho_final * 1.0154;
  - one prior pseudo-reading: refit_r5a's model rho for the test (r3 mode-0 rates x judge r5/r3 ratio).
mean rho = mean of all (prior included); max rho = max of the real readings. Readings >= 4.70 s count only if exact/origtrunc.
eff = min((TS - s0 - B) / mean, (TMAX - s0 - B) / max): centre 4.45 s, slowest reading <= 4.50 s (as refit_r3b / refit_r5a).
"""
import sys, os, json, math, statistics as S
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed as M, mk_seed_r2 as R
SL = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'); W = '/tmp/claude-0/s/426902832024/scratchpad'
F = {(15, 24): 0.985}
TS, TMAX, TT = 4.45, 4.50, 4.70
BEAM = (8, 12, 21, 25); PATCHED = (3, 6, 10, 19, 23); R4FAM = (3, 17, 18); RF = math.exp(0.0153)


def main():
    st = json.load(open(SL + '/seedstate.json')); log = M.readlog(SL + '/seedlog.tsv'); rep = R.replays(st, log)
    K = M.knowledge(dict(rounds=[r for r in st['rounds'] if r['k'] <= 7]), log); rounds = {r['k']: r for r in st['rounds']}
    k2t = {(T['b1'], T['b2']): i for i, T in K.items()}
    a5 = json.load(open(SL + '/r2cal/refit_r5b.json'))
    # refit_r5a's model per test, as used when r5a was built (its log; fixed columns from the end of each line):
    # ... B  rho3 mean/max  rho5 mean/max  eff_r3b  eff_r5a  pred_mean / pred_max
    model, B = {}, {}
    for l in open(SL + '/r2cal/refit_r5a.log'):
        f = l.split()
        if len(f) > 10 and f[0].isdigit() and f[-2] == '/':
            i = int(f[0]); model[i] = float(f[-6].split('/')[0]); B[i] = float(f[-8])
    out = {}; L = ['test   N  readings (src: eff t -> rho)                                                            prior   B     mean    max     eff_r5b eff_r5c  pred mean/max']
    for i, T in sorted(K.items()):
        key = (T['b1'], T['b2']); s0 = M.s0(T['N']); b = B.get(i, 0.0); rh = []; desc = []
        for k in (18, 23):
            if (k, i) not in log: continue
            row = [r for r in rounds[k]['rows'] if r[0] == key[0] and r[1] == key[1]][0]
            sc, tms, mb = log[(k, i)]; t = tms / 1000.0; eff = 4.0 * row[4]; v = row[3] % 100
            ok = t < TT or any(x[3] in ('exact', 'origtrunc') for x in rep.get((i, R.R5TAG, row[2], v, round(row[4], 6)), []))
            if ok: rh.append((t - s0 - b) / eff * (F.get((i, v), 1.0) if v else 1.0)); desc.append('r%d: %.3f %.3f' % (k, eff, t))
        for k in (22,):
            if k not in rounds or (k, i) not in log: continue
            r = [x for x in rounds[k]['rows'] if x[0] == key[0] and x[1] == key[1]]
            if not r or r[0][3] // 100 != 0: continue
            vs = [x for x in rep.get((i, R.R5TAG, r[0][2], r[0][3] % 100, round(r[0][4], 6)), []) if x[0] == k and x[3] in ('exact', 'origtrunc')]
            if vs: rh.append((vs[0][2] - s0 - b) / (4.0 * r[0][4]) * RF); desc.append('f%d0: %.3f %.3f' % (k, 4.0 * r[0][4], vs[0][2]))
        if i not in PATCHED and i not in BEAM and i not in R4FAM:
            for k in (16, 17, 19, 20, 22):
                if k not in rounds or (k, i) not in log: continue
                r = [x for x in rounds[k]['rows'] if x[0] == key[0] and x[1] == key[1]]
                if not r or r[0][3] // 100 not in (2, 3): continue
                ob, var = R._origin(rounds[k]['base'], r[0][3])
                if var: continue
                vs = [x for x in rep.get((i, ob, r[0][2], var, round(r[0][4], 6)), []) if x[0] == k and x[3] in ('exact', 'origtrunc')]
                if not vs: continue
                rh.append((vs[0][2] - s0) / (4.0 * r[0][4]) * RF); desc.append('f%d: %.3f %.3f' % (k, 4.0 * r[0][4], vs[0][2]))
        pr = model.get(i)
        mean = S.mean(rh + ([pr] if pr else [])); mx = max(rh) if rh else mean
        e = max(0.5, min((TS - s0 - b) / mean, (TMAX - s0 - b) / mx))
        out[i] = e
        L.append('%3d %4d  %-92s %.4f  %4.2f  %.4f  %.4f   %.3f   %.3f    %.2f / %.2f' % (i, T['N'], '  '.join(desc), pr or 0, b, mean, mx,
                 a5[str(i)], e, s0 + b + e * mean, s0 + b + e * mx))
    json.dump(out, open(SL + '/r2cal/refit_r5c.json', 'w'), indent=1)
    open(SL + '/r2cal/refit_r5c.log', 'w').write('\n'.join(L) + '\n'); print('\n'.join(L))


if __name__ == '__main__':
    main()
