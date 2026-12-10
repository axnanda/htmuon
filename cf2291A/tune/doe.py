#!/usr/bin/env python3
"""Randomised 3-level factorial screening of the solver knobs (all factors varied simultaneously).

Every run draws each factor independently from {lo, default, hi} (balanced per instance), so each run contributes to
the estimate of every factor: main effects for ~16 knobs cost about as much as one A/B test.
Analysis: OLS with instance fixed effects on relative points (% of the instance mean), dummy coded per factor level
(coefficient = effect of moving that knob from its default to lo / hi, averaged over the design), HC1 robust SE.

usage: doe.py run  NAME ROUNDS [--sets all] [--tl 4.6] [-P 4]
       doe.py show NAME [--sets ...] [--min-n N] [--max-n N]
"""
import sys, os, random, math, json
import numpy as np
import th

SRC = 'tune/ksol.cpp'

# name -> (lo, default, hi)
FACTORS = {
    'pM':    (8, 18, 30),            # Metropolis share in % (100 - PHB - PHS)
    'swF':   (0.06, 12 / 82, 0.30),  # heat-bath swap share of the heat-bath moves
    'mNb':   (1 / 3, 1, 3),          # weight multipliers inside the Metropolis group: nb-guided block moves
    'mCy':   (1 / 3, 1, 3),          # 3-cycles
    'mSw':   (1 / 3, 1, 3),          # pair swaps
    'mRv':   (1 / 3, 1, 3),          # short reversals
    'PLONG': (5, 15, 40),
    'DS':    (5, 12, 30),
    'KN':    (4, 8, 16),
    'LEN1':  (96, 128, 176),         # P(segment length 1) in 1/256 (rest split evenly between 2 and 3)
    'LENMAX': (3, 3, 6),             # lo == default: effectively a 2-level factor
    'SKIPLO': (8, 26, 64),           # hop-insertion rate (of 128) on instances without many narrow windows
    'SKIPHI': (64, 128, 128),        # ... on instances with >=2 % narrow windows (lo only)
    'T0M':   (0.6, 1.0, 1.7),
    'T1M':   (0.4, 1.0, 3.0),
    'REBTH': (0.005, 0.02, 0.08),
    'FASTN': (50, 100, 250),
    'RUNM':  (0.5, 1, 2),            # multiplier on the number of restarts (8/5/3/2/1 for N<=40/70/110/160/else)
    'TC0':   (0.4, 1, 2.5),          # phase-0 (cost-only) temperature multiplier; only matters when the start is over budget
}
FN = list(FACTORS)


def default_runs(n):
    return 8 if n <= 40 else 5 if n <= 70 else 3 if n <= 110 else 2 if n <= 160 else 1


def make_env(lv, n):
    """lv: {factor: -1|0|1} -> env dict for the knob binary (instance size n needed for the restart rule)."""
    v = {k: FACTORS[k][lv.get(k, 0) + 1] for k in FN}
    e = {}
    hb = 100 - v['pM']
    phs = int(round(hb * v['swF']))
    phb = hb - phs
    if phb != 70:
        e['PHB'] = phb
    if phs != 12:
        e['PHS'] = phs
    w = {'nb': 25 * v['mNb'], 'blk': 30.0, 'cy': 20 * v['mCy'], 'sw': 15 * v['mSw'], 'rv': 10 * v['mRv']}
    tot = sum(w.values())
    pnb, pcy, psw, prv = (int(round(100 * w[k] / tot)) for k in ('nb', 'cy', 'sw', 'rv'))
    if pnb != 25:
        e['PNB'] = pnb
    if pcy != 20:
        e['PCY'] = pcy
    if psw != 15:
        e['PSW'] = psw
    if prv != 10:
        e['PRV'] = prv
    for k in ('PLONG', 'DS', 'KN', 'LENMAX', 'SKIPLO', 'SKIPHI', 'T0M', 'T1M', 'REBTH', 'FASTN', 'TC0'):
        if lv.get(k, 0) != 0 and v[k] != FACTORS[k][1]:
            e[k] = v[k]
    if lv.get('LEN1', 0) != 0:
        p1 = v['LEN1']
        p2 = (256 - p1) // 2
        e['LENP'] = f'{p1}:{p2}'
    if lv.get('RUNM', 0) != 0:
        r = max(1, int(round(default_runs(n) * v['RUNM'])))
        if r != default_runs(n):
            e['RUNS'] = r
    return e


def design_jobs(name, rounds, insts, tl, b):
    """Deterministic design: for instance i, factor k: a balanced random sequence of levels over blocks of 3 rounds."""
    jobs = []
    for i in insts:
        rng = random.Random(f'{name}|{i}')
        seqs = {}
        for k in FN:
            s = []
            while len(s) < rounds:
                blk = [-1, 0, 1]
                rng.shuffle(blk)
                s += blk
            seqs[k] = s
        for r in range(rounds):
            lv = {k: seqs[k][r] for k in FN}
            j = th.job(b, make_env(lv, th.inst_n(i)), i, 1000 + r, tl)
            j['lv'] = lv
            j['round'] = r
            jobs.append(j)
    return jobs


def cmd_run(name, rounds, sets, tl, P):
    b = th.build(SRC)
    insts = sorted(set(sum((th.inst_list(s) for s in sets.split(',')), [])))
    jobs = design_jobs(name, rounds, insts, tl, b)
    rng = random.Random(4242)
    jobs = th.blocked_order(jobs, lambda j: j['round'], rng)
    jobs.sort(key=lambda j: j['round'])  # rounds in order, random order inside each round
    th.run_jobs(jobs, P=P, tag=f'doe {name}')


def fit(rows, quiet=False, title=''):
    """rows: list of (inst, lv dict, pts). Returns {(factor, level): (coef %, se %)}."""
    insts = sorted(set(r[0] for r in rows))
    ii = {i: k for k, i in enumerate(insts)}
    cols = []
    for k in FN:
        lo, de, hi = FACTORS[k]
        if lo != de:
            cols.append((k, -1))
        if hi != de:
            cols.append((k, 1))
    n = len(rows)
    X = np.zeros((n, len(cols)))
    y = np.zeros(n)
    g = np.zeros(n, dtype=int)
    for t, (i, lv, pts) in enumerate(rows):
        for c, (k, l) in enumerate(cols):
            if lv[k] == l:
                X[t, c] = 1.0
        y[t] = pts
        g[t] = ii[i]
    # relative points in % of the instance mean, within-instance centring of y and X (instance fixed effects)
    ng = len(insts)
    cnt = np.bincount(g, minlength=ng).astype(float)
    my = np.bincount(g, weights=y, minlength=ng) / cnt
    y = 100.0 * (y / my[g] - 1.0)
    for c in range(X.shape[1]):
        mx = np.bincount(g, weights=X[:, c], minlength=ng) / cnt
        X[:, c] -= mx[g]
    beta, *_ = np.linalg.lstsq(X, y, rcond=None)
    res = y - X @ beta
    XtXi = np.linalg.pinv(X.T @ X)
    meat = (X * (res ** 2)[:, None]).T @ X
    dof = max(1, n - ng - X.shape[1])
    cov = XtXi @ meat @ XtXi * (n / dof)
    se = np.sqrt(np.diag(cov))
    out = {cols[c]: (beta[c], se[c]) for c in range(len(cols))}
    if not quiet:
        sd_raw = float(np.std(y))
        print(f'-- {title}: runs={n} instances={ng} resid sd={float(np.std(res)):.4f}% (raw {sd_raw:.4f}%)')
        for k in FN:
            lo, de, hi = FACTORS[k]
            parts = []
            for l, val in ((-1, lo), (1, hi)):
                if (k, l) in out:
                    bcoef, s = out[(k, l)]
                    z = bcoef / s if s > 0 else 0
                    flag = '***' if abs(z) > 3.3 else '** ' if abs(z) > 2.6 else '*  ' if abs(z) > 2 else '   '
                    parts.append(f'{str(round(val, 3)):>6s}: {bcoef:+.4f} ±{s:.4f} {flag}')
                else:
                    parts.append(' ' * 28)
            print(f'   {k:<7s} (def {str(round(de, 3)):>5s})  ' + '   '.join(parts))
    return out


def load_rows(name, rounds, insts, tl):
    b = th.build(SRC)
    rows = []
    for j in design_jobs(name, rounds, insts, tl, b):
        r = th.get(j)
        if r is not None:
            rows.append((j['i'], j['lv'], r['pts'], r))
    return rows


def cmd_show(name, rounds, sets, tl, min_n=0, max_n=10 ** 9):
    insts = sorted(set(sum((th.inst_list(s) for s in sets.split(',')), [])))
    insts = [i for i in insts if min_n <= th.inst_n(i) <= max_n]
    rows = load_rows(name, rounds, insts, tl)
    bad = [r for r in rows if not r[3]['ok']]
    print(f'design {name}: {len(rows)} runs found, invalid={len(bad)}, max wall={max(r[3]["w"] for r in rows):.2f}s')
    for r in bad[:10]:
        print('   INVALID', r[0], r[3]['e'], r[3].get('why'))
    rows3 = [(r[0], r[1], r[2]) for r in rows]
    groups = [
        ('ALL', lambda i: True),
        ('main N>=300 (big)', lambda i: th.inst_set(i) == 'main' and th.inst_n(i) >= 300),
        ('main N=500', lambda i: th.inst_set(i) == 'main' and th.inst_n(i) == 500),
        ('main N=300-400', lambda i: th.inst_set(i) == 'main' and 300 <= th.inst_n(i) <= 400),
        ('main+small N=90-200', lambda i: th.inst_set(i) in ('main', 'small') and 90 <= th.inst_n(i) <= 200),
        ('main+small N=45-60', lambda i: th.inst_set(i) in ('main', 'small') and 45 <= th.inst_n(i) <= 60),
        ('main+small N<=30', lambda i: th.inst_set(i) in ('main', 'small') and th.inst_n(i) <= 30),
        ('tight', lambda i: th.inst_set(i) == 'tight'),
        ('pinned', lambda i: th.inst_set(i) == 'pinned'),
    ]
    for f in range(13):
        groups.append((f'family {f}', lambda i, f=f: th.inst_fam(i) == f))
    for nm, fn in groups:
        sub = [r for r in rows3 if fn(r[0])]
        if len(sub) >= 60:
            fit(sub, title=nm)


if __name__ == '__main__':
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument('cmd')
    ap.add_argument('name')
    ap.add_argument('rounds', type=int)
    ap.add_argument('--sets', default='all')
    ap.add_argument('--tl', type=float, default=4.6)
    ap.add_argument('-P', type=int, default=4)
    ap.add_argument('--min-n', type=int, default=0)
    ap.add_argument('--max-n', type=int, default=10 ** 9)
    a = ap.parse_args()
    if a.cmd == 'run':
        cmd_run(a.name, a.rounds, a.sets, a.tl, a.P)
    else:
        cmd_show(a.name, a.rounds, a.sets, a.tl, a.min_n, a.max_n)
