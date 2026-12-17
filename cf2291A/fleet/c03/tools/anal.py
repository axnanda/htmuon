#!/usr/bin/env python3
"""anal.py INST OUT : structural stats of an order on an instance"""
import sys, numpy as np
def load(fn):
    t = open(fn).read().split(); k = 0
    def nx():
        nonlocal k; k += 1; return t[k-1]
    n = int(nx()); L0 = int(nx()); B = int(nx())
    Q = np.zeros(n); O = np.zeros(n, np.int64); pin = np.zeros(n, np.int64); pout = np.zeros(n, np.int64)
    for i in range(n):
        Q[i] = float(nx()); O[i] = int(nx()); pin[i] = int(nx()); pout[i] = int(nx())
    S = np.array([float(nx()) for _ in range(n*n)]).reshape(n, n)
    R = np.array([float(nx()) for _ in range(n*n)]).reshape(n, n)
    m = int(nx()); E = [(int(nx())-1, int(nx())-1) for _ in range(m)]
    lo = np.zeros(n, int); hi = np.zeros(n, int)
    for i in range(n):
        lo[i] = int(nx()); hi[i] = int(nx())
    return dict(n=n, L0=L0, B=B, Q=Q, O=O, pin=pin, pout=pout, S=S, R=R, E=E, lo=lo, hi=hi)
def terms(I, order):
    n = I['n']; O = I['O'][order]; T = I['L0'] + np.cumsum(O) - O
    C = int(np.sum(I['pin'][order]*T) + np.sum(I['pout'][order]*O))
    G = I['S'][order[:-1], order[1:]].sum(); E = I['R'][order[:-1], order[1:]].sum()
    Qs = I['Q'].sum(); U = Qs + 100*(n-1)
    lp = np.log((Qs+G)/U) - C/I['B'] - 0.002*E
    return C, G, E, 100*np.exp(lp)
if __name__ == "__main__":
    I = load(sys.argv[1]); n = I['n']
    order = np.array([int(x)-1 for x in open(sys.argv[2]).read().split()])
    C, G, E, P = terms(I, order)
    pos = np.empty(n, int); pos[order] = np.arange(1, n+1)
    full = (I['lo'] == 1) & (I['hi'] == n)
    win = ~full
    atL = (pos == I['lo']) & win; atR = (pos == I['hi']) & win; pinned = I['lo'] == I['hi']
    key = (I['O']+1e-9)/I['pin']; sm = np.argsort(key, kind='stable'); srank = np.empty(n, int); srank[sm] = np.arange(1, n+1)
    print("C/B %.4f G/edge %.2f E/edge %.4f pts %.4f | windowed %d atLeft %d atRight %d pinned %d | mean|pos-smith| full %.1f win %.1f" % (
        C/I['B'], G/(n-1), E/(n-1), P, win.sum(), (atL & ~pinned).sum(), (atR & ~pinned).sum(), pinned.sum(),
        np.abs(pos-srank)[full].mean(), np.abs(pos-srank)[win].mean()))
