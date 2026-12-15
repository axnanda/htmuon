#!/usr/bin/env python3
"""Proposes a new per-class center from a foldover design: per knob maximize b~*D + q~*D^2 over D in [-dmax, dmax] (steps),
b~ = b*max(0,1-tb0^2/t^2) (shrink, zero below |t|<tb0), q~ = q if q<0 and |tq|>2 else qprior (weak concavity prior).
usage: step.py OUT.json NAME [NAME..] [--old=CENTER.json] [--scale=1] [--tb0=2] [--dmax=1] [--qprior=-0.02] [--classes=ld,mid,ls]"""
import sys, json, math
sys.argv, args = [sys.argv[0]], sys.argv[1:]
from analyze import *
opts = {a.split('=')[0][2:]: a.split('=')[1] for a in args if a.startswith('--')}
pos = [a for a in args if not a.startswith('--')]
out, names = pos[0], pos[1:]
old = json.load(open(opts['old'])) if 'old' in opts else {}
scale = float(opts.get('scale', 1)); tb0 = float(opts.get('tb0', 2)); dmax = float(opts.get('dmax', 1)); qp = float(opts.get('qprior', -0.02))
classes = opts.get('classes', 'ld,mid,ls').split(',')
rows = []
for nm in names:
    rows += load([nm], res_override=f'{H}/res/{opts.get("res", "scr_all")}.jsonl') if nm.startswith('scr') else load([nm])
new = {c: dict(old.get(c, {})) for c in ['ld', 'mid', 'ls']}
for c in classes:
    act = sorted(set(k for r in rows if CLASS[fam(r[0])] == c for k in r[1] if r[1][k] != 0))
    b, _ = fit_diff(rows, act, c, verbose=False); q, _ = fit_sum(rows, act, c, verbose=False)
    for k in act:
        bb, sb = b[k][0] / scale, b[k][1] / scale; qq, sq = q[k][0] / scale ** 2, q[k][1] / scale ** 2
        t = bb / sb; bt = bb * max(0.0, 1 - tb0 * tb0 / (t * t)) if t != 0 else 0
        qt = qq if (qq < 0 and qq / sq < -2) else qp
        best, bv = 0.0, 0.0
        for i in range(-20, 21):
            D = dmax * i / 20; v = bt * D + qt * D * D
            if v > bv + 1e-12: best, bv = D, v
        if k in ('TOUR', 'TRYMID'): best = float(round(best))
        if abs(best) > 1e-9:
            new[c][k] = round(new[c].get(k, 0) + best, 3)
            print(f'{c:4s} {k:8s} b={bb:+.4f}±{sb:.4f} (t {t:+.1f}) q={qq:+.4f}±{sq:.4f} -> move {best:+.2f} step (pred {bv:+.3f}%)')
json.dump(new, open(out, 'w'), indent=1, sort_keys=True)
print(json.dumps(new, sort_keys=True))
