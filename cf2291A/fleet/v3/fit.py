#!/usr/bin/env python3
"""fit.py: hypothesis-agnostic proxy-v3 fitting harness (loo).

usage: fit.py NAME [--extra "k=v ..."] [--per "T:k=v ..."]... [--tests 2,6,10,19,23] [--controls 1,11,14,15]
              [--iseeds 1,2] [--rseeds 1,2] [--tl1] [--analyze-only]

For each test T: spec = v2 spec of T (specs_v2.txt) + --extra knobs + --per knobs for T. Instances are generated with
gen6.py into r/NAME/inst. For each (instance, run seed) the four judge-measured solvers run concurrently on cores 0..3:
sol, d1 (at its judge CPU time D1MS[T]), s7 (submit7), g4. With --tl1, g4 also runs at TL=1.0 (four files at a time).

Comparison with the judge per test (z-scores; the judge saw one instance and one run per solver, so the reference sd is
the spread of single (instance, run) samples, plus the se of the v3 mean):
  (a) g4 score: 100 ln(v3 mean / judge); S/edge and R/edge: distance outside the decoded bucket
  (b) lineage: d_X = 100 ln(X/g4) for X in sol, d1, s7: v3 mean vs judge
  (c) gain 100 ln(g4@4.6 / g4@1.0) vs judge (only if the judge value is known)
Prints a per-test table and chi^2 = sum z^2 over (b) [the lineage response], (a) and (c) reported separately.
"""
import sys, os, subprocess, re, math, argparse, statistics as st
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import judge as J
H = '/home/user/htmuon/cf2291A'
BIN = '/tmp/claude-0/s/762452622791/scratchpad/bin'
GEN = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'gen6.py')

ap = argparse.ArgumentParser()
ap.add_argument('name'); ap.add_argument('--extra', default=''); ap.add_argument('--per', action='append', default=[])
ap.add_argument('--tests', default='2,6,10,19,23'); ap.add_argument('--controls', default='1,11,14,15')
ap.add_argument('--iseeds', default='1,2'); ap.add_argument('--rseeds', default='1,2')
ap.add_argument('--tl1', action='store_true'); ap.add_argument('--analyze-only', action='store_true')
ap.add_argument('--tlscale', type=float, default=1.0)
ap.add_argument('--floor', type=float, default=0.3)  # judge single-run noise floor (% log score) added to every z  # local seconds per judge second (judge ~1.9x faster)
a = ap.parse_args()
FLOOR = a.floor
tests = [int(x) for x in a.tests.split(',') if x] + [int(x) for x in a.controls.split(',') if x]
iseeds = [int(x) for x in a.iseeds.split(',')]; rseeds = [int(x) for x in a.rseeds.split(',')]
per = {}
for p in a.per:
    t, k = p.split(':', 1); per[int(t)] = k
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'r', a.name)
os.makedirs(R + '/inst', exist_ok=True); os.makedirs(R + '/o', exist_ok=True)
open(R + '/spec.txt', 'w').write(f'extra: {a.extra}\nper: {per}\n')

def inst(t, s): return f'{R}/inst/p{t:02d}_s{s}.txt'

def score(f, o):
    r = subprocess.run([H + '/scorer', f, o], capture_output=True, text=True).stdout
    m = re.search(r'points: ([0-9.]+)', r); g = re.search(r'gain: ([0-9.]+)', r); e = re.search(r'risk: ([0-9.]+)', r)
    return (float(m.group(1)) if m else 0.0, float(g.group(1)) if g else 0.0, float(e.group(1)) if e else 0.0)

done = {}
resf = R + '/res.csv'
if os.path.exists(resf):
    for l in open(resf):
        t, s, rs, v, pts, g, e = l.strip().split(',')
        done[(int(t), int(s), int(rs), v)] = (float(pts), float(g), float(e))

if not a.analyze_only:
    # generate
    for t in tests:
        for s in iseeds:
            if not os.path.exists(inst(t, s)):
                args = J.SPEC[t].split() + a.extra.split() + per.get(t, '').split() + [f'seed={s}']
                subprocess.run(['python3', GEN, inst(t, s)] + args, check=True, capture_output=True)
    log = open(resf, 'a')
    # four solvers concurrently
    for rs in rseeds:
        for t in tests:
            for s in iseeds:
                todo = [v for v in ('sol', 'd1', 's7', 'g4') if (t, s, rs, v) not in done]
                if not todo: continue
                ps = []
                for k, v in enumerate(todo):
                    tl = (4.6 if v != 'd1' else min(4.6, J.D1MS.get(t, 4600) / 1000.0)) * a.tlscale
                    o = f'{R}/o/p{t:02d}_s{s}_{rs}_{v}.out'
                    env = dict(os.environ, TL=str(tl), SEED=str(rs))
                    ps.append((v, o, subprocess.Popen(['taskset', '-c', str(k % 4), f'{BIN}/{v}'], stdin=open(inst(t, s)),
                                                      stdout=open(o, 'w'), stderr=subprocess.DEVNULL, env=env)))
                for v, o, p in ps: p.wait()
                for v, o, p in ps:
                    r = score(inst(t, s), o); done[(t, s, rs, v)] = r
                    log.write(f'{t},{s},{rs},{v},{r[0]},{r[1]},{r[2]}\n'); log.flush()
    if a.tl1:
        jobs = [(t, s, rs) for rs in rseeds for t in tests for s in iseeds if (t, s, rs, 'g4tl1') not in done]
        for i in range(0, len(jobs), 4):
            ps = []
            for k, (t, s, rs) in enumerate(jobs[i:i + 4]):
                o = f'{R}/o/p{t:02d}_s{s}_{rs}_g4tl1.out'
                env = dict(os.environ, TL=str(1.0 * a.tlscale), SEED=str(rs))
                ps.append(((t, s, rs), o, subprocess.Popen(['taskset', '-c', str(k), f'{BIN}/g4'], stdin=open(inst(t, s)),
                                                           stdout=open(o, 'w'), stderr=subprocess.DEVNULL, env=env)))
            for key, o, p in ps: p.wait()
            for (t, s, rs), o, p in ps:
                r = score(inst(t, s), o); done[(t, s, rs, 'g4tl1')] = r
                log.write(f'{t},{s},{rs},g4tl1,{r[0]},{r[1]},{r[2]}\n'); log.flush()

# ---------- analysis ----------
def nedges(t): return int(J.SPEC[t].split()[0]) - 1
JUD = {'sol': J.SOL, 'd1': J.D1, 's7': J.S7}
chi_b = 0.0; chi_a = 0.0; chi_c = 0.0; nb = 0
rows = []
for t in tests:
    samp = {}
    for (tt, s, rs, v), r in done.items():
        if tt == t and r[0] > 0: samp.setdefault((s, rs), {})[v] = r
    keys = [k for k in samp if 'g4' in samp[k]]
    if not keys: continue
    g4l = [100 * math.log(samp[k]['g4'][0]) for k in keys]
    g4m = math.exp(st.mean(g4l) / 100)
    sdg = st.stdev(g4l) if len(g4l) > 1 else 1.0
    za = 100 * math.log(g4m / J.G4[t]) / math.sqrt(sdg ** 2 + 0.3 ** 2)  # 0.3% judge run noise
    ne = nedges(t)
    se_ = st.mean(samp[k]['g4'][1] / ne for k in keys); re_ = st.mean(samp[k]['g4'][2] / ne for k in keys)
    zs = zr = 0.0
    if t in J.BUCK:
        (s0, s1), (r0, r1) = J.BUCK[t]
        sdS = st.stdev([samp[k]['g4'][1] / ne for k in keys]) if len(keys) > 1 else 1.0
        sdR = st.stdev([samp[k]['g4'][2] / ne for k in keys]) if len(keys) > 1 else 0.01
        zs = (se_ - s1) / max(sdS, 0.3) if se_ > s1 else (se_ - s0) / max(sdS, 0.3) if se_ < s0 else 0.0
        zr = (re_ - r1) / max(sdR, 0.003) if re_ > r1 else (re_ - r0) / max(sdR, 0.003) if re_ < r0 else 0.0
    chi_a += za * za + zs * zs + zr * zr
    line = f'{t:3d} g4 {g4m:7.3f} (judge {J.G4[t]:6.2f}, z {za:+5.1f}) S/e {se_:5.1f} R/e {re_:.3f} (z {zs:+4.1f} {zr:+4.1f}) |'
    for v in ('sol', 'd1', 's7'):
        dl = [100 * math.log(samp[k][v][0] / samp[k]['g4'][0]) for k in keys if v in samp[k] and samp[k][v][0] > 0]
        if len(dl) < 2 or t not in JUD[v]: line += f' {v} --'; continue
        m = st.mean(dl); sd = st.stdev(dl); jd = 100 * math.log(JUD[v][t] / J.G4[t])
        z = (m - jd) / math.sqrt(sd ** 2 + sd ** 2 / len(dl) + FLOOR ** 2)
        chi_b += z * z; nb += 1
        line += f' {v} {m:+5.2f} (j {jd:+5.2f}, z {z:+4.1f})'
    tl1 = [k for k in keys if 'g4tl1' in samp[k]]
    if tl1:
        gl = [100 * math.log(samp[k]['g4'][0] / samp[k]['g4tl1'][0]) for k in tl1]
        gm = st.mean(gl)
        line += f' | gain1.0 {gm:+5.2f}'
        if t in J.G4TL1 and len(gl) > 1:
            jg = 100 * math.log(J.G4[t] / J.G4TL1[t]); z = (gm - jg) / math.sqrt(st.stdev(gl) ** 2 * (1 + 1 / len(gl)) + FLOOR ** 2)
            chi_c += z * z; line += f' (j {jg:+5.2f}, z {z:+4.1f})'
    rows.append(line)
print(f'== {a.name}  extra="{a.extra}" per={per}  samples/test={len(iseeds)*len(rseeds)}  tlscale={a.tlscale}')
for l in rows: print(l)
print(f'chi2 lineage (b) = {chi_b:.1f} over {nb} terms | chi2 g4/buckets (a) = {chi_a:.1f} | chi2 time (c) = {chi_c:.1f}')
