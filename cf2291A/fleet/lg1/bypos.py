"""bypos.py INST...: long-short difference by position decile (percent log-score units):
S term 100*dG/(Q+G), risk -0.2*dE, cost -100*dCost/B, for edges/agents at positions in each decile; averaged over short x long pairs."""
import sys, numpy as np
import an
def parts(I, p):
    n = I['n']; a, b = p[:-1], p[1:]
    s = I['S'][a, b]; r = I['R'][a, b]
    O = I['O'][p]; pin = I['pin'][p]
    T = I['L0'] + np.concatenate(([0], np.cumsum(O)[:-1]))
    c = pin * T + I['pout'][p] * O
    return s, r, c
tot = []
for nm in sys.argv[1:]:
    I = an.load(nm); n = I['n']; S = an.runs(nm, 'short'); L = an.runs(nm, 'long')
    den = I['Q'].sum() + np.mean([an.terms(I, p)['G'] for _, p in S])
    dec = np.minimum((np.arange(n) * 10) // n, 9)
    acc = np.zeros((3, 10)); k = 0
    for _, ps in S:
        s1, r1, c1 = parts(I, ps)
        for _, pl in L:
            s2, r2, c2 = parts(I, pl)
            for d in range(10):
                e = dec[:-1] == d
                acc[0, d] += 100 * (s2[e].sum() - s1[e].sum()) / den
                acc[1, d] += -0.2 * (r2[e].sum() - r1[e].sum())
                acc[2, d] += -100 * (c2[dec == d].sum() - c1[dec == d].sum()) / I['B']
            k += 1
    acc /= k; tot.append(acc)
    print(f'{nm}: decile  ' + ' '.join(f'{d:6d}' for d in range(10)))
    for i, lab in enumerate(['S', 'risk', 'cost']):
        print(f'   {lab:5s} ' + ' '.join(f'{x:+6.3f}' for x in acc[i]) + f'   sum {acc[i].sum():+.3f}')
