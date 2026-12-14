#!/usr/bin/env python3
"""Controlled-family instance generator for CF2291A diagnosis.
usage: gen2.py OUTDIR [family-substring] [N,N,...]
Writes OUTDIR/<family>_n<N>.txt and, when an optimal order is known by construction, OUTDIR/<family>_n<N>.opt
(score it with ./scorer to get the exact optimum / upper bound)."""
import sys, os, functools
from fractions import Fraction
import numpy as np

def cost_of(order, L0, O, pin, pout):
    T = L0; c = 0
    for a in order:
        c += int(pin[a]) * T + int(pout[a]) * int(O[a]); T += int(O[a])
    return c

def smith(O, pin):
    idx = list(range(len(O)))
    idx.sort(key=lambda a: Fraction(int(O[a]), int(pin[a])))
    return idx

def chain_opt(chains, O, pin):
    """exact min of sum_{i before j} O_i*pin_j under parallel-chain precedence (Sidney blocks)."""
    blocks = []
    for ci, ch in enumerate(chains):
        s = 0; bi = 0
        while s < len(ch):
            bp = bw = 0; best = None; be = s
            p = w = 0
            for e in range(s, len(ch)):
                p += int(O[ch[e]]); w += int(pin[ch[e]])
                r = Fraction(p, w)
                if best is None or r <= best: best = r; be = e
            blocks.append((best, ci, bi, ch[s:be + 1])); s = be + 1; bi += 1
    blocks.sort(key=lambda b: (b[0], b[1], b[2]))
    return [a for b in blocks for a in b[3]]

def agents(rng, n, kind='std'):
    Q = rng.uniform(0, 100, n); O = rng.integers(0, 50001, n); pin = rng.integers(1, 10001, n); pout = rng.integers(1, 10001, n)
    L0 = int(rng.integers(1, 200001))
    return Q, O, pin, pout, L0

def plant(M, path, val):
    for a, b in zip(path[:-1], path[1:]): M[a][b] = val

def make(fam, n, seed=1):
    rng = np.random.default_rng(abs(hash((fam, n, seed))) % (2**32) if False else (sum(map(ord, fam)) * 1000003 + n * 131 + seed))
    Q, O, pin, pout, L0 = agents(rng, n)
    S = rng.uniform(0, 100, (n, n)); R = rng.uniform(0, 1, (n, n))
    edges = []; lo = [1] * n; hi = [n] * n
    opt = None; B = None; bmult = 1.3; bbase = 'smith'
    hid = [int(x) for x in rng.permutation(n)]
    def nocost():
        nonlocal O, pin, pout, L0, B
        O = np.zeros(n, dtype=np.int64); pin = np.ones(n, dtype=np.int64); pout = np.ones(n, dtype=np.int64); L0 = 1; B = 10**15
    def sparse(k, lo_=1, hi_=100):
        M = np.zeros((n, n))
        for i in range(n):
            js = rng.choice([j for j in range(n) if j != i], size=min(k, n - 1), replace=False)
            M[i, js] = rng.uniform(lo_, hi_, len(js))
        return M
    t = fam
    # ---------------- gain only ----------------
    if t in ('g_unif_q50', 'g_unif_q0', 'g_unif_q100'):
        R[:] = 0; B = 10**15
        if t.endswith('q0'): Q[:] = 0
        if t.endswith('q100'): Q[:] = 100
    elif t in ('g_plant10_q0', 'g_plant90_q0', 'g_plant99_q0', 'g_plant90_q100'):
        nocost(); R[:] = 0
        S = rng.uniform(0, int(t[7:9]), (n, n)); plant(S, hid, 100.0); opt = hid
        Q[:] = 0 if t.endswith('q0') else 100
    elif t in ('g_binplant_d2_q0', 'g_binplant_d8_q0', 'g_binplant_d30_q0'):
        d = int(t.split('_')[2][1:]); nocost(); R[:] = 0; Q[:] = 0
        S = np.where(rng.uniform(0, 1, (n, n)) < d / n, 100.0, 0.0); plant(S, hid, 100.0); opt = hid
    elif t == 'g_sparse3_q0':
        R[:] = 0; B = 10**15; Q[:] = 0; S = sparse(3)
    elif t == 'g_sparse3_q0_nocost':
        nocost(); R[:] = 0; Q[:] = 0; S = sparse(3)
    elif t == 'g_clustered':
        R[:] = 0; B = 10**15; cl = rng.integers(0, max(2, n // 10), n)
        same = cl[:, None] == cl[None, :]; S = np.where(same, rng.uniform(60, 100, (n, n)), rng.uniform(0, 30, (n, n)))
    elif t == 'g_lowrank':
        R[:] = 0; B = 10**15; a = rng.uniform(0, 1, n); b = rng.uniform(0, 1, n); S = 100 * np.outer(a, b)
    elif t == 'g_banded':
        nocost(); R[:] = 0; ps = np.argsort(hid); d = np.abs(ps[:, None] - ps[None, :])
        S = np.maximum(0, 100 - 15.0 * (d - 1)); opt = hid; Q[:] = 20
    # ---------------- risk only ----------------
    elif t == 'r_unif':
        nocost(); S[:] = 0; Q[:] = 50
    elif t == 'r_plant':
        nocost(); S[:] = 0; Q[:] = 50; R = rng.uniform(0.5, 1, (n, n)); plant(R, hid, 0.0); opt = hid
    elif t in ('r_binplant_d3', 'r_binplant_d10'):
        d = int(t.split('_d')[1]); nocost(); S[:] = 0; Q[:] = 50
        R = np.where(rng.uniform(0, 1, (n, n)) < d / n, 0.0, 1.0); plant(R, hid, 0.0); opt = hid
    elif t == 'r_unif_cost':   # risk + cost, S flat
        S[:] = 50; bmult = 1.3
    # ---------------- cost only ----------------
    elif t in ('c_b100', 'c_b102', 'c_b120', 'c_b300'):
        S[:] = 0; R[:] = 0; Q[:] = 50; bmult = int(t[3:]) / 100; opt = smith(O, pin)
    elif t == 'c_zeroO_b102':
        S[:] = 0; R[:] = 0; Q[:] = 50; O = np.where(rng.uniform(0, 1, n) < 0.7, 0, rng.integers(0, 2000, n))
        O[rng.choice(n, size=min(5, n), replace=False)] = 50000; bmult = 1.02; opt = smith(O, pin)
    elif t in ('c_chain_b100', 'c_chain_b1005', 'c_chain_b110', 'c_longchain_b100'):
        S[:] = 0; R[:] = 0; Q[:] = 50; L = 10 if 'long' not in t else max(10, n // 4)
        chains = [hid[i:i + L] for i in range(0, n, L)]
        for ch in chains: edges += list(zip(ch[:-1], ch[1:]))
        opt = chain_opt(chains, O, pin); bbase = 'opt'; bmult = {'100': 1.0, '1005': 1.0005, '110': 1.1}[t.split('_b')[1]]
    elif t == 'c_win_b100':     # cost only, windows +-n/10 around a random hidden order, B = hidden cost (loose) -> minimise cost
        S[:] = 0; R[:] = 0; Q[:] = 50; w = max(2, n // 10)
        for k, a in enumerate(hid): lo[a] = max(1, k + 1 - int(rng.integers(0, w + 1))); hi[a] = min(n, k + 1 + int(rng.integers(0, w + 1)))
        bbase = 'hid'; bmult = 1.0
    elif t == 'c_prec_b100':    # cost only, dense random DAG, B = hidden cost
        S[:] = 0; R[:] = 0; Q[:] = 50; want = min(5000, n * (n - 1) // 6); E = set()
        while len(E) < want:
            a, b = sorted(int(x) for x in rng.integers(0, n, 2))
            if a != b and b - a <= n // 3 + 2: E.add((hid[a], hid[b]))
        edges = sorted(E); bbase = 'hid'; bmult = 1.0
    # ---------------- mixed ----------------
    elif t == 'm_base': pass
    elif t == 'm_tightB': bmult = 1.02
    elif t == 'm_b3': bmult = 3.0
    elif t == 'm_anti': R = 1 - S / 100
    elif t == 'm_corr': R = S / 100
    elif t == 'm_q0': Q[:] = 0
    elif t == 'm_q100': Q[:] = 100
    elif t == 'm_q0_sparse3': Q[:] = 0; S = sparse(3)
    elif t == 'm_q0_sparse3_b102': Q[:] = 0; S = sparse(3); bmult = 1.02
    elif t == 'm_bin_q0': Q[:] = 0; S = np.where(rng.uniform(0, 1, (n, n)) < 0.1, 100.0, 0.0); R = np.where(rng.uniform(0, 1, (n, n)) < 0.5, 1.0, 0.0)
    elif t == 'm_Oprop':
        c = 5; pin = rng.integers(1, 10001, n); O = c * pin; bbase = 'smith'; bmult = 1.0
    elif t == 'm_pinconst': pin[:] = 5000
    elif t == 'm_fewhuge': O = np.where(rng.uniform(0, 1, n) < 0.8, 0, 50000)
    elif t == 'm_plant_cost':
        S = rng.uniform(0, 40, (n, n)); plant(S, hid, 100.0); bmult = 1.5
    elif t in ('m_plant_smith', 'm_plant_smith_q0'):
        hid = smith(O, pin); S = rng.uniform(0, 60, (n, n)); plant(S, hid, 100.0); R = rng.uniform(0.2, 1, (n, n)); plant(R, hid, 0.0)
        opt = hid; bmult = 1.05
        if t.endswith('q0'): Q[:] = 0
    elif t in ('m_e5000', 'm_chains25', 'm_narrow3', 'm_wide', 'm_pinned50', 'm_allcons'):
        key = (O + 1.0) / pin * np.exp(rng.uniform(-0.7, 0.7, n)); hid = [int(x) for x in np.argsort(key)]
        bbase = 'hid'; bmult = 1.1
        if t in ('m_e5000', 'm_allcons'):
            want = min(5000, n * (n - 1) // 6); E = set()
            while len(E) < want:
                a, b = sorted(int(x) for x in rng.integers(0, n, 2))
                if a != b: E.add((hid[a], hid[b]))
            edges = sorted(E)
        if t == 'm_chains25':
            for i in range(0, n, 25):
                ch = hid[i::max(1, n // 25)] if False else None
            perm = [int(x) for x in rng.permutation(n)]
            for i in range(0, n, 25):
                ch = sorted(perm[i:i + 25], key=lambda a: hid.index(a)); edges += list(zip(ch[:-1], ch[1:]))
        if t in ('m_narrow3', 'm_allcons'):
            for k, a in enumerate(hid): lo[a] = max(1, k + 1 - int(rng.integers(0, 4))); hi[a] = min(n, k + 1 + int(rng.integers(0, 4)))
        if t == 'm_wide':
            for k, a in enumerate(hid): lo[a] = max(1, k + 1 - int(rng.integers(0, n // 4 + 1))); hi[a] = min(n, k + 1 + int(rng.integers(0, n // 4 + 1)))
        if t == 'm_pinned50':
            for k, a in enumerate(hid):
                if rng.uniform() < 0.5: lo[a] = hi[a] = k + 1
    else:
        raise SystemExit('unknown family ' + t)
    np.fill_diagonal(S, 0); np.fill_diagonal(R, 0)
    S = np.round(S, 3); R = np.round(R, 3)
    if B is None:
        base = {'smith': lambda: smith(O, pin), 'hid': lambda: hid, 'opt': lambda: opt}[bbase]()
        cb = cost_of(base, L0, O, pin, pout)
        B = min(10**15, max(cb, int(cb * bmult) if bmult != 1.0 else cb))
    return dict(n=n, L0=L0, B=B, Q=Q, O=O, pin=pin, pout=pout, S=S, R=R, edges=edges, lo=lo, hi=hi, opt=opt)

FAMS = ['g_unif_q50', 'g_unif_q0', 'g_unif_q100', 'g_plant10_q0', 'g_plant90_q0', 'g_plant99_q0', 'g_plant90_q100',
        'g_binplant_d2_q0', 'g_binplant_d8_q0', 'g_binplant_d30_q0', 'g_sparse3_q0', 'g_sparse3_q0_nocost', 'g_clustered', 'g_lowrank', 'g_banded',
        'r_unif', 'r_plant', 'r_binplant_d3', 'r_binplant_d10', 'r_unif_cost',
        'c_b100', 'c_b102', 'c_b120', 'c_b300', 'c_zeroO_b102', 'c_chain_b100', 'c_chain_b1005', 'c_chain_b110', 'c_longchain_b100',
        'c_win_b100', 'c_prec_b100',
        'm_base', 'm_tightB', 'm_b3', 'm_anti', 'm_corr', 'm_q0', 'm_q100', 'm_q0_sparse3', 'm_q0_sparse3_b102', 'm_bin_q0', 'm_Oprop',
        'm_pinconst', 'm_fewhuge', 'm_plant_cost', 'm_plant_smith', 'm_plant_smith_q0',
        'm_e5000', 'm_chains25', 'm_narrow3', 'm_wide', 'm_pinned50', 'm_allcons']

def write(d, path):
    n = d['n']; out = ['%d %d %d' % (n, d['L0'], d['B'])]
    for i in range(n): out.append('%.3f %d %d %d' % (d['Q'][i], d['O'][i], d['pin'][i], d['pout'][i]))
    for M in (d['S'], d['R']):
        for i in range(n): out.append(' '.join('%.3f' % x for x in M[i]))
    out.append(str(len(d['edges'])))
    for a, b in d['edges']: out.append('%d %d' % (a + 1, b + 1))
    for i in range(n): out.append('%d %d' % (d['lo'][i], d['hi'][i]))
    open(path, 'w').write('\n'.join(out) + '\n')
    if d['opt'] is not None: open(path[:-4] + '.opt', 'w').write(' '.join(str(a + 1) for a in d['opt']) + '\n')

if __name__ == '__main__':
    outdir = sys.argv[1]; sub = sys.argv[2] if len(sys.argv) > 2 else ''
    Ns = [int(x) for x in sys.argv[3].split(',')] if len(sys.argv) > 3 else [30, 80, 150, 300, 500]
    os.makedirs(outdir, exist_ok=True)
    for f in FAMS:
        if sub and sub not in f: continue
        for n in Ns: write(make(f, n), '%s/%s_n%d.txt' % (outdir, f, n))
