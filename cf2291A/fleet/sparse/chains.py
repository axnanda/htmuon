#!/usr/bin/env python3
"""Chain structure of an order on the sparse-S tests: chains = maximal runs whose consecutive pairs have S > 0.
Also: displacement from the Smith order, cost above Smith split by the Smith-rank distance of inverted pairs,
and the cost of re-ordering the chains (kept intact) by aggregate Smith ratio (windows/precedence ignored, then checked)."""
import sys, math, numpy as np
sys.path.insert(0, '../basin'); from inst import *
def analyse(I, o, lab):
    n = I.n; o = np.asarray(o); t = I.terms(o)
    key = I.O/np.maximum(I.pin, 1); smith = np.argsort(key, kind='stable'); srank = np.empty(n, int); srank[smith] = np.arange(n)
    cs = I.terms(smith)['C']
    s_edges = I.S[o[:-1], o[1:]]; brk = np.flatnonzero(s_edges == 0)
    chains = np.split(o, brk+1); L = [len(c) for c in chains]
    pos = I.pos(o); disp = np.abs(pos - srank)
    # inverted pairs vs Smith, charged by Smith-rank distance
    i, j = np.triu_indices(n, 1); a, b = smith[i], smith[j]              # a before b in Smith
    inv = pos[a] > pos[b]; a, b = a[inv], b[inv]; d = (I.O[b]*I.pin[a] - I.O[a]*I.pin[b]).astype(float)   # extra cost of b before a
    dist = np.abs(srank[a]-srank[b]); bins = [(1,8),(9,32),(33,128),(129,10**9)]
    cb = [d[(dist>=lo)&(dist<=hi)].sum()/I.B for lo,hi in bins]
    # chains reordered by aggregate ratio (sum O / sum pin), each chain intact
    agg = sorted(chains, key=lambda c: I.O[c].sum()/max(1, I.pin[c].sum()))
    ro = np.concatenate(agg); rt = I.terms(ro)
    print(f"{lab}: pts {math.exp(t['F']):.3f} G {t['G']:.0f} E {t['E']:.1f} C/B {t['CB']:.4f} (Smith {cs/I.B:.4f}) | chains {len(chains)} "
          f"(len max {max(L)}, med {int(np.median(L))}) | |pos-smith| med {np.median(disp):.0f} q90 {np.quantile(disp,.9):.0f} max {disp.max()} | "
          f"C-Smith by Smith distance 1-8 / 9-32 / 33-128 / >128: " + " ".join(f"{100*c:.2f}" for c in cb) + " %"
          f" | chains by ratio: C/B {rt['CB']:.4f} valid={I.valid(ro) or 'yes'}")
if __name__ == '__main__':
    I = Inst(sys.argv[1])
    for f in sys.argv[2:]: analyse(I, read_order(f), f.split('/')[-1])
