#!/usr/bin/env python3
"""Compare solutions of one instance. usage: charstats.py INSTANCE CSV[:filter] ...  (rows of that instance are used)
Prints per solution: points, S/edge, R/edge, C/B, Smith displacement, successor-rank stats, edge-S quantiles,
and pairwise edge overlap / position displacement vs the best solution."""
import sys, csv, numpy as np
def load(f):
    t = open(f).read().split(); p = 0
    n = int(t[0]); L0 = int(t[1]); B = int(t[2]); p = 3
    A = np.array(t[p:p + 4 * n], dtype=float).reshape(n, 4); p += 4 * n
    S = np.array(t[p:p + n * n], dtype=float).reshape(n, n); p += n * n
    R = np.array(t[p:p + n * n], dtype=float).reshape(n, n); p += n * n
    m = int(t[p]); p += 1; E = np.array(t[p:p + 2 * m], dtype=int).reshape(m, 2) - 1; p += 2 * m
    W = np.array(t[p:p + 2 * n], dtype=int).reshape(n, 2)
    return n, L0, B, A, S, R, E, W
def stats(inst, order):
    n, L0, B, A, S, R, E, W = inst
    O = A[:, 1].astype(np.int64); pin = A[:, 2].astype(np.int64); pout = A[:, 3].astype(np.int64); Q = A[:, 0].sum()
    o = np.array(order) - 1; T = L0 + np.concatenate([[0], np.cumsum(O[o])[:-1]])
    C = int((pin[o] * T + pout[o] * O[o]).sum()); s = S[o[:-1], o[1:]]; r = R[o[:-1], o[1:]]
    G, Ee = s.sum(), r.sum(); pts = 100 * (Q + G) / (Q + 100 * (n - 1)) * np.exp(-C / B) * np.exp(-0.002 * Ee)
    w = S / (Q + G) - 0.002 * R; np.fill_diagonal(w, -1e9)
    rank_succ = (w[o[:-1]] > w[o[:-1], o[1:]][:, None]).sum(1)      # 0 = best possible successor
    smith = np.argsort(O / pin, kind='stable'); srank = np.empty(n, int); srank[smith] = np.arange(n)
    pos = np.empty(n, int); pos[o] = np.arange(n)
    disp = np.abs(pos - srank).mean() / n; rho = np.corrcoef(pos, srank)[0, 1]
    return dict(pts=pts, Se=G / (n - 1), Re=Ee / (n - 1), CB=C / B, disp=disp, rho=rho, rk0=(rank_succ == 0).mean(),
                rk5=(rank_succ < 5).mean(), rkmed=np.median(rank_succ), s90=(s >= 90).mean(), s10=np.quantile(s, 0.1),
                r10=(r <= 0.1).mean(), pos=pos, edges=set(zip(o[:-1].tolist(), o[1:].tolist())))
if __name__ == '__main__':
    inst = load(sys.argv[1]); name = sys.argv[1].split('/')[-1][:-4]; sols = []
    for spec in sys.argv[2:]:
        f, _, tag = spec.partition(':')
        for r in csv.reader(open(f)):
            if r[0] == name: sols.append(('%s/%s' % (tag or f.split('/')[-1][:-4], r[1]), [int(x) for x in r[6].split()]))
    st = [(k, stats(inst, o)) for k, o in sols]; bk, bs = max(st, key=lambda x: x[1]['pts'])
    print('%-14s %8s %6s %6s %6s %6s %6s %5s %5s %5s %5s %5s %6s %6s' % ('solution', 'pts', 'S/e', 'R/e', 'C/B', 'disp', 'rhoSm', 'top1', 'top5', 'S>=90', 'R<.1', 'S10%', 'shared', 'dPos'))
    for k, s in st:
        sh = len(s['edges'] & bs['edges']) / len(bs['edges']); dp = np.abs(s['pos'] - bs['pos']).mean()
        print('%-14s %8.4f %6.2f %6.3f %6.4f %6.3f %6.3f %5.3f %5.3f %5.3f %5.3f %5.1f %6.3f %6.1f' % (k, s['pts'], s['Se'], s['Re'], s['CB'], s['disp'], s['rho'], s['rk0'], s['rk5'], s['s90'], s['r10'], s['s10'], sh, dp))
