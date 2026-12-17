"""static.py INST...: do input-only edge rankings predict the long-run edges as well as the short run's thermal frequencies?
Rankings (top n-1 edges each): V = S/den - 0.002 R (den = Q + G_short); AP reduced cost (Hungarian duals on V);
AP solution edges; thermal frequency (el 0.2-0.4) from instrumented short runs; final short edges."""
import sys, glob, os, numpy as np
import an


def hungarian_max(M):
    """max-weight perfect assignment on square M (numpy). returns (assign row->col, u, v) with M[i,j] <= u[i]+v[j]."""
    n = M.shape[0]
    C = -M  # minimise
    INF = 1e18
    u = np.zeros(n + 1); v = np.zeros(n + 1); p = np.zeros(n + 1, int); way = np.zeros(n + 1, int)
    Cp = np.zeros((n + 1, n + 1)); Cp[1:, 1:] = C
    for i in range(1, n + 1):
        p[0] = i; j0 = 0
        minv = np.full(n + 1, INF); used = np.zeros(n + 1, bool)
        while True:
            used[j0] = True; i0 = p[j0]
            cur = Cp[i0, 1:] - u[i0] - v[1:]
            free = ~used[1:]
            upd = free & (cur < minv[1:])
            minv[1:][upd] = cur[upd]; way[1:][upd] = j0
            cand = np.where(free, minv[1:], INF)
            j1 = int(np.argmin(cand)) + 1; delta = cand[j1 - 1]
            uj = used.copy()
            u[p[uj]] += delta; v[uj] -= delta
            minv[~uj] -= delta
            j0 = j1
            if p[j0] == 0: break
        while True:
            j1 = way[j0]; p[j0] = p[j1]; j0 = j1
            if j0 == 0: break
    asg = np.zeros(n, int)
    for j in range(1, n + 1): asg[p[j] - 1] = j - 1
    return asg, -u[1:], -v[1:]


def topk(score, k, excl_diag=True):
    s = score.copy()
    if excl_diag: np.fill_diagonal(s, -np.inf)
    idx = np.argsort(s, axis=None)[::-1][:k]
    return set((int(i // s.shape[1]), int(i % s.shape[1])) for i in idx)


def main(names):
    for nm in names:
        I = an.load(nm); n = I['n']
        L = an.runs(nm, 'long')
        if not L: print(nm, 'no long'); continue
        EL = [an.edgeset(p) for _, p in L]
        Lc = set.intersection(*EL) if len(EL) > 1 else EL[0]
        S0 = an.runs(nm, 'short')
        G = np.mean([an.terms(I, p)['G'] for _, p in S0])
        V = I['S'] / (I['Q'].sum() + G) - 0.002 * I['R']
        # forbid edges against precedence closure
        reach = np.zeros((n, n), bool)
        if I['m']:
            import collections
            succ = collections.defaultdict(list)
            for a, b in I['edges']: succ[a].append(b)
            # transitive closure by DFS (n=500 ok)
            for s in range(n):
                st = [s]; seen = set()
                while st:
                    x = st.pop()
                    for y in succ[x]:
                        if y not in seen: seen.add(y); st.append(y)
                reach[s, list(seen)] = True
        Vf = V.copy(); Vf[reach.T] = -1.0  # edge u->v impossible if v reaches u
        np.fill_diagonal(Vf, -1.0)
        asg, uu, vv = hungarian_max(Vf)
        red = Vf - uu[:, None] - vv[None, :]  # <= 0, 0 on AP edges
        apE = set((i, int(asg[i])) for i in range(n))
        def ov(E):
            return np.mean([len(E & e) / (n - 1) for e in EL]), len(E & Lc) / max(len(Lc), 1)
        res = {'topV': ov(topk(Vf, n - 1)), 'topRed': ov(topk(red, n - 1)), 'APsol': ov(apE)}
        fins = []; ths = []
        for f in sorted(glob.glob(os.path.join(an.ROOT, 'runs', 'inst', nm + '_I*_T4.75.st'))):
            st = an.read_stats(f)
            fins.append(ov(an.edgeset(st['final'])))
            F = np.zeros((n, n))
            for b in range(4, 8):
                for (a, c), k in st['edges'][b].items(): F[a, c] += k / max(st['cnt'][b], 1)
            ths.append(ov(topk(F, n - 1)))
            # combined: thermal frequency + small static tie-break
            res.setdefault('thermal+red', []).append(ov(topk(F + 1e-3 * red / (np.abs(red).max() + 1e-12), n - 1)))
        res['final(short)'] = tuple(np.mean(fins, 0)); res['thermal(0.2-0.4)'] = tuple(np.mean(ths, 0))
        res['thermal+red'] = tuple(np.mean(res['thermal+red'], 0))
        LL = np.mean([len(EL[0] & EL[1]) / (n - 1)]) if len(EL) > 1 else float('nan')
        print(f'== {nm}: L-L edge overlap {LL:.3f}; consensus {len(Lc)}; AP value check {Vf[np.arange(n), asg].sum():.4f}')
        for k, (a, b) in res.items():
            print(f'   {k:18s} overlap-with-long {a:.3f}  share-of-consensus {b:.3f}')


if __name__ == '__main__':
    main(sys.argv[1:])
