#!/usr/bin/env python3
"""gapeq.py TAG...: planted gap (100*(ref - run)) per planted instance and mean, for out/eq_TAG/<inst>_<seed>.out."""
import sys, os, glob, math
sys.path.insert(0, '/tmp/claude-0/s/487886871918/scratchpad/c15')
from ev import load, score
import numpy as np
W = '/tmp/claude-0/s/487886871918/scratchpad/c15'
refs = {'p15_s1_plant': ('inst', 'out/t300/p15_s1_none.out'), 'p15_s2_plant': ('inst', 'out/t120/p15_s2_none.out'),
        'p15_s3_plant': ('inst', 'out/t120/p15_s3_none.out'), 'p15_s4_plant': ('inst', 'out/t120/p15_s4_none.out'),
        'p10_s1_plant': ('other', 'out/t100o/p10_s1_none.out'), 'p23_s1_plant': ('other', 'out/t100o/p23_s1_none.out'),
        'p02_s1_plant': ('inst', 'out/t300/p02_s1_none.out'), 'p14_s1_plant': ('inst', 'out/t120/p14_s1_none.out')}
rd = lambda p: np.array(open(p).read().split(), dtype=int) - 1
cache = {}
for tag in sys.argv[1:]:
    allg = []; line = []; bad = 0
    for b, (dd, r) in refs.items():
        fs = sorted(glob.glob('%s/out/eq_%s/%s_*.out' % (W, tag, b)))
        if not fs: continue
        if b not in cache: cache[b] = load('%s/%s/%s.txt' % (W, dd, b))
        d = cache[b]; ref = score(d, rd('%s/%s' % (W, r)))['ln']
        gs = []
        for f in fs:
            sc = score(d, rd(f))
            if not sc['ok']: bad += 1; continue
            gs.append(100 * (ref - sc['ln']))
        allg += gs; line.append('%s %.3f(n%d)' % (b.replace('_plant', ''), np.mean(gs), len(gs)))
    m = np.mean(allg); se = np.std(allg, ddof=1) / math.sqrt(len(allg)) if len(allg) > 1 else float('nan')
    print('%-8s mean gap %.3f +- %.3f  invalid %d | %s' % (tag, m, se, bad, ' '.join(line)))
