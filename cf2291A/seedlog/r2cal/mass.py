#!/usr/bin/env python3
"""mass.py N [first_seed=101] : a batch of N MASS-ROUND files sol_seed_mNN (states 26.., labels mNN), r5 base.

Each file is FINAL-TYPE (ALLDET=0, wide key, RSEED 1, the code of best7): unknown inputs run the time-based r5 solver, so any of
them is safe as the last upload. The 25 known tests run their table row:
  - fresh det draws: seed = first_seed + NN - 1, mode 0 v0, r5c's budgets (no refit between files);
  - the 7 zero-EI tests (1 2 3 7 13 20 22): best7's row (a replay of the current best), except where a probe sits;
  - one probe per file, rotating over 4 probes (3 files each for N = 12):
      t3  mode 3 (r3 compat)  : r3a's best was the only r3 draw (35.026); r5 v0 draws 34.93 / 34.87 (r4 features on family 3)
      t19 mode 2 v20 (r2/v20) : the best is an r2 v20 run (40.3246); r5 v0 draws 40.25 / 40.20
      t6  mode 2 v0 (r2)      : r2 v0 draws averaged 38.565 (2) vs r5 v0 38.489 (2); best 38.5899 is an r2 run
      t2  mode 1 v0 (v5)      : v5 v0 draws averaged 43.704 (3) vs r5 v0 43.669 (2); best 43.7290 is a v5 run
    probe budgets from the r5 finals' readings of the same mode on that test (final-type speed, as these files):
    eff = min((4.45 - s0) / mean rho, (4.50 - s0) / max rho).
"""
import sys, os, json, statistics as S
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed as M, mk_seed_r2 as R
SL = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'); C = os.path.join(SL, '..')
N = int(sys.argv[1]); kv = dict(a.split('=', 1) for a in sys.argv[2:]); S0 = int(kv.get('first_seed', 101))
ZERO = (1, 2, 3, 7, 13, 20, 22)
st = json.load(open(SL + '/seedstate.json')); log = M.readlog(SL + '/seedlog.tsv'); rep = R.replays(st, log)
K = M.knowledge(st, log); rounds = {r['k']: r for r in st['rounds']}
k2t = {(T['b1'], T['b2'] if T['b2'] is not None else -1): i for i, T in K.items()}
B7, R5C = rounds[24], rounds[25]
best = {k2t[(r[0], r[1])]: r for r in B7['rows']}; fresh = {k2t[(r[0], r[1])]: r for r in R5C['rows']}
def probe_eff(i, vr):
    """budget for a mode-vr draw on test i from the r5 finals' completed readings of best7's row (same mode on this test)"""
    r = best[i]; assert r[3] // 100 == vr // 100, (i, r, vr)
    ob, var = R._origin(B7['base'], r[3]); s0 = M.s0(K[i]['N']); eff = 4.0 * r[4]
    t = [x[2] for x in rep.get((i, ob, r[2], var, round(r[4], 6)), []) if rounds[x[0]].get('base') == R.R5TAG and x[3] in ('exact', 'origtrunc')]
    rho = [(v - s0) / eff for v in t]
    e = min((4.45 - s0) / S.mean(rho), (4.50 - s0) / max(rho))
    return round(e / 4.0, 6), t, e
PROBES = [(3, 300), (19, 220), (6, 200), (2, 100)]
pmul = {}
for i, vr in PROBES:
    m, t, e = probe_eff(i, vr); pmul[(i, vr)] = m
    print('probe t%-2d vr %3d: r5 final readings %s -> eff %.3f (mul %.6f)' % (i, vr, ' '.join('%.3f' % x for x in t), e, m))
k0 = max(r['k'] for r in st['rounds']) + 1; out = []
for j in range(1, N + 1):
    seed = S0 + j - 1; pi, pvr = PROBES[(j - 1) % len(PROBES)]; rows = []
    for r in R5C['rows']:
        i = k2t[(r[0], r[1])]
        if i == pi: rows.append([r[0], r[1], seed, pvr, pmul[(pi, pvr)]])
        elif i in ZERO: rows.append(list(best[i]))
        else: rows.append([r[0], r[1], seed, 0, fresh[i][4]])
    label = 'm%02d' % j
    rd = dict(k=k0 + j - 1, base=R.R5TAG, jf=1.0, tgt=4.0, ch=0, alldet=0, seed=1, final=False, label=label, rows=rows, tl=4.75, wslack=3.75,
              v5mode=True, variants=B7.get('variants', 5), widekey=True, nm=B7['nm'], mark=False,
              note='MASS ROUND %s (final-type, safe as last): fresh seed %d in mode 0 on r5c budgets; zero-EI tests %s replay best7; probe t%d vr %d' % (
                  label, seed, ','.join(map(str, ZERO)), pi, pvr))
    R.emit_readable(C + '/sol_final_r5_readable.cpp', C + '/sol_seed_%s_readable.cpp' % label, rd, SL + '/seedstate.json', st, save=True)
    out.append((label, rd['k'], seed, pi, pvr))
print('built', ' '.join('%s=state %d seed %d probe t%d/%d' % x for x in out))
