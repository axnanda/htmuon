#!/usr/bin/env python3
"""relink.py INSTANCE A.out B.out [mode]

Second half of the diff tool (difftool.py gives the region split; on N>=350 short vs long runs the region is the whole
order, so this script decomposes the global difference into compound moves).

Path relinking A -> B with B-directed block moves: blocks are maximal runs of the current order whose adjacencies are
also adjacencies of B; a move takes one block and inserts it right after its B-predecessor's block or right before its
B-successor's block (it creates >= 1 B adjacency and breaks none). Every step applies the best-scoring such move
(mode 'free': any state; mode 'feas': only states that satisfy windows, precedence and the budget, falling back to the
best infeasible move when no feasible one exists).

A "record" is a state better than every earlier state on the path. The moves between two consecutive records form one
compound move: its depth (number of block moves), its gain, the barrier inside it (worst loss vs the previous record),
how many distinct regions of the order it touches, and the lengths of the moved blocks are reported. Two moves are
"linked" when the second moves a block that touches the gap or the insertion point of the first (ejection-chain shape).
"""
import sys, math
import numpy as np
sys.path.insert(0, __file__.rsplit('/', 1)[0])
from difftool import load, read_order, parts, lscore


def main():
    I = load(sys.argv[1]); n = I['n']
    A = read_order(sys.argv[2], n); Bo = read_order(sys.argv[3], n)
    mode = sys.argv[4] if len(sys.argv) > 4 else 'feas'
    S, R, O, PI, PO = I['S'], I['R'], I['O'], I['PI'], I['PO']
    Bn = I['B']; L0 = I['L0']; Qs = I['Q'].sum(); U = Qs + 100 * (n - 1)
    nxtB = {u: v for u, v in zip(Bo[:-1], Bo[1:])}; prvB = {v: u for u, v in zip(Bo[:-1], Bo[1:])}
    lo, hi = I['lo'], I['hi']
    preds = [[] for _ in range(n)]
    for u, v in I['E']: preds[v].append(u)

    def score(p):
        G, E, C = parts(I, p)
        return lscore(I, G, E, C), C

    def feas(p, C):
        if C > Bn: return False
        pos = np.empty(n, dtype=int); pos[np.asarray(p)] = np.arange(n)
        if np.any(pos + 1 < lo) or np.any(pos + 1 > hi): return False
        e = I['E']
        if len(e) and np.any(pos[e[:, 0]] > pos[e[:, 1]]): return False
        return True

    X = list(A); f0, C0 = score(X)
    fB, _ = score(Bo)
    traj = [(f0, True, None)]
    step = 0
    while True:
        # blocks of X
        blocks = []; cur = [X[0]]
        for u, v in zip(X[:-1], X[1:]):
            if nxtB.get(u) == v: cur.append(v)
            else: blocks.append(cur); cur = [v]
        blocks.append(cur)
        if len(blocks) == 1: break
        head = {b[0]: i for i, b in enumerate(blocks)}; tail = {b[-1]: i for i, b in enumerate(blocks)}
        cands = []
        for i, b in enumerate(blocks):
            # after B-predecessor's block (pred must be the tail of its block)
            pu = prvB.get(b[0])
            if pu is not None and pu in tail:
                j = tail[pu]
                if j != i - 1: cands.append((i, j, 'after'))
            su = nxtB.get(b[-1])
            if su is not None and su in head:
                j = head[su]
                if j != i + 1: cands.append((i, j, 'before'))
        best = None; bestF = None
        for (i, j, how) in cands:
            rest = blocks[:i] + blocks[i + 1:]
            jj = j if j < i else j - 1
            ins = jj + 1 if how == 'after' else jj
            nb = rest[:ins] + [blocks[i]] + rest[ins:]
            Y = [u for bl in nb for u in bl]
            f, C = score(Y)
            fe = feas(Y, C)
            key = f
            if best is None or key > best[0]: best = (key, Y, fe, (i, j, how, len(blocks[i]), blocks[i][0]))
            if fe and (bestF is None or key > bestF[0]): bestF = (key, Y, fe, (i, j, how, len(blocks[i]), blocks[i][0]))
        pick = bestF if (mode == 'feas' and bestF is not None) else best
        X = pick[1]; traj.append((pick[0], pick[2], pick[3])); step += 1
    print(f"n={n} relink A->B mode={mode}: {step} block moves; f(A)={f0:.6f} f(B)={fB:.6f} B-A {100 * (fB - f0):+.4f}%")
    # records and compound moves
    recs = [0]; best = traj[0][0]
    for t in range(1, len(traj)):
        if traj[t][0] > best + 1e-12 and (traj[t][1] or mode == 'free'):
            recs.append(t); best = traj[t][0]
    comp = []
    for a, b in zip(recs[:-1], recs[1:]):
        gain = 100 * (traj[b][0] - traj[a][0])
        barrier = 100 * min(traj[t][0] - traj[a][0] for t in range(a, b + 1))
        lens = [traj[t][2][3] for t in range(a + 1, b + 1)]
        infe = sum(1 for t in range(a + 1, b) if not traj[t][1])
        comp.append((b - a, gain, barrier, lens, infe))
    tail_loss = 100 * (traj[-1][0] - best)
    print(f"  records {len(recs) - 1}; compound moves by depth (depth: count, total gain %, mean barrier %, mean moved block len, infeasible intermediates)")
    from collections import defaultdict
    agg = defaultdict(lambda: [0, 0.0, 0.0, 0.0, 0])
    for d, g, bar, lens, infe in comp:
        a = agg[d]; a[0] += 1; a[1] += g; a[2] += bar; a[3] += sum(lens) / len(lens); a[4] += infe
    for d in sorted(agg):
        a = agg[d]
        print(f"   depth {d:3d}: {a[0]:4d}  gain {a[1]:+.4f}%  barrier {a[2] / a[0]:+.4f}%  blocklen {a[3] / a[0]:.2f}  infeasible {a[4]}")
    print(f"  best record {100 * (best - f0):+.4f}% vs A; the last {len(traj) - 1 - recs[-1]} moves to reach B change it by {tail_loss:+.4f}%")
    dd = sorted(comp, key=lambda c: -c[1])[:12]
    print("  largest compound moves (depth, gain%, barrier%, moved block lengths):")
    for d, g, bar, lens, infe in dd:
        print(f"   {d:3d} {g:+.4f} {bar:+.4f} {lens[:12]}{'...' if len(lens) > 12 else ''}")


if __name__ == '__main__':
    main()
