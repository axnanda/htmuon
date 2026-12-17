#!/usr/bin/env python3
"""mkjobs_v5.py INSTDIR SEEDS(comma) TAG [rounds=2,3,4] [tests=all] : v5 det jobs at the judge's exact iteration budgets.
Each (test, instance seed, judge round k) -> SEED=k JF=mul_k on sol_det4 (GUARD lifted, CH 0): same maxIt formula as the judge."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from judge_v5 import rows
inst, seeds, tag = sys.argv[1], sys.argv[2].split(','), sys.argv[3]
kv = dict(a.split('=', 1) for a in sys.argv[4:])
rounds = [int(x) for x in kv.get('rounds', '2,3,4').split(',')]
tests = None if kv.get('tests', 'all') == 'all' else [int(x) for x in kv['tests'].split(',')]
binp = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', kv.get('bin', 'sol_det4')))
for r in rows():
    if r['k'] not in rounds or (tests and r['test'] not in tests): continue
    for s in seeds:
        f = os.path.abspath(os.path.join(inst, 'p%02d_s%s.txt' % (r['test'], s)))
        print('\t'.join([tag, f, binp, 'SEED=%d JF=%.6f' % (r['seed'], r['mul'])]))
