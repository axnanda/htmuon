#!/usr/bin/env python3
# tm.py: CPU time of fixed-MAXIT runs. usage: tm.py MAXIT SEED REPS BIN1[,BIN2..] INST...
# runs each (bin, inst) REPS times, one process per core (4 cores), reports min user+sys CPU per (bin, inst)
import os, sys, subprocess, itertools, time
maxit, seed, reps = sys.argv[1], sys.argv[2], int(sys.argv[3])
bins = sys.argv[4].split(','); insts = sys.argv[5:]
ncores = int(os.environ.get("NC", "4"))
jobs = [(b, f, r) for r in range(reps) for f in insts for b in bins]
res = {}
running = {}
free = list(range(ncores))
env = dict(os.environ, MAXIT=maxit, SEED=seed)
outs = {}
def start(job, core):
    b, f, r = job
    fin = open(f)
    pr = subprocess.Popen(["taskset", "-c", str(core), b], stdin=fin, stdout=subprocess.PIPE, env=env)
    running[pr.pid] = (pr, job, core, fin)
ji = 0
while ji < len(jobs) or running:
    while free and ji < len(jobs):
        start(jobs[ji], free.pop()); ji += 1
    pid, status, ru = os.wait4(-1, 0)
    if pid not in running: continue
    pr, job, core, fin = running.pop(pid)
    out = pr.stdout.read(); fin.close(); free.append(core)
    t = ru.ru_utime + ru.ru_stime
    key = (job[0], job[1])
    res.setdefault(key, []).append(t)
    outs.setdefault(key, set()).add(out)
for f in insts:
    row = [os.path.basename(f)]
    for b in bins:
        ts = res[(b, f)]
        row.append("%.3f" % min(ts))
    same = len(set().union(*[outs[(b, f)] for b in bins])) == 1
    row.append("same" if same else "DIFF")
    print("\t".join(row), flush=True)
