#!/usr/bin/env python3
"""an_v5.py RES.tsv : v5 det at the judge's iteration budgets on stand-ins vs the judge (no time conversion involved).
Per test: judge score per round (non-truncated), stand-in mean over instances, d = 100 ln(judge/stand-in), z with the
predictive sd (instance spread + run spread); and the speed ratio r = local CPU / judge CPU per instance."""
import sys, os, math, collections, statistics as stt
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from judge_v5 import rows
def load(path, tag=None):
    R = collections.defaultdict(list)
    for l in open(path):
        f = l.rstrip('\n').split('\t')
        if tag and f[0] != tag: continue
        inst = os.path.basename(f[1]); t = int(inst[1:3]); s = inst.split('_s')[1].split('.')[0]
        env = dict(x.split('=') for x in f[3].split())
        R[(t, env.get('SEED'), env.get('JF'))].append(dict(s=s, cpu=float(f[4]) + float(f[5]), pts=float(f[7]), cost=int(f[8]), B=int(f[9]),
                                                          gain=float(f[10]), risk=float(f[11]), N=int(f[12])))
    return R
def main():
    R = load(sys.argv[1])
    J = rows()
    print('test round judge  standin(mean of inst)  d%%   sd_inst%%  z | ratio r=local/judge per inst (mean)')
    ratios = {}
    summ = []
    for t in range(1, 26):
        ds = []; zs = []
        for r in J:
            if r['test'] != t: continue
            x = R.get((t, str(r['seed']), '%.6f' % r['mul']))
            if not x: continue
            lx = [100 * math.log(max(1e-9, a['pts'])) for a in x]
            m = stt.mean(lx); sd = stt.stdev(lx) if len(lx) > 1 else float('nan')
            d = 100 * math.log(r['score']) - m
            rr = [a['cpu'] / (r['ms'] / 1000.0) for a in x]
            if not r['trunc']:
                ratios.setdefault(t, []).append((r['k'], {a['s']: a['cpu'] / (r['ms'] / 1000.0) for a in x}))
                ds.append(d); zs.append(d / math.sqrt(sd * sd * (1 + 1.0 / len(lx))))
            print('%2d k=%d %7.3f %7.3f d=%+6.2f sd=%5.2f z=%+5.1f %s | r=%s' % (t, r['k'], r['score'], math.exp(m / 100), d, sd,
                  d / math.sqrt(sd * sd * (1 + 1.0 / len(lx))) if sd == sd and sd > 0 else 0, 'TRUNC' if r['trunc'] else '     ',
                  ' '.join('%.3f' % v for v in rr)))
        if ds: summ.append((t, stt.mean(ds), stt.mean(zs)))
    print('\nper test: mean d over non-truncated rounds, mean z; ratio (geo-mean over instances and rounds)')
    for t, d, z in summ:
        rs = [v for k, dd in ratios.get(t, []) for v in dd.values()]
        print('%2d d=%+6.2f%% z=%+5.1f ratio=%.3f (min %.3f max %.3f)' % (t, d, z, math.exp(stt.mean(map(math.log, rs))), min(rs), max(rs)))
if __name__ == '__main__':
    main()
