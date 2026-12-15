#!/usr/bin/env python3
"""Knob table for RESULT.md: every knob, screening effects at 4.6 s (all classes and per class) and local slopes in the
refinement rounds.  usage: mktable.py FINAL_CENTER.json > knob_table.md"""
import sys, json, math
sys.argv, args = [sys.argv[0]], sys.argv[1:]
from analyze import *
from knobs import KNOBS, value, env_for
final = json.load(open(args[0]))
r46 = load(['scr46h'], res_override=f'{H}/res/scr_all.jsonl')
r115 = load(['scr115'], res_override=f'{H}/res/scr_all.jsonl')
S = {}
for c in ['all', 'ld', 'mid', 'ls']:
    S[c] = (fit_diff(r46, NAMES, c, verbose=False)[0], fit_sum(r46, NAMES, c, verbose=False)[0])
S115 = fit_diff(r115, NAMES, 'all', verbose=False)[0]
# refinement rounds (z unit = half step -> convert to per step)
R = {}
def loc(name, cls, scale=0.5):
    rows = load([name])
    act = sorted(set(k for r in rows if CLASS[fam(r[0])] == cls for k in r[1] if r[1][k] != 0))
    b = fit_diff(rows, act, cls, verbose=False)[0]
    return {k: (v[0] / scale, v[1] / scale) for k, v in b.items()}
extra = [a for a in args[1:]]
for spec in extra:            # e.g. r1:ld r1:mid ls1:ls ls2:ls
    nm, c = spec.split(':'); R[spec] = loc(nm, c)
def lvl(k):
    if k[3] == 'tour': return 'off / p=.5 / k=2 / k=3 / k=4'
    if k[3] == 'trymid': return 'off/off/off/4/9'
    return ' / '.join(f'{value(k, x):.4g}' for x in (-2, -1, 0, 1, 2))
def eff(b, q, x):
    m = b[0] * x + q[0] * x * x; s = math.sqrt(x * x * b[1] ** 2 + x ** 4 * q[1] ** 2); return f'{m:+.3f}±{s:.3f}'
def sl(b): return f'{b[0]:+.3f}±{b[1]:.3f}'
hdr = ['knob', 'levels -2/-1/0/+1/+2', 'all: eff -1 step', 'all: eff +1 step', 'slope/step all', 'slope ld', 'slope mid',
       'slope ls', 'slope all @1.15 s'] + [f'local slope {s}' for s in extra] + ['final ld / mid / ls']
print('| ' + ' | '.join(hdr) + ' |'); print('|' + '---|' * len(hdr))
for k in KNOBS:
    n = k[0]
    b, q = S['all'][0][n], S['all'][1][n]
    cells = [n, lvl(k), eff(b, q, -1), eff(b, q, 1), sl(b), sl(S['ld'][0][n]), sl(S['mid'][0][n]), sl(S['ls'][0][n]), sl(S115[n])]
    for s in extra: cells.append(sl(R[s][n]) if n in R[s] else '')
    fv = []
    for c in ['ld', 'mid', 'ls']:
        x = final.get(c, {}).get(n, 0)
        if x == 0: fv.append('=')
        else:
            e = env_for({n: x}); fv.append(','.join(f'{a}={v}' for a, v in e.items()) if e else '=')
    cells.append(' / '.join(fv))
    print('| ' + ' | '.join(cells) + ' |')
