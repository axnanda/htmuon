#!/usr/bin/env python3
"""Regression analysis of foldover screening designs.
usage: analyze.py NAME [NAME...] [--class all|ld|ls|mid] [--quad]
Model per run r:  y_r = 100*ln(points_r) = mu_inst + sum_k b_k x_kr + sum_k q_k (x_kr^2 - c) + e_r
(instance fixed effects; foldover pairs make b orthogonal to mu and q).  se: OLS and HC1 (heteroskedasticity-robust).
Effects at levels -2,-1,+1,+2 relative to the default: b*x + q*x^2.
"""
import sys, os, json, math
import numpy as np
H = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, H)
from knobs import KNOBS, NAMES

CLASS = {}
for f in ['01', '02', '06', '11', '14', '15', '19']: CLASS[f] = 'ld'   # loose dense
for f in ['10', '23']: CLASS[f] = 'ls'                                # loose sparse S, Q=0
for f in ['03', '04', '16', '17', '08', '21']: CLASS[f] = 'mid'      # mid constrained
TRAIN = set(CLASS)                                                   # the 15 training families (proxy v1 tuning)
GATE5 = {'05': 'mid', '09': 'mid', '12': 'mid', '18': 'mid', '22': 'mid', '25': 'mid', '13': 'ld'}   # sol_merge v5 gates on v2.1
CLASS.update(GATE5)
def fam(inst): return inst[1:3]

def load(names, res_override=None):
    rows = []
    for nm in names:
        des = json.load(open(f'{H}/jobs/{nm}.design.json'))
        res = {}
        rf = res_override or f'{H}/res/{nm}.jsonl'
        for l in open(rf):
            d = json.loads(l); res[d['id']] = d['pts']
        for u in des:
            ip, im = f'{nm}_{u["unit"]}_p', f'{nm}_{u["unit"]}_m'
            if ip in res and im in res:
                if res[ip] <= 0 or res[im] <= 0:
                    print('INVALID', nm, u); continue
                rows.append((u['inst'], u['x'], 100 * math.log(res[ip]), 100 * math.log(res[im]), u['seed']))
    return rows

def fit_dummy(rows, knobs=NAMES, cls='all', verbose=True):
    """Model-free per-level effects: y = mu_inst + sum_k sum_{l in -2,-1,1,2} d_kl [x_k == l] + e (HC1 se)."""
    if cls != 'all': rows = [r for r in rows if CLASS[fam(r[0])] == cls]
    insts = sorted(set(r[0] for r in rows)); ii = {s: i for i, s in enumerate(insts)}
    L = (-2, -1, 1, 2); K = len(knobs); n = 2 * len(rows); o = len(insts)
    X = np.zeros((n, o + 4 * K)); y = np.zeros(n)
    for j, (inst, x, yp, ym, sd) in enumerate(rows):
        for s, yy, row in ((1, yp, 2 * j), (-1, ym, 2 * j + 1)):
            X[row, ii[inst]] = 1; y[row] = yy
            for k, kn in enumerate(knobs):
                v = s * x[kn]
                if v != 0: X[row, o + 4 * k + L.index(v)] = 1
    beta, *_ = np.linalg.lstsq(X, y, rcond=None)
    res = y - X @ beta; dof = n - X.shape[1]; s2 = res @ res / dof
    XtXi = np.linalg.pinv(X.T @ X)
    cov = XtXi @ ((X * res[:, None] ** 2).T @ X) @ XtXi * n / dof
    out = {}
    for k, kn in enumerate(knobs):
        out[kn] = {l: (beta[o + 4 * k + i], math.sqrt(cov[o + 4 * k + i, o + 4 * k + i])) for i, l in enumerate(L)}
    if verbose:
        print(f"[level dummies] class={cls} runs={n} resid_sd={math.sqrt(s2):.3f}")
        for kn in knobs:
            print(f"{kn:8s} " + ' '.join(f"{l:+d}:{out[kn][l][0]:+6.3f}±{out[kn][l][1]:.3f}" for l in L))
    return out

def fit(rows, knobs=NAMES, quad=True, cls='all', verbose=True, robust=True):
    if cls != 'all': rows = [r for r in rows if CLASS[fam(r[0])] == cls]
    insts = sorted(set(r[0] for r in rows)); ii = {s: i for i, s in enumerate(insts)}
    K = len(knobs); n = 2 * len(rows)
    ncol = len(insts) + K + (K if quad else 0)
    X = np.zeros((n, ncol)); y = np.zeros(n)
    for j, (inst, x, yp, ym, sd) in enumerate(rows):
        for s, yy, row in ((1, yp, 2 * j), (-1, ym, 2 * j + 1)):
            X[row, ii[inst]] = 1; y[row] = yy
            for k, kn in enumerate(knobs):
                v = s * x[kn]
                X[row, len(insts) + k] = v
                if quad: X[row, len(insts) + K + k] = v * v - 2.0
    beta, *_ = np.linalg.lstsq(X, y, rcond=None)
    res = y - X @ beta
    dof = n - ncol
    s2 = res @ res / dof
    XtXi = np.linalg.pinv(X.T @ X)
    cov = s2 * XtXi
    if robust:
        meat = (X * res[:, None] ** 2).T @ X
        covr = XtXi @ meat @ XtXi * n / dof
        cov = np.maximum(cov, covr) if False else covr
    out = {'n_runs': n, 'n_units': len(rows), 'resid_sd': math.sqrt(s2), 'dof': dof, 'knobs': {}}
    o = len(insts)
    for k, kn in enumerate(knobs):
        b = beta[o + k]; vb = cov[o + k, o + k]
        q = beta[o + K + k] if quad else 0.0
        vq = cov[o + K + k, o + K + k] if quad else 0.0
        cbq = cov[o + k, o + K + k] if quad else 0.0
        eff = {}
        for x in (-2, -1, 1, 2):
            m = b * x + q * x * x
            v = x * x * vb + x ** 4 * vq + 2 * x ** 3 * cbq
            eff[x] = (m, math.sqrt(max(v, 0)))
        out['knobs'][kn] = {'b': b, 'se_b': math.sqrt(vb), 'q': q, 'se_q': math.sqrt(vq), 'eff': eff}
    if verbose:
        print(f"class={cls} units={len(rows)} runs={n} resid_sd={math.sqrt(s2):.3f} dof={dof}")
        print(f"{'knob':8s} {'slope/step':>14s} {'t':>6s} {'curv':>14s} {'t':>6s} | {'eff -2':>13s} {'eff -1':>13s} {'eff +1':>13s} {'eff +2':>13s}")
        for kn in sorted(knobs, key=lambda k: -abs(out['knobs'][k]['b'] / out['knobs'][k]['se_b'])):
            d = out['knobs'][kn]
            e = ' '.join(f"{d['eff'][x][0]:+6.3f}±{d['eff'][x][1]:.3f}" for x in (-2, -1, 1, 2))
            print(f"{kn:8s} {d['b']:+7.4f}±{d['se_b']:.4f} {d['b'] / d['se_b']:+6.1f} {d['q']:+7.4f}±{d['se_q']:.4f} {d['q'] / max(d['se_q'], 1e-12):+6.1f} | {e}")
    return out

if __name__ == '__main__':
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    cls = 'all'
    for a in sys.argv[1:]:
        if a.startswith('--class='): cls = a.split('=')[1]
    rows = load(args)
    if '--dummy' in sys.argv: fit_dummy(rows, cls=cls)
    else: fit(rows, cls=cls)

def fit_diff(rows, knobs=NAMES, cls='all', verbose=True, scale=1.0):
    """Slopes from foldover differences only: d_u = y(+z)-y(-z) = 2 sum_k b_k z_k + odd terms + e.
    Even-order terms (curvature, all 2-factor interactions, instance effect) cancel exactly. HC1 se."""
    if cls != 'all': rows = [r for r in rows if CLASS[fam(r[0])] == cls]
    n = len(rows); K = len(knobs)
    X = np.array([[2 * r[1][k] for k in knobs] for r in rows], float); d = np.array([r[2] - r[3] for r in rows])
    beta, *_ = np.linalg.lstsq(X, d, rcond=None)
    res = d - X @ beta; dof = n - K; s2 = res @ res / dof
    XtXi = np.linalg.pinv(X.T @ X)
    cov = XtXi @ ((X * res[:, None] ** 2).T @ X) @ XtXi * n / dof
    out = {kn: (beta[i], math.sqrt(cov[i, i])) for i, kn in enumerate(knobs)}
    if verbose:
        print(f"[diff] class={cls} units={n} resid sd of d={math.sqrt(s2):.3f} (per run {math.sqrt(s2 / 2):.3f})")
    return out, math.sqrt(s2)

def fit_sum(rows, knobs=NAMES, cls='all', verbose=True):
    """Curvatures from pair sums: s_u = y(+z)+y(-z) = 2 mu_inst + 2 sum_k q_k (z_k^2-2) + even interactions + e."""
    if cls != 'all': rows = [r for r in rows if CLASS[fam(r[0])] == cls]
    insts = sorted(set(r[0] for r in rows)); ii = {s: i for i, s in enumerate(insts)}
    n = len(rows); K = len(knobs); o = len(insts)
    X = np.zeros((n, o + K)); s = np.array([r[2] + r[3] for r in rows])
    for j, r in enumerate(rows):
        X[j, ii[r[0]]] = 2
        for i, k in enumerate(knobs): X[j, o + i] = 2 * (r[1][k] ** 2 - 2)
    beta, *_ = np.linalg.lstsq(X, s, rcond=None)
    res = s - X @ beta; dof = n - X.shape[1]; s2 = res @ res / dof
    XtXi = np.linalg.pinv(X.T @ X)
    cov = XtXi @ ((X * res[:, None] ** 2).T @ X) @ XtXi * n / dof
    out = {kn: (beta[o + i], math.sqrt(cov[o + i, o + i])) for i, kn in enumerate(knobs)}
    if verbose:
        print(f"[sum] class={cls} units={n} resid sd of s={math.sqrt(s2):.3f}")
    return out, math.sqrt(s2)

def table(rows, cls='all', knobs=NAMES, sortkey=True):
    b, sdd = fit_diff(rows, knobs, cls, verbose=False); q, sds = fit_sum(rows, knobs, cls, verbose=False)
    print(f"class={cls}: resid sd per run, diff part {sdd / math.sqrt(2):.3f}, sum part {sds / math.sqrt(2):.3f}")
    print(f"{'knob':8s} {'slope/step':>15s} {'t':>5s} {'curv/step^2':>15s} {'t':>5s} | effects vs default: -2 -1 +1 +2 (se)")
    ks = sorted(knobs, key=lambda k: -abs(b[k][0] / b[k][1])) if sortkey else knobs
    for k in ks:
        bb, sb = b[k]; qq, sq = q[k]
        effs = ' '.join(f"{bb * x + qq * x * x:+.3f}({math.sqrt(x * x * sb * sb + x ** 4 * sq * sq):.3f})" for x in (-2, -1, 1, 2))
        print(f"{k:8s} {bb:+.4f}±{sb:.4f} {bb / sb:+5.1f} {qq:+.4f}±{sq:.4f} {qq / sq:+5.1f} | {effs}")
    return b, q
