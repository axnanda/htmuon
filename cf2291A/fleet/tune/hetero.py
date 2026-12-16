#!/usr/bin/env python3
"""Instance (family) x knob interaction: for each focal knob k, fit the foldover difference model
  d_u = 2 sum_j b_j z_ju + 2 sum_f delta_f z_ku [family(u) = f]   (sum_f delta_f weighted to 0 by construction: b_k absorbed)
i.e. a family-specific slope for k on top of the pooled main effects of all other knobs, then test the spread of the family
slopes (Cochran Q ~ chi2(F-1)). usage: hetero.py DESIGN[:CLASS] ... (designs at mixed step scales are reported per step)"""
import sys, math, json
sys.argv, args = [sys.argv[0]], sys.argv[1:]
from analyze import *
from math import lgamma, exp, log

def chi2_sf(q, k):  # upper tail of chi2 with k dof (series for the regularized gamma)
    if q <= 0: return 1.0
    a, x = k / 2.0, q / 2.0
    # P(a,x) via series; Q = 1-P
    s, t, n = 1.0 / a, 1.0 / a, 0
    while t > 1e-12 * s and n < 1000:
        n += 1; t *= x / (a + n); s += t
    P = s * exp(-x + a * log(x) - lgamma(a))
    return max(0.0, 1.0 - P)

def family_slopes(rows, cls, scale, knobs=None):
    rows = [r for r in rows if cls == 'all' or CLASS[fam(r[0])] == cls]
    act = knobs or sorted(set(k for r in rows for k in r[1] if r[1][k] != 0))
    fams = sorted(set(fam(r[0]) for r in rows))
    d = np.array([r[2] - r[3] for r in rows]); out = {}
    for k in act:
        cols = [kk for kk in act if kk != k]
        X = [[2 * r[1][kk] for kk in cols] + [2 * r[1][k] * (fam(r[0]) == f) for f in fams] for r in rows]
        X = np.array(X, float)
        beta, *_ = np.linalg.lstsq(X, d, rcond=None)
        res = d - X @ beta; dof = len(d) - X.shape[1]
        XtXi = np.linalg.pinv(X.T @ X)
        cov = XtXi @ ((X * res[:, None] ** 2).T @ X) @ XtXi * len(d) / dof
        o = len(cols)
        b = beta[o:] / scale; se = np.sqrt(np.diag(cov)[o:]) / scale
        w = 1 / se ** 2; bm = float(np.sum(w * b) / np.sum(w))
        Q = float(np.sum(w * (b - bm) ** 2)); p = chi2_sf(Q, len(fams) - 1)
        tau2 = max(0.0, (Q - (len(fams) - 1)) / (np.sum(w) - np.sum(w * w) / np.sum(w)))   # DerSimonian-Laird between-family var
        out[k] = {'fams': fams, 'b': b.tolist(), 'se': se.tolist(), 'mean': bm, 'Q': Q, 'p': p, 'tau': math.sqrt(tau2)}
    return out

if __name__ == '__main__':
    res = {}
    for a in args:
        nm, cls, scale = (a.split(':') + ['all', '1'])[:3]
        rows = load([nm], res_override=f'{H}/res/scr_all.jsonl') if nm.startswith('scr') else load([nm])
        o = family_slopes(rows, cls, float(scale))
        res[a] = o
        print(f'== {a}: per-family slopes per step; Q test of equal slopes across families; tau = between-family sd of the slope')
        for k, v in sorted(o.items(), key=lambda kv: kv[1]['p']):
            fs = ' '.join(f'{f}:{b:+.3f}' for f, b in zip(v['fams'], v['b']))
            print(f"  {k:8s} mean {v['mean']:+.3f} tau {v['tau']:.3f} Q={v['Q']:.1f} p={v['p']:.3g} | {fs}")
    json.dump(res, open(f'{H}/hetero.json', 'w'))
