#!/usr/bin/env python3
# tmab.py MAXIT SEED REPS BIN_A BIN_B INST... : interleaved A/B CPU-time comparison at fixed MAXIT.
# Each instance is pinned to one core (4 instances run at a time, one per core); on its core it alternates
# A,B,B,A,A,B,... REPS times each. Reports min CPU per arm, ratio of mins (B/A), median of per-rep ratios,
# and checks that A and B outputs are byte-identical.
import os, sys, subprocess, statistics, threading
maxit, seed, reps = sys.argv[1], sys.argv[2], int(sys.argv[3])
A, B = sys.argv[4], sys.argv[5]
insts = sys.argv[6:]
ncores = int(os.environ.get("NC", "4"))
env = dict(os.environ, MAXIT=maxit, SEED=seed)
res = {}
lock = threading.Lock()

def run(b, f, core):
    with open(f) as fin:
        p = subprocess.Popen(["taskset", "-c", str(core), b], stdin=fin, stdout=subprocess.PIPE, env=env)
        out = p.stdout.read()
        _, st, ru = os.wait4(p.pid, 0)
    return ru.ru_utime + ru.ru_stime, out

def worker(core, queue):
    while True:
        with lock:
            if not queue: return
            f = queue.pop(0)
        ta, tb, outs = [], [], set()
        for r in range(reps):
            order = (A, B) if r % 2 == 0 else (B, A)
            for b in order:
                t, o = run(b, f, core)
                (ta if b == A else tb).append(t); outs.add(o)
        with lock:
            res[f] = (ta, tb, len(outs) == 1)

queue = list(insts)
ths = [threading.Thread(target=worker, args=(c, queue)) for c in range(ncores)]
for t in ths: t.start()
for t in ths: t.join()
lr = []
for f in insts:
    ta, tb, same = res[f]
    rat = [b / a for a, b in zip(ta, tb)]
    r = min(tb) / min(ta); lr.append(r)
    print("%-14s A %.3f  B %.3f  B/A(min) %.4f  B/A(med pair) %.4f  %s" % (os.path.basename(f), min(ta), min(tb), r, statistics.median(rat), "same" if same else "DIFF"), flush=True)
import math
print("geomean B/A(min) %.4f over %d instances" % (math.exp(sum(math.log(x) for x in lr) / len(lr)), len(lr)))
mp = [statistics.median([b / a for a, b in zip(res[f][0], res[f][1])]) for f in insts]
print("geomean B/A(med pair) %.4f" % math.exp(sum(math.log(x) for x in mp) / len(mp)))
