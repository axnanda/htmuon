#!/usr/bin/env python3
"""arun.py: paired multi-arm runner (ref.py protocol: all arms of a job at once, one per core, arm->core rotated per job and per seed pass).
usage: arun.py TAG INSTS SEEDS ARM [ARM ...]
  INSTS : comma list of instance files or globs
  SEEDS : e.g. 1001-1006 or 1001,1002
  ARM   : name=binary[:ENV1=v,ENV2=v]
Writes TAG.tsv rows: inst seed arm pts G E cost B user wall rc
"""
import os, sys, glob, time, subprocess, re, math, itertools
W = os.path.dirname(os.path.abspath(__file__))
SCORER = os.path.join(W, "bin", "scorer")
WALL_KILL = float(os.environ.get("WALL_KILL", "9.0"))
tag, insts, seeds = sys.argv[1], sys.argv[2], sys.argv[3]
arms = []
for a in sys.argv[4:]:
    name, rest = a.split("=", 1)
    if ":" in rest:
        b, e = rest.split(":", 1); env = dict(kv.split("=", 1) for kv in e.split(",") if kv)
    else:
        b, env = rest, {}
    arms.append((name, os.path.abspath(b), env))
files = []
for g in insts.split(","):
    files += sorted(glob.glob(g)) if any(c in g for c in "*?[") else [g]
if "-" in seeds:
    a, b = map(int, seeds.split("-")); seedl = list(range(a, b + 1))
else:
    seedl = [int(x) for x in seeds.split(",")]
cores = sorted(os.sched_getaffinity(0))[:4]
outdir = os.path.join(W, "runs", tag); os.makedirs(outdir, exist_ok=True)
jobs = [(f, s) for s in seedl for f in files]
na = len(arms)
assert na <= len(cores)

def score(inst, out):
    try:
        r = subprocess.run([SCORER, inst, out], capture_output=True, text=True, timeout=60).stdout
        g = lambda k: float(re.findall(k + r":\s*([0-9.eE+-]+)", r)[-1])
        c = re.findall(r"cost:\s*([0-9]+)\s*/\s*([0-9]+)", r)[-1]
        return g("points"), g("gain"), g("risk"), int(c[0]), int(c[1])
    except Exception:
        return 0.0, 0, 0, 0, 1

fo = open(os.path.join(W, tag + ".tsv"), "a")
t00 = time.time()
for k, (f, sd) in enumerate(jobs):
    procs = []
    for i, (name, binp, env) in enumerate(arms):
        core = cores[(i + k + k // len(files)) % len(cores)]   # rotate per seed pass too (fixed map when len(files) % 4 == 0)
        e = dict(os.environ); e.pop("TL", None); e.pop("MAXIT", None); e.update(env); e["SEED"] = str(sd)
        op = os.path.join(outdir, "%s_%s_%d.out" % (name, os.path.basename(f)[:-4], sd))
        fin = open(f, "rb"); fout = open(op, "wb")
        t0 = time.time()
        p = subprocess.Popen([binp], stdin=fin, stdout=fout, stderr=subprocess.DEVNULL, env=e,
                             preexec_fn=(lambda c=core: os.sched_setaffinity(0, {c})))
        procs.append([p, fin, fout, op, t0, None])
    left = set(range(na))
    wk = float(env.get("WALL_KILL", WALL_KILL)) if False else WALL_KILL
    while left:
        for i in list(left):
            p, fin, fout, op, t0, _ = procs[i]
            pid, st, ru = os.wait4(p.pid, os.WNOHANG)
            if pid:
                procs[i][5] = (ru.ru_utime, time.time() - t0, os.waitstatus_to_exitcode(st)); left.discard(i)
            elif time.time() - t0 > wk:
                p.kill()
        time.sleep(0.005)
    for i, (p, fin, fout, op, t0, info) in enumerate(procs):
        fin.close(); fout.close()
        user, wall, rc = info
        pts, G, E, C, B = score(f, op) if rc == 0 else (0.0, 0, 0, 0, 1)
        if wall > wk: pts = 0.0
        fo.write("%s\t%d\t%s\t%.10f\t%.3f\t%.3f\t%d\t%d\t%.3f\t%.2f\t%d\n" % (os.path.basename(f), sd, arms[i][0], pts, G, E, C, B, user, wall, rc))
    fo.flush()
    if (k + 1) % 4 == 0 or k + 1 == len(jobs):
        print("%s: %d/%d jobs %.1f min" % (tag, k + 1, len(jobs), (time.time() - t00) / 60), file=sys.stderr, flush=True)
