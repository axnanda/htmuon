#!/usr/bin/env python3
"""Optimal-schedule analysis from probe dumps (cooling branch).

For every instance: take the cooling levels (first half of the ladder), keep the equilibrated ones
(|drift| small and above the freezing point), fit smooth curves in x = ln T of
  ln tau(x)  (integrated autocorrelation time of F, iterations)  -- quadratic fit, extrapolated below Tg
  ln C(x)    (fluctuation specific heat var(F)/T^2)               -- equilibrium levels, held constant below
  ln rho(x)  (acceptance per iteration), ln rate(x) (iterations per CPU second)
and build time densities per unit ln T (seconds):
  constant thermodynamic speed  : w_cts(x) = tau(x)*sqrt(C(x))/rate(x)
  Lam-Delosme                   : w_lam(x) = C(x)^1.5 / (G(rho(x)) * rate(x)),  G = 4 rho (1-rho)^2/(2-rho)^2
Given a budget (CPU seconds) and the start temperature, the end temperature follows from the total
"length" the speed allows; we report schedules for several end temperatures and how the time is split
between temperature bands, plus the implied acceptance-rate curve rho(t).
"""
import sys, json, math
import numpy as np
sys.path.insert(0, __file__.rsplit('/', 1)[0])
from anaprobe import read, analyse

def G(r):
    return 4 * r * (1 - r) ** 2 / (2 - r) ** 2

def fit(xs, ys, deg=2):
    return np.polyfit(xs, ys, deg)

def prof(fn, budget=4.4):
    lv = read(fn)
    rows = analyse(lv)
    nl = len(rows)
    ncool = (nl + 1) // 2 if nl > 30 else nl
    cool = rows[:ncool]
    heat = {round(r['tb'], 4): r for r in rows[ncool:]}
    eq = []
    for r in cool:
        h = heat.get(round(r['tb'], 4))
        hyst = abs(h['F'] - r['F']) if h else 0.0
        qhalf = r['qcurve'][len(r['qcurve']) // 2] if len(r['qcurve']) > 2 else 1.0
        ok = bool(abs(r['d12']) < 1.0 * r['sdF'] and hyst < 1.0 * r['sdF'] and qhalf < 0.45)
        eq.append((r, ok, hyst))
    good = [r for r, ok, _ in eq if ok]
    base = lv[0]['base']
    x = np.array([math.log(r['T']) for r in good])
    lt = np.array([math.log(r['tauF']) for r in good])
    lc = np.array([math.log(r['C']) for r in good])
    lr = np.array([math.log(r['acc']) for r in good])
    lq = np.array([math.log(r['rate']) for r in good])
    xa = np.array([math.log(r['T']) for r in cool])
    pt = fit(x, lt, 2 if len(x) >= 6 else 1)
    pc = fit(x, lc, 2 if len(x) >= 6 else 1)
    pr = fit(xa, np.log(np.array([max(r['acc'], 1e-5) for r in cool])), 3)
    pq = fit(xa, np.log(np.array([r['rate'] for r in cool])), 2)
    tg = min(r['tb'] for r in good)
    return dict(fn=fn, base=base, good=good, cool=cool, eq=eq, pt=pt, pc=pc, pr=pr, pq=pq, tg=tg)

def sched(P, tb0, tb1, kind, budget=4.4, npts=400):
    base = P['base']
    xs = np.linspace(math.log(tb0 * base), math.log(tb1 * base), npts)
    xmin = math.log(P['tg'] * base)
    sl = np.polyval(np.polyder(P['pt']), xmin)
    tau = np.where(xs >= xmin, np.exp(np.polyval(P['pt'], xs)), np.exp(np.polyval(P['pt'], xmin) + sl * (xs - xmin)))
    xc = np.maximum(xs, xmin)  # hold C at its value at the lowest equilibrated level
    C = np.exp(np.polyval(P['pc'], xc))
    rho = np.clip(np.exp(np.polyval(P['pr'], xs)), 1e-6, 0.99)
    rate = np.exp(np.polyval(P['pq'], xs))
    if kind == 'cts':
        w = tau * np.sqrt(C) / rate
    elif kind == 'lam':
        w = C ** 1.5 / (G(rho) * rate)
    else:
        raise ValueError(kind)
    dx = np.abs(np.diff(xs))
    seg = 0.5 * (w[1:] + w[:-1]) * dx
    t = np.concatenate([[0], np.cumsum(seg)])
    L = t[-1]
    t = t / L * budget
    return xs, t, rho, tau, C, rate, L

def main():
    files = sys.argv[1:]
    out = {}
    for fn in files:
        P = prof(fn)
        name = fn.rsplit('/', 1)[-1].split('.')[0]
        print(f"== {name}  base={P['base']:.3e}  lowest equilibrated T/base={P['tg']:.4f}")
        print("   equilibrated levels:", ' '.join(f"{r['tb']:.3f}" for r in P['good']))
        print("   C peak: T/base=%.3f C=%.0f" % max(((r['tb'], r['C']) for r in P['good']), key=lambda z: z[1]))
        print("   tau slope dln(tau)/dln(T) at Tg: %.2f ; tau(Tg)=%.2e it ; rho(Tg)=%.4f" % (np.polyval(np.polyder(P['pt']), math.log(P['tg']*P['base'])), math.exp(np.polyval(P['pt'], math.log(P['tg']*P['base']))), min(r['acc'] for r in P['good'])))
        for kind in ('cts', 'lam'):
            for tb1 in (P['tg'], P['tg'] * 0.87, P['tg'] * 0.75, P['tg'] * 0.65):
                xs, t, rho, tau, C, rate, L = sched(P, 0.5, tb1, kind)
                tb = np.exp(xs) / P['base']
                # time fractions in bands of T/base relative to tg
                fr = []
                for a, b in ((10, 2.0), (2.0, 1.5), (1.5, 1.2), (1.2, 1.0), (1.0, 0.0)):
                    m = (tb <= a * P['tg']) & (tb > b * P['tg'])
                    if m.sum() < 2:
                        fr.append(0.0)
                        continue
                    idx = np.where(m)[0]
                    fr.append((t[idx[-1]] - t[idx[0]]) / t[-1])
                # implied acceptance at fractions of the run
                el = [0.02, 0.05, 0.1, 0.2, 0.4, 0.6, 0.8, 0.95]
                rr = [float(np.interp(e * t[-1], t, rho)) for e in el]
                tt = [float(np.interp(e * t[-1], t, tb)) for e in el]
                print(f"   {kind} end {tb1:.3f}: time >2Tg {fr[0]:.2f} 2-1.5 {fr[1]:.2f} 1.5-1.2 {fr[2]:.2f} 1.2-1 {fr[3]:.2f} <Tg {fr[4]:.2f} | "
                      f"T/base@el " + ' '.join(f"{v:.3f}" for v in tt) + " | rho@el " + ' '.join(f"{v:.4f}" for v in rr))
        out[name] = dict(base=P['base'], tg=P['tg'], pt=list(P['pt']), pc=list(P['pc']), pr=list(P['pr']), pq=list(P['pq']),
                         levels=[dict(tb=r['tb'], C=r['C'], tauF=r['tauF'], acc=r['acc'], rate=r['rate'], F=r['F'], ok=ok, hyst=h)
                                 for r, ok, h in P['eq']])
    json.dump(out, open('/tmp/claude-0/s/258686734483/scratchpad/theory.json', 'w'), indent=1)

if __name__ == '__main__':
    main()
