"""wrong.py INST...: which edges/agents of a short final order differ from the long orders, and can the short run predict them?
Target per agent u (u not last): succ_short(u) is NOT the successor of u in either long run.
Predictors (AUC, higher = predicts 'wrong'): -F_early(u,succ) (thermal freq of the final edge, el .2-.4), -F_late,
max_v F_early(u,v) - F_early(u,succ) (a better edge exists in the marginals), -V(u,succ) (static edge value),
window width, precedence degree, |O/pin rank - pos| ... and positional displacement > 20 likewise."""
import sys, glob, os, numpy as np
import an


def auc(score, y):
    y = np.asarray(y, bool); s = np.asarray(score, float)
    if y.all() or (~y).all(): return float('nan')
    r = np.argsort(np.argsort(s, kind='stable'), kind='stable') + 1.0
    # average ranks for ties
    order = np.argsort(s, kind='stable'); ss = s[order]; rk = np.empty(len(s))
    i = 0
    while i < len(s):
        j = i
        while j + 1 < len(s) and ss[j + 1] == ss[i]: j += 1
        rk[order[i:j + 1]] = (i + j) / 2 + 1; i = j + 1
    n1 = y.sum(); n0 = len(y) - n1
    return (rk[y].sum() - n1 * (n1 + 1) / 2) / (n1 * n0)


def freq(st, b0, b1, n):
    F = np.zeros((n, n))
    for b in range(b0, b1):
        for (a, c), k in st['edges'][b].items(): F[a, c] += k / max(st['cnt'][b], 1)
    return F / (b1 - b0)


def main(names):
    tot = {}
    for nm in names:
        I = an.load(nm); n = I['n']
        L = an.runs(nm, 'long')
        if len(L) < 2: print(nm, 'need 2 long'); continue
        PL = [an.positions(p) for _, p in L]
        sL = [dict(zip(p[:-1].tolist(), p[1:].tolist())) for _, p in L]
        S0 = an.runs(nm, 'short'); G = np.mean([an.terms(I, p)['G'] for _, p in S0])
        V = I['S'] / (I['Q'].sum() + G) - 0.002 * I['R']
        deg = np.zeros(n)
        for a, b in I['edges']: deg[a] += 1; deg[b] += 1
        width = I['hi'] - I['lo']
        smith_rank = np.argsort(np.argsort(I['O'] / I['pin'])) + 1
        for f in sorted(glob.glob(os.path.join(an.ROOT, 'runs', 'inst', nm + '_I*_T4.75.st'))):
            st = an.read_stats(f); fin = st['final']; pf = an.positions(fin)
            Fe = freq(st, 4, 8, n); Fm = freq(st, 8, 14, n); Fl = freq(st, 14, 20, n)
            u = fin[:-1]; v = fin[1:]
            y = np.array([sL[0].get(a) != b and sL[1].get(a) != b for a, b in zip(u, v)])
            preds = {
                '-Fearly(u,succ)': -Fe[u, v], '-Fmid(u,succ)': -Fm[u, v], '-Flate(u,succ)': -Fl[u, v],
                'maxFe-Fe(succ)': Fe[u].max(1) - Fe[u, v],
                '-V(u,succ)': -V[u, v], 'width(u)': width[u], 'precdeg(u)': deg[u],
                '|smith-pos|': np.abs(smith_rank[u] - pf[u]),
            }
            dpos = np.mean([np.abs(pf - pl) for pl in PL], 0)
            y2 = dpos > 20
            th_pos = np.abs(st['pos'][6] - pf)  # thermal mean at el .3 vs final
            preds2 = {'|thermal pos(.3)-final|': th_pos, 'sd pos(.3)': st['sd'][6], 'width': width, 'precdeg': deg,
                      'Fe of own edges(-)': -(np.r_[Fe[fin[:-1], fin[1:]], 0][np.argsort(fin)] + np.r_[0, Fe[fin[:-1], fin[1:]]][np.argsort(fin)])}
            for k, s in preds.items(): tot.setdefault(('edge', nm[:3], k), []).append(auc(s, y))
            for k, s in preds2.items(): tot.setdefault(('pos', nm[:3], k), []).append(auc(s, y2))
            tot.setdefault(('rate', nm[:3], 'edge wrong'), []).append(y.mean())
            tot.setdefault(('rate', nm[:3], 'pos>20'), []).append(y2.mean())
    for k in sorted(tot):
        print(f'{k[0]:5s} {k[1]} {k[2]:28s} {np.nanmean(tot[k]):.3f}  (n={len(tot[k])})')


if __name__ == '__main__':
    main(sys.argv[1:])
