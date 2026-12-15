#!/usr/bin/env python3
# usage: spd.py BIN_A BIN_B [--maxit M] [--files ...] [--seeds 1] [--reps 5] [--cores 0,1,2,3] [--check]
# A/B throughput at fixed MAXIT: alternating runs on the same core; reports min- and median-based speedup of B over A,
# and whether outputs are identical.
import sys, os, subprocess, argparse, statistics, math, threading, queue
ap = argparse.ArgumentParser()
ap.add_argument('a'); ap.add_argument('b')
ap.add_argument('--maxit', default='1500000'); ap.add_argument('--seeds', default='1')
ap.add_argument('--files', default='p02,p06,p10,p15,p03,p17,p05,p12,p18')
ap.add_argument('--reps', type=int, default=5); ap.add_argument('--cores', default='0,1,2,3')
ap.add_argument('--inst', default='_s1'); ap.add_argument('--env', default='')
a = ap.parse_args()
H = os.path.dirname(os.path.abspath(__file__))
SCR = '/tmp/claude-0/s/171399615621/scratchpad'
extra = dict(kv.split('=') for kv in a.env.split(',') if kv)
def timed(binp, f, seed, core, tag):
    env = dict(os.environ, MAXIT=a.maxit, SEED=str(seed), **extra)
    of = f'{SCR}/sp_{tag}_{core}.out'
    cmd = f'taskset -c {core} {binp} < {H}/../../proxy/inst/{f}{a.inst}.txt > {of} 2>/dev/null'
    r = subprocess.run(['bash', '-c', f'TIMEFORMAT=%U; {{ time {cmd} ; }} 2>&1'], env=env, capture_output=True, text=True)
    return float(r.stdout.strip().split()[-1]), open(of, 'rb').read()
jobs = queue.Queue()
for f in a.files.split(','):
    for s in a.seeds.split(','): jobs.put((f, int(s)))
res = {}
def worker(core):
    while True:
        try: f, s = jobs.get_nowait()
        except queue.Empty: return
        ta, tb = [], []; same = True
        for r in range(a.reps):
            order = [(a.a, ta, 'A'), (a.b, tb, 'B')] if r % 2 == 0 else [(a.b, tb, 'B'), (a.a, ta, 'A')]
            outs = {}
            for binp, lst, tag in order:
                t, o = timed(os.path.abspath(binp), f, s, core, tag); lst.append(t); outs[tag] = o
            same = same and outs['A'] == outs['B']
        res[(f, s)] = (ta, tb, same)
ths = [threading.Thread(target=worker, args=(c,)) for c in a.cores.split(',')]
for t in ths: t.start()
for t in ths: t.join()
lr_min = []; lr_med = []; nsame = 0
for (f, s), (ta, tb, same) in sorted(res.items()):
    rmin = min(ta) / min(tb); rmed = statistics.median(ta) / statistics.median(tb)
    lr_min.append(math.log(rmin)); lr_med.append(math.log(rmed)); nsame += same
    print(f'{f} s{s}: A min {min(ta):.3f} B min {min(tb):.3f}  speedup(min) {rmin:.3f} speedup(med) {rmed:.3f} {"SAME" if same else "DIFF"}')
print(f'GEOMEAN speedup(min) {math.exp(sum(lr_min)/len(lr_min)):.3f} speedup(med) {math.exp(sum(lr_med)/len(lr_med)):.3f} identical {nsame}/{len(res)}')
