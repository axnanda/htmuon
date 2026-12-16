#!/usr/bin/env python3
# anq4u.py OUTDIR CLASSFILE : q4.sh run with arms v7, v7dup, un, undup: union - v7 (both pairings), and the two duplicate floors, by class
import sys, os, math, collections
O, CF = sys.argv[1], sys.argv[2]; cls = {}
for l in open(CF):
    t = l.split(); f = t[0].replace('.txt', ''); g = dict(x.split('=') for x in t[1:] if '=' in x and not x.startswith('old'))
    old = l.split('oldmid=')[1].split()[0] if 'oldmid=' in l else '0'; n = int(g.get('n', 0))
    c = ('rev (n<200)' if n < 200 else 'sparse (10/23)' if g.get('sparse') == '1' else ('mid, old gate' if old == '1' else 'mid, widened')
         if g.get('mid') == '1' else 'loose n>=350' if g.get('loo') == '1' else 'scan only' if g.get('scan') == '1' else 'none')
    cls[f] = c
def p(a, b): return float(open(f'{O}/{a}/{b}.pts').read() or 0)
def st(v):
    n = len(v); m = sum(v) / n; se = (sum((x - m) ** 2 for x in v) / max(1, n - 1)) ** .5 / n ** .5
    return f"n={n:3d} {m:+.3f} ± {se:.3f} ({m / se if se else 0:+.1f} se) wins {sum(x > 0 for x in v)}/{n}"
U = collections.defaultdict(list); D7 = collections.defaultdict(list); DU = collections.defaultdict(list)
for x in sorted(os.listdir(O + '/v7')):
    if not x.endswith('.pts'): continue
    b = x[:-4]; f = b.rsplit('_', 1)[0]; c = cls.get(f, '?')
    try: a7, a7d, au, aud = p('v7', b), p('v7dup', b), p('un', b), p('undup', b)
    except FileNotFoundError: continue
    if min(a7, a7d, au, aud) <= 0: print('ZERO/INVALID', b); continue
    u = 100 * (math.log(au) + math.log(aud) - math.log(a7) - math.log(a7d)) / 2   # mean of the two arms each side
    for k in (c, 'ALL'): U[k].append(u); D7[k].append(100 * math.log(a7 / a7d)); DU[k].append(100 * math.log(au / aud))
order = lambda d: sorted(d.items(), key=lambda x: x[0] != 'ALL')
print('union - v7 (mean of 2 arms each side, per job):'); [print(f'  {c:16s} {st(v)}') for c, v in order(U)]
print('v7 - v7dup:'); [print(f'  {c:16s} {st(v)}') for c, v in order(D7)]
print('un - undup:'); [print(f'  {c:16s} {st(v)}') for c, v in order(DU)]
