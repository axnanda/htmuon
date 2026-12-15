#!/usr/bin/env python3
"""Per-agent edge churn between two orders: d_a = [S(a,succ_A)-S(a,succ_B)]/(Q+G_B) - 0.002[R(a,succ_A)-R(a,succ_B)]
(S+R terms of dF, linearised, assigned to the edge's tail agent). Gross churn sum|d| vs net sum d, and concentration."""
import sys, numpy as np
sys.path.insert(0, '.'); from inst import *
LS = '../ub/longsol'; IN = '../../proxy2/inst'
def churn(I, A, B):
    n = I.n; sa = np.full(n, -1); sb = np.full(n, -1); sa[A[:-1]] = A[1:]; sb[B[:-1]] = B[1:]
    GB = I.terms(B)['G']; d = np.zeros(n)
    for a in range(n):
        va = (I.S[a, sa[a]]/(I.Qsum+GB) - 0.002*I.R[a, sa[a]]) if sa[a] >= 0 else 0.0
        vb = (I.S[a, sb[a]]/(I.Qsum+GB) - 0.002*I.R[a, sb[a]]) if sb[a] >= 0 else 0.0
        d[a] = va - vb
    ch = d[sa != sb]; pos = np.sort(ch[ch > 0])[::-1]
    net = d.sum(); top = pos[:max(1, len(ch)//10)].sum()
    return dict(changed=len(ch)/n, net=100*net, gross=100*np.abs(ch).sum(), win=np.mean(ch > 0), top10=100*top)
tests = [int(x) for x in sys.argv[1:]] or [3, 14, 15, 2, 17, 19]
print("S+R part of dF per agent (successor edge), % units.  changed = agents whose successor differs")
print("test pair     | changed | net (S+R)  gross churn | share of changed edges that gain | top-10% gainers sum")
for t in tests:
    I = Inst(f'{IN}/p{t:02d}_s1.txt'); A = read_order(f'{LS}/p{t:02d}_s1_300s.ord')
    B1 = read_order(f'{LS}/p{t:02d}_s1_4.6s_seed1.ord'); B2 = read_order(f'{LS}/p{t:02d}_s1_4.6s_seed2.ord')
    for lab, X, Y in (('300 vs 4.6', A, B1), ('4.6 vs 4.6', B2, B1)):
        c = churn(I, X, Y)
        print(f"{t:3d} {lab} |  {c['changed']:.2f}  | {c['net']:+6.2f}    {c['gross']:6.2f}    |   {c['win']:.2f}   | {c['top10']:+6.2f}")
