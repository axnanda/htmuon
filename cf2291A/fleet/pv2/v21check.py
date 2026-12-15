#!/usr/bin/env python3
"""Validate replaced spec lines (proxy v2.1) like v2: sol_g4 4.6 s score / S/edge / R/edge vs the judge, plus the
time-sensitivity target: local gain 1.86 -> 8.56 s (= judge 1.0 -> 4.6 s at speed factor a = 1.86, timecal.py) vs the
judge's 1.0 -> 4.6 s gain, z against the v2 noise model of the same test.  usage: v21check.py RUNDIR [tests]"""
import sys, os, math, re, subprocess
H = os.path.dirname(os.path.abspath(__file__)); D = sys.argv[1]
tests = [int(x) for x in sys.argv[2:]] or [5, 6, 8, 13, 18, 19, 21]
exec(open(H+'/tjudge.py').read())
G = {'__file__': H+'/timecal.py', '__name__': 'x'}; exec(open(H+'/timecal.py').read(), G); T, Lv2, a = G['T'], G['L'], G['a']
J = {'__file__': H+'/judge.py'}; exec(open(H+'/judge.py').read().replace("'__file__' in dir()", "True"), J); Bk = J['B']
def run(tl, t):
    v = []; S = []; R = []
    for s in (1, 2):
        for k in (1, 2, 3, 4):
            b = f'p{t:02d}_s{k}'; v.append(math.log(float(open(f'{D}/r{tl}_s{s}/{b}.pts').read())))
            if tl == '4.6':
                o = subprocess.run([H+'/../bb2/ana', f'{D}/inst/{b}.txt', f'{D}/r{tl}_s{s}/{b}.out'], capture_output=True, text=True).stdout
                m = re.search(r'S/edge=([\d.]+) R/edge=([\d.]+)', o); S.append(float(m.group(1))); R.append(float(m.group(2)))
    return 100*sum(v)/len(v), (sum(S)/len(S) if S else 0), (sum(R)/len(R) if R else 0)
print(f"speed factor a = {a:.2f}: judge 1.0 -> 4.6 s compared with local {a:.2f} -> {4.6*a:.2f} s (v2.1 measured at 1.86 -> 8.56 s)")
print("| test | v2.1 4.6 s pts | judge (3 runs) | diff | S/e v2.1 | judge | R/e v2.1 | judge | gain v2.1 | judge gain | z | v2 (old line): diff, gain, z |")
print("|---|---|---|---|---|---|---|---|---|---|---|---|")
for t in tests:
    l46, Se, Re = run('4.6', t); l1, _, _ = run('1.86', t); l8, _, _ = run('8.56', t)
    jm = (r1[t-1]+r2[t-1]+r3[t-1])/3; d = l46 - 100*math.log(jm); g = l8 - l1; d0 = T[t]
    z = (d0['jg']-g)/d0['se']; g0 = Lv2(t, 4.6*a)-Lv2(t, a); z0 = (d0['jg']-g0)/d0['se']
    # old v2 4.6 s residual from the published runs
    v = [math.log(float(open(f'{H}/runs/fin2_g4_s{s}/p{t:02d}_s{k}.pts').read())) for s in (1, 2) for k in (1, 2, 3, 4)]
    d_old = 100*sum(v)/len(v) - 100*math.log(jm)
    sb, rb = Bk.get(t, ((0, 0), (0, 0)))
    print(f"| {t} | {math.exp(l46/100):.3f} | {jm:.3f} | {d:+.2f} % | {Se:.1f} | {sb[0]}-{sb[1]} | {Re:.3f} | {rb[0]:.2f}-{rb[1]:.2f} | "
          f"{g:+.2f} % | {d0['jg']:+.2f} % | {z:+.1f} | {d_old:+.2f} %, {g0:+.2f} %, {z0:+.1f} |")
