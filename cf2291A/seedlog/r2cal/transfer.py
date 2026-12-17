#!/usr/bin/env python3
"""transfer.py [rref=FILE[,FILE...]] : does each r3 patch transfer to the judge? Per test, plain r3 judge draws against plain r2
judge draws, written to seedlog/r3_transfer.txt (running table: re-run whenever r2c, r3a or another time-based upload is read).

plain r2 draws: rows that ran mode 0 / variant 0 in non-final rounds on the r2 base (rounds 8, 9, 11, ...)
plain r3 draws: rows that ran mode 0 / variant 0 in non-final rounds on the r3 base (r3a = state 13, ...) plus rref pastes of
                time-based r3 uploads (sol_final_r3.cpp)
A det draw read at >= 4.70 s counts only if a final reproduced it (an origtrunc run counts with its completed value).
diff %  = (mean r3 - mean r2) / mean r2 * 100
se %    = pooled per-draw sd (relative, from every test with >= 2 plain draws of one code: r2 draws and, once there are two,
          r3 draws) * sqrt(1/n2 + 1/n3)
z0      = diff / se (patch helps or hurts), zx = (diff - 0.7 * stand-in gain) / se (patch transfers as expected); the coordinator
          wants a flag at zx <= -2 for a patch.
The 16 tests r3 does not change (mode-0 output == mode-2 output on their stand-ins) are listed as a control: their diff measures
det r2 vs time-based r3 on the same code (expected about -0.04 %).
"""
import sys, os, json, math
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed as M, mk_seed_r2 as R
SL = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
GAIN = {3: 0.203, 10: 0.353, 23: 0.425, 12: 0.111, 25: 0.059, 8: 0.073, 21: 0.075, 6: 0.091, 19: 0.025}   # coordinator's fresh-file gate, %
PATCH = {3: 'c03', 10: 'c10', 23: 'c10', 8: 'c12', 12: 'c12', 21: 'c12', 25: 'c12', 6: 'c06', 19: 'c06'}


def main():
    kv = dict(x.split('=', 1) for x in sys.argv[1:])
    st = json.load(open(os.path.join(SL, 'seedstate.json'))); log = M.readlog(os.path.join(SL, 'seedlog.tsv'))
    rref = R.load_draws(kv['rref']) if 'rref' in kv else {}
    K = M.knowledge(st, log); rep = R.replays(st, log)
    d2, d3 = {}, {}
    for i, T in K.items():
        for rd in st['rounds']:
            if rd.get('final') or (rd['k'], i) not in log or rd.get('base') not in (R.R2TAG, R.R3TAG): continue
            row = [r for r in rd['rows'] if r[0] == T['b1'] and (r[1] < 0 or r[1] == T['b2'])]
            if not row or row[0][3] != 0: continue
            sc, tt = log[(rd['k'], i)][0], log[(rd['k'], i)][1] / 1000.0
            rl = rep.get((i, rd['base'], row[0][2], 0, round(row[0][4], 6)), [])
            ot = [x[1] for x in rl if x[3] == 'origtrunc']
            if ot: sc = max(ot)                     # the run's completed value (its banked reading was guard-truncated)
            elif tt >= 4.70 and not any(x[3] == 'exact' for x in rl): continue   # possibly guard-truncated det draw
            (d2 if rd['base'] == R.R2TAG else d3).setdefault(i, []).append(sc)
        d3.setdefault(i, []).extend(rref.get(i, []))
    # pooled relative per-draw variance from every test with >= 2 draws of one code
    ss = df = 0.0
    for D in (d2, d3):
        for i, x in D.items():
            if len(x) >= 2:
                m = sum(x) / len(x); ss += sum((v / m - 1) ** 2 for v in x); df += len(x) - 1
    sd = math.sqrt(ss / df) * 100 if df else float('nan')
    L = ['# r3 transfer table (r2cal/transfer.py): plain r3 judge draws vs plain r2 judge draws, per test', '#',
         '# pooled per-draw sd %.4f %% of the score (df %d)' % (sd, df), '#',
         'test patch  gain%%   n2  mean r2      n3  mean r3      diff%%     se%%     z0     zx(0.7 gain)']
    agg = {}
    for i in sorted(K):
        x2, x3 = d2.get(i, []), d3.get(i, [])
        if not x2 or not x3: continue
        m2, m3 = sum(x2) / len(x2), sum(x3) / len(x3)
        diff = (m3 - m2) / m2 * 100; se = sd * math.sqrt(1 / len(x2) + 1 / len(x3)); g = GAIN.get(i)
        z0 = diff / se; zx = (diff - 0.7 * g) / se if g is not None else float('nan')
        L.append('%3d  %-5s  %s  %2d  %10.4f  %2d  %10.4f  %+7.3f  %6.3f  %+6.2f  %s' % (
            i, PATCH.get(i, '-'), ('%+.3f' % g) if g is not None else '   -  ', len(x2), m2, len(x3), m3, diff, se, z0,
            ('%+6.2f%s' % (zx, '  <-- below -2 se' if zx <= -2 else '')) if g is not None else '  (control)'))
        a = agg.setdefault(PATCH.get(i, 'none'), [0.0, 0.0, 0.0]); w = 1 / se ** 2
        a[0] += w * diff; a[1] += w; a[2] += w * (0.7 * g if g is not None else 0.0)
    L += ['', 'patch   tests              diff%% (w)   se%%     z0     expected (0.7 gain)  zx']
    for p, tl in (('c03', '3'), ('c10', '10 23'), ('c12', '8 12 21 25'), ('c06', '6 19'), ('none', '16 unchanged (control)')):
        if p not in agg: continue
        s, w, e = agg[p]; d = s / w; se = 1 / math.sqrt(w); ex = e / w
        L.append('%-6s  %-18s %+7.3f    %6.3f  %+6.2f   %+7.3f            %s' % (
            p, tl, d, se, d / se, ex, ('%+6.2f%s' % ((d - ex) / se, '  <-- below -2 se' if (d - ex) / se <= -2 else '')) if p != 'none' else '  -'))
    out = os.path.join(SL, 'r3_transfer.txt'); open(out, 'w').write('\n'.join(L) + '\n'); print('\n'.join(L))


if __name__ == '__main__':
    main()
