#!/usr/bin/env python3
"""Run the test-13 fingerprint on instances and print one line per instance.
usage: run13.py [-P 3] [-s SEEDS] [-j JOBS] [-o RUNDIR] inst1.txt inst2.txt ...
JOBS (comma list) default 'g4:4.6,g4:0.5,pr1:0.2,...,pr5:0.2' (prK = probes/probeK.cpp without the CPU burn)  (binary name in cf2291A/ as sol_<name>, TL)
Prints for each instance: pts / S per edge / R per edge / Cost/B for the first job, then the ratio of every other job.
Judge fingerprint of test 13: g4@4.6 25.38 pts, S/e ~55 (52.5-57.5), R/e ~0.35 (0.325-0.375), g4@0.5 / g4@4.6 = 0.991,
s8@0.2 / g4@4.6 ~ 0.919 (23.35 / 25.42).
"""
import sys, os, subprocess, argparse, concurrent.futures as cf, math
H = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))  # cf2291A
ap = argparse.ArgumentParser()
ap.add_argument('-P', type=int, default=3); ap.add_argument('-s', default='1'); ap.add_argument('-j', default='g4:4.6,g4:0.5,pr1:0.2,pr2:0.2,pr3:0.2,pr4:0.2,pr5:0.2')
ap.add_argument('-o', default=os.path.join(os.path.dirname(os.path.abspath(__file__)), 'runs')); ap.add_argument('-q', action='store_true')
ap.add_argument('--cores', default='1,2,3')
ap.add_argument('files', nargs='+')
A = ap.parse_args()
jobs = [(j.split(':')[0], j.split(':')[1]) for j in A.j.split(',')]
seeds = A.s.split(',')
cores = A.cores.split(',')
os.makedirs(A.o, exist_ok=True)

def score(inst, out):
    r = subprocess.run([os.path.join(H, 'scorer'), inst, out], capture_output=True, text=True).stdout
    d = {}
    for line in r.splitlines():
        k, _, v = line.partition(':'); d[k.strip()] = v.strip()
    if d.get('valid') != 'yes': return None
    c, b = d['cost'].split('/')
    n = int(open(inst).readline().split()[0])
    return dict(pts=float(d['points']), Se=float(d['gain']) / (n - 1), Re=float(d['risk']) / (n - 1), CB=int(c) / int(b))

import threading, queue
coreq = queue.Queue()
for c in cores[:A.P]: coreq.put(c)
def run(task):
    inst, (b, tl), seed = task
    name = os.path.basename(inst)[:-4]
    out = os.path.join(A.o, f'{name}__{b}_{tl}_s{seed}.out')
    if not os.path.exists(out) or os.path.getsize(out) == 0:
        core = coreq.get()
        try:
            env = dict(os.environ, TL=tl, SEED=seed)
            with open(inst) as fi, open(out, 'w') as fo:
                subprocess.run(['taskset', '-c', core, os.path.join(H, 'sol_' + b)], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=env)
        finally:
            coreq.put(core)
    return task, score(inst, out)

tasks = [(f, j, s) for f in A.files for s in seeds for j in jobs]
res = {}
with cf.ThreadPoolExecutor(A.P) as ex:
    for (f, j, s), r in ex.map(run, tasks):
        res[(f, j, s)] = r
prj = [j for j in jobs[1:] if j[0].startswith('pr')]
hdr = f"{'instance':40s} {'pts':>7s} {'S/e':>6s} {'R/e':>6s} {'C/B':>6s} " + ' '.join(f"{b}@{tl}" for b, tl in jobs[1:]) + ('  prMean' if prj else '')
print(hdr)
for f in A.files:
    for s in seeds:
        r0 = res[(f, jobs[0], s)]
        if r0 is None: print(f"{os.path.basename(f):40s} INVALID"); continue
        rat = []
        for j in jobs[1:]:
            r = res[(f, j, s)]
            rat.append(f"{r['pts'] / r0['pts']:.3f}" if r else 'INV')
        pm = ''
        if prj:
            v = [res[(f, j, s)]['pts'] / r0['pts'] for j in prj if res[(f, j, s)]]
            pm = f"  {sum(v) / len(v):.3f}"
        print(f"{os.path.basename(f)[:-4]+'/'+s:40s} {r0['pts']:7.3f} {r0['Se']:6.2f} {r0['Re']:6.3f} {r0['CB']:6.3f} " + ' '.join(f"{x:>8s}" for x in rat) + pm)
