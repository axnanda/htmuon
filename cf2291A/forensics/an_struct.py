#!/usr/bin/env python3
"""Structure of solutions per rung: edge-value ranks, Smith displacement, cost excess, boundary occupation.
usage: an_struct.py [instances...]"""
import fx, sys, os, glob, numpy as np
insts = sys.argv[1:] or sorted(os.path.basename(d) for d in glob.glob(os.path.join(fx.HERE, 'runs', '*')))
hdr = f"{'inst':9s} {'rung':>6s} {'k':>2s} | {'meanV':>7s} {'out0%':>5s} {'out<3':>5s} {'out<10':>6s} {'medOut':>6s} {'p90Out':>6s} {'mnOut':>6s} | {'b25r0%':>6s} {'b25med':>6s} {'regB25':>7s} | {'sdDisp':>6s} {'p90|d|':>6s} {'exC/B':>7s} | {'atLo':>4s} {'atHi':>4s} {'tightP':>6s}"
print(hdr)
for inst in insts:
    I = fx.load(inst)
    rows = {}
    for r, s, pre in fx.runs(inst):
        p = fx.read_order(pre + '.ord'); e = fx.evaluate(I, p)
        V = fx.Vmat(I, e['G'])
        er = fx.edge_ranks(I, p, V); eb = fx.edge_ranks(I, p, V, band=25)
        ss = fx.smith_stats(I, p); bs = fx.boundary_stats(I, p)
        mr = np.minimum(er['outr'], er['inr'])
        rows.setdefault(r, []).append([1e4 * er['val'].mean(), 100 * (er['outr'] == 0).mean(), 100 * (er['outr'] < 3).mean(), 100 * (er['outr'] < 10).mean(), np.median(er['outr']), np.percentile(er['outr'], 90), er['outr'].mean(),
                                       100 * (eb['outr'] == 0).mean(), np.median(eb['outr']), 1e4 * (eb['best_out'] - eb['val']).mean(),
                                       ss['disp'].std(), np.percentile(np.abs(ss['disp']), 90), ss['excess'], bs['at_lo'], bs['at_hi'], bs['tight_prec']])
    for r in sorted(rows):
        a = np.array(rows[r]).mean(0)
        print(f"{inst:9s} {r:6.1f} {len(rows[r]):2d} | {a[0]:7.3f} {a[1]:5.1f} {a[2]:5.1f} {a[3]:6.1f} {a[4]:6.1f} {a[5]:6.1f} {a[6]:6.2f} | {a[7]:6.1f} {a[8]:6.1f} {a[9]:7.3f} | {a[10]:6.1f} {a[11]:6.1f} {a[12]:7.4f} | {a[13]:4.0f} {a[14]:4.0f} {a[15]:6.0f}")
    print()
