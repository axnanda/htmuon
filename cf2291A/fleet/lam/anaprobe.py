#!/usr/bin/env python3
"""Reads probe dumps (fleet/lam/probe.cpp) and prints per-level equilibrium statistics.

usage: anaprobe.py FILE.bin [FILE2.bin ...]   (prints a table per file; --json OUT writes all levels)
Per level (statistics over the second half of the level unless noted):
  Tb      T/base;  T = Tb*base (log-score units)
  rate    iterations per CPU second over the whole level
  F       mean log score;  dF12 = mean(2nd half) - mean(1st half) (drift; ~0 in equilibrium)
  sdF     standard deviation of F;  C = var(F)/T^2 (fluctuation specific heat)
  acc     accepted moves per iteration
  tauF    integrated autocorrelation time of F in iterations (Sokal window c=6)
  q(k)    edge overlap: fraction of agents whose successor is unchanged after lag k iterations,
          averaged over all snapshot pairs of the level (whole level), reported at lags 1e5,1e6,1e7 it
  t50     lag (iterations) at which the edge overlap falls to 0.5 + 0.5*q_end (half-way to its last value)
"""
import sys, struct, json, math
import numpy as np

HDR = '<iidd i q d q q q d d d d d d d'

def read(fn):
    out = []
    with open(fn, 'rb') as f:
        while True:
            h = f.read(struct.calcsize(HDR))
            if len(h) < struct.calcsize(HDR):
                break
            (mg, li, tb, base, n, its, cpu, nF, snapI, nS, F0, mu, slack, best, G, E, cb) = struct.unpack(HDR, h)
            assert mg == 0x4C414D31, hex(mg)
            Fv = np.frombuffer(f.read(4 * nF), dtype=np.float32).astype(np.float64) + F0
            Av = np.frombuffer(f.read(2 * nF), dtype=np.uint16).astype(np.float64)
            Sv = np.frombuffer(f.read(2 * nS * n), dtype=np.uint16).reshape(nS, n)
            out.append(dict(li=li, tb=tb, base=base, n=n, its=its, cpu=cpu, snapI=snapI, F=Fv, A=Av, S=Sv,
                            mu=mu, slack=slack, best=best, G=G, E=E, cb=cb))
    return out

def tau_int(x, c=6.0):
    x = x - x.mean()
    m = len(x)
    if m < 16 or x.var() == 0:
        return float('nan'), 0
    f = np.fft.rfft(x, 2 * m)
    acf = np.fft.irfft(f * np.conj(f))[:m]
    acf /= acf[0]
    t = 0.5
    for w in range(1, m):
        t += acf[w]
        if w >= c * t:
            return t, w
    return t, m

def succ_of(S):
    # S[k] = permutation p[1..n] (agent ids); successor of agent p[x] is p[x+1], last agent -> n
    nS, n = S.shape
    su = np.full((nS, n), n, dtype=np.int32)
    rows = np.arange(nS)[:, None]
    su[rows, S[:, :-1]] = S[:, 1:]
    return su

def overlap_curve(S):
    su = succ_of(S)
    nS = su.shape[0]
    q = np.zeros(nS)
    q[0] = 1.0
    for k in range(1, nS):
        q[k] = (su[k:] == su[:-k]).mean()
    return q

def analyse(levels):
    rows = []
    for L in levels:
        T = L['tb'] * L['base']
        F = L['F']; A = L['A']
        h = len(F) // 2
        F2 = F[h:]
        mF = F2.mean(); vF = F2.var()
        d12 = F2.mean() - F[:h].mean()
        acc = A[h:].sum() / (256.0 * len(A[h:]))
        tf, w = tau_int(F2)
        q = overlap_curve(L['S'])
        lags = np.arange(len(q)) * L['snapI']
        def qat(k):
            if k > lags[-1]:
                return float('nan')
            return float(np.interp(k, lags, q))
        qend = q[-1] if len(q) > 1 else float('nan')
        thr = 0.5 + 0.5 * qend
        idx = np.argmax(q < thr) if (q < thr).any() else -1
        t50 = float(lags[idx]) if idx > 0 else float('nan')
        rows.append(dict(li=L['li'], tb=L['tb'], T=T, rate=L['its'] / L['cpu'], F=mF, sdF=math.sqrt(vF), C=vF / T / T,
                         d12=d12, acc=acc, tauF=tf * 256.0, q5=qat(1e5), q6=qat(1e6), q7=qat(1e7), qend=float(qend),
                         t50=t50, mu=L['mu'], slack=L['slack'], best=L['best'], its=L['its'], cpu=L['cpu'],
                         qcurve=[float(x) for x in q[::max(1, len(q) // 100)]], snapI=L['snapI'] * max(1, len(q) // 100)))
    return rows

def main():
    args = sys.argv[1:]
    jout = None
    if '--json' in args:
        i = args.index('--json'); jout = args[i + 1]; del args[i:i + 2]
    allr = {}
    for fn in args:
        r = analyse(read(fn))
        allr[fn] = r
        print('==', fn)
        print(' lv    Tb    rate       F        dF12      sdF        C      acc     tauF     q@1e5  q@1e6  q@1e7  qend    t50')
        for x in r:
            print(f"{x['li']:3d} {x['tb']:.4f} {x['rate']:.2e} {x['F']:.6f} {x['d12']:+.2e} {x['sdF']:.2e} {x['C']:8.1f} {x['acc']:.4f} {x['tauF']:.2e}  "
                  f"{x['q5']:.3f}  {x['q6']:.3f}  {x['q7']:.3f}  {x['qend']:.3f} {x['t50']:.2e}")
    if jout:
        json.dump(allr, open(jout, 'w'))

if __name__ == '__main__':
    main()
