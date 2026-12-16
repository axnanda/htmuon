#!/usr/bin/env python3
# anq4.py OUTDIR CLASSFILE : analysis of a q4.sh run with arms v1, v7, v7dup, v7scan0: per-job differences of 100*ln(points),
# overall and by class (classes from v7's GATES line + old mid gate), the duplicate-arm noise floor, and scan off vs on.
import sys, os, math, collections
O, CF = sys.argv[1], sys.argv[2]
cls = {}
for l in open(CF):
    t = l.split(); f = t[0].replace('.txt', '')
    g = dict(x.split('=') for x in t[1:] if '=' in x and not x.startswith('old'))
    old = l.split('oldmid=')[1].split()[0] if 'oldmid=' in l else '0'
    n = int(g.get('n', 0))
    if n < 200: c = 'rev (n<200)'
    elif g.get('sparse') == '1': c = 'sparse (10/23)'
    elif g.get('mid') == '1': c = 'mid, old gate' if old == '1' else 'mid, widened'
    elif g.get('loo') == '1': c = 'loose n>=350 (loo/gap60)'
    elif g.get('scan') == '1': c = 'scan only'
    else: c = 'none'
    cls[f] = c
def pts(arm, b):
    p = f'{O}/{arm}/{b}.pts'
    return float(open(p).read() or 0) if os.path.exists(p) else None
jobs = sorted(x[:-4] for x in os.listdir(f'{O}/v7') if x.endswith('.pts'))
def st(v):
    n = len(v); m = sum(v) / n; sd = (sum((x - m) ** 2 for x in v) / max(1, n - 1)) ** .5; se = sd / n ** .5
    return f"n={n:3d} {m:+.3f} ± {se:.3f} ({m / se if se > 0 else 0:+.1f} se) wins {sum(x > 0 for x in v)}/{n}"
D = collections.defaultdict(list); DUP = collections.defaultdict(list); SC = collections.defaultdict(list); bad = 0
for b in jobs:
    f = b.rsplit('_', 1)[0]; c = cls.get(f, '?')
    a1, a7, ad, a0 = pts('v1', b), pts('v7', b), pts('v7dup', b), pts('v7scan0', b)
    if None in (a1, a7, ad, a0): continue
    if min(a1, a7, ad, a0) <= 0: bad += 1; continue
    d = 100 * math.log(a7 / a1); D[c].append(d); D['ALL'].append(d)
    e = 100 * math.log(a7 / ad); DUP[c].append(e); DUP['ALL'].append(e)
    s = 100 * math.log(a7 / a0)
    if 'scan=1' in open(CF).read().split(f + '.txt')[1].split('\n')[0]: SC['scan files'].append(s)
    else: SC['scan inactive (= 2nd duplicate)'].append(s)
print(f'jobs analysed: {len(D["ALL"])}, zero/invalid: {bad}')
print('v7 - v1 (%):'); [print(f'  {c:28s} {st(v)}') for c, v in sorted(D.items(), key=lambda x: x[0] != 'ALL')]
print('v7 - v7dup (same binary, noise floor):'); [print(f'  {c:28s} {st(v)}') for c, v in sorted(DUP.items(), key=lambda x: x[0] != 'ALL')]
print('scan on - off:'); [print(f'  {c:34s} {st(v)}') for c, v in SC.items()]
