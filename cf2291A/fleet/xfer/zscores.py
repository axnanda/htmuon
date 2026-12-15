#!/usr/bin/env python3
"""zscores.py : per judge test, z-score of (judge s7->g4 delta) minus (proxy-v2 expected g4-vs-s8 delta).
Judge vectors from the coordinator (2026-12-15). Expected deltas: interleaved A/B on proxy v2 (fleet/v2), 8 pairs per test."""
import math,statistics as st,sys,os
J7=[47.664,43.317,34.465,32.666,29.947,38.301,32.092,39.739,29.217,36.525,46.651,27.544,25.417,46.472,44.028,36.022,32.854,30.003,40.110,29.281,41.146,29.717,35.205,47.749,27.778]
G1=[47.904,43.474,34.600,32.942,29.863,38.077,32.092,39.735,29.379,36.592,46.859,27.480,25.418,46.596,44.282,36.055,33.234,30.005,40.197,29.281,41.156,29.796,35.552,47.674,27.754]
G2=[47.828,43.710,34.720,32.979,29.851,38.272,32.092,39.741,29.257,36.808,46.889,27.524,25.377,46.671,44.106,35.972,33.126,29.984,40.320,29.281,41.137,29.757,35.681,47.711,27.761]
starved2={1,22,23}
D=sys.argv[1] if len(sys.argv)>1 else '/home/user/htmuon/cf2291A/fleet/xfer'
# expected: per-pair values 100*ln(s8/g4) from abi result files (columns: file seed ptsA(g4) ptsB(s8))
pairs={}
for fn in ('abi_s8_results.txt','abi_s8rest_results.txt'):
    for line in open(os.path.join(D,fn)):
        b,sd,a,bb=line.split(); a=float(a); bb=float(bb)
        if a>0 and bb>0: pairs.setdefault(int(b[1:3]),[]).append(100*math.log(a/bb))  # g4 over s8
# judge noise from g4 run1 vs run2 (non-starved, N>=200 tests: deterministic small tests excluded)
N={1:319,2:400,3:500,4:358,5:450,6:500,7:127,8:319,9:400,10:500,11:254,12:450,13:500,14:383,15:479,16:200,17:419,18:500,19:319,20:63,21:358,22:440,23:500,24:127,25:479}
dd=[100*math.log(G2[t-1]/G1[t-1]) for t in range(1,26) if t not in starved2 and N[t]>=200]
sig=(sum(x*x for x in dd)/len(dd))**.5/math.sqrt(2)
print(f'judge single-run noise sigma = {sig:.3f}% (from {len(dd)} run1-vs-run2 pairs, N>=200, non-starved)')
print('test | judge s7 | g4 mean (runs) | judge delta % | v2 expected % (se) | diff | z')
rows=[]
for t in range(1,26):
    g=[G1[t-1]] if t in starved2 else [G1[t-1],G2[t-1]]
    dj=100*math.log(st.mean(g)/J7[t-1])
    e=pairs.get(t,[]); E=st.mean(e) if e else float('nan'); se=st.stdev(e)/len(e)**.5 if len(e)>1 else 0
    s=sig if N[t]>=200 else 0.05
    var=s*s*(1+1/len(g))+se*se
    z=(dj-E)/math.sqrt(var) if e else float('nan')
    rows.append((t,dj,E,z))
    print(f'{t:3d} | {J7[t-1]:.3f} | {st.mean(g):.3f} ({len(g)}) | {dj:+.2f} | {E:+.2f} ({se:.2f}) | {dj-E:+.2f} | {z:+.1f}')
tot_j=sum(100*math.log((G1[t-1] if t in starved2 else (G1[t-1]+G2[t-1])/2)/J7[t-1]) for t in range(1,26))/25
print(f'mean judge delta {tot_j:+.3f}%; mean expected {st.mean(r[2] for r in rows):+.3f}%; tests with |z|>2: {[r[0] for r in rows if abs(r[3])>2]}')
