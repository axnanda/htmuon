#!/usr/bin/env python3
"""Forensics library for CF 2291A solutions: instance loading, exact evaluation, term decomposition,
edge-rank / Smith-displacement / boundary statistics, backbone overlap, snapshot and move-stat readers."""
import os, sys, glob, math
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)


def inst_path(name):
    if os.path.exists(name):
        return name
    for d in ('inst', 'insts', 'inst2', 'inst3', 'instx'):
        p = os.path.join(ROOT, d, name + '.txt')
        if os.path.exists(p):
            return p
    raise FileNotFoundError(name)


class Inst:
    pass


_cache = {}


def load(name):
    """Load an instance (by name like 'f0_n500' or by path). Windows are tightened exactly as in sol.cpp."""
    if name in _cache:
        return _cache[name]
    path = inst_path(name)
    tok = open(path).read().split()
    I = Inst()
    I.name = os.path.basename(path)[:-4]
    n = I.n = int(tok[0]); I.L0 = int(tok[1]); I.B = int(tok[2])
    idx = 3
    A = np.array(tok[idx:idx + 4 * n], dtype=np.float64).reshape(n, 4); idx += 4 * n
    I.Q = A[:, 0].copy(); I.O = A[:, 1].astype(np.int64); I.pin = A[:, 2].astype(np.int64); I.pout = A[:, 3].astype(np.int64)
    I.Qsum = float(I.Q.sum())
    I.S = np.array(tok[idx:idx + n * n], dtype=np.float64).reshape(n, n); idx += n * n
    I.R = np.array(tok[idx:idx + n * n], dtype=np.float64).reshape(n, n); idx += n * n
    m = I.m = int(tok[idx]); idx += 1
    I.edges = np.array(tok[idx:idx + 2 * m], dtype=np.int64).reshape(m, 2) - 1; idx += 2 * m
    lh = np.array(tok[idx:idx + 2 * n], dtype=np.int64).reshape(n, 2)
    I.lo0 = lh[:, 0].copy(); I.hi0 = lh[:, 1].copy()
    # closure
    succ = [[] for _ in range(n)]; pred = [[] for _ in range(n)]
    for u, v in I.edges:
        succ[u].append(v); pred[v].append(u)
    deg = [len(pred[i]) for i in range(n)]
    topo = [i for i in range(n) if deg[i] == 0]
    h = 0
    while h < len(topo):
        u = topo[h]; h += 1
        for v in succ[u]:
            deg[v] -= 1
            if deg[v] == 0:
                topo.append(v)
    reach = np.zeros((n, n), dtype=bool)
    for u in reversed(topo):
        for v in succ[u]:
            reach[u] |= reach[v]; reach[u, v] = True
    I.reach = reach                      # reach[u,v]: u must precede v
    anc = reach.T
    lo = I.lo0.copy(); hi = I.hi0.copy()
    for v in topo:
        lo[v] = max(lo[v], int(anc[v].sum()) + 1)
        for u in pred[v]:
            lo[v] = max(lo[v], lo[u] + 1)
    for u in reversed(topo):
        hi[u] = min(hi[u], n - int(reach[u].sum()))
        for v in succ[u]:
            hi[u] = min(hi[u], hi[v] - 1)
    I.lo = lo; I.hi = hi                 # 1-based positions
    # transitive reduction (direct successors)
    I.dsucc = [[v for v in succ[u] if not (reach[succ[u]][:, v]).any()] for u in range(n)]
    I.dpred = [[] for _ in range(n)]
    for u in range(n):
        for v in I.dsucc[u]:
            I.dpred[v].append(u)
    # Smith order (unconstrained cost optimum): ascending O/pin
    ratio = I.O / I.pin
    I.ratio = ratio
    order = np.lexsort((np.arange(n), ratio))
    I.smith = order
    I.srank = np.empty(n, dtype=np.int64); I.srank[order] = np.arange(n)
    I.Csmith = cost(I, order)
    I.constC = int((I.pout * I.O).sum()) + int(I.L0 * I.pin.sum())
    _cache[name] = I
    return I


def cost(I, perm):
    perm = np.asarray(perm)
    O = I.O[perm]; ctx = I.L0 + np.concatenate(([0], np.cumsum(O)[:-1]))
    return int((I.pin[perm] * ctx).sum() + (I.pout[perm] * O).sum())


def evaluate(I, perm):
    """Exact evaluation. Returns dict with G, E, C, F, lnQG, CB, rE, pts, valid."""
    perm = np.asarray(perm)
    G = float(I.S[perm[:-1], perm[1:]].sum()); E = float(I.R[perm[:-1], perm[1:]].sum()); C = cost(I, perm)
    lnQG = math.log(I.Qsum + G); CB = C / I.B; rE = 0.002 * E
    F = lnQG - CB - rE
    pts = 100.0 * math.exp(F) / (I.Qsum + 100.0 * (I.n - 1))
    return dict(G=G, E=E, C=C, F=F, lnQG=lnQG, CB=CB, rE=rE, pts=pts, valid=is_valid(I, perm))


def is_valid(I, perm):
    n = I.n; perm = np.asarray(perm)
    if len(perm) != n or len(set(perm.tolist())) != n:
        return False
    pos = np.empty(n, dtype=np.int64); pos[perm] = np.arange(1, n + 1)
    if (pos < I.lo0).any() or (pos > I.hi0).any():
        return False
    if I.m and (pos[I.edges[:, 0]] >= pos[I.edges[:, 1]]).any():
        return False
    return cost(I, perm) <= I.B


def read_order(path):
    """1-based ids file -> 0-based numpy array."""
    return np.array(open(path).read().split(), dtype=np.int64) - 1


def posof(perm):
    pos = np.empty(len(perm), dtype=np.int64); pos[np.asarray(perm)] = np.arange(len(perm))
    return pos


def Vmat(I, G):
    """Linearised edge value matrix in log-score units at total gain G."""
    return I.S / (I.Qsum + G) - 0.002 * I.R


def edge_set(perm):
    perm = np.asarray(perm)
    return set(zip(perm[:-1].tolist(), perm[1:].tolist()))


def edge_keys(perm, n):
    perm = np.asarray(perm)
    return perm[:-1] * n + perm[1:]


def edge_ranks(I, perm, V=None, band=None):
    """For each used edge (u->v): out-rank of v among candidates j for u (0 = best) and in-rank of u for v.
    band=None: all agents; band=W: only agents within W positions of u (resp. v) in this order."""
    perm = np.asarray(perm); n = I.n
    if V is None:
        V = Vmat(I, float(I.S[perm[:-1], perm[1:]].sum()))
    pos = posof(perm)
    u = perm[:-1]; v = perm[1:]
    val = V[u, v]
    if band is None:
        Vo = V.copy(); np.fill_diagonal(Vo, -np.inf)
        outr = (Vo[u] > val[:, None]).sum(1)
        inr = (Vo[:, v] > val[None, :]).sum(0)
        bo = Vo[u].max(1); bi = Vo[:, v].max(0)
    else:
        outr = np.zeros(n - 1, dtype=np.int64); inr = np.zeros(n - 1, dtype=np.int64); bo = np.zeros(n - 1); bi = np.zeros(n - 1)
        for k in range(n - 1):
            a, b = u[k], v[k]
            m = (np.abs(pos - pos[a]) <= band); m[a] = False
            outr[k] = (V[a, m] > val[k]).sum(); bo[k] = V[a, m].max()
            m = (np.abs(pos - pos[b]) <= band); m[b] = False
            inr[k] = (V[m, b] > val[k]).sum(); bi[k] = V[m, b].max()
    return dict(val=val, outr=outr, inr=inr, best_out=bo, best_in=bi)


def smith_stats(I, perm):
    """Displacement from the Smith rank and the exact cost excess over the unconstrained Smith order."""
    perm = np.asarray(perm); pos = posof(perm)
    disp = pos - I.srank
    return dict(disp=disp, excess=(cost(I, perm) - I.Csmith) / I.B)


def move_cost_profile(I, perm, dmax=60):
    """c[i, d]: exact cost/B change of moving the agent at position k by d positions (others shift), d in -dmax..dmax.
    Rows are positions (0-based), columns d+dmax. NaN outside the sequence. Ignores windows/precedence."""
    perm = np.asarray(perm); n = I.n
    O = I.O[perm].astype(np.float64); P = I.pin[perm].astype(np.float64)
    PO = np.concatenate(([0.0], np.cumsum(O))); PP = np.concatenate(([0.0], np.cumsum(P)))
    out = np.full((n, 2 * dmax + 1), np.nan)
    k = np.arange(n)
    for d in range(-dmax, dmax + 1):
        if d == 0:
            out[:, dmax] = 0.0; continue
        if d > 0:
            ok = k + d < n; kk = k[ok]
            # passes agents at positions kk+1..kk+d : delta = pin_i * O(M) - O_i * pin(M)
            oM = PO[kk + d + 1] - PO[kk + 1]; pM = PP[kk + d + 1] - PP[kk + 1]
            out[kk, d + dmax] = (P[kk] * oM - O[kk] * pM) / I.B
        else:
            ok = k + d >= 0; kk = k[ok]
            oM = PO[kk] - PO[kk + d]; pM = PP[kk] - PP[kk + d]
            out[kk, d + dmax] = (O[kk] * pM - P[kk] * oM) / I.B
    return out


def boundary_stats(I, perm):
    perm = np.asarray(perm); n = I.n; pos1 = posof(perm) + 1
    at_lo = int((pos1 == I.lo).sum()); at_hi = int((pos1 == I.hi).sum()); pinned = int((I.lo == I.hi).sum())
    tightp = 0; nd = 0
    for u in range(n):
        for v in I.dsucc[u]:
            nd += 1
            if pos1[v] == pos1[u] + 1:
                tightp += 1
    width = I.hi - I.lo
    return dict(at_lo=at_lo, at_hi=at_hi, pinned=pinned, tight_prec=tightp, n_direct=nd, med_width=float(np.median(width)), mean_width=float(width.mean()))


# ---------- run files ----------
def run_dir(inst):
    return os.path.join(HERE, 'runs', inst)


def runs(inst, rung=None):
    """List of (rung(float), seed(int), path_prefix) available for an instance."""
    out = []
    for f in sorted(glob.glob(os.path.join(run_dir(inst), 'r*_s*.ord'))):
        b = os.path.basename(f)[:-4]
        r, s = b[1:].split('_s')
        if rung is not None and float(r) != float(rung):
            continue
        out.append((float(r), int(s), f[:-4]))
    out.sort()
    return out


def read_snap(path):
    """Snapshots: list of dicts with k, el, T, iters, acc, F, bestF, G, E, C, cur (0-based order), best."""
    out = []
    with open(path) as f:
        while True:
            h = f.readline()
            if not h:
                break
            t = h.split()
            cur = np.array(f.readline().split(), dtype=np.int64); best = np.array(f.readline().split(), dtype=np.int64)
            out.append(dict(k=int(t[1]), el=float(t[2]), T=float(t[3]), iters=int(t[4]), acc=int(t[5]), F=float(t[6]), bestF=float(t[7]),
                            G=float(t[8]), E=float(t[9]), C=int(t[10]), cur=cur, best=best))
    return out


def read_stat(path):
    """Returns (header dict, energy rows list of dict, move rows dict[(k, cls)] -> dict, pos rows)."""
    H = {}; E = []; M = {}; P = {}
    for line in open(path):
        t = line.split()
        if t[0] == 'H':
            H = {t[i]: float(t[i + 1]) for i in range(1, len(t), 2)}
        elif t[0] == 'E':
            d = {'k': int(t[1])}
            for i in range(2, len(t), 2):
                d[t[i]] = float(t[i + 1])
            E.append(d)
        elif t[0] == 'M':
            d = {}
            i = 3
            while t[i] != 'dh':
                d[t[i]] = float(t[i + 1]); i += 2
            d['dh'] = [int(x) for x in t[i + 1:]]
            M[(int(t[1]), t[2])] = d
        elif t[0] == 'P':
            k = int(t[1]); d = {}
            i = 2
            while i < len(t):
                d[t[i]] = [float(x) for x in t[i + 1:i + 11]]; i += 11
            P[k] = d
    return H, E, M, P


CLS = ["hop1", "ins1", "ins2", "ins3", "rev2", "rev3", "hbswap", "nbblock", "rndblock", "cyc3", "swap", "rev"]


def best_known(inst):
    """Best order over all runs of an instance: (evaluation dict, perm, prefix)."""
    best = None
    I = load(inst)
    for r, s, pre in runs(inst):
        p = read_order(pre + '.ord'); e = evaluate(I, p)
        if e['valid'] and (best is None or e['F'] > best[0]['F']):
            best = (e, p, pre)
    return best
