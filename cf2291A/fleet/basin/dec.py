#!/usr/bin/env python3
"""Objective decomposition: what a long-run sol_g4 solution has that a 4.6 s one lacks (proxy v2, instance s1).
dF = d ln(Q+G) - d C/B - 0.002 dE  (F = log points; x100 = %).  Usage: dec.py [tests]  (default: 12 non-converged)
Structure: ordered-edge overlap, displacement, block agreement, and the cost change split by the A-distance of the
inverted pairs (a pair inverted between A and B changes C by O_i pin_j - O_j pin_i)."""
import sys, math, numpy as np
sys.path.insert(0, '.'); from inst import *
LS = '../ub/longsol'; IN = '../../proxy2/inst'
CLS = {1:'loose',2:'loose',6:'loose S=pow',10:'loose sparse',11:'loose',14:'loose',15:'loose corrOP',19:'loose S=pow',23:'loose sparse',
       3:'constr+pins',4:'mid 50%',17:'mid 50%'}
def sol(t, tag): return read_order(f'{LS}/p{t:02d}_s1_{tag}.ord')
def struct(I, A, B):
    n = I.n; pa, pb = I.pos(A), I.pos(B)
    ea = set(zip(A[:-1].tolist(), A[1:].tolist())); eb = set(zip(B[:-1].tolist(), B[1:].tolist()))
    d = np.abs(pa - pb)
    blk = {K: float(np.mean(pa//K == pb//K)) for K in (16, 32, 64)}
    # cost change by inverted pairs, binned by distance in A
    i, j = np.triu_indices(n, 1)
    inv = (pa[i] - pa[j]) * (pb[i] - pb[j]) < 0
    i, j = i[inv], j[inv]
    a_ij = pa[i] < pa[j]                       # in A, i before j
    O, P = I.O.astype(float), I.pin.astype(float)
    dC = np.where(a_ij, O[i]*P[j] - O[j]*P[i], O[j]*P[i] - O[i]*P[j])   # C_A - C_B per inverted pair
    dist = np.abs(pa[i] - pa[j])
    bins = [(1,4),(5,16),(17,64),(65,10**9)]
    cb = [float(dC[(dist>=lo)&(dist<=hi)].sum())/I.B for lo,hi in bins]
    # new edges in A: how far apart were their endpoints in B?
    newA = [e for e in ea if e not in eb]
    far = np.array([abs(pb[u]-pb[v]) for u,v in newA]) if newA else np.zeros(1)
    return dict(ov=len(ea & eb)/(n-1), dmed=float(np.median(d)), d90=float(np.quantile(d,.9)), dmax=int(d.max()),
                f16=float(np.mean(d>16)), blk=blk, ninv=int(inv.sum()), cbin=cb, dCB=float(dC.sum())/I.B,
                nnew=len(newA), far16=float(np.mean(far>16)), far64=float(np.mean(far>64)))
def main():
    tests = [int(x) for x in sys.argv[1:]] or [1,2,3,4,6,10,11,14,15,17,19,23]
    print("ΔF = F(long) - F(4.6 s), in % (x100 F units); 4.6 s = mean over solver seeds 1, 2.  S = Δln(Q+G), C = -ΔC/B, R = -0.002ΔE")
    print("test class          | 300 s: ΔF    S      C      R  |  60 s: ΔF    S      C      R  |  18 s: ΔF    S      C      R")
    rows = {}
    for t in tests:
        I = Inst(f'{IN}/p{t:02d}_s1.txt')
        base = [I.terms(sol(t, f'4.6s_seed{s}')) for s in (1, 2)]
        out = []
        for tag in ('300s', '60s', '18s'):
            x = I.terms(sol(t, tag))
            dS = 100*np.mean([x['lnQG']-b['lnQG'] for b in base]); dC = -100*np.mean([x['CB']-b['CB'] for b in base])
            dR = -100*np.mean([x['rE']-b['rE'] for b in base]); out.append((dS+dC+dR, dS, dC, dR))
        rows[t] = out
        print(f"{t:4d} {CLS.get(t,''):14s} | " + " | ".join(f"{a:+6.2f} {b:+6.2f} {c:+6.2f} {d:+6.2f}" for a,b,c,d in out))
    print("\nstructure, 300 s vs 4.6 s seed 1 (and 4.6 s seed 2 vs seed 1 as the 'independent run' baseline)")
    print("test | edge overlap | |Δpos| med q90 max  >16 | same block 16/32/64 | inverted pairs | -ΔC/B by A-distance 1-4 5-16 17-64 >64 (%) | new edges: endpoints >16 / >64 apart before")
    for t in tests:
        I = Inst(f'{IN}/p{t:02d}_s1.txt'); A = sol(t, '300s'); B1 = sol(t, '4.6s_seed1'); B2 = sol(t, '4.6s_seed2')
        for lab, X, Y in (('300|4.6', A, B1), ('4.6|4.6', B2, B1)):
            s = struct(I, X, Y)
            print(f"{t:3d} {lab} | {s['ov']:.3f} | {s['dmed']:5.0f} {s['d90']:5.0f} {s['dmax']:4d} {s['f16']:.2f} | "
                  f"{s['blk'][16]:.2f} {s['blk'][32]:.2f} {s['blk'][64]:.2f} | {s['ninv']:6d} | "
                  + " ".join(f"{-100*c:+6.3f}" for c in s['cbin']) + f" | {s['nnew']:3d}: {s['far16']:.2f} / {s['far64']:.2f}")
if __name__ == '__main__': main()
