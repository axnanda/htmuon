#!/usr/bin/env python3
"""Tabulate the seeding experiment: per test and seed type, mean log points over solver seeds relative to plain g4 4.6 s,
and the fraction of the 300 s gain recovered.  usage: tab.py WORKDIR [TESTS]"""
import sys, os, math, glob
W = sys.argv[1]; tests = sys.argv[2].split() if len(sys.argv) > 2 else "03 14 15 02 17 19".split()
H = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
def pts(f): return float(open(f).read())
def L(t, c, e):
    v = [100*math.log(pts(f)) for f in sorted(glob.glob(f'{W}/out/p{t}_{c}_e{e}_s*.pts')) if pts(f) > 0]
    return (sum(v)/len(v), len(v)) if v else (float('nan'), 0)
rej = [f for f in glob.glob(f'{W}/out/*.err') if 'rejected' in open(f).read()]
print(f"INIT rejected in {len(rej)} runs" + (': '+' '.join(os.path.basename(x) for x in rej[:6]) if rej else ''))
cfgs = [('full300','300 s order itself'),('c16','300 s coarse, K=16'),('c32','300 s coarse, K=32'),('c64','300 s coarse, K=64'),
        ('full46','4.6 s order itself'),('b32','4.6 s coarse, K=32')]
els = ['0','0.3','0.5','0.7']
print("values: % vs plain g4 4.6 s (mean of solver seeds); [x] = fraction of the 300 s run's gain recovered")
for t in tests:
    b, nb = L(t, 'none', '0'); r300 = 100*math.log(pts(f'{H}/fleet/ub/longsol/p{t}_s1_300s.ord'.replace('.ord','.pts'))) if False else None
    import subprocess
    sc = subprocess.run([f'{H}/scorer', f'{H}/proxy2/inst/p{t}_s1.txt', f'{H}/fleet/ub/longsol/p{t}_s1_300s.ord'], capture_output=True, text=True).stdout
    g300 = 100*math.log(float(sc.strip().split('points:')[1])) - b
    nc, _ = L(t, 'none', '0.5')
    print(f"\ntest {t}: plain g4 4.6 s = {math.exp(b/100):.3f} (n={nb});  300 s run = {g300:+.2f} %;  no seed, schedule from 0.5: {nc-b:+.2f} %")
    print("  seed                    " + "".join(f"  start {e:>4}      " for e in els))
    for c, lab in cfgs:
        row = []
        for e in els:
            v, k = L(t, c, e); row.append(f"{v-b:+6.2f} [{(v-b)/g300:+.2f}]" if k else "      –       ")
        print(f"  {lab:22s} " + "  ".join(row))
