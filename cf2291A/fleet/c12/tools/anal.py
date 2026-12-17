#!/usr/bin/env python3
"""anal.py INST [OUT]: structure stats of an instance (and of a solution)."""
import sys, numpy as np
def load(fn):
    t = open(fn).read().split()
    it = iter(t)
    N = int(next(it)); L0 = int(next(it)); B = int(next(it))
    Q = np.zeros(N); O = np.zeros(N, np.int64); pin = np.zeros(N, np.int64); pout = np.zeros(N, np.int64)
    for i in range(N):
        Q[i] = float(next(it)); O[i] = int(next(it)); pin[i] = int(next(it)); pout[i] = int(next(it))
    S = np.array([float(next(it)) for _ in range(N * N)]).reshape(N, N)
    R = np.array([float(next(it)) for _ in range(N * N)]).reshape(N, N)
    M = int(next(it)); E = [(int(next(it)) - 1, int(next(it)) - 1) for _ in range(M)]
    lo = np.zeros(N, int); hi = np.zeros(N, int)
    for i in range(N): lo[i] = int(next(it)); hi[i] = int(next(it))
    return dict(N=N, L0=L0, B=B, Q=Q, O=O, pin=pin, pout=pout, S=S, R=R, E=E, lo=lo, hi=hi)

def cost(d, order):
    O = d['O'][order]; T = d['L0'] + np.cumsum(O) - O
    return int(np.sum(d['pin'][order] * T) + np.sum(d['pout'][order] * O))

def closure(d):
    N = d['N']; succ = [[] for _ in range(N)]; pred = [[] for _ in range(N)]
    for u, v in d['E']: succ[u].append(v); pred[v].append(u)
    deg = [len(pred[i]) for i in range(N)]; topo = [i for i in range(N) if deg[i] == 0]
    for h in range(N):
        for v in succ[topo[h]]:
            deg[v] -= 1
            if deg[v] == 0: topo.append(v)
    reach = [0] * N; anc = [0] * N
    for u in reversed(topo):
        for v in succ[u]: reach[u] |= reach[v] | (1 << v)
    for v in topo:
        for u in pred[v]: anc[v] |= anc[u] | (1 << u)
    lo = d['lo'].copy(); hi = d['hi'].copy()
    for v in topo:
        lo[v] = max(lo[v], bin(anc[v]).count('1') + 1)
        for u in pred[v]: lo[v] = max(lo[v], lo[u] + 1)
    for u in reversed(topo):
        hi[u] = min(hi[u], N - bin(reach[u]).count('1'))
        for v in succ[u]: hi[u] = min(hi[u], hi[v] - 1)
    return reach, anc, lo, hi

if __name__ == '__main__':
    d = load(sys.argv[1]); N = d['N']
    key = (d['O'] + 1e-9) / d['pin']; smith = np.argsort(key, kind='stable'); cs = cost(d, smith)
    full = np.mean((d['lo'] <= 1) & (d['hi'] >= N))
    reach, anc, lo, hi = closure(d)
    w = hi - lo + 1
    comp = sum(bin(reach[i]).count('1') for i in range(N))
    print("N %d M %d full %.3f smith/B %.4f  comparable pairs %.3f" % (N, len(d['E']), full, cs / d['B'], comp / (N * (N - 1) / 2)))
    print("tightened width: mean %.1f median %d p10 %d p90 %d; <=3: %d; full: %d" % (w.mean(), np.median(w), np.percentile(w, 10), np.percentile(w, 90), np.sum(w <= 3), np.sum(w >= N)))
    cnt = np.zeros(N + 2, int)
    for i in range(N): cnt[lo[i]] += 1; cnt[hi[i] + 1] -= 1
    cand = np.cumsum(cnt)[1:N + 1]
    print("agents allowed per position: mean %.1f median %d min %d max %d" % (cand.mean(), np.median(cand), cand.min(), cand.max()))
    # incomparable agents with overlapping windows: mean count per agent
    inc = []
    for i in range(N):
        c = 0
        for j in range(N):
            if j != i and not (reach[i] >> j & 1) and not (reach[j] >> i & 1) and lo[j] <= hi[i] and lo[i] <= hi[j]: c += 1
        inc.append(c)
    inc = np.array(inc)
    print("free partners (incomparable, overlapping window): mean %.1f median %d p10 %d p90 %d" % (inc.mean(), np.median(inc), np.percentile(inc, 10), np.percentile(inc, 90)))
    S = d['S']; R = d['R']
    print("S mean %.2f  R mean %.3f  Q sum %.0f  O mean %.0f pin mean %.0f corr(logO,logpin) %.2f" % (S.sum() / (N * (N - 1)), R.sum() / (N * (N - 1)), d['Q'].sum(), d['O'].mean(), d['pin'].mean(), np.corrcoef(np.log(d['O'] + 1), np.log(d['pin']))[0, 1]))
    if len(sys.argv) > 2:
        order = np.array([int(x) - 1 for x in open(sys.argv[2]).read().split()])
        c = cost(d, order); G = sum(S[order[k], order[k + 1]] for k in range(N - 1)); E = sum(R[order[k], order[k + 1]] for k in range(N - 1))
        rank = np.empty(N, int); rank[smith] = np.arange(N); pos = np.empty(N, int); pos[order] = np.arange(N)
        disp = pos - rank
        print("solution: cost/B %.5f (smith %.5f, excess %.3f%%) G/edge %.2f E/edge %.4f  |disp| mean %.1f median %d p90 %d max %d" % (
            c / d['B'], cs / d['B'], 100 * (c - cs) / d['B'], G / (N - 1), E / (N - 1), np.abs(disp).mean(), np.median(np.abs(disp)), np.percentile(np.abs(disp), 90), np.abs(disp).max()))
        U = d['Q'].sum() + 100 * (N - 1)
        print("log terms: ln((Q+G)/U) %.5f  -cost/B %.5f  -0.002E %.5f  points %.4f" % (np.log((d['Q'].sum() + G) / U), -c / d['B'], -0.002 * E, 100 * (d['Q'].sum() + G) / U * np.exp(-c / d['B'] - 0.002 * E)))
        # best S per row bound
        rowmax = np.sort(S - 0.002 * (d['Q'].sum() + G) * R, axis=1)[:, -1]
        print("Q+G %.0f ; mean over rows of max(S-0.002(Q+G)R) %.2f" % (d['Q'].sum() + G, rowmax.mean()))
