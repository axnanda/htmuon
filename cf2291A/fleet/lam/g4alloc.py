#!/usr/bin/env python3
"""Where does a traced run spend its time?  usage: g4alloc.py THEORY_JSON TRACEDIR TAG inst..."""
import sys, json, numpy as np
th = json.load(open(sys.argv[1])); d = sys.argv[2]; tag = sys.argv[3]
bands = ((10, 2.0), (2.0, 1.5), (1.5, 1.2), (1.2, 1.0), (1.0, 0.8), (0.8, 0.0))
print(f"{'inst':8s} Tg/base  " + ' '.join(f"{a:>4}-{b:<4}" for a, b in bands) + "   rho@el .05 .1 .2 .4 .6 .8 .95")
for inst in sys.argv[4:]:
    tg = th[inst]['tg']
    rows = [l.split() for l in open(f"{d}/{inst}_{tag}.tr") if l.startswith('TR ')]
    el = np.array([float(r[1]) for r in rows]); tb = np.array([float(r[2]) for r in rows]); rho = np.array([float(r[3]) for r in rows])
    # time weight of each trace interval = its el width (CPU-time based schedule)
    w = np.diff(np.concatenate([el, [1.0]]))
    x = tb / tg
    fr = [w[(x <= a) & (x > b)].sum() for a, b in bands]
    rr = [np.interp(e, el, rho) for e in (.05, .1, .2, .4, .6, .8, .95)]
    print(f"{inst:8s} {tg:.3f}   " + ' '.join(f"{v:9.2f}" for v in fr) + "   " + ' '.join(f"{v:.4f}" for v in rr))
