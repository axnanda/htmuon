#!/usr/bin/env python3
"""run.py OUTDIR BIN [env K=V ...] -- INST... ; env SEEDS="1 2", P=4 parallel (pinned to cores 0..P-1).
Writes OUTDIR/<inst>_s<seed>.out and OUTDIR/res.tsv (inst seed pts cost/B G E user)."""
import os, sys, subprocess, time, re
from concurrent.futures import ThreadPoolExecutor
import threading
W = os.path.dirname(os.path.abspath(__file__))
SC = os.path.join(W, "bin", "scorer")
a = sys.argv[1:]
out = a[0]; binp = os.path.abspath(a[1]); i = a.index("--")
env_extra = dict(kv.split("=", 1) for kv in a[2:i]); insts = a[i + 1:]
seeds = [int(x) for x in os.environ.get("SEEDS", "1").split()]
P = int(os.environ.get("P", "4"))
os.makedirs(out, exist_ok=True)
jobs = [(f, s) for s in seeds for f in insts]
free = list(range(P)); lock = threading.Lock()

def score(inst, op):
    r = subprocess.run([SC, inst, op], capture_output=True, text=True)
    d = {}
    for line in r.stdout.splitlines():
        m = re.match(r"(\w+):\s*(.*)", line)
        if m: d[m.group(1)] = m.group(2)
    pts = float(d.get("points", "0"))
    c = d.get("cost", "0 / 1").split("/")
    cb = float(c[0]) / float(c[1]) if len(c) == 2 else 0
    return pts, cb, float(d.get("gain", "0")), float(d.get("risk", "0"))

def job(js):
    f, s = js
    with lock: core = free.pop()
    try:
        e = dict(os.environ); e.pop("TL", None); e.pop("MAXIT", None); e.update(env_extra); e["SEED"] = str(s)
        b = os.path.splitext(os.path.basename(f))[0]
        op = os.path.join(out, "%s_s%d.out" % (b, s))
        t0 = time.time()
        with open(f, "rb") as fi, open(op, "wb") as fo, open(op + ".err", "wb") as fe:
            p = subprocess.Popen([binp], stdin=fi, stdout=fo, stderr=fe, env=e, preexec_fn=lambda: os.sched_setaffinity(0, {core}))
            _, st, ru = os.wait4(p.pid, 0)
        pts, cb, g, r = score(f, op)
        return (b, s, pts, cb, g, r, ru.ru_utime, time.time() - t0)
    finally:
        with lock: free.append(core)

with ThreadPoolExecutor(P) as ex:
    res = list(ex.map(job, jobs))
with open(os.path.join(out, "res.tsv"), "a") as fo:
    for r in res:
        fo.write("%s\t%d\t%.10f\t%.8f\t%.3f\t%.3f\t%.3f\t%.2f\n" % r)
for r in res:
    print("%s s%d pts %.5f cost/B %.5f G %.2f E %.3f user %.2f wall %.1f" % r)
