#!/usr/bin/env python3
"""ev.py INST [OUT ...] : decompose the score of each output order.
prints: lnpts  lnQG  -C/B  -0.002E  S/edge R/edge  valid
with --ub: also the assignment upper bound on lnQG-0.002E (linearised at the first output's G) and Smith cost bound."""
import sys, numpy as np
def load(path):
    t = open(path).read().split()
    it = 0
    n = int(t[0]); L0 = int(t[1]); B = int(t[2]); it = 3
    a = np.array(t[it:it+4*n], dtype=float).reshape(n, 4); it += 4*n
    Q, O, pin, pout = a[:,0], a[:,1].astype(np.int64), a[:,2].astype(np.int64), a[:,3].astype(np.int64)
    S = np.array(t[it:it+n*n], dtype=float).reshape(n, n); it += n*n
    R = np.array(t[it:it+n*n], dtype=float).reshape(n, n); it += n*n
    m = int(t[it]); it += 1
    E = np.array(t[it:it+2*m], dtype=int).reshape(m, 2) - 1 if m else np.zeros((0,2),int); it += 2*m
    W = np.array(t[it:it+2*n], dtype=int).reshape(n, 2)
    return dict(n=n, L0=L0, B=B, Q=Q, O=O, pin=pin, pout=pout, S=S, R=R, E=E, W=W)
def cost(d, order):
    o = d['O'][order]; T = d['L0'] + np.cumsum(o) - o
    return int(np.sum(d['pin'][order]*T) + np.sum(d['pout'][order]*o))
def score(d, order):
    n = d['n']; order = np.asarray(order)
    ok = len(order) == n and len(set(order.tolist())) == n
    pos = np.empty(n, int); pos[order] = np.arange(n)
    if ok and len(d['E']): ok = bool(np.all(pos[d['E'][:,0]] < pos[d['E'][:,1]]))
    if ok: ok = bool(np.all((pos+1 >= d['W'][:,0]) & (pos+1 <= d['W'][:,1])))
    G = d['S'][order[:-1], order[1:]].sum(); Er = d['R'][order[:-1], order[1:]].sum(); C = cost(d, order)
    if C > d['B']: ok = False
    Qs = d['Q'].sum(); U = Qs + 100*(n-1)
    lnQG = np.log((Qs+G)/U); cb = C/d['B']; er = 0.002*Er
    return dict(ok=ok, ln=lnQG-cb-er, lnQG=lnQG, cb=cb, er=er, G=G, E=Er, Sx=G/(n-1), Rx=Er/(n-1))
def smith(d):
    key = (d['O']+1e-9)/d['pin']; return np.argsort(key, kind='stable')
def ub(d, G0):
    from scipy.optimize import linear_sum_assignment
    n = d['n']; Qs = d['Q'].sum(); den = Qs + G0; U = Qs + 100*(n-1)
    # path = assignment with a dummy node (start/end)
    w = np.zeros((n+1, n+1)); w[:n,:n] = d['S']/den - 0.002*d['R']; np.fill_diagonal(w, -1e9); w[n,n] = -1e9
    r, c = linear_sum_assignment(-w)
    val = w[r, c].sum()
    # ln(Q+G) <= ln(den) + (G-G0)/den ; G/den-0.002E <= val
    lnub = np.log(den/U) - G0/den + val
    return lnub, cost(d, smith(d))/d['B']
if __name__ == '__main__':
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    d = load(args[0]); first = None
    for o in args[1:]:
        order = np.array(open(o).read().split(), dtype=int) - 1
        s = score(d, order)
        if first is None: first = s
        print('%-40s ln %.5f lnQG %.5f C/B %.5f 0.002E %.5f S/e %.2f R/e %.4f %s' % (o[-40:], s['ln'], s['lnQG'], s['cb'], s['er'], s['Sx'], s['Rx'], 'ok' if s['ok'] else 'INVALID'))
    if '--ub' in sys.argv and first is not None:
        lu, sb = ub(d, first['G'])
        print('UB(assign, lin at G) lnQG-0.002E <= %.5f ; smith C/B %.5f ; UB ln <= %.5f ; first output gap %.3f%%' % (lu, sb, lu-sb, 100*(lu-sb-first['ln'])))
