#!/usr/bin/env python3
"""Headroom table. usage: table.py BASE.csv LONG1.csv [LONG2.csv ...]  (csv rows: inst,seed,points,cost,gain,risk,order)
headroom% = 100*(best_known/mean_4.6s - 1); judge pts = headroom% * judge score (submit7, probes/decoded.json col 12)."""
import sys, csv, json, collections, os
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
J = {('t%02d' % r[0]): r[11] for r in json.load(open(os.path.join(ROOT, 'probes/decoded.json')))}
base = collections.defaultdict(list); best = collections.defaultdict(lambda: (0.0, ''))
for r in csv.reader(open(sys.argv[1])): base[r[0]].append(float(r[2]))
for f in sys.argv[2:]:
    if not os.path.exists(f): continue
    for r in csv.reader(open(f)):
        if float(r[2]) > best[r[0]][0]: best[r[0]] = (float(r[2]), f)
rows = []
for t in sorted(base):
    m = sum(base[t]) / len(base[t]); b4 = max(base[t]); bl = best[t][0]; ba = max(b4, bl)
    h = 100 * (ba / m - 1); rows.append((t, m, b4, bl, ba, h, h * J[t] / 100, os.path.basename(best[t][1]) if bl >= b4 else 'base'))
print('| test | g4@4.6 mean (4) | best of 4 | best long | best known | headroom % | judge pts | judge score | from |')
print('|---|---|---|---|---|---|---|---|---|')
for t, m, b4, bl, ba, h, p, src in rows:
    print('| %s | %.3f | %.3f | %s | %.3f | %+.2f | %+.3f | %.2f | %s |' % (t[1:], m, b4, '%.3f' % bl if bl else '-', ba, h, p, J[t], src))
tot = sum(r[6] for r in rows); print('\nsum of judge-point headroom over 25 tests: %+.2f  (x4 on the 100-test final)' % tot)
top = sorted(rows, key=lambda r: -r[6])[:6]; print('top 6:', ', '.join('%s %+.2f' % (r[0][1:], r[6]) for r in top), ' = %+.2f' % sum(r[6] for r in top))
