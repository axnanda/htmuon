#!/usr/bin/env python3
"""Adversarial instances (feasible by construction: built around a hidden order). usage: gen_adv.py OUTDIR"""
import sys, os, numpy as np
OUT = sys.argv[1]; os.makedirs(OUT, exist_ok=True)
def write(name, n, L0, B, Q, O, pin, pout, S, R, E, lo, hi):
    with open(os.path.join(OUT, name + '.txt'), 'w') as f:
        f.write('%d %d %d\n' % (n, L0, B))
        for i in range(n): f.write('%.3f %d %d %d\n' % (Q[i], O[i], pin[i], pout[i]))
        np.savetxt(f, S, fmt='%.3f'); np.savetxt(f, R, fmt='%.3f')
        f.write('%d\n' % len(E))
        for u, v in E: f.write('%d %d\n' % (u + 1, v + 1))
        for i in range(n): f.write('%d %d\n' % (lo[i], hi[i]))
def cost(order, L0, O, pin, pout):
    c = 0; T = L0
    for a in order: c += int(pin[a]) * T + int(pout[a]) * int(O[a]); T += int(O[a])
    return c
def make(name, seed, n=500, M=0, span=None, win=None, pinfrac=0.0, bmode='mult', bmult=1.2, Qz=False, Sm='unif', Rm='unif', Om='unif', hid='rand', chains=0):
    rng = np.random.default_rng(seed)
    L0 = int(rng.integers(1, 200001)); Q = np.zeros(n) if Qz else rng.uniform(0, 100, n)
    O = rng.integers(0, 50001, n); pin = rng.integers(1, 10001, n); pout = rng.integers(1, 10001, n)
    if Om == 'max': O[:] = 50000; pin[:] = 10000; pout[:] = 10000; L0 = 200000
    if Om == 'zero': O[:] = 0
    S = rng.uniform(0, 100, (n, n)); R = rng.uniform(0, 1, (n, n))
    if Sm == 'zero': S[:] = 0
    if Sm == 'tie': S[:] = 100.0; R[:] = 0.0
    if Sm == 'sparse99': S = np.where(rng.uniform(0, 1, (n, n)) < 0.99, 0.0, S)
    np.fill_diagonal(S, 0); np.fill_diagonal(R, 0)
    key = (O + 1e-9) / pin
    hp = np.argsort(key, kind='stable') if hid == 'smith' else (np.argsort(np.log(key + 1e-12) + 0.3 * rng.normal(size=n), kind='stable') if hid == 'near' else rng.permutation(n))
    pos = np.empty(n, int); pos[hp] = np.arange(n)
    E = set()
    if chains:
        L = n // chains
        for c in range(chains):
            mem = sorted(range(c * L, min(n, (c + 1) * L)))
            for k in range(len(mem) - 1): E.add((int(hp[mem[k]]), int(hp[mem[k + 1]])))
    tries = 0
    while len(E) < M and tries < M * 50:
        tries += 1; x = int(rng.integers(0, n)); d = int(rng.integers(1, (span or n) + 1)); y = x + d
        if y < n: E.add((int(hp[x]), int(hp[y])))
    lo = np.ones(n, int); hi = np.full(n, n)
    for i in range(n):
        if rng.uniform() < pinfrac: lo[i] = hi[i] = pos[i] + 1
        elif win is not None: lo[i] = max(1, pos[i] + 1 - win); hi[i] = min(n, pos[i] + 1 + win)
    ch = cost(list(hp), L0, O, pin, pout)
    B = ch if bmode == 'exact' else (ch + 1 if bmode == 'plus1' else (10**15 if bmode == 'huge' else int(ch * bmult)))
    write(name, n, L0, B, Q, O, pin, pout, S, R, sorted(E), lo, hi)
specs = [
 ('a_dense5000', dict(M=5000)), ('a_dense5000_win2', dict(M=5000, win=2)), ('a_dense5000_span10', dict(M=5000, span=10)),
 ('a_chain1', dict(chains=1)), ('a_chain10', dict(chains=10)), ('a_chain10_tight', dict(chains=10, bmode='exact', hid='near')),
 ('a_pinned_all', dict(pinfrac=1.0)), ('a_pinned_half_exact', dict(pinfrac=0.5, bmode='exact', hid='near')),
 ('a_smith_exact', dict(hid='smith', bmode='exact')), ('a_smith_plus1', dict(hid='smith', bmode='plus1')),
 ('a_smith_exact_win5_M1000', dict(hid='smith', bmode='exact', win=5, M=1000, span=20)),
 ('a_near_exact_M5000', dict(hid='near', bmode='exact', M=5000, span=150)), ('a_near_exact_win10', dict(hid='near', bmode='exact', win=10)),
 ('a_near_1.001', dict(hid='near', bmult=1.001)), ('a_near_1.001_M2000', dict(hid='near', bmult=1.001, M=2000, span=100)),
 ('a_maxvals', dict(Om='max', bmode='exact', hid='near')), ('a_maxvals_loose', dict(Om='max', bmult=1.5)),
 ('a_zeroO', dict(Om='zero')), ('a_S0_Q0', dict(Sm='zero', Qz=True)), ('a_tie', dict(Sm='tie')),
 ('a_sparse99_Q0', dict(Sm='sparse99', Qz=True)), ('a_huge_budget', dict(bmode='huge')),
 ('a_win1_all', dict(win=1)), ('a_win0_all_exact', dict(win=0, bmode='exact')),
]
for k, (name, kw) in enumerate(specs):
    for s in (1, 2):
        make('%s_s%d' % (name, s), 1000 + 37 * k + s, **kw)
for n in (2, 3, 4, 7):
    for s in (1, 2, 3):
        make('a_tiny%d_exact_s%d' % (n, s), 5000 + 10 * n + s, n=n, hid='near', bmode='exact', M=n // 2)
        make('a_tiny%d_plus1_s%d' % (n, s), 6000 + 10 * n + s, n=n, hid='smith', bmode='plus1', win=1)
print(len(os.listdir(OUT)), 'instances')
