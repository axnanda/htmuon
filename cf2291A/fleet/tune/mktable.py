#!/usr/bin/env python3
"""Knob tables for RESULT.md (every knob, including the nulls).
usage: mktable.py FINAL_CENTER.json ROUND:CLASS ... > knob_tables.md
  Table A: screening at 4.6 s (540 foldover pairs, 55 knobs moved at once): effect of -2,-1,+1,+2 steps vs the sol_g4
           default (all 15 families), slope per step for each class, and the slope at 1.15 s (1080 pairs).
  Table B: local slopes (per step) in the refinement rounds (half-step designs around the moving center; blank = not active).
  Table C: final values per class (sol_tune.cpp).
Effects are 100*ln(points) differences, i.e. % of score; +-1 se (HC1)."""
import sys, json, math
sys.argv, args = [sys.argv[0]], sys.argv[1:]
from analyze import *
from knobs import KNOBS, value, env_for
final = json.load(open(args[0])); rounds = args[1:]
r46 = load(['scr46h'], res_override=f'{H}/res/scr_all.jsonl')
r115 = load(['scr115'], res_override=f'{H}/res/scr_all.jsonl')
S = {c: (fit_diff(r46, NAMES, c, verbose=False)[0], fit_sum(r46, NAMES, c, verbose=False)[0]) for c in ['all', 'ld', 'mid', 'ls']}
S115 = fit_diff(r115, NAMES, 'all', verbose=False)[0]
def loc(name, cls, scale=0.5):
    rows = load([name])
    act = sorted(set(k for r in rows if CLASS[fam(r[0])] == cls for k in r[1] if r[1][k] != 0))
    b = fit_diff(rows, act, cls, verbose=False)[0]
    return {k: (v[0] / scale, v[1] / scale) for k, v in b.items()}
R = {s: loc(*s.split(':')) for s in rounds}
def lvl(k):
    if k[3] == 'tour': return 'TOURP=0 / TOURP=64 / **k=2** / k=3 / k=4'
    if k[3] == 'trymid': return 'off / off / **off** / 4 / 9 tries'
    return ' / '.join((f'**{value(k, x):.4g}**' if x == 0 else f'{value(k, x):.4g}') for x in (-2, -1, 0, 1, 2))
def eff(b, q, x):
    m = b[0] * x + q[0] * x * x; s = math.sqrt(x * x * b[1] ** 2 + x ** 4 * q[1] ** 2)
    t = abs(m) / s if s else 0
    return (f'**{m:+.3f}**' if t >= 3 else f'{m:+.3f}') + f'±{s:.3f}'
def sl(b):
    t = abs(b[0]) / b[1] if b[1] else 0
    return (f'**{b[0]:+.3f}**' if t >= 3 else f'{b[0]:+.3f}') + f'±{b[1]:.3f}'
print('### Table A — screening (4.6 s; bold = |t| >= 3)\n')
hdr = ['knob', 'group', 'levels -2 / -1 / **0** / +1 / +2', 'eff -2', 'eff -1', 'eff +1', 'eff +2', 'slope ld', 'slope mid', 'slope ls', 'slope all @1.15 s']
print('| ' + ' | '.join(hdr) + ' |'); print('|' + '---|' * len(hdr))
for k in KNOBS:
    n = k[0]; b, q = S['all'][0][n], S['all'][1][n]
    print('| ' + ' | '.join([n, k[5], lvl(k), eff(b, q, -2), eff(b, q, -1), eff(b, q, 1), eff(b, q, 2),
                             sl(S['ld'][0][n]), sl(S['mid'][0][n]), sl(S['ls'][0][n]), sl(S115[n])]) + ' |')
print('\n### Table B — local slopes per step in the refinement rounds (bold = |t| >= 3; blank = knob not in that design)\n')
hdr = ['knob'] + rounds
print('| ' + ' | '.join(hdr) + ' |'); print('|' + '---|' * len(hdr))
for k in KNOBS:
    n = k[0]
    cells = [sl(R[s][n]) if n in R[s] else '' for s in rounds]
    if any(cells): print('| ' + ' | '.join([n] + cells) + ' |')
print('\n### Table C — final values (sol_tune.cpp; "=" = sol_g4 default)\n')
print('| knob | sol_g4 default | ld | mid | ls |'); print('|---|---|---|---|---|')
for k in KNOBS:
    n = k[0]; row = []
    for c in ['ld', 'mid', 'ls']:
        x = final.get(c, {}).get(n, 0)
        e = env_for({n: x}) if x else {}
        if k[3] in ('muli', 'addi') and e and int(list(e.values())[0]) == k[2]: e = {}   # rounds back to the default
        row.append(', '.join(f'{a}={v}' for a, v in e.items()) if e else '=')
    if any(r != '=' for r in row):
        d = 'TOURP=128,TOURK=2' if k[3] == 'tour' else ('off' if k[3] == 'trymid' else f'{k[2]}')
        print('| ' + ' | '.join([n, d] + row) + ' |')
