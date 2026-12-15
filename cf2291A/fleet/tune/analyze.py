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
