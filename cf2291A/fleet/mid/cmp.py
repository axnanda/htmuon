#!/usr/bin/env python3
# cmp.py BASETAG TAG SEEDS : paired % difference per test family (pNN) and overall, pooled over seeds
import sys, os, math, collections
H = '/home/user/htmuon/cf2291A/fleet/mid/runs'
bt, tt = sys.argv[1], sys.argv[2]; seeds = sys.argv[3].split()
d = collections.defaultdict(list); allv = []
for sd in seeds:
    A = f'{H}/{bt}_k{sd}'; Bd = f'{H}/{tt}_k{sd}'
    for f in sorted(os.listdir(Bd)):
        if not f.endswith('.pts'): continue
        if not os.path.exists(f'{A}/{f}'): continue
        a = float(open(f'{A}/{f}').read()); b = float(open(f'{Bd}/{f}').read())
        if a <= 0 or b <= 0: print('ZERO', sd, f); continue
        v = 100 * math.log(b / a); d[f[:-4].split('_s')[0]].append(v); allv.append(v)
k = len(allv); m = sum(allv) / k; sd_ = (sum((x - m) ** 2 for x in allv) / max(1, k - 1)) ** .5
print(f"{tt} vs {bt}: n={k} mean {m:+.3f} se {sd_/k**.5:.3f} wins {sum(x>0 for x in allv)}/{k} | " + ' '.join(f"{t}:{sum(v)/len(v):+.2f}" for t, v in sorted(d.items())))
