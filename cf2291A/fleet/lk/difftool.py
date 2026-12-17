#!/usr/bin/env python3
"""difftool.py INSTANCE A.out B.out [maxk]

Compares two orders of the same instance (A = short run, B = long run) and reports the smallest set of linked
segment moves that turns A into B, region by region.

Method
- Common directed adjacencies (u->v in both) cut A into maximal blocks; B is then a permutation of these blocks.
- Independent regions: minimal position intervals that hold the same set of blocks in A and in B. Inside a region the
  prefix sums at both ends are equal, so its cost delta is local; edge terms are local too. Regions are independent
  except for the ln(Q+G) curvature (negligible).
- For each region: agents, blocks, breakpoints, the score delta of applying B's arrangement alone, the minimum number of
  segment moves (transpositions of adjacent runs = "cut a run, insert it elsewhere") by BFS when the region has at most
  `maxk` blocks, and on the shortest paths: the smallest barrier (largest intermediate loss vs A), whether some shortest
  path is feasible at every step (windows, precedence, budget), and how far moved runs travel (in agents).
- Larger regions: lower bound ceil(breakpoints/3), upper bound blocks - LIS (single-block insertions).
Scores are log points; deltas in % of points (100 * delta ln points).
"""
import sys, math
from collections import deque
import numpy as np


def load(path):
    t = open(path).read().split()
    n, L0, B = int(t[0]), int(t[1]), int(t[2])
    k = 3
    a = np.array(t[k:k + 4 * n], dtype=float).reshape(n, 4); k += 4 * n
    Q, O, PI, PO = a[:, 0], a[:, 1].astype(np.int64), a[:, 2].astype(np.int64), a[:, 3].astype(np.int64)
    S = np.array(t[k:k + n * n], dtype=float).reshape(n, n); k += n * n
    R = np.array(t[k:k + n * n], dtype=float).reshape(n, n); k += n * n
    m = int(t[k]); k += 1
    e = np.array(t[k:k + 2 * m], dtype=int).reshape(m, 2) - 1 if m else np.zeros((0, 2), dtype=int); k += 2 * m
    w = np.array(t[k:k + 2 * n], dtype=int).reshape(n, 2)
    return dict(n=n, L0=L0, B=B, Q=Q, O=O, PI=PI, PO=PO, S=S, R=R, E=e, lo=w[:, 0], hi=w[:, 1])


def read_order(path, n):
    v = [int(x) - 1 for x in open(path).read().split()]
    assert len(v) == n and sorted(v) == list(range(n)), path
    return v


def parts(I, p):
    p = np.asarray(p)
    G = float(I['S'][p[:-1], p[1:]].sum()); E = float(I['R'][p[:-1], p[1:]].sum())
    O = I['O'][p]; T = I['L0'] + np.concatenate(([0], np.cumsum(O)[:-1]))
    C = int((I['PI'][p] * T).sum() + (I['PO'][p] * I['O'][p]).sum())
    return G, E, C


def lscore(I, G, E, C):
    n = I['n']; U = I['Q'].sum() + 100 * (n - 1)
    return math.log(100 * (I['Q'].sum() + G) / U) - C / I['B'] - 0.002 * E


def feasible(I, p, pred_of):
    pos = {u: i for i, u in enumerate(p)}
    for i, u in enumerate(p):
        if not (I['lo'][u] <= i + 1 <= I['hi'][u]):
            return False
    for u, v in I['E']:
        if pos[u] > pos[v]:
            return False
    return True


def lis_len(seq):
    import bisect
    t = []
    for x in seq:
        j = bisect.bisect_left(t, x)
        if j == len(t): t.append(x)
        else: t[j] = x
    return len(t)


def neighbours(s):
    k = len(s)
    for i in range(k):
        for j in range(i + 1, k):
            for l in range(j + 1, k + 1):
                yield s[:i] + s[j:l] + s[i:j] + s[l:], (i, j, l)


def bfs(start, target):
    d = {start: 0}; q = deque([start])
    while q:
        s = q.popleft()
        if s == target: break
        for t, _ in neighbours(s):
            if t not in d:
                d[t] = d[s] + 1; q.append(t)
    return d


def main():
    I = load(sys.argv[1]); n = I['n']
    A = read_order(sys.argv[2], n); Bo = read_order(sys.argv[3], n)
    maxk = int(sys.argv[4]) if len(sys.argv) > 4 else 7
    GA, EA, CA = parts(I, A); GB, EB, CB = parts(I, Bo)
    fA, fB = lscore(I, GA, EA, CA), lscore(I, GB, EB, CB)
    print(f"n={n} A: G={GA:.1f} E={EA:.3f} C/B={CA / I['B']:.5f} ln={fA:.6f} | B: G={GB:.1f} E={EB:.3f} "
          f"C/B={CB / I['B']:.5f} ln={fB:.6f} | B-A {100 * (fB - fA):+.4f}%")
    qg = I['Q'].sum() + GA
    print(f"  split (lin.): edges S {100 * (GB - GA) / qg:+.4f}%  risk {-0.2 * (EB - EA):+.4f}%  cost {-100 * (CB - CA) / I['B']:+.4f}%")
    common = set(zip(Bo[:-1], Bo[1:]))
    # blocks of A
    blocks = []; cur = [A[0]]
    for u, v in zip(A[:-1], A[1:]):
        if (u, v) in common: cur.append(v)
        else: blocks.append(cur); cur = [v]
    blocks.append(cur)
    K = len(blocks); bid = {}
    for b, bl in enumerate(blocks):
        bid[bl[0]] = b
    # B as a sequence of block ids
    seqB = []; i = 0
    while i < n:
        b = bid[Bo[i]]; seqB.append(b); i += len(blocks[b])
    assert len(seqB) == K
    print(f"  common edges {len(common & set(zip(A[:-1], A[1:])))}/{n - 1}  blocks K={K}  "
          f"mean block len {n / K:.2f}  LIS(B over A blocks)={lis_len(seqB)}")
    # regions: minimal intervals [lo,hi] of block indices with the same set in A and B
    regions = []; st = 0; mx = -1
    for t, b in enumerate(seqB):
        mx = max(mx, b)
        if mx == t:
            if t > st: regions.append((st, t))
            st = t + 1
    startpos = np.cumsum([0] + [len(b) for b in blocks])
    pidx = np.zeros(n, dtype=int)
    rows = []; tot = 0.0
    for (lo, hi) in regions:
        kb = hi - lo + 1
        sub = seqB[lo:hi + 1]
        a0, a1 = startpos[lo], startpos[hi + 1]
        newA = A[:a0] + [u for b in sub for u in blocks[b]] + A[a1:]
        G2, E2, C2 = parts(I, newA)
        dl = 100 * (lscore(I, G2, E2, C2) - fA)
        dS = 100 * (G2 - GA) / qg; dR = -0.2 * (E2 - EA); dC = -100 * (C2 - CA) / I['B']
        tot += dl
        # breakpoints in block space: adjacent pair (x,y) in B-region with y != x+1 plus the two ends
        ext = [lo - 1] + sub + [hi + 1]
        bp = sum(1 for x, y in zip(ext[:-1], ext[1:]) if y != x + 1)
        lb = math.ceil(bp / 3)
        rel = [b - lo for b in sub]
        ub = kb - lis_len(rel)
        info = dict(lo=lo, hi=hi, agents=int(a1 - a0), kb=kb, bp=bp, lb=lb, ub=ub, d=None, dl=dl, dS=dS, dR=dR, dC=dC,
                    span=int(a1 - a0), apos=int(a0) + 1, feas_path=None, barrier=None, travel=None)
        if kb <= maxk:
            start = tuple(range(kb)); target = tuple(rel)
            d1 = bfs(start, target); dmin = d1[target]
            d2 = bfs(target, start)
            info['d'] = dmin
            # states on shortest paths; bottleneck path maximizing the minimum intermediate score
            def stscore(s):
                seq = A[:a0] + [u for b in s for u in blocks[b + lo]] + A[a1:]
                G3, E3, C3 = parts(I, seq)
                return 100 * (lscore(I, G3, E3, C3) - fA), feasible(I, seq, None) and C3 <= I['B']
            layers = {}
            for s, dv in d1.items():
                if dv <= dmin and d2.get(s, 1 << 30) == dmin - dv:
                    layers.setdefault(dv, []).append(s)
            cache = {}
            def sc(s):
                if s not in cache: cache[s] = stscore(s)
                return cache[s]
            best = {start: (0.0, True)}  # (bottleneck min score, all feasible)
            bestf = {start: 0.0}  # bottleneck over feasible-only paths
            for dv in range(1, dmin + 1):
                for s in layers.get(dv, []):
                    v, fz = sc(s)
                    cand = []; candf = []
                    for t, _ in neighbours(s):
                        if t in best and d1.get(t) == dv - 1:
                            cand.append(min(best[t][0], v if dv < dmin else 1e9))
                            if t in bestf and fz:
                                candf.append(min(bestf[t], v if dv < dmin else 1e9))
                    if cand: best[s] = (max(cand), True)
                    if candf: bestf[s] = max(candf)
            info['barrier'] = best[target][0] if dmin > 1 else 0.0
            info['feas_path'] = (target in bestf)
            info['barrier_feas'] = bestf.get(target)
        rows.append(info)
    print(f"  regions {len(rows)}; sum of region deltas {tot:+.4f}% (joint {100 * (fB - fA):+.4f}%)")
    rows.sort(key=lambda r: -r['dl'])
    print("   apos agents blocks bp  moves(lb/ub/exact) delta%   [S R C]%          barrier% feasPath")
    for r in rows[:40]:
        ex = '-' if r['d'] is None else str(r['d'])
        bar = '' if r['barrier'] is None else f"{min(0.0, r['barrier']):+.4f}"
        fp = '' if r['feas_path'] is None else ('yes' if r['feas_path'] else 'no')
        print(f"   {r['apos']:4d} {r['agents']:5d} {r['kb']:5d} {r['bp']:3d}  {r['lb']:3d}/{r['ub']:3d}/{ex:>3s}  {r['dl']:+.4f}  "
              f"[{r['dS']:+.4f} {r['dR']:+.4f} {r['dC']:+.4f}]  {bar:>9s} {fp}")
    # summaries
    pos_rows = [r for r in rows if r['dl'] > 0]
    print(f"  improving regions {len(pos_rows)} sum {sum(r['dl'] for r in pos_rows):+.4f}%; worsening {len(rows) - len(pos_rows)} "
          f"sum {sum(r['dl'] for r in rows if r['dl'] <= 0):+.4f}%")
    for cap in (1, 2, 3, 4, 5, 6, 8, 12, 20, 40, 1 << 30):
        s = sum(r['dl'] for r in rows if r['dl'] > 0 and r['ub'] <= cap)
        c = sum(1 for r in rows if r['dl'] > 0 and r['ub'] <= cap)
        print(f"   improving regions with <= {cap if cap < 1 << 30 else 'any'} single-block moves (ub): {c:3d}  gain {s:+.4f}%")
    big = sorted(rows, key=lambda r: -r['agents'])[:5]
    print("  largest regions (agents, blocks, delta%):", [(r['agents'], r['kb'], round(r['dl'], 4)) for r in big])


if __name__ == '__main__':
    main()
