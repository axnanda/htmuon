"""Analysis helpers for lg1 (long-run vs short-run orders). numpy only."""
import numpy as np, os, glob, math, functools

ROOT = os.path.dirname(os.path.abspath(__file__))


@functools.lru_cache(maxsize=None)
def load(name):
    """name like 'p03_s1' -> dict with arrays (0-indexed agents)."""
    path = os.path.join(ROOT, 'inst', name + '.txt')
    tok = open(path).read().split()
    it = 0
    n = int(tok[0]); L0 = int(tok[1]); B = int(tok[2]); it = 3
    a = np.array(tok[it:it + 4 * n], dtype=float).reshape(n, 4); it += 4 * n
    Q, O, pin, pout = a[:, 0], a[:, 1].astype(np.int64), a[:, 2].astype(np.int64), a[:, 3].astype(np.int64)
    S = np.array(tok[it:it + n * n], dtype=float).reshape(n, n); it += n * n
    R = np.array(tok[it:it + n * n], dtype=float).reshape(n, n); it += n * n
    m = int(tok[it]); it += 1
    E = np.array(tok[it:it + 2 * m], dtype=int).reshape(m, 2) - 1 if m else np.zeros((0, 2), int); it += 2 * m
    W = np.array(tok[it:it + 2 * n], dtype=int).reshape(n, 2); it += 2 * n
    return dict(n=n, L0=L0, B=B, Q=Q, O=O, pin=pin, pout=pout, S=S, R=R, m=m, edges=E, lo=W[:, 0], hi=W[:, 1])


def read_order(path):
    v = np.array(open(path).read().split(), dtype=int) - 1
    return v


def terms(I, perm):
    """returns dict G, E, C, logscore (natural log of points/100 up to const), valid"""
    S, R = I['S'], I['R']
    a, b = perm[:-1], perm[1:]
    G = S[a, b].sum(); E = R[a, b].sum()
    O = I['O'][perm]; pin = I['pin'][perm]; pout = I['pout'][perm]
    T = I['L0'] + np.concatenate([[0], np.cumsum(O)[:-1]])
    C = int((pin * T + pout * O).sum())
    n = I['n']
    U = I['Q'].sum() + 100 * (n - 1)
    ls = math.log((I['Q'].sum() + G) / U) - C / I['B'] - 0.002 * E
    pos = np.empty(n, int); pos[perm] = np.arange(1, n + 1)
    ok = (len(set(perm.tolist())) == n and C <= I['B'] and np.all(pos >= I['lo']) and np.all(pos <= I['hi'])
          and all(pos[u] < pos[v] for u, v in I['edges']))
    return dict(G=G, E=E, C=C, ls=ls, pts=100 * math.exp(ls), ok=ok)


def decomp(I, pa, pb):
    """percent contributions (b relative to a) of S, risk, cost to 100*(ls_b - ls_a)."""
    ta, tb = terms(I, pa), terms(I, pb)
    Q = I['Q'].sum()
    dS = 100 * (math.log(Q + tb['G']) - math.log(Q + ta['G']))
    dE = -100 * 0.002 * (tb['E'] - ta['E'])
    dC = -100 * (tb['C'] - ta['C']) / I['B']
    return dict(tot=100 * (tb['ls'] - ta['ls']), S=dS, E=dE, C=dC)


def positions(perm):
    pos = np.empty(len(perm), int); pos[perm] = np.arange(1, len(perm) + 1)
    return pos


def edgeset(perm):
    return set(zip(perm[:-1].tolist(), perm[1:].tolist()))


def runs(name, kind):
    """kind 'short' or 'long' -> list of (tag, perm)"""
    d = os.path.join(ROOT, 'runs', kind)
    out = []
    for f in sorted(glob.glob(os.path.join(d, name + '_*.out'))):
        out.append((os.path.basename(f)[len(name) + 1:-4], read_order(f)))
    return out


def read_stats(path):
    """parse STATS file from r3inst -> dict(snaps=[(el,T,G,E,C,perm)], pos[20,n], sd[20,n], cnt[20], edges[b]={(u,v):c}, final, iters, acc)"""
    snaps = []; pos = {}; pos2 = {}; cnt = {}; edges = {}; final = None; iters = acc = None
    for line in open(path):
        t = line.split()
        if not t: continue
        if t[0] == 'snap':
            snaps.append((float(t[1]), float(t[2]), float(t[3]), float(t[4]), int(t[5]), np.array(t[6:], dtype=int)))
        elif t[0] == 'pos':
            b = int(t[1]); cnt[b] = int(t[2]); pos[b] = np.array(t[3:], dtype=float)
        elif t[0] == 'pos2':
            b = int(t[1]); pos2[b] = np.array(t[3:], dtype=float)
        elif t[0] == 'edges':
            b = int(t[1]); d = {}
            for e in t[2:]:
                u, v, c = e.split(':'); d[(int(u), int(v))] = int(c)
            edges[b] = d
        elif t[0] == 'final':
            final = np.array(t[1:], dtype=int)
        elif t[0] == 'iters':
            iters, acc = int(t[1]), int(t[3])
    nb = len(pos)
    P = np.array([pos[b] for b in range(nb)]); P2 = np.array([pos2[b] for b in range(nb)])
    sd = np.sqrt(np.maximum(P2 - P * P, 0))
    return dict(snaps=snaps, pos=P, sd=sd, cnt=np.array([cnt[b] for b in range(nb)]), edges=edges, final=final, iters=iters, acc=acc)
