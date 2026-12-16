#!/usr/bin/env python3
# anv3b.py OUTDIR ARMS_FILE : q4 queue with one "on" arm (base) and three off arms; per job 100*ln(base/arm), per family and overall.
import sys, os, math, collections
O, AF = sys.argv[1], sys.argv[2]
arms = [l.split('|') for l in open(AF).read().split('\n') if l.strip()]
names = [a[0] for a in arms]; envs = [a[1] for a in arms]
def pts(arm, b):
    p = f'{O}/{arm}/{b}.pts'
    if not os.path.exists(p): return None
    s = open(p).read().strip(); return float(s) if s else None
def st(v):
    n = len(v); m = sum(v) / n
    if n < 2: return m, 0.0
    return m, (sum((x - m) ** 2 for x in v) / (n - 1)) ** .5 / n ** .5
jobs = sorted(x[:-4] for x in os.listdir(f'{O}/{names[0]}') if x.endswith('.pts'))
R = collections.defaultdict(lambda: collections.defaultdict(list)); bad = 0; nj = 0
for b in jobs:
    fam = int(b.split('_')[0][1:]); v = [pts(n, b) for n in names]
    if None in v: continue
    if min(v) <= 0: bad += 1; continue
    nj += 1
    for k in range(1, len(names)): R[f'{names[0]} - {names[k]} ({envs[k]})'][fam].append(100 * math.log(v[0] / v[k]))
print(f'{O}: jobs {nj}, zero/invalid {bad}')
for lab, D in R.items():
    allv = [x for f in D for x in D[f]]; m, se = st(allv)
    print(f'  {lab}: {m:+.3f}% ± {se:.3f} ({m / se if se else 0:+.1f} se), n={len(allv)}, wins {sum(x > 0 for x in allv)}/{len(allv)}  | ' +
          '  '.join(f'{f:02d}:{st(D[f])[0]:+.2f}±{st(D[f])[1]:.2f}' for f in sorted(D)))
