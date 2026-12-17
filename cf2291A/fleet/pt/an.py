#!/usr/bin/env python3
# an.py OUTDIR BASEARM : per-job 100*ln(arm/base) for every other arm, overall and per family (pNN), mean ± se.
import sys, os, math, collections
O, BA = sys.argv[1], sys.argv[2]
arms = sorted(d for d in os.listdir(O) if os.path.isdir(f'{O}/{d}') and d != BA)
def pts(a, b):
    p = f'{O}/{a}/{b}.pts'
    try: return float(open(p).read())
    except: return None
jobs = sorted(x[:-4] for x in os.listdir(f'{O}/{BA}') if x.endswith('.pts'))
def st(v):
    n = len(v); m = sum(v) / n; sd = (sum((x - m) ** 2 for x in v) / max(1, n - 1)) ** .5; se = sd / n ** .5 if n > 1 else 0
    return f"n={n:3d} {m:+.3f} ± {se:.3f} ({m / se if se > 0 else 0:+.1f} se)"
for a in arms:
    D = collections.defaultdict(list); bad = 0
    for b in jobs:
        x, y = pts(a, b), pts(BA, b)
        if x is None or y is None: continue
        if x <= 0 or y <= 0: bad += 1; continue
        d = 100 * math.log(x / y); D['ALL'].append(d); D[b.split('_')[0]].append(d)
    if not D: continue
    print(f'{a} - {BA}: {st(D["ALL"])}  zero/invalid={bad}')
    if len(sys.argv) > 3: print('   ' + '  '.join(f'{k}:{sum(v)/len(v):+.2f}' for k, v in sorted(D.items()) if k != 'ALL'))
