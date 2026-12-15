#!/usr/bin/env python3
"""paired stats for abpair csv: per instance mean of log(B/A) over seeds, then mean/se over instances, by group prefix"""
import sys, csv, math, collections
d = collections.defaultdict(list)
for f in sys.argv[1:]:
    for r in csv.reader(open(f)): d[r[0]].append(100 * math.log(float(r[3]) / float(r[2])))
def st(v):
    m = sum(v) / len(v); return m, (sum((x - m) ** 2 for x in v) / max(1, len(v) - 1)) ** .5 / len(v) ** .5
per = {k: sum(v) / len(v) for k, v in d.items()}; g = collections.defaultdict(list)
for k, v in per.items(): g[k[:5]].append(v)
m, se = st(list(per.values())); runs = sum(len(v) for v in d.values())
print('B vs A: ALL instances=%d runs=%d mean %+.3f%% se %.3f  (%.1f se)  wins %d/%d' % (len(per), runs, m, se, m / se if se else 0, sum(x > 0 for x in per.values()), len(per)))
for k, v in sorted(g.items()): m, se = st(v); print('  %s n=%d mean %+.3f%% se %.3f' % (k, len(v), m, se))
