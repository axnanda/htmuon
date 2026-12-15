#!/usr/bin/env python3
"""pstat.py OUTDIR... : paired stats from pairq.py: per test class and per instance, mean 100*ln(B/A) +- se, wins,
plus the run-to-run sd of A and of B per instance (variance itself) and pooled."""
import sys, math, collections, re
d = collections.defaultdict(list); inst = collections.defaultdict(lambda: ([], [])); bad = 0
for o in sys.argv[1:]:
    for l in open(o + '/pairs.txt'):
        t = l.split()
        if len(t) < 3: continue
        a, b = float(t[1]), float(t[2])
        if a <= 0 or b <= 0: bad += 1; continue
        m = re.match(r'(p\d+[a-z]?)_s(\d+)_(\d+)', t[0]); test, iseed = m.group(1), m.group(2)
        v = 100 * math.log(b / a); d[test].append(v); d['ALL'].append(v)
        inst[test + '_s' + iseed][0].append(100 * math.log(a)); inst[test + '_s' + iseed][1].append(100 * math.log(b))
def st(v):
    k = len(v); m = sum(v) / k; sd = (sum((x - m) ** 2 for x in v) / max(1, k - 1)) ** .5
    return m, sd / k ** .5, sum(x > 0 for x in v), k
def sd(v):
    m = sum(v) / len(v); return (sum((x - m) ** 2 for x in v) / max(1, len(v) - 1)) ** .5
for c in sorted(d, key=lambda x: (x != 'ALL', x)):
    m, se, w, k = st(d[c]); print(f"{c:6s} n={k:4d}  B vs A {m:+.3f}% +- {se:.3f}  ({m/se if se>0 else 0:+.1f} se)  wins {w}/{k}")
print("per instance: n, sd(A)%, sd(B)%, mean diff")
pa = []; pb = []
for k in sorted(inst):
    A, B = inst[k]
    if len(A) < 3: continue
    pa.append(sd(A) ** 2); pb.append(sd(B) ** 2)
    print(f"  {k:9s} n={len(A):3d} sdA {sd(A):.3f} sdB {sd(B):.3f}  diff {sum(B)/len(B)-sum(A)/len(A):+.3f}")
if pa: print(f"pooled run-to-run sd: A {(sum(pa)/len(pa))**.5:.3f}%  B {(sum(pb)/len(pb))**.5:.3f}%")
print('zero/invalid:', bad)
