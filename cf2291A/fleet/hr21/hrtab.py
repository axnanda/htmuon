#!/usr/bin/env python3
"""Headroom on proxy v2.1 (tests 5 18 21 8 12 25 9 22, instances s1 s2): sol_merge v3 at 4.6 / 8.8 (2 seeds), 60, 300 s;
best-known = max over all runs here plus any DP order in runs/dp/pNN_sK*.ord. Gap of sol_merge 8.8 s (= judge 4.6 s at the
fitted speed factor 1.86) to best-known, in % and in judge points (judge g4 4.6 s score x gap)."""
import os, glob, math, subprocess
H = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
exec(open(H+'/fleet/pv2/tjudge.py').read())
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'runs')
def pts(f):
    try: return float(open(f).read())
    except Exception: return None
def score(inst, order):
    o = subprocess.run([H+'/scorer', inst, order], capture_output=True, text=True).stdout
    return float(o.strip().split('points:')[1]) if 'points:' in o else 0.0
tests = [5, 18, 21, 8, 12, 25, 9, 22]
print("| test | inst | 4.6 s (2 seeds) | 8.8 s (2 seeds) | 60 s | 300 s | DP best | best-known | gap 8.8 s → best | judge pts × gap |")
print("|---|---|---|---|---|---|---|---|---|---|")
tot = 0
for t in tests:
    J = (r1[t-1]+r2[t-1]+r3[t-1])/3; g_t = []
    for k in (1, 2):
        b = f'p{t:02d}_s{k}'; inst = f'{H}/proxy21/inst/{b}.txt'
        v46 = [pts(f'{R}/T4.6_seed{s}/{b}.pts') for s in (1, 2)]; v88 = [pts(f'{R}/T8.8_seed{s}/{b}.pts') for s in (1, 2)]
        v60 = pts(f'{R}/T60_seed1/{b}.pts'); v300 = pts(f'{R}/T300_seed1/{b}.pts')
        dp = [score(inst, f) for f in glob.glob(f'{R}/dp/{b}*.ord')]; dpb = max(dp) if dp else None
        allv = [x for x in v46 + v88 + [v60, v300, dpb] if x]
        best = max(allv) if allv else None
        m88 = math.exp(sum(math.log(x) for x in v88 if x)/max(1, len([x for x in v88 if x]))) if any(v88) else None
        gap = 100*math.log(best/m88) if best and m88 else None
        if gap is not None: g_t.append(gap)
        f = lambda x: f"{x:.3f}" if x else "–"
        print(f"| {t} | s{k} | {f(v46[0])} / {f(v46[1])} | {f(v88[0])} / {f(v88[1])} | {f(v60)} | {f(v300)} | {f(dpb)} | {f(best)} | "
              + (f"{gap:+.2f} %" if gap is not None else "–") + f" | {J*gap/100:.2f} |" if gap is not None else " – |")
    if g_t: tot += J*sum(g_t)/len(g_t)/100
print(f"\nsum over the 8 tests of judge points × mean gap (s1, s2): {tot:.2f} points")
