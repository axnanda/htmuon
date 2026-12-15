#!/usr/bin/env python3
"""Per test: best-known solution vs mean of the 4.6 s solutions.  usage: charsum.py BASE.csv OTHER.csv... -- tests"""
import sys, csv, collections, numpy as np
sys.path.insert(0, '.')
from charstats import load, stats
args = sys.argv[1:]; k = args.index('--'); files, tests = args[:k], args[k + 1:]
rows = collections.defaultdict(list)
for f in files:
    for r in csv.reader(open(f)): rows[r[0]].append((f, r))
print('| test | dS/e | dR/e | dC/B | Smith disp 4.6/best | top1 4.6/best | top5 4.6/best | S>=90 4.6/best | shared edges best vs 4.6 | mean |dpos| |')
print('|---|---|---|---|---|---|---|---|---|---|')
for t in tests:
    inst = load('inst/%s.txt' % t)
    base = [stats(inst, [int(x) for x in r[6].split()]) for f, r in rows[t] if f == files[0]]
    bf, br = max(rows[t], key=lambda x: float(x[1][2])); b = stats(inst, [int(x) for x in br[6].split()])
    m = lambda key: np.mean([s[key] for s in base])
    sh = np.mean([len(s['edges'] & b['edges']) / len(b['edges']) for s in base]); dp = np.mean([np.abs(s['pos'] - b['pos']).mean() for s in base])
    print('| %s | %+.2f | %+.4f | %+.4f | %.3f / %.3f | %.3f / %.3f | %.3f / %.3f | %.3f / %.3f | %.2f | %.1f |' % (t[1:], b['Se'] - m('Se'), b['Re'] - m('Re'), b['CB'] - m('CB'), m('disp'), b['disp'], m('rk0'), b['rk0'], m('rk5'), b['rk5'], m('s90'), b['s90'], sh, dp))
