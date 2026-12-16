#!/usr/bin/env python3
"""hs_fit.py (syn): lineage-fingerprint harness for the hidden-structure hunt.

Derived from loo's fleet/v3/fit.py (claude/fleet-loo 8a49286). Differences:
- the lineage has five members: sol, d1, submit7 (s7), g4 and **merge** (sol_merge c6215e3 at TL 4.40, the judge's 907.978 run);
- g4 is also run at TL 1.0 (judge list known for all tests except 4), giving the time term (c);
- generator gen6s.py (gen6 + clp pipeline stages + rankU exact marginals);
- per-test chi^2 is printed so families can be compared test by test.

usage:
  hs_fit.py run NAME --extra "k=v ..." --tests 2,10 [--iseeds 1,2] [--rseeds 1,2] [--tlscale 1.9]
  hs_fit.py ana NAME [--tests ...] [--csv]     (analysis only)

Run: per (instance, run seed) sol, d1 (at its judge CPU time D1MS), s7 and g4 run concurrently on cores 0-3 at
TL*tlscale; then merge (TL 4.40*tlscale) and g4 at TL 1.0*tlscale, four at a time. Never more than four processes.

Comparison with the judge per test (z; the judge saw one instance and one run per solver):
  (a) g4 score 100 ln(mean/judge g4 mean), S/edge and R/edge distance outside the decoded memory bucket;
  (b) lineage d_X = 100 ln(X/g4), X in sol d1 s7 merge: proxy mean vs judge, sd = sqrt(s^2 + s^2/n + FLOOR^2);
  (c) g4 gain 100 ln(g4@4.6 / g4@1.0) vs judge.
"""
import sys, os, subprocess, re, math, argparse, statistics as st
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import hs_judge as J
H = '/home/user/htmuon/cf2291A'
SP = '/tmp/claude-0/s/688924808105/scratchpad'
BIN = {'sol': SP + '/bin2/sol', 'd1': SP + '/bin2/d1', 's7': SP + '/bin2/s7', 'g4': SP + '/bin2/g4',
       'merge': SP + '/hs/bin/merge1', 'g4tl1': SP + '/bin2/g4'}
GEN = HERE + '/gen6s.py'
RROOT = SP + '/hs/r'

ap = argparse.ArgumentParser()
ap.add_argument('mode', choices=['run', 'ana']); ap.add_argument('name')
ap.add_argument('--extra', default=''); ap.add_argument('--tests', default='2,10,23,3,4,16,17')
ap.add_argument('--iseeds', default='1,2'); ap.add_argument('--rseeds', default='1,2')
ap.add_argument('--tlscale', type=float, default=1.9); ap.add_argument('--floor', type=float, default=0.3)
ap.add_argument('--csv', action='store_true')
ap.add_argument('--jnoise', action='store_true', help='per-test floor = max(floor, sd of the judge g4 runs of that test)')
a = ap.parse_args()
tests = [int(x) for x in a.tests.split(',') if x]
iseeds = [int(x) for x in a.iseeds.split(',')]; rseeds = [int(x) for x in a.rseeds.split(',')]
R = f'{RROOT}/{a.name}'
os.makedirs(R + '/inst', exist_ok=True); os.makedirs(R + '/o', exist_ok=True)
resf = R + '/res.csv'

def inst(t, s): return f'{R}/inst/p{t:02d}_s{s}.txt'

def score(f, o):
    r = subprocess.run([H + '/scorer', f, o], capture_output=True, text=True).stdout
    m = re.search(r'points: ([0-9.]+)', r); g = re.search(r'gain: ([0-9.]+)', r); e = re.search(r'risk: ([0-9.]+)', r)
    return (float(m.group(1)) if m else 0.0, float(g.group(1)) if g else 0.0, float(e.group(1)) if e else 0.0)

def tl_of(v, t):
    if v == 'd1': return min(4.6, J.D1MS.get(t, 4600) / 1000.0) * a.tlscale
    if v == 'merge': return 4.40 * a.tlscale
    if v == 'g4tl1': return 1.0 * a.tlscale
    return 4.6 * a.tlscale

done = {}
if os.path.exists(resf):
    for l in open(resf):
        t, s, rs, v, pts, g, e = l.strip().split(',')
        done[(int(t), int(s), int(rs), v)] = (float(pts), float(g), float(e))

def launch(batch, log):
    ps = []
    for k, (t, s, rs, v) in enumerate(batch):
        o = f'{R}/o/p{t:02d}_s{s}_{rs}_{v}.out'
        env = dict(os.environ, TL=str(tl_of(v, t)), SEED=str(rs))
        ps.append(((t, s, rs, v), o, subprocess.Popen(['taskset', '-c', str(k % 4), BIN[v]], stdin=open(inst(t, s)),
                                                       stdout=open(o, 'w'), stderr=subprocess.DEVNULL, env=env)))
    for key, o, p in ps: p.wait()
    for (t, s, rs, v), o, p in ps:
        r = score(inst(t, s), o); done[(t, s, rs, v)] = r
        log.write(f'{t},{s},{rs},{v},{r[0]},{r[1]},{r[2]}\n'); log.flush()

if a.mode == 'run':
    open(R + '/spec.txt', 'a').write(f'extra: {a.extra} tlscale {a.tlscale}\n')
    log = open(resf, 'a')
    for t in tests:
        for s in iseeds:
            if not os.path.exists(inst(t, s)):
                args = J.SPEC[t].split() + a.extra.split() + [f'seed={s}']
                subprocess.run(['python3', '-I', GEN, inst(t, s)] + args, check=True, capture_output=True)
        samples = [(s, rs) for rs in rseeds for s in iseeds]
        for s, rs in samples:   # wave 1: the four 4.6 s solvers of one sample together
            todo = [(t, s, rs, v) for v in ('sol', 'd1', 's7', 'g4') if (t, s, rs, v) not in done]
            if todo: launch(todo, log)
        for v in ('merge', 'g4tl1'):   # waves 2-3: four samples at a time
            todo = [(t, s, rs, v) for s, rs in samples if (t, s, rs, v) not in done]
            for i in range(0, len(todo), 4): launch(todo[i:i + 4], log)

# ---------- analysis ----------
def nedges(t): return int(J.SPEC[t].split()[0]) - 1
JUD = {'sol': J.SOL, 'd1': J.D1, 's7': J.S7, 'merge': J.MERGE}
FLOOR = a.floor
def jsd(t):
    runs = [J.G4R1[t - 1], J.G4R2[t - 1], J.G4R3[t - 1]]
    if t in (2, 23): runs = runs[1:]
    l = [100 * math.log(x) for x in runs]
    return st.stdev(l)
def floor_t(t): return max(FLOOR, jsd(t)) if a.jnoise else FLOOR
tot = {'b': 0.0, 'a': 0.0, 'c': 0.0, 'nb': 0}
out = []
for t in tests:
    samp = {}
    for (tt, s, rs, v), r in done.items():
        if tt == t and r[0] > 0: samp.setdefault((s, rs), {})[v] = r
    keys = [k for k in samp if 'g4' in samp[k]]
    if not keys: continue
    g4l = [100 * math.log(samp[k]['g4'][0]) for k in keys]
    g4m = math.exp(st.mean(g4l) / 100); sdg = st.stdev(g4l) if len(g4l) > 1 else 1.0
    za = 100 * math.log(g4m / J.G4[t]) / math.sqrt(sdg ** 2 + (max(0.3, jsd(t) / math.sqrt(J.G4K[t])) if a.jnoise else 0.3) ** 2)
    ne = nedges(t)
    se_ = st.mean(samp[k]['g4'][1] / ne for k in keys); re_ = st.mean(samp[k]['g4'][2] / ne for k in keys)
    zs = zr = 0.0
    if t in J.BUCK:
        (s0, s1), (r0, r1) = J.BUCK[t]
        sdS = st.stdev([samp[k]['g4'][1] / ne for k in keys]) if len(keys) > 1 else 1.0
        sdR = st.stdev([samp[k]['g4'][2] / ne for k in keys]) if len(keys) > 1 else 0.01
        zs = (se_ - s1) / max(sdS, 0.3) if se_ > s1 else (se_ - s0) / max(sdS, 0.3) if se_ < s0 else 0.0
        zr = (re_ - r1) / max(sdR, 0.003) if re_ > r1 else (re_ - r0) / max(sdR, 0.003) if re_ < r0 else 0.0
    ca = za * za + zs * zs + zr * zr
    cb = 0.0; zl = {}; ml = {}; res_ = {}
    for v in ('sol', 'd1', 's7', 'merge'):
        dl = [100 * math.log(samp[k][v][0] / samp[k]['g4'][0]) for k in keys if v in samp[k] and samp[k][v][0] > 0]
        if len(dl) < 2 or t not in JUD[v]: continue
        m = st.mean(dl); sd = st.stdev(dl); jd = 100 * math.log(JUD[v][t] / J.G4[t])
        z = (m - jd) / math.sqrt(sd ** 2 + sd ** 2 / len(dl) + floor_t(t) ** 2)
        cb += z * z; tot['nb'] += 1; zl[v] = z; ml[v] = (m, jd)
        res_[v] = (m - jd, math.sqrt(sd ** 2 + sd ** 2 / len(dl) + floor_t(t) ** 2))
    # split: common mode cm = weighted mean residual (what a shifted judge g4 reference would produce), with variance
    # 1/sum(w) + judge g4-mean noise (run sd^2 / k runs); pattern = what is left (len-1 dof)
    zcm = float('nan'); cpat = float('nan')
    if len(res_) >= 2:
        w = {v: 1 / sg ** 2 for v, (r, sg) in res_.items()}; W = sum(w.values())
        cm = sum(w[v] * res_[v][0] for v in res_) / W
        sg_ref = max(FLOOR, jsd(t)) / math.sqrt(J.G4K[t])
        zcm = cm / math.sqrt(1 / W + sg_ref ** 2)
        cpat = sum((res_[v][0] - cm) ** 2 / res_[v][1] ** 2 for v in res_)
    cc = 0.0; gz = None; gm = None
    tl1 = [k for k in keys if 'g4tl1' in samp[k]]
    if tl1 and t in J.G4TL1:
        gl = [100 * math.log(samp[k]['g4'][0] / samp[k]['g4tl1'][0]) for k in tl1]
        gm = st.mean(gl); jg = 100 * math.log(J.G4[t] / J.G4TL1[t])
        if len(gl) > 1:
            gz = (gm - jg) / math.sqrt(st.stdev(gl) ** 2 * (1 + 1 / len(gl)) + floor_t(t) ** 2); cc = gz * gz
    tot['a'] += ca; tot['b'] += cb; tot['c'] += cc
    if a.csv:
        out.append(','.join([a.name, str(t), str(len(keys)), f'{cb:.2f}', f'{ca:.2f}', f'{cc:.2f}', f'{za:+.2f}', f'{zs:+.2f}', f'{zr:+.2f}']
                            + [f'{zl.get(v, float("nan")):+.2f}' for v in ('sol', 'd1', 's7', 'merge')]
                            + [f'{gz:+.2f}' if gz is not None else 'nan', f'{g4m:.3f}', f'{se_:.2f}', f'{re_:.4f}']
                            + [f'{ml[v][0]:+.3f}' if v in ml else 'nan' for v in ('sol', 'd1', 's7', 'merge')]
                            + [f'{cpat:.2f}', f'{zcm:+.2f}']))
    else:
        line = f'{t:3d} n{len(keys)} g4 {g4m:7.3f} (j {J.G4[t]:6.2f} z {za:+5.1f}) S/e {se_:5.1f} R/e {re_:.3f} (z {zs:+4.1f} {zr:+4.1f}) |'
        for v in ('sol', 'd1', 's7', 'merge'):
            if v in zl: line += f' {v} {ml[v][0]:+5.2f} (j {ml[v][1]:+5.2f} z {zl[v]:+4.1f})'
            else: line += f' {v} --'
        if gm is not None: line += f' | gain1 {gm:+5.2f}' + (f' (z {gz:+4.1f})' if gz is not None else '')
        line += f' || chi2 b {cb:5.1f} (pattern {cpat:4.1f}, common z {zcm:+4.1f}) a {ca:5.1f} c {cc:4.1f}'
        out.append(line)
if not a.csv:
    print(f'== {a.name}  extra="{a.extra}"  tlscale={a.tlscale}  floor={FLOOR}' + ('  (per-test judge noise: max(floor, judge g4 run sd))' if a.jnoise else ''))
for l in out: print(l)
if not a.csv:
    print(f'TOTAL chi2 lineage (b) = {tot["b"]:.1f} over {tot["nb"]} terms | g4/buckets (a) = {tot["a"]:.1f} | time (c) = {tot["c"]:.1f}')
