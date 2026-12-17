#!/usr/bin/env python3
# ratefit.py RAW SIBDIR : r2 ('new') and v5 ('old') local det rates per stand-in, least-squares refit of
# log2 rate = a + b log2 N + c full + d log2(1+M/N) + e sparse for each base, residual sd, and per-test CPU predictions.
import sys, os, math, collections
import numpy as np
raw, sib = sys.argv[1], sys.argv[2]
feat = {}
def features(f):
    if f in feat: return feat[f]
    t = open(f).read().split(); it = iter(t)
    n = int(next(it)); next(it); next(it)
    for _ in range(4 * n): next(it)
    z = 0
    for i in range(n):
        for j in range(n):
            x = next(it)
            if i != j and float(x) == 0.0: z += 1
    for _ in range(n * n): next(it)
    m = int(next(it))
    for _ in range(2 * m): next(it)
    full = 0
    for i in range(n):
        l = int(next(it)); r = int(next(it)); full += (l <= 1 and r >= n)
    feat[f] = (n, m, full / n, 1 if z * 2 > n * (n - 1) else 0)
    return feat[f]
R = collections.defaultdict(list)
for l in open(raw):
    if l.startswith('#'): continue
    t, sb, sd, w, it_, cpu, mx = l.split()
    if float(cpu) <= 0: continue
    R[(int(t), int(sb), w if w != 'old2' else 'old')].append(float(it_) / float(cpu))
for which in ('old', 'new'):
    X = []; y = []; keys = []
    for (t, sb, w), v in sorted(R.items()):
        if w != which: continue
        n, m, full, sp = features(os.path.join(sib, 'p%02d_s%d.txt' % (t, sb)))
        X.append([1, math.log2(n), full, math.log2(1 + m / n), sp]); y.append(math.log2(np.median(v))); keys.append((t, sb))
    X = np.array(X); y = np.array(y)
    c, *_ = np.linalg.lstsq(X, y, rcond=None); res = y - X @ c
    ref = np.array([23.591, -0.2201, -0.6883, 0.3799, -0.1454])
    print('%s base: log2 rate = %.3f %+.4f log2N %+.4f full %+.4f log2(1+M/N) %+.4f sparse   resid sd %.3f max %.3f  (n=%d)' % (
        'v5' if which == 'old' else 'r2', *c, res.std(ddof=5), abs(res).max(), len(y)))
    print('   mean log2(local rate / v5 reference formula) = %+.3f' % np.mean(y - X @ ref))
    if which == 'new':
        per = collections.defaultdict(list)
        for (t, sb), r in zip(keys, res): per[t].append(r)
        print('   per-test mean residual (log2):', ' '.join('%d:%+.2f' % (t, np.mean(v)) for t, v in sorted(per.items())))
