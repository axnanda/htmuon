#!/usr/bin/env python3
# split_ov.py OUTDIR... : paired % 100*ln(B/A) split into old proxies and proxy v2 (pair.sh output names: v2 files end in 'v2.pts')
import sys, os, math
for o in sys.argv[1:]:
    g = {'old': [], 'v2': []}
    for f in sorted(os.listdir(o + '/A')):
        if not f.endswith('.pts') or not os.path.exists(f'{o}/B/{f}'): continue
        a = float(open(f'{o}/A/{f}').read() or 0); b = float(open(f'{o}/B/{f}').read() or 0)
        if a <= 0 or b <= 0: print('ZERO/INVALID', f); continue
        g['v2' if f.endswith('v2.pts') else 'old'].append(100 * math.log(b / a))
    for k, v in g.items():
        if not v: continue
        n = len(v); m = sum(v) / n; sd = (sum((x - m) ** 2 for x in v) / max(1, n - 1)) ** .5
        print(f"{os.path.basename(o)} {k:3s} n={n:3d} mean {m:+.3f} se {sd / n ** .5:.3f} wins {sum(x > 0 for x in v)}/{n}")
