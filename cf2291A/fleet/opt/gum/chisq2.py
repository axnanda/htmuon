#!/usr/bin/env python3
"""As chisq.py, with a third sampler column (Gumbel with independent RNG and exact logs) and N from env/arg.
usage: chisq2.py N files..."""
import sys, collections
from scipy.stats import chi2
N = int(sys.argv[1]); tot = collections.Counter(); worst = []
for fn in sys.argv[2:]:
    A = collections.defaultdict(list); meta = {}
    for l in open(fn):
        t = l.split()
        if t[0] == 'GT': meta[int(t[2])] = l.strip()
        elif t[0] == 'GTB': A[int(t[1])].append((int(t[3]), int(t[4]), float(t[5]), int(t[6]) if len(t) > 6 else 0))
    for a in sorted(A):
        rows = A[a]; big = [r for r in rows if r[2] * N >= 5]; small = [r for r in rows if r[2] * N < 5]
        P = big + ([tuple(sum(r[i] for r in small) for i in range(4))] if small else [])
        def gof(i):
            x = sum((r[i] - N * r[2]) ** 2 / (N * r[2]) for r in P if r[2] > 0); df = len(P) - 1
            return chi2.sf(x, df) if df > 0 else 1.0
        po, pn, px = gof(0), gof(1), gof(3); st = rows[-1]
        tot['n'] += 1
        for k, p in (('old', po), ('proto', pn), ('exactrng', px)): tot[k + '_p<0.001'] += p < 0.001; tot[k + '_p<0.01'] += p < 0.01
        worst.append((min(pn, 1), fn.split('/')[-1], a, po, pn, px, st[2], st[0] / N, st[1] / N, st[3] / N, len(rows) - 1))
worst.sort()
for w in worst[:8]: print('%s a%-2d nc %3d | p old %.4f proto %.4f exactrng %.4f | P(stay) exact %.5f old %.5f proto %.5f exactrng %.5f' % (w[1], w[2], w[10], w[3], w[4], w[5], w[6], w[7], w[8], w[9]))
print(dict(tot))
# combined test across anchors: Fisher's method per sampler
import math
for k, i in (('old', 3), ('proto', 4), ('exactrng', 5)):
    X = -2 * sum(math.log(max(w[i], 1e-300)) for w in worst); print('Fisher combined %-8s chi2 %.1f df %d p %.4g' % (k, X, 2 * len(worst), chi2.sf(X, 2 * len(worst))))
