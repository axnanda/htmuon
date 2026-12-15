#!/usr/bin/env python3
"""Compare knob effects at TL 1.15 vs 4.6 on the same design units (scr115 units 0..539 vs scr46h)."""
import sys, math
import numpy as np
sys.argv = ['x']
from analyze import *
r115 = load(['scr115'], res_override=f'{H}/res/scr_all.jsonl')
r46 = load(['scr46h'], res_override=f'{H}/res/scr_all.jsonl')
units46 = set((r[0], r[4]) for r in r46)
r115s = [r for r in r115 if (r[0], r[4]) in units46]
print('units 1.15 (same units):', len(r115s), ' 4.6:', len(r46))
for cls in ['all', 'ld', 'ls', 'mid']:
    a = fit(r115s, cls=cls, verbose=False); b = fit(r46, cls=cls, verbose=False)
    ba = np.array([a['knobs'][k]['b'] for k in NAMES]); bb = np.array([b['knobs'][k]['b'] for k in NAMES])
    sa = np.array([a['knobs'][k]['se_b'] for k in NAMES]); sb = np.array([b['knobs'][k]['se_b'] for k in NAMES])
    qa = np.array([a['knobs'][k]['q'] for k in NAMES]); qb = np.array([b['knobs'][k]['q'] for k in NAMES])
    # effects at +-1, +-2
    ea = np.array([[a['knobs'][k]['eff'][x][0] for x in (-2, -1, 1, 2)] for k in NAMES]).ravel()
    eb = np.array([[b['knobs'][k]['eff'][x][0] for x in (-2, -1, 1, 2)] for k in NAMES]).ravel()
    r = np.corrcoef(ba, bb)[0, 1]; re_ = np.corrcoef(ea, eb)[0, 1]
    # noise ceiling: expected corr if true slopes equal: var(true)/sqrt(var_a var_b)
    vt = max(np.var(ba) - np.mean(sa ** 2), 1e-12); vt2 = max(np.var(bb) - np.mean(sb ** 2), 1e-12)
    ceil = math.sqrt(vt / np.var(ba) * vt2 / np.var(bb))
    k = np.sum(ba * bb) / np.sum(ba * ba)
    print(f'class {cls:4s} resid sd 1.15={a["resid_sd"]:.3f} 4.6={b["resid_sd"]:.3f} | corr(slopes)={r:+.2f} (noise ceiling {ceil:.2f}) '
          f'corr(level effects)={re_:+.2f} | slope 4.6 on 1.15 = {k:.2f}')
    sig = [kn for i, kn in enumerate(NAMES) if abs(ba[i] / sa[i]) > 3 or abs(bb[i] / sb[i]) > 3]
    for kn in sig:
        i = NAMES.index(kn)
        print(f'    {kn:8s} 1.15: b {ba[i]:+.3f}±{sa[i]:.3f} q {qa[i]:+.3f}   4.6: b {bb[i]:+.3f}±{sb[i]:.3f} q {qb[i]:+.3f}')
