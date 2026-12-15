#!/usr/bin/env python3
# cmpb.py SEEDS... : paired % (100*ln(merge/g4)) by class: mid (gated), loose (80% full), constrained (rest)
import sys, os, math, collections
seeds = sys.argv[1:]; H = os.path.dirname(os.path.abspath(__file__))
MID = {'03', '04', '08', '16', '17', '21', '03q', '16q'}; LOOSE = {'01', '02', '06', '10', '11', '13', '14', '15', '19', '23', '24'}
cls = collections.defaultdict(list); per = collections.defaultdict(list); bad = 0
for sd in seeds:
    A = f'{H}/runs/sol_g4_k{sd}'; B = f'{H}/runs/sol_merge_k{sd}'
    for f in sorted(os.listdir(B)):
        if not f.endswith('.pts') or not os.path.exists(f'{A}/{f}'): continue
        a = float(open(f'{A}/{f}').read()); b = float(open(f'{B}/{f}').read())
        if a <= 0 or b <= 0: bad += 1; continue
        t = f[1:].split('_s')[0]; v = 100 * math.log(b / a)
        c = 'mid' if t in MID else 'loose' if t in LOOSE else 'constrained'
        cls[c].append(v); cls['all'].append(v); per[t].append(v)
def st(v):
    k = len(v); m = sum(v) / k; sd = (sum((x - m) ** 2 for x in v) / max(1, k - 1)) ** .5
    return f"n={k} mean {m:+.3f} se {sd / k ** .5:.3f} wins {sum(x > 0 for x in v)}/{k}"
for c in ['all', 'mid', 'loose', 'constrained']: print(f"{c:12s} {st(cls[c])}")
print('per test:', ' '.join(f"{t}:{sum(v)/len(v):+.2f}" for t, v in sorted(per.items())))
print('invalid/zero:', bad)
