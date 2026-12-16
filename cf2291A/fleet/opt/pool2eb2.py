#!/usr/bin/env python3
"""From a pool csv (multi.py rows with orders) write per instance: runs/eb_<inst>.txt (union of edges, weight = share of
pool solutions containing the edge) and runs/init_<inst>.txt (best pool order).  usage: pool2eb2.py POOL.csv TAG  (writes runs/eb<TAG>_<inst>.txt, runs/init<TAG>_<inst>.txt)"""
import sys, csv, collections, os
TAG = sys.argv[2]
os.makedirs('runs', exist_ok=True)
pool = collections.defaultdict(list)
for r in csv.reader(open(sys.argv[1])): pool[r[0]].append((float(r[2]), [int(x) for x in r[6].split()]))
for inst, sols in pool.items():
    cnt = collections.Counter()
    for _, o in sols:
        for a, b in zip(o[:-1], o[1:]): cnt[(a, b)] += 1
    k = len(sols)
    with open('runs/eb%s_%s.txt' % (TAG, inst), 'w') as f:
        for (a, b), c in cnt.items(): f.write('%d %d %.4f\n' % (a, b, c / k))
    best = max(sols)
    open('runs/init%s_%s.txt' % (TAG, inst), 'w').write(' '.join(map(str, best[1])) + '\n')
    shared = sum(1 for c in cnt.values() if c == k)
    print(inst, 'pool', k, 'best %.4f' % best[0], 'union edges', len(cnt), 'edges in all', shared, 'per-sol', len(best[1]) - 1)
