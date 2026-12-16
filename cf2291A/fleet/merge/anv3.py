#!/usr/bin/env python3
# anv3.py OUTDIR ARMS_FILE [CLASSFILE] : analysis of one q4.sh queue with arms base, dup, X, Y.
# If X and Y run the same env (duplicate off arms) the piece effect per job is mean(ln base, ln dup) - mean(ln X, ln Y);
# otherwise two effects, mean(ln base, ln dup) - ln X and ... - ln Y. Reported in % (100*ln ratio) per family and overall,
# plus the family-summed effect in points (each family stands in for one judge test), raw and with pv3's transfer weights
# (time effects x0.5 on constrained families 5 7 8 9 12 13 16 18 21 25, x0.7 on 6/19, x1 elsewhere).
import sys, os, math, collections
O, AF = sys.argv[1], sys.argv[2]
arms = [l.split('|') for l in open(AF).read().split('\n') if l.strip()]
names = [a[0] for a in arms]; envs = [a[1] for a in arms]
assert names[0] == 'base' and names[1] == 'dup'
pair = envs[2] == envs[3]
CON = {5, 7, 8, 9, 12, 13, 16, 18, 21, 25}; LOWS = {6, 19}
W = lambda fam: 0.5 if fam in CON else 0.7 if fam in LOWS else 1.0
def pts(arm, b):
    p = f'{O}/{arm}/{b}.pts'
    if not os.path.exists(p): return None
    s = open(p).read().strip()
    return float(s) if s else None
jobs = sorted(x[:-4] for x in os.listdir(f'{O}/base') if x.endswith('.pts'))
def st(v):
    n = len(v); m = sum(v) / n
    if n < 2: return m, 0.0
    sd = (sum((x - m) ** 2 for x in v) / (n - 1)) ** .5; return m, sd / n ** .5
eff = {} if pair else {}
labs = ['dupfloor', names[2] if pair else names[2], None if pair else names[3]]
R = collections.defaultdict(lambda: collections.defaultdict(list))   # R[label][fam] -> list of (pct, dpts)
bad = 0; nj = 0
for b in jobs:
    f = b.split('_')[0]; fam = int(f[1:])
    v = [pts(n, b) for n in names]
    if None in v: continue
    if min(v) <= 0: bad += 1; continue
    nj += 1
    lb, ld, lx, ly = (math.log(x) for x in v)
    on = (lb + ld) / 2; pon = (v[0] + v[1]) / 2
    R['dup floor (base-dup)'][fam].append((100 * (lb - ld), v[0] - v[1]))
    if pair:
        R[f'on-off {names[2]} ({envs[2]})'][fam].append((100 * (on - (lx + ly) / 2), pon - (v[2] + v[3]) / 2))
    else:
        R[f'on-off {names[2]} ({envs[2]})'][fam].append((100 * (on - lx), pon - v[2]))
        R[f'on-off {names[3]} ({envs[3]})'][fam].append((100 * (on - ly), pon - v[3]))
print(f'{O}: jobs analysed {nj}, zero/invalid {bad}')
for lab, D in R.items():
    allp = [x[0] for fam in D for x in D[fam]]
    m, se = st(allp)
    sp = sw = vs = vw = 0.0
    for fam in D:
        dp = [x[1] for x in D[fam]]; mm, ss = st(dp)
        sp += mm; vs += ss * ss; sw += W(fam) * mm; vw += (W(fam) * ss) ** 2
    print(f'  {lab}: all {m:+.3f}% ± {se:.3f} ({m / se if se else 0:+.1f} se), n={len(allp)}, wins {sum(x > 0 for x in allp)}/{len(allp)};'
          f' family-summed {sp:+.3f} ± {vs ** .5:.3f} pts (raw), {sw:+.3f} ± {vw ** .5:.3f} pts (pv3-weighted)')
    print('    per family (%): ' + '  '.join(f'{fam:02d}:{st([x[0] for x in D[fam]])[0]:+.2f}±{st([x[0] for x in D[fam]])[1]:.2f}' for fam in sorted(D)))
