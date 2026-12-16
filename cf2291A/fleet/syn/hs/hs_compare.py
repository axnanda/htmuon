#!/usr/bin/env python3
"""hs_compare.py (syn): per-test comparison of structure families against iid (v2), from hs_fit.py results.

usage: hs_compare.py FAM1,FAM2,... [--tests 2,10,...] [--ref iid]
For each test: lineage chi^2 (b, 4 terms: sol d1 s7 merge vs g4), g4-observable chi^2 (a: g4 score, S/edge, R/edge
buckets), time chi^2 (c: g4 1.0 -> 4.6 s gain). "Better than iid at equal g4 observables" = lower b with a no worse
than iid's a + 4.
"""
import sys, subprocess, os, collections
HERE = os.path.dirname(os.path.abspath(__file__))
fams = sys.argv[1].split(',')
tests = '2,10,23,3,4,16,17'
ref = 'iid'
for i, x in enumerate(sys.argv):
    if x == '--tests': tests = sys.argv[i + 1]
    if x == '--ref': ref = sys.argv[i + 1]
rows = collections.defaultdict(dict)
cols = ['name', 't', 'n', 'b', 'a', 'c', 'zg4', 'zS', 'zR', 'zsol', 'zd1', 'zs7', 'zmerge', 'zgain', 'g4', 'Se', 'Re',
        'dsol', 'dd1', 'ds7', 'dmerge', 'pat', 'zcm']
for f in [ref] + [x for x in fams if x != ref]:
    out = subprocess.run(['python3', HERE + '/hs_fit.py', 'ana', f, '--tests', tests, '--csv'] + (['--jnoise'] if '--jnoise' in sys.argv else []), capture_output=True, text=True).stdout
    for l in out.strip().split('\n'):
        if not l: continue
        d = dict(zip(cols, l.split(',')))
        rows[int(d['t'])][f] = d
print(f'per test: lineage chi2 b (4 terms) | g4-observables chi2 a | time chi2 c ; delta b vs {ref}; * = b lower by > 4 with a <= a_ref + 4')
for t in [int(x) for x in tests.split(',')]:
    if t not in rows: continue
    r = rows[t]; base = r.get(ref)
    print(f'test {t}:')
    for f in [ref] + [x for x in fams if x != ref]:
        if f not in r: continue
        d = r[f]; b = float(d['b']); a_ = float(d['a']); c = float(d['c'])
        db = '' if base is None or f == ref else f'  db {b - float(base["b"]):+6.1f}'
        star = ''
        if base is not None and f != ref and b < float(base['b']) - 4 and a_ <= float(base['a']) + 4: star = '  *'
        print(f'   {f:10s} n{d["n"]:>2s} b {b:6.1f} (pat {float(d["pat"]):5.1f} cm {d["zcm"]}) a {a_:6.1f} c {c:5.1f}{db}{star} | z sol {d["zsol"]} d1 {d["zd1"]} s7 {d["zs7"]} '
              f'merge {d["zmerge"]} gain {d["zgain"]} | g4 {d["g4"]} (z {d["zg4"]}) S/e {d["Se"]} R/e {d["Re"]}')
