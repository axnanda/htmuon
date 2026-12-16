#!/usr/bin/env python3
"""3-arm stats: per class (loose / mid / constrained) and total: iteration ratios B/A, A2/A and score 100*ln(B/base),
100*ln(A2/A) with base = A (and with base = mean of A, A2). usage: abstat.py ab.csv"""
import sys, csv, collections, math
cls = {}
for l in open('gum/gates.txt'):
    t = l.split(); g = dict(kv.split('=') for kv in t[2:] if '=' in kv)
    cls[t[0]] = 'mid' if g.get('mid') == '1' else ('loose' if g.get('loo') == '1' or g.get('scan') == '1' else 'constrained')
R = collections.defaultdict(dict)
for sp, ins, sd, arm, p, it in csv.reader(open(sys.argv[1])): R[(sp, ins, sd)][arm] = (float(p), int(it))
def ms(v):
    m = sum(v) / len(v); se = (sum((x - m) ** 2 for x in v) / (len(v) - 1)) ** 0.5 / len(v) ** 0.5 if len(v) > 1 else float('nan'); return m, se
groups = collections.defaultdict(lambda: collections.defaultdict(list))
for k, d in R.items():
    if not all(a in d for a in ('A', 'B', 'A2')): continue
    c = cls[k[0]]
    for g in (c, 'total'):
        G = groups[g]; A, B, A2 = d['A'], d['B'], d['A2']
        G['B/A'].append(100 * math.log(B[0] / A[0])); G['A2/A'].append(100 * math.log(A2[0] / A[0]))
        G['B/base'].append(100 * math.log(B[0] / ((A[0] + A2[0]) / 2)))
        G['itB/A'].append(B[1] / A[1]); G['itA2/A'].append(A2[1] / A[1]); G['itB/base'].append(B[1] / ((A[1] + A2[1]) / 2))
print('%-12s %4s | %-22s %-22s %-22s | %-8s %-8s %-8s' % ('class', 'n', 'B vs A %', 'A2 vs A % (null)', 'B vs mean(A,A2) %', 'it B/A', 'it A2/A', 'it B/base'))
for g in ['loose', 'mid', 'constrained', 'total']:
    G = groups[g]
    if not G['B/A']: continue
    f = lambda k: '%+.3f +- %.3f (%+.1f)' % (ms(G[k])[0], ms(G[k])[1], ms(G[k])[0] / ms(G[k])[1] if ms(G[k])[1] else 0)
    print('%-12s %4d | %-22s %-22s %-22s | %.3f    %.3f    %.3f' % (g, len(G['B/A']), f('B/A'), f('A2/A'), f('B/base'), ms(G['itB/A'])[0], ms(G['itA2/A'])[0], ms(G['itB/base'])[0]))
