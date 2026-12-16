#!/usr/bin/env python3
"""(a) time curve on 03/06 (single runs: 4.6, 8.8, 18, 37, 75, 150, 300, 3600 s) with the gain per doubling between
consecutive points; (b) short-run recombination: pool of 6 short runs -> edge-bonus run (or chained control), score vs
total time, compared with the single-run curve at the same total time (log-time interpolation) and the 300 s pool mean."""
import csv, collections, math, os, glob, re
def load(fn):
    d = collections.defaultdict(list)
    if os.path.exists(fn):
        for r in csv.reader(open(fn)):
            if len(r) >= 3: d[os.path.basename(r[0]).replace('.txt', '')].append(float(r[2]))
    return d
pts = [(4.6, 'base46.csv'), (8.8, 'base88.csv'), (18, 'curve18.csv'), (37, 'curve37.csv'), (75, 'curve75.csv'), (150, 'curve150.csv'), (300, 'pool300.csv'), (3600, 'long3600.csv')]
data = {t: load(f) for t, f in pts}
insts = ['v21_03_s1', 'v21_06_s1']
ms = lambda v: (sum(v) / len(v), (sum((x - sum(v) / len(v)) ** 2 for x in v) / (len(v) - 1)) ** 0.5 / len(v) ** 0.5 if len(v) > 1 else float('nan'))
curve = {}
print('(a) single-run time curve: mean points (se, n) and gain vs 4.6 s; slope = %% gain per doubling since the previous point')
for i in insts:
    print('== %s' % i); prev = None; curve[i] = []
    for t, f in pts:
        v = data[t].get(i, [])
        if not v: continue
        m, se = ms(v); curve[i].append((t, m))
        base = ms(data[4.6][i])[0]
        sl = '' if prev is None else '  slope %+.3f%%/doubling' % (100 * math.log(m / prev[1]) / math.log2(t / prev[0]))
        print('  %7.1f s  %.4f (se %.4f, n=%d)  %+.3f%% vs 4.6 s%s' % (t, m, se, len(v), 100 * (m / base - 1), sl)); prev = (t, m)
def interp(i, T):
    c = curve[i]
    for (t0, m0), (t1, m1) in zip(c, c[1:]):
        if t0 <= T <= t1: a = math.log(T / t0) / math.log(t1 / t0); return m0 * (m1 / m0) ** a
    return float('nan')
print('\n(b) short-run recombination: pool of 6 x Tp, then one run of Tr with the pool-union edge bonus (EBK) from the best pool order')
p300 = {i: ms(data[300].get(i, [float('nan')]))[0] for i in insts}
rows = []
for fn in sorted(glob.glob('rec_p*_k*_t*.csv')) + sorted(glob.glob('chn_p*_t*.csv')):
    m = re.match(r'(rec|chn)_p(\d+)(?:_k([\d.]+))?_t([\d.]+)\.csv', fn); kind, tag, k, tr = m.group(1), m.group(2), m.group(3), float(m.group(4))
    tp = 4.6 if tag == '46' else 9.0; d = load(fn); poolf = 'rpool46.csv' if tag == '46' else 'rpool9.csv'; pool = load(poolf)
    for i in insts:
        if not d.get(i): continue
        mm, se = ms(d[i]); T = 6 * tp + tr; single = interp(i, T); pbest = max(pool.get(i, [float('nan')]))
        rows.append((i, kind, tag, k or '-', tr, T, mm, se, single, pbest))
print('%-10s %-4s %-5s %-4s %5s %6s | %8s (se)     | single@T  rec-single  vs pool-best  vs 300s-pool-mean' % ('inst', 'kind', 'pool', 'EBK', 'Tr', 'T', 'score'))
for i, kind, tag, k, tr, T, mm, se, single, pbest in rows:
    print('%-10s %-4s 6x%-3s %-4s %5.1f %6.1f | %8.4f (%.4f) | %8.4f  %+.3f%%     %+.3f%%      %+.3f%%' % (i, kind, '4.6' if tag == '46' else '9', k, tr, T, mm, se, single, 100 * (mm / single - 1), 100 * (mm / pbest - 1), 100 * (mm / p300[i] - 1)))
