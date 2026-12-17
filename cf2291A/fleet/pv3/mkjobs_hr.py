#!/usr/bin/env python3
"""mkjobs_hr.py RES_V5.tsv INSTDIR TAG [base_seeds=1,2,3,4] [base_inst=1,2] [l60=1,2] [l300=1] [tests=all]
Headroom / seed-sd jobs for merge v5 (time-based sol_mv5):
  TAG_base : TL = 4.6 x r_i (judge-equivalent, r_i from the v5 det runs at judge budgets on that instance), several seeds
  TAG_60   : TL 60 (local s), seed 1      TAG_300 : TL 300 (local s), seed 1"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mkjobs_lin import ratios
H = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
res, inst, tag = sys.argv[1:4]; kv = dict(a.split('=', 1) for a in sys.argv[4:])
R = ratios(res)
tests = range(1, 26) if kv.get('tests', 'all') == 'all' else [int(x) for x in kv['tests'].split(',')]
B = os.path.join(H, 'sol_mv5')
L300 = []
for t in tests:
    for s in kv.get('base_inst', '1,2').split(','):
        b = 'p%02d_s%s.txt' % (t, s); f = os.path.join(os.path.abspath(inst), b)
        for sd in kv.get('base_seeds', '1,2,3,4').split(','):
            print('\t'.join([tag + '_base', f, B, 'SEED=%s TL=%.3f' % (sd, 4.6 * R[b])]))
    for s in kv.get('l60', '1,2').split(','):
        print('\t'.join([tag + '_60', os.path.join(os.path.abspath(inst), 'p%02d_s%s.txt' % (t, s)), B, 'SEED=1 TL=60']))
    for s in kv.get('l300', '1').split(','):
        if s: L300.append('\t'.join([tag + '_300', os.path.join(os.path.abspath(inst), 'p%02d_s%s.txt' % (t, s)), B, 'SEED=1 TL=300']))
for l in L300: print(l)
