#!/usr/bin/env python3
"""Big-valley check: do independent long runs share more edges with each other than short runs do?
Pairwise ordered-edge overlap among 300 s runs (seed 1 = _300s, seeds 2,3 = _300s_seed2/3 in ../ub/longsol), among 4.6/7.8 s runs,
and between the classes; plus the per-term decomposition averaged over the three 300 s runs."""
import sys, glob, itertools, numpy as np
sys.path.insert(0, '.'); from inst import *
LS = '../ub/longsol'; X = '../ub/longsol'; IN = '../../proxy2/inst'
def edges(o): return set(zip(o[:-1].tolist(), o[1:].tolist()))
def ov(a, b): return len(edges(a) & edges(b)) / (len(a)-1)
tests = [int(x) for x in sys.argv[1:]] or [3, 14, 15, 2, 17, 19]
print("test | 300s pts (3 runs)       | edge overlap: 300-300   4.6/7.8 among   300 vs 4.6/7.8 | per-term ΔF 300 s (3-run mean) vs 4.6 s (2 runs): ΔF  S  C  R  (sd of ΔF over runs)")
for t in tests:
    I = Inst(f'{IN}/p{t:02d}_s1.txt')
    L = [read_order(f'{LS}/p{t:02d}_s1_300s.ord')] + [read_order(f) for f in sorted(glob.glob(f'{X}/p{t:02d}_s1_300s_seed*.ord'))]
    S = [read_order(f'{LS}/p{t:02d}_s1_{x}.ord') for x in ('4.6s_seed1','4.6s_seed2','7.8s_seed1','7.8s_seed2')]
    oll = np.mean([ov(a, b) for a, b in itertools.combinations(L, 2)]) if len(L) > 1 else float('nan')
    oss = np.mean([ov(a, b) for a, b in itertools.combinations(S, 2)]); ols = np.mean([ov(a, b) for a in L for b in S])
    base = [I.terms(o) for o in S[:2]]; rows = []
    for o in L:
        x = I.terms(o); dS = 100*np.mean([x['lnQG']-b['lnQG'] for b in base]); dC = -100*np.mean([x['CB']-b['CB'] for b in base])
        dR = -100*np.mean([x['rE']-b['rE'] for b in base]); rows.append((dS+dC+dR, dS, dC, dR))
    r = np.array(rows); m = r.mean(0); sd = r[:,0].std(ddof=1) if len(r) > 1 else float('nan')
    pts = " ".join(f"{np.exp(I.terms(o)['F']):.3f}" for o in L)
    print(f"{t:4d} | {pts:23s} |   {oll:.3f}     {oss:.3f}        {ols:.3f}       |  {m[0]:+.2f} {m[1]:+.2f} {m[2]:+.2f} {m[3]:+.2f}  ({sd:.2f}, n={len(L)})")
print("\nconsensus as a predictor: share of edges kept by the 300 s runs, by how many of the 4 short runs (4.6 s x2, 7.8 s x2) contain them")
print("test | in 4 short runs: n  kept | in 2-3: n  kept | in 1: n  kept | 300 s edges found in no short run")
for t in tests:
    L = [read_order(f'{LS}/p{t:02d}_s1_300s.ord')] + [read_order(f) for f in sorted(glob.glob(f'{X}/p{t:02d}_s1_300s_seed*.ord'))]
    S = [read_order(f'{LS}/p{t:02d}_s1_{x}.ord') for x in ('4.6s_seed1','4.6s_seed2','7.8s_seed1','7.8s_seed2')]
    cnt = {}
    for o in S:
        for e in edges(o): cnt[e] = cnt.get(e, 0) + 1
    res = []
    for lo, hi in ((4, 4), (2, 3), (1, 1)):
        es = [e for e, c in cnt.items() if lo <= c <= hi]
        kept = np.mean([np.mean([e in edges(o) for e in es]) for o in L]) if es else float('nan')
        res.append(f"{len(es):4d} {kept:.2f}")
    new = np.mean([np.mean([e not in cnt for e in edges(o)]) for o in L])
    print(f"{t:4d} | " + " | ".join(res) + f" | {new:.2f}")
