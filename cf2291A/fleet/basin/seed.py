#!/usr/bin/env python3
"""Coarse-order seeds (mode smith|rand|keep) and fine-only seeds (mode segshuf: segments of length K kept, their order
shuffled): keep only the block index (position // K) of each agent in a reference order, order agents
inside a block by a neutral key (smith: O/pin ascending, rand), then repair to window/precedence feasibility with an
EDF-safe list scheduler.  usage: seed.py INST REF_ORDER K MODE OUT   (K=1: the reference order itself)"""
import sys, numpy as np
sys.path.insert(0, '.'); from inst import *
def tightened(I):
    n = I.n; lo = I.lo.copy(); hi = I.hi.copy()
    deg = np.array([len(I.pred[v]) for v in range(n)]); topo = [v for v in range(n) if deg[v] == 0]
    for v in topo:
        for w in I.succ[v]:
            deg[w] -= 1
            if deg[w] == 0: topo.append(w)
    for _ in range(50):
        ch = False
        for v in topo:
            for u in I.pred[v]:
                if lo[v] < lo[u]+1: lo[v] = lo[u]+1; ch = True
        for u in reversed(topo):
            for v in I.succ[u]:
                if hi[u] > hi[v]-1: hi[u] = hi[v]-1; ch = True
        if not ch: break
    return lo, hi
def repair(I, desired):
    """list-schedule positions 1..n: candidates = unplaced, preds placed, lo<=k; take the most-desired candidate
    unless that would break a deadline (EDF feasibility check), else the candidate with the earliest deadline."""
    n = I.n; lo, hi = tightened(I); rank = np.empty(n, np.int64); rank[np.asarray(desired)] = np.arange(n)
    placed = np.zeros(n, bool); npred = np.array([len(I.pred[v]) for v in range(n)]); out = []
    for k in range(1, n+1):
        cand = [v for v in range(n) if not placed[v] and npred[v] == 0 and lo[v] <= k]
        if not cand: return None
        cand.sort(key=lambda v: rank[v])
        un = np.sort(hi[~placed])                      # deadlines of unplaced agents
        def ok(v):                                       # after placing v at k: for every d, #unplaced(hi<=d) <= d-k
            h = un.copy(); idx = np.searchsorted(h, hi[v]); h = np.delete(h, min(idx, len(h)-1)) if len(h) else h
            return bool(np.all(np.arange(1, len(h)+1) <= h - k)) if len(h) else True
        pick = next((v for v in cand[:8] if ok(v)), None)
        if pick is None: pick = min(cand, key=lambda v: (hi[v], rank[v]))
        placed[pick] = True; out.append(pick)
        for w in I.succ[pick]: npred[w] -= 1
    return np.array(out)
def coarse(I, ref, K, mode, rng):
    n = I.n; p = I.pos(ref); blk = p // K
    if mode == 'smith': fine = I.O / np.maximum(I.pin, 1)
    elif mode == 'rand': fine = rng.random(n)
    elif mode == 'keep': fine = p.astype(float)
    elif mode == 'segshuf':                       # keep segments of length K of the reference, shuffle their order
        segs = [ref[i:i+K] for i in range(0, n, K)]; perm = rng.permutation(len(segs))
        return repair(I, np.concatenate([segs[i] for i in perm]))
    else: raise SystemExit('mode')
    desired = np.lexsort((fine, blk))
    return desired if K == 1 or mode == 'keep' else repair(I, desired)
if __name__ == '__main__':
    inst, ref, K, mode, out = sys.argv[1:6]
    I = Inst(inst); r = read_order(ref); o = coarse(I, r, int(K), mode, np.random.default_rng(1))
    v = I.valid(o) if o is not None else 'repair failed'
    if o is not None: write_order(out, o)
    pr, po = I.pos(r), I.pos(o) if o is not None else None
    t = I.terms(o) if o is not None else None
    print(f"{out}: valid={v or 'yes'}" + (f" F={t['F']:.5f} (ref {I.terms(r)['F']:.5f})  same {K}-block {np.mean(pr//int(K)==po//int(K)):.3f}  edge overlap with ref "
          f"{len(set(zip(r[:-1].tolist(),r[1:].tolist()))&set(zip(o[:-1].tolist(),o[1:].tolist())))/(I.n-1):.3f}" if o is not None else ''))
