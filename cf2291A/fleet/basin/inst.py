# instance / order utilities for the basin study (numpy only)
import numpy as np, math
class Inst:
    def __init__(s, path):
        tok = open(path).read().split(); i = 0
        s.n = n = int(tok[0]); s.L0 = int(tok[1]); s.B = int(tok[2]); i = 3
        a = np.array(tok[i:i+4*n], dtype=float).reshape(n, 4); i += 4*n
        s.Q, s.O, s.pin, s.pout = a[:,0], a[:,1].astype(np.int64), a[:,2].astype(np.int64), a[:,3].astype(np.int64)
        s.S = np.array(tok[i:i+n*n], dtype=float).reshape(n, n); i += n*n
        s.R = np.array(tok[i:i+n*n], dtype=float).reshape(n, n); i += n*n
        m = int(tok[i]); i += 1
        e = np.array(tok[i:i+2*m], dtype=np.int64).reshape(m, 2) - 1; i += 2*m
        s.edges = e
        w = np.array(tok[i:i+2*n], dtype=np.int64).reshape(n, 2); s.lo, s.hi = w[:,0], w[:,1]   # 1-based positions
        s.Qsum = s.Q.sum(); s.U = s.Qsum + 100.0*(n-1)
        s.pred = [[] for _ in range(n)]; s.succ = [[] for _ in range(n)]
        for u, v in e: s.pred[v].append(u); s.succ[u].append(v)
    def terms(s, order):           # order: array of agent ids 0-based, in sequence
        o = np.asarray(order); O = s.O[o]; T = s.L0 + np.cumsum(O) - O
        C = int(np.sum(s.pin[o]*T) + np.sum(s.pout[o]*O))
        G = float(s.S[o[:-1], o[1:]].sum()); E = float(s.R[o[:-1], o[1:]].sum())
        return dict(lnQG=math.log(s.Qsum+G), CB=C/s.B, rE=0.002*E, G=G, E=E, C=C,
                    F=math.log(100.0)+math.log(s.Qsum+G)-math.log(s.U)-C/s.B-0.002*E)
    def valid(s, order):
        o = np.asarray(order); n = s.n
        if sorted(o.tolist()) != list(range(n)): return 'not a permutation'
        pos = np.empty(n, np.int64); pos[o] = np.arange(1, n+1)
        if np.any(pos < s.lo) or np.any(pos > s.hi): return 'window'
        if len(s.edges) and np.any(pos[s.edges[:,0]] >= pos[s.edges[:,1]]): return 'precedence'
        if s.terms(o)['C'] > s.B: return 'budget'
        return None
    def pos(s, order):
        p = np.empty(s.n, np.int64); p[np.asarray(order)] = np.arange(s.n); return p
def read_order(path): return np.array(open(path).read().split(), dtype=np.int64) - 1
def write_order(path, order): open(path, 'w').write(' '.join(str(int(x)+1) for x in order) + '\n')
