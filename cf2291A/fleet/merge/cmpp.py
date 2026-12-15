#!/usr/bin/env python3
# cmpp.py OUTDIR... : paired % 100*ln(B/A) by class (gated feature) for pair.sh output
import sys, os, math, collections
CLS = {'mid': {'03', '04', '08', '16', '17', '21', '03q', '16q'}, 'loo': {'02', '06', '10', '13', '14', '15', '23'},
       'rev(N<200)': {'07', '20', '24'}}
d = collections.defaultdict(list); per = collections.defaultdict(list); bad = 0
for o in sys.argv[1:]:
    for f in sorted(os.listdir(o + '/A')):
        if not f.endswith('.pts') or not os.path.exists(f'{o}/B/{f}'): continue
        a = float(open(f'{o}/A/{f}').read() or 0); b = float(open(f'{o}/B/{f}').read() or 0)
        if a <= 0 or b <= 0: bad += 1; continue
        t = f[1:].split('_s')[0]; v = 100 * math.log(b / a)
        c = next((k for k, s in CLS.items() if t in s), 'none(spd only)')
        d[c].append(v); d['ALL'].append(v); per[t].append(v)
def st(v):
    k = len(v); m = sum(v) / k; sd = (sum((x - m) ** 2 for x in v) / max(1, k - 1)) ** .5
    return f"n={k:3d} mean {m:+.3f} se {sd / k ** .5:.3f} wins {sum(x > 0 for x in v)}/{k}"
for c in ['ALL', 'mid', 'loo', 'rev(N<200)', 'none(spd only)']:
    if d[c]: print(f"{c:15s} {st(d[c])}")
print('per test:', ' '.join(f"{t}:{sum(v)/len(v):+.2f}" for t, v in sorted(per.items())))
print('zero/invalid:', bad)
