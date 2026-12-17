"""cmp.py INST [INST...]: long vs short evidence (scores, decomposition, agreement)."""
import sys, math, itertools, numpy as np
import an


def blocks(pa, pb):
    """maximal runs of pb that appear consecutively (same direction) in pa -> list of lengths"""
    posa = an.positions(pa)
    L = []
    cur = 1
    for k in range(1, len(pb)):
        if posa[pb[k]] == posa[pb[k - 1]] + 1:
            cur += 1
        else:
            L.append(cur); cur = 1
    L.append(cur)
    return L


def pairstats(A, B):
    pa, pb = an.positions(A), an.positions(B)
    d = np.abs(pa - pb)
    ea, eb = an.edgeset(A), an.edgeset(B)
    bl = blocks(A, B)
    return dict(mad=d.mean(), f20=(d > 20).mean(), f50=(d > 50).mean(), edge=len(ea & eb) / (len(A) - 1),
                nbl=len(bl), bl10=sum(x for x in bl if x >= 10) / len(A))


def fmt(d):
    return ' '.join(f'{k}={v:.3f}' if isinstance(v, float) else f'{k}={v}' for k, v in d.items())


def main(names):
    for nm in names:
        I = an.load(nm)
        S = an.runs(nm, 'short'); L = an.runs(nm, 'long')
        if not S or not L:
            print(nm, 'missing', len(S), len(L)); continue
        ts = [an.terms(I, p) for _, p in S]; tl = [an.terms(I, p) for _, p in L]
        lsS = np.array([t['ls'] for t in ts]); lsL = np.array([t['ls'] for t in tl])
        print(f'== {nm} n={I["n"]}  short {len(S)}: mean pts {np.mean([t["pts"] for t in ts]):.4f} sd% {100*lsS.std(ddof=1):.3f} '
              f'| long {len(L)}: ' + ' '.join(f'{t["pts"]:.4f}' for t in tl) +
              f'  gap% {100*(lsL.mean()-lsS.mean()):.3f}  valid {all(t["ok"] for t in ts+tl)}')
        # decomposition long vs each short, averaged
        D = [an.decomp(I, ps, pl) for _, ps in S for _, pl in L]
        print('  decomp long-short (%):', fmt({k: float(np.mean([d[k] for d in D])) for k in D[0]}))
        if len(L) >= 2:
            D2 = [an.decomp(I, L[a][1], L[b][1]) for a, b in itertools.combinations(range(len(L)), 2)]
            print('  decomp long-long  (%):', fmt({k: float(np.mean([abs(d[k]) for d in D2])) for k in D2[0]}), '(abs)')
        # agreement
        def avg(pairs):
            st = [pairstats(a, b) for a, b in pairs]
            return {k: float(np.mean([s[k] for s in st])) for k in st[0]}
        LL = avg([(L[a][1], L[b][1]) for a, b in itertools.combinations(range(len(L)), 2)]) if len(L) >= 2 else None
        SL = avg([(s, l) for _, s in S for _, l in L])
        SS = avg([(S[a][1], S[b][1]) for a, b in itertools.combinations(range(len(S)), 2)])
        if LL: print('  L-L:', fmt(LL))
        print('  S-L:', fmt(SL))
        print('  S-S:', fmt(SS))
        # consistency of displacement: centre = mean short position
        P = np.array([an.positions(p) for _, p in S], float)
        Pl = np.array([an.positions(p) for _, p in L], float)
        c = P.mean(0)
        if len(L) >= 2:
            d1, d2 = Pl[0] - c, Pl[1] - c
            # control: leave-two-out shorts
            if len(S) >= 4:
                c2 = P[:-2].mean(0); e1, e2 = P[-2] - c2, P[-1] - c2
                ctrl = np.corrcoef(e1, e2)[0, 1]
            else:
                ctrl = float('nan')
            print(f'  displacement corr(L1-Sbar, L2-Sbar) = {np.corrcoef(d1, d2)[0,1]:.3f}  (control two shorts vs mean of rest: {ctrl:.3f})'
                  f'  sd(pos) short-seed {P.std(0, ddof=1).mean():.1f}  |Lmean-Sbar| {np.abs(Pl.mean(0)-c).mean():.1f}')


if __name__ == '__main__':
    main(sys.argv[1:])
