#!/usr/bin/env python3
# usage: exact.py BIN [--ref REFBIN] [--maxit M] [--seeds 1,2] [--files p02,p12] [--par 2]
# Runs BIN at fixed MAXIT on proxies, compares output with REFBIN's (cached), reports CPU time ratio.
import sys, os, subprocess, argparse, resource, time, hashlib
from concurrent.futures import ThreadPoolExecutor
ap = argparse.ArgumentParser()
ap.add_argument('bin'); ap.add_argument('--ref', default='../../sol_g4')
ap.add_argument('--maxit', default='1500000'); ap.add_argument('--seeds', default='1')
ap.add_argument('--files', default='p02,p06,p10,p15,p03,p17,p05,p12,p18')
ap.add_argument('--par', type=int, default=2); ap.add_argument('--cores', default='0,1')
ap.add_argument('--inst', default='_s1'); ap.add_argument('--reps', type=int, default=2)
a = ap.parse_args()
H = os.path.dirname(os.path.abspath(__file__))
os.makedirs(f'{H}/refs', exist_ok=True)
def run(binp, f, seed):
    env = dict(os.environ, MAXIT=a.maxit, SEED=str(seed))
    inp = open(f'{H}/../../proxy/inst/{f}{a.inst}.txt', 'rb')
    t0 = time.time()
    p = subprocess.Popen(['taskset', '-c', a.cores, binp], stdin=inp, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, env=env)
    out, _ = p.communicate()
    _, status, ru = os.wait4(p.pid, 0) if False else (0, 0, None)
    return out
def timed(binp, f, seed):
    env = dict(os.environ, MAXIT=a.maxit, SEED=str(seed))
    cmd = f'taskset -c {a.cores} {binp} < {H}/../../proxy/inst/{f}{a.inst}.txt'
    r = subprocess.run(['bash', '-c', f'TIMEFORMAT=%U; {{ time {cmd} > /tmp/claude-0/s/171399615621/scratchpad/o_{os.getpid()}_{f}_{seed}_{abs(hash(binp))} 2>/dev/null; }} 2>&1'], env=env, capture_output=True, text=True)
    t = float(r.stdout.strip().split()[-1])
    out = open(f'/tmp/claude-0/s/171399615621/scratchpad/o_{os.getpid()}_{f}_{seed}_{abs(hash(binp))}', 'rb').read()
    return t, out
files = a.files.split(','); seeds = [int(s) for s in a.seeds.split(',')]
jobs = [(f, s) for f in files for s in seeds]
def refjob(js):
    f, s = js
    fn = f'{H}/refs/{f}{a.inst}_s{s}_m{a.maxit}.out'
    tn = fn + '.t'
    if not os.path.exists(fn):
        t, out = timed(os.path.abspath(a.ref), f, s)
        open(fn, 'wb').write(out); open(tn, 'w').write(str(t))
    return open(fn, 'rb').read(), float(open(tn).read())
with ThreadPoolExecutor(a.par) as ex: refs = list(ex.map(refjob, jobs))
# interleaved timing: ref and new alternately, REPS times each, take min time per (job,bin)
def both(js):
    tr = []; tn = []; out = None
    for r in range(a.reps):
        t, _ = timed(os.path.abspath(a.ref), *js); tr.append(t)
        t, out = timed(os.path.abspath(a.bin), *js); tn.append(t)
    return min(tr), min(tn), out
with ThreadPoolExecutor(a.par) as ex: res2 = list(ex.map(both, jobs))
refs = [(ro, r2[0]) for (ro, _), r2 in zip(refs, res2)]
res = [(r2[1], r2[2]) for r2 in res2]
tr = tb = 0; same = 0
for (f, s), (ro, rt), (t, out) in zip(jobs, refs, res):
    eq = ro == out; same += eq; tr += rt; tb += t
    print(f'{f} s{s}: ref {rt:.2f}s new {t:.2f}s ratio {rt/t:.3f} {"SAME" if eq else "DIFF"}')
print(f'TOTAL ref {tr:.2f}s new {tb:.2f}s speedup {tr/tb:.3f}  identical {same}/{len(jobs)}')
