#!/usr/bin/env python3
# sprof_tab.py BIN sprof... : per-instance category table (percent of samples), columns = instances
import sys, subprocess, collections, os, importlib.util
binp = sys.argv[1]; files = sys.argv[2:]
spec = importlib.util.spec_from_file_location('an', os.path.join(os.path.dirname(__file__), 'sprof_an_lib.py'))
an = importlib.util.module_from_spec(spec); spec.loader.exec_module(an)
cols = []; allc = collections.Counter()
for f in files:
    c = an.categorize(binp, [f]); cols.append((os.path.basename(f).split('_', 1)[1].replace('.sprof', ''), c))
    for k, v in c.items(): allc[k] += v / sum(c.values())
keys = [k for k, _ in sorted(allc.items(), key=lambda x: -x[1])]
print('%-28s' % 'category' + ''.join('%7s' % n[:6] for n, _ in cols))
def row(name, f):
    print('%-28s' % name + ''.join('%7.1f' % f(c) for _, c in cols))
row('K total', lambda c: 100 * sum(v for k, v in c.items() if k.startswith('K:')) / sum(c.values()))
row('P total', lambda c: 100 * sum(v for k, v in c.items() if not k.startswith('K:')) / sum(c.values()))
for k in keys:
    if allc[k] / len(cols) < 0.002: continue
    row(k[:28], lambda c, k=k: 100 * c.get(k, 0) / sum(c.values()))
