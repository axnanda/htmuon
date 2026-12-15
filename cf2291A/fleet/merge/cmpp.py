#!/usr/bin/env python3
# cmpp.py [--v2] OUTDIR... : paired % 100*ln(B/A) by class (which merge pieces fire) for pair.sh output
import sys, os, math, collections
v2 = '--v2' in sys.argv; dirs = [a for a in sys.argv[1:] if a != '--v2']
CLS = {'mid': {'03', '04', '08', '16', '17', '21', '03q', '16q'}, 'loo+scan': {'02', '06', '10', '14', '15', '23'} | (set() if v2 else {'13'}),
       'px13+scan': {'13'} if v2 else set(), 'scan': {'01', '11', '19'}, 'rev(N<200)': {'07', '20', '24'}, 'none': {'05', '09', '12', '18', '22', '25'}}
d = collections.defaultdict(list); per = collections.defaultdict(list); bad = 0
for o in dirs:
    for f in sorted(os.listdir(o + '/A')):
        if not f.endswith('.pts') or not os.path.exists(f'{o}/B/{f}'): continue
        a = float(open(f'{o}/A/{f}').read() or 0); b = float(open(f'{o}/B/{f}').read() or 0)
        if a <= 0 or b <= 0: bad += 1; continue
        t = f[1:].split('_s')[0]; v = 100 * math.log(b / a)
        if f.endswith('v2.pts') and not v2: pass
        c = next((k for k, s in CLS.items() if t in s), '?')
        d[c].append(v); d['ALL'].append(v); per[t].append(v)
def st(v):
    k = len(v); m = sum(v) / k; sd = (sum((x - m) ** 2 for x in v) / max(1, k - 1)) ** .5
    return f"n={k:3d} mean {m:+.3f} se {sd / k ** .5:.3f} wins {sum(x > 0 for x in v)}/{k}"
for c in ['ALL', 'mid', 'loo+scan', 'px13+scan', 'scan', 'rev(N<200)', 'none', '?']:
    if d[c]: print(f"{c:11s} {st(d[c])}")
print('per test:', ' '.join(f"{t}:{sum(v)/len(v):+.2f}" for t, v in sorted(per.items())))
print('zero/invalid:', bad)
