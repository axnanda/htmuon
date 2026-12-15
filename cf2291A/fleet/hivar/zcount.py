#!/usr/bin/env python3
"""zcount.py RUNDIR [INSTDIR] : per run, number of zero-S (and low-S < 20) edges in the output; correlation with points."""
import sys, os, re, math, collections
import numpy as np
H = os.path.dirname(os.path.abspath(__file__)); C = os.path.abspath(H + '/../..')
rd = sys.argv[1]; idir = sys.argv[2] if len(sys.argv) > 2 else C + '/proxy2/inst'
S = {}
def load(inst):
    if inst not in S:
        t = open(f'{idir}/{inst}.txt').read().split(); n = int(t[0]); k = 3 + 4 * n
        S[inst] = (np.array(t[k:k + n * n], dtype=float).reshape(n, n), np.array(t[k + n * n:k + 2 * n * n], dtype=float).reshape(n, n))
    return S[inst]
res = {}
if os.path.exists(rd + '/res.txt'):
    for l in open(rd + '/res.txt'): t = l.split(); res[t[0]] = float(t[1])
g = collections.defaultdict(list)
for f in sorted(os.listdir(rd)):
    if not f.endswith('.out'): continue
    tag = f[:-4]; m = re.search(r'(p\d+[a-z]?_s\d+)', tag)
    if not m or tag not in res: continue
    inst = m.group(1); Sm, Rm = load(inst)
    p = np.array(open(f'{rd}/{f}').read().split(), dtype=int) - 1
    e = Sm[p[:-1], p[1:]]; r = Rm[p[:-1], p[1:]]
    g[re.sub(r'_\d+$', '', tag)].append((math.log(res[tag]), int((e == 0).sum()), int((e < 20).sum()), e.sum(), r.sum()))
def corr(a, b):
    a = np.array(a, float); b = np.array(b, float)
    if a.std() == 0 or b.std() == 0: return float('nan')
    return float(np.corrcoef(a, b)[0, 1])
for k, v in sorted(g.items()):
    c = list(zip(*v))
    print(f"{k:16s} n={len(v):3d} zeros mean {np.mean(c[1]):.2f} (min {min(c[1])} max {max(c[1])}) corr(pts,zeros) {corr(c[0], c[1]):+.2f}  low<20 mean {np.mean(c[2]):.2f} corr {corr(c[0], c[2]):+.2f}")
