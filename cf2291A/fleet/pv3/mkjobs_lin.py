#!/usr/bin/env python3
"""mkjobs_lin.py RES_V5.tsv INSTDIR SEEDS TAG [solvers=g4tl1,g4,mv1,d1] [rseeds=1,2] [tests=all]
Time-based lineage jobs at the judge-equivalent local time: TL_local = TL_judge * r_i, with r_i = local CPU / judge CPU of the
v5 det runs at the judge's iteration budget on the same instance (geo-mean over non-truncated judge rounds, run under the same
P=4 load as these jobs)."""
import sys, os, math, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from judge_v5 import rows
from judge_data import D1MS
H = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
def ratios(res):
    J = {(r['test'], str(r['seed']), '%.6f' % r['mul']): r for r in rows()}
    acc = collections.defaultdict(list)
    for l in open(res):
        f = l.rstrip('\n').split('\t'); env = dict(x.split('=') for x in f[3].split())
        r = J.get((int(os.path.basename(f[1])[1:3]), env['SEED'], env['JF']))
        if r is None or r['trunc']: continue
        acc[os.path.basename(f[1])].append(math.log((float(f[4]) + float(f[5])) / (r['ms'] / 1000.0)))
    return {k: math.exp(sum(v) / len(v)) for k, v in acc.items()}
if __name__ == '__main__':
    res, inst, seeds, tag = sys.argv[1:5]
    kv = dict(a.split('=', 1) for a in sys.argv[5:])
    sol = kv.get('solvers', 'g4tl1,g4,mv1,d1').split(','); rseeds = kv.get('rseeds', '1,2').split(',')
    tests = None if kv.get('tests', 'all') == 'all' else [int(x) for x in kv['tests'].split(',')]
    R = ratios(res)
    for t in range(1, 26):
        if tests and t not in tests: continue
        for s in seeds.split(','):
            b = 'p%02d_s%s.txt' % (t, s); f = os.path.join(os.path.abspath(inst), b); r = R[b]
            for so in sol:
                if so == 'g4tl1': binp, tl, rs = 'sol_g4', 1.0, rseeds
                elif so == 'g4': binp, tl, rs = 'sol_g4', 4.6, rseeds
                elif so == 'mv1': binp, tl, rs = 'sol_mv1', 4.40, rseeds
                elif so == 'd1':
                    if D1MS[t-1] is None: continue
                    binp, tl, rs = 'sol_d1b', D1MS[t-1] / 1000.0, rseeds[:1]
                else: raise SystemExit(so)
                for sd in rs:
                    print('\t'.join(['%s_%s' % (tag, so), f, os.path.join(H, binp), 'SEED=%s TL=%.3f' % (sd, tl * r)]))
