#!/usr/bin/env python3
"""an_obs.py RES_LIN.tsv SPECS [tag=lin_g4]: g4 observables at the judge-equivalent 4.6 s vs the judge's r3 buckets.
S/edge = G/(N-1), R/edge = E/(N-1), (C/B - rho)."""
import sys, os, collections, statistics as stt
MEM = {1:177,2:177,3:146,4:178,5:116,6:97,8:192,10:150,11:196,14:177,15:177,16:167,17:161,18:131,19:99,21:192,23:134}
BK = {}
for t, m in MEM.items():
    v = m - 12; a, b = divmod(v, 16); BK[t] = ((70 + 2*a - 1, 70 + 2*a + 1), (0.02*b - 0.01, 0.02*b + 0.01))
BK[9] = ((0, 71), (0.09, 0.11)); BK[22] = ((0, 71), (0.07, 0.09)); BK[12] = ((79, 81), (0.19, 0.21)); BK[25] = ((79, 81), (0.17, 0.19))
BK[13] = ((52.5, 57.5), (0.325, 0.375))
def rho_of(specs):
    R = {}
    for l in open(specs):
        if l.startswith('#') or not l.strip(): continue
        f = l.split(); R[int(f[0])] = float(f[4])
    return R
if __name__ == '__main__':
    res, specs = sys.argv[1], sys.argv[2]; kv = dict(a.split('=', 1) for a in sys.argv[3:]); tag = kv.get('tag', 'lin_g4')
    rho = rho_of(specs); A = collections.defaultdict(list)
    for l in open(res):
        f = l.rstrip('\n').split('\t')
        if f[0] != tag: continue
        t = int(os.path.basename(f[1])[1:3]); N = int(f[12])
        A[t].append((float(f[10]) / (N - 1), float(f[11]) / (N - 1), int(f[8]) / int(f[9]) - rho[t]))
    print('test  S/edge (judge bucket)    R/edge (judge bucket)     (C/B - Smith/B)')
    for t in sorted(A):
        s = stt.mean(x[0] for x in A[t]); r = stt.mean(x[1] for x in A[t]); c = stt.mean(x[2] for x in A[t])
        b = BK.get(t)
        fs = '' if not b else ('' if b[0][0] <= s <= b[0][1] else ' OUT')
        fr = '' if not b else ('' if b[1][0] <= r <= b[1][1] else ' OUT')
        print('%2d  %6.2f %-13s%-4s %6.3f %-14s%-4s %+.4f' % (t, s, '(%g-%g)' % b[0] if b else '(-)', fs, r, '(%.2f-%.2f)' % b[1] if b else '(-)', fr, c))
