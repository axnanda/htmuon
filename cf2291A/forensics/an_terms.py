#!/usr/bin/env python3
"""Ladder table: per instance and rung, mean points / F and the term-by-term decomposition of the gap to the best rung.
usage: an_terms.py [instances...]   (default: all with runs)"""
import fx, sys, os, glob, numpy as np
insts = sys.argv[1:] or sorted(os.path.basename(d) for d in glob.glob(os.path.join(fx.HERE, 'runs', '*')))
print(f"{'inst':9s} {'rung':>6s} {'k':>2s} {'pts':>8s} {'sd':>6s} {'F':>10s} | gap to top rung (1e-4 log units): {'dF':>7s} {'dlnQG':>7s} {'-dC/B':>7s} {'-drE':>7s} | {'%gain':>5s} {'%cost':>5s} {'%risk':>5s} | {'G':>8s} {'E':>7s} {'C/B':>7s}")
tot = {}
for inst in insts:
    I = fx.load(inst)
    rows = {}
    for r, s, pre in fx.runs(inst):
        e = fx.evaluate(I, fx.read_order(pre + '.ord')); assert e['valid'], pre
        rows.setdefault(r, []).append(e)
    if not rows: continue
    top = max(rows)
    m = lambda r, k: float(np.mean([e[k] for e in rows[r]]))
    for r in sorted(rows):
        dF = m(top, 'F') - m(r, 'F'); dg = m(top, 'lnQG') - m(r, 'lnQG'); dc = m(r, 'CB') - m(top, 'CB'); dr = m(r, 'rE') - m(top, 'rE')
        sh = (lambda x: 100 * x / dF) if abs(dF) > 1e-9 else (lambda x: 0.0)
        print(f"{inst:9s} {r:6.1f} {len(rows[r]):2d} {m(r,'pts'):8.4f} {np.std([e['pts'] for e in rows[r]]):6.4f} {m(r,'F'):10.6f} | {'':34s} {1e4*dF:7.2f} {1e4*dg:7.2f} {1e4*dc:7.2f} {1e4*dr:7.2f} | {sh(dg):5.0f} {sh(dc):5.0f} {sh(dr):5.0f} | {m(r,'G'):8.1f} {m(r,'E'):7.2f} {m(r,'CB'):7.4f}")
        tot.setdefault(r, []).append((m(r, 'pts'), dF, dg, dc, dr))
    print()
print("mean over instances:")
for r in sorted(tot):
    a = np.array(tot[r]); print(f"  rung {r:6.1f} ninst={len(a):2d} pts {a[:,0].mean():8.4f}  dF {1e4*a[:,1].mean():7.2f}  dlnQG {1e4*a[:,2].mean():7.2f}  -dC/B {1e4*a[:,3].mean():7.2f}  -drE {1e4*a[:,4].mean():7.2f}")
