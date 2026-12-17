"""relink.py INST SHORTTAG LONGTAG: greedy path from short order A to long order B by block insertions.
A block = maximal run of the current order that is contiguous (same direction) in B. Each step moves one block next to its
B-neighbour (after its B-predecessor or before its B-successor); among all such moves pick the best-scoring feasible one
(windows, precedence, budget). Prints the score profile (percent log-score relative to A), barrier, move lengths/distances."""
import sys, math, numpy as np
import an


class Ev:
    def __init__(s, I):
        s.I = I; s.n = I['n']
        s.Qs = I['Q'].sum(); s.U = s.Qs + 100 * (s.n - 1)
        s.lo = I['lo'] - 1; s.hi = I['hi'] - 1
        s.eu = I['edges'][:, 0] if I['m'] else None; s.ev = I['edges'][:, 1] if I['m'] else None

    def ls(s, perm):
        I = s.I; S, R = I['S'], I['R']
        a, b = perm[:-1], perm[1:]
        G = S[a, b].sum(); E = R[a, b].sum()
        O = I['O'][perm]; pin = I['pin'][perm]
        T = I['L0'] + np.concatenate(([0], np.cumsum(O)[:-1]))
        C = float((pin * T).sum() + (I['pout'][perm] * O).sum())
        return math.log((s.Qs + G) / s.U) - C / I['B'] - 0.002 * E, C, G, E

    def feasible(s, perm, C):
        if C > s.I['B']: return False
        pos = np.empty(s.n, int); pos[perm] = np.arange(s.n)
        if np.any(pos < s.lo) or np.any(pos > s.hi): return False
        if s.eu is not None and np.any(pos[s.eu] >= pos[s.ev]): return False
        return True


def blocks_of(C, posB):
    bl = []; st = 0
    for k in range(1, len(C) + 1):
        if k == len(C) or posB[C[k]] != posB[C[k - 1]] + 1:
            bl.append((st, k)); st = k
    return bl


def relink(I, A, B, verbose=False):
    ev = Ev(I); n = I['n']
    posB = an.positions(B) - 1
    C = list(A)
    l0, c0, _, _ = ev.ls(np.array(C))
    lB, _, _, _ = ev.ls(np.array(B))
    prof = [0.0]; moves = []; infeas_steps = 0
    while True:
        bl = blocks_of(C, posB)
        if len(bl) == 1: break
        cpos = {v: i for i, v in enumerate(C)}
        cands = []
        for (st, en) in bl:
            x0, x1 = C[st], C[en - 1]
            seg = C[st:en]; rest = C[:st] + C[en:]
            # after B-predecessor of x0
            if posB[x0] > 0:
                y = B[posB[x0] - 1]
                j = rest.index(y) + 1
                cands.append((rest[:j] + seg + rest[j:], len(seg), abs(cpos[y] + 1 - st) if cpos[y] < st else abs(cpos[y] - en + 1)))
            if posB[x1] < n - 1:
                z = B[posB[x1] + 1]
                j = rest.index(z)
                cands.append((rest[:j] + seg + rest[j:], len(seg), abs(cpos[z] - en) if cpos[z] > en else abs(st - cpos[z])))
        best = None; bestf = None
        for (P, L, d) in cands:
            P = np.array(P); l, c, _, _ = ev.ls(P)
            f = ev.feasible(P, c)
            key = (f, l)
            if best is None or key > bestf:
                best = (P, L, d, l, f); bestf = key
        P, L, d, l, f = best
        if not f: infeas_steps += 1
        C = list(P); prof.append(100 * (l - l0)); moves.append((L, d, f))
    prof = np.array(prof)
    return dict(n0blocks=len(blocks_of(list(A), posB)), steps=len(moves), end=100 * (lB - l0), minp=prof.min(),
                barrier=prof.min() - 0.0, maxp=prof.max(), argmin=int(prof.argmin()), infeas=infeas_steps,
                prof=prof, moves=moves)


if __name__ == '__main__':
    nm, ta, tb = sys.argv[1:4]
    I = an.load(nm)
    A = dict(an.runs(nm, 'short'))[ta] if ta in dict(an.runs(nm, 'short')) else dict(an.runs(nm, 'long'))[ta]
    B = dict(an.runs(nm, 'long'))[tb] if tb in dict(an.runs(nm, 'long')) else dict(an.runs(nm, 'short'))[tb]
    r = relink(I, A, B)
    Ls = np.array([m[0] for m in r['moves']]); Ds = np.array([m[1] for m in r['moves']])
    print(f'{nm} {ta}->{tb}: blocks {r["n0blocks"]} steps {r["steps"]} end {r["end"]:+.3f}% min {r["minp"]:+.3f}% at step {r["argmin"]} '
          f'max {r["maxp"]:+.3f}% infeasible-steps {r["infeas"]}  move len mean {Ls.mean():.1f} med {np.median(Ls):.0f} max {Ls.max()} '
          f'dist mean {Ds.mean():.1f} med {np.median(Ds):.0f}')
    pr = r['prof']; k = len(pr)
    print('  profile at 0,10,..,100% of steps:', ' '.join(f'{pr[min(k-1, int(round(q*(k-1))))]:+.3f}' for q in np.linspace(0, 1, 11)))
