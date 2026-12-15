#!/usr/bin/env python3
"""Write runs/best_<test>.txt (best order over all given csv files) and print the best score per test."""
import sys, csv, os
best = {}
for f in sys.argv[1:]:
    if not os.path.exists(f): continue
    for r in csv.reader(open(f)):
        if r[0] not in best or float(r[2]) > best[r[0]][0]: best[r[0]] = (float(r[2]), r[6], os.path.basename(f), r[1])
os.makedirs('runs', exist_ok=True)
for t, (p, order, f, s) in sorted(best.items()):
    open('runs/best_%s.txt' % t, 'w').write(order + '\n'); print(t, '%.4f' % p, f, s)
