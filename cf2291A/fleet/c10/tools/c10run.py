#!/usr/bin/env python3
"""c10run.py TAG ARMS SEEDS INST...   ARMS = "name=bin[@K=V@K=V],name=bin,..." (2-4 arms; arm 0 = reference)
Every job (inst, seed) runs all arms at once, one per core, arm->core rotated per job. CPU-clock binaries expected.
Reports per arm vs arm 0: mean 100 ln(pts/pts0) +- se; per family; component deltas (lnG, -0.002E, -C/B) in %."""
import os, sys, subprocess, time, math, json
W = os.path.dirname(os.path.abspath(__file__))
tag, armspec, seeds = sys.argv[1], sys.argv[2], sys.argv[3]
insts = sys.argv[4:]
arms = []
for a in armspec.split(","):
    name, rest = a.split("=", 1)
    parts = rest.split("@"); env = dict(kv.split("=", 1) for kv in parts[1:])
    arms.append((name, os.path.abspath(parts[0]), env))
seeds = [int(s) for s in seeds.split()] if " " in seeds else list(range(int(seeds.split("-")[0]), int(seeds.split("-")[1]) + 1))
outdir = os.path.join(W, "runs", tag); os.makedirs(outdir, exist_ok=True)
resf = os.path.join(outdir, "res.jsonl")
done = set()
if os.path.exists(resf):
    for l in open(resf):
        d = json.loads(l); done.add((d["inst"], d["seed"]))
jobs = [(f, s) for s in seeds for f in insts]
k0 = 0
t00 = time.time()
for k, (f, sd) in enumerate(jobs):
    if (os.path.basename(f), sd) in done: continue
    procs = []
    for i, (name, binp, env) in enumerate(arms):
        core = (i + k) % 4
        e = dict(os.environ); e.pop("TL", None); e.pop("MAXIT", None); e.update(env); e["SEED"] = str(sd)
        op = os.path.join(outdir, "%s_%s_%d.out" % (name, os.path.basename(f)[:-4], sd))
        fin = open(f, "rb"); fo = open(op, "wb")
        p = subprocess.Popen(["taskset", "-c", str(core), binp], stdin=fin, stdout=fo, stderr=subprocess.DEVNULL, env=e)
        procs.append((p, fin, fo, op))
    row = {"inst": os.path.basename(f), "seed": sd}
    for i, (p, fin, fo, op) in enumerate(procs):
        p.wait(); fin.close(); fo.close()
        r = subprocess.run([os.path.join(W, "sc"), f, op], capture_output=True, text=True).stdout.split()
        row[arms[i][0]] = [float(x) for x in r] if len(r) == 5 else [0, 0, 0, 0, 0]
    with open(resf, "a") as fo: fo.write(json.dumps(row) + "\n")
    k0 += 1
    if k0 % 8 == 0: print("  %d/%d jobs %.1f min" % (k + 1, len(jobs), (time.time() - t00) / 60), file=sys.stderr, flush=True)
