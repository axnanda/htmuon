#!/usr/bin/env python3
"""pair.py CAND_BIN BASE_BIN TAG SEEDS INST...   (ref.py protocol: 4 arms at once, one per core, rotated per job)
env: CAND_ENV / BASE_ENV extra env ("K=V K2=V2"). Writes res/<TAG>.tsv and prints the table (per family + total).
Family = first 3 chars of the instance basename (p03, p16, ...)."""
import os, sys, math, time, re
sys.path.insert(0, "/home/user/htmuon/cf2291A/fleet/ref")
import importlib.util
spec = importlib.util.spec_from_file_location("ref", "/home/user/htmuon/cf2291A/fleet/ref/ref.py")
ref = importlib.util.module_from_spec(spec); spec.loader.exec_module(ref)
W = os.path.dirname(os.path.abspath(__file__))
cand, base, tag, seeds = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4]
insts = sys.argv[5:]
seeds = [int(s) for s in seeds.split(",")] if "," in seeds or not seeds.isdigit() or int(seeds) > 100 else list(range(1001, 1001 + int(seeds)))
def envd(s): return dict(kv.split("=", 1) for kv in s.split() if "=" in kv)
CE = envd(os.environ.get("CAND_ENV", "")); BE = envd(os.environ.get("BASE_ENV", ""))
arms = [("base", BE, base), ("cand", CE, cand), ("base2", BE, base), ("cand2", CE, cand)]
cores = sorted(os.sched_getaffinity(0))[:4]
scorer = os.path.join(W, "bin", "scorer")
outdir = os.path.join(W, "res", tag + ".d"); os.makedirs(outdir, exist_ok=True)
jobs = [(f, s) for s in seeds for f in insts]
busy = ref.cpu_busy()
if busy > 0.08: print("WARNING: machine %.0f%% busy" % (100 * busy))
print("%s: %d jobs, ~%.1f min" % (tag, len(jobs), len(jobs) * 5.0 / 60), flush=True)
fo = open(os.path.join(W, "res", tag + ".tsv"), "w")
fo.write("inst\tseed\tarm\tpts\tuser\tsys\trss\twall\trc\tcore\n")
rows = []
for k, (f, sd) in enumerate(jobs):
    r = ref.run_job(arms, f, sd, cores, k, outdir, scorer)
    rows.append((f, sd, r))
    for a in r:
        fo.write("%s\t%d\t%s\t%.10f\t%.3f\t%.3f\t%.1f\t%.2f\t%d\t%d\n" % (os.path.basename(f), sd, a["name"], a["pts"], a["user"], a["sys"], a["rss"], a["wall"], a["rc"], a["core"]))
    fo.flush()
fo.close()
fams = {}; inval = 0; cpumax = 0
for f, sd, r in rows:
    p = [a["pts"] for a in r]; inval += (p[1] <= 0) + (p[3] <= 0); cpumax = max(cpumax, r[1]["user"], r[3]["user"])
    fam = os.path.basename(f)[:3]
    g = fams.setdefault(fam, dict(g=[], g2=[], fb=[], fc=[]))
    if min(p) > 0:
        L = [100 * math.log(x) for x in p]
        g["g"].append(L[1] - L[0]); g["g2"].append((L[1] + L[3] - L[0] - L[2]) / 2)
        g["fb"].append(L[2] - L[0]); g["fc"].append(L[3] - L[1])
tot = dict(g=[], g2=[], fb=[], fc=[])
print("%-6s %4s  %-17s %-17s %-17s %-17s" % ("fam", "n", "gain c-b", "gain 2+2", "floor b2-b", "floor c2-c"))
for fam in sorted(fams):
    g = fams[fam]
    for kk in tot: tot[kk] += g[kk]
    print("%-6s %4d  %-17s %-17s %-17s %-17s" % (fam, len(g["g"]), ref.fmt(*ref.mse(g["g"])), ref.fmt(*ref.mse(g["g2"])), ref.fmt(*ref.mse(g["fb"])), ref.fmt(*ref.mse(g["fc"]))))
print("%-6s %4d  %-17s %-17s %-17s %-17s" % ("TOTAL", len(tot["g"]), ref.fmt(*ref.mse(tot["g"])), ref.fmt(*ref.mse(tot["g2"])), ref.fmt(*ref.mse(tot["fb"])), ref.fmt(*ref.mse(tot["fc"]))))
print("invalid cand outputs: %d   max cand user CPU %.2f" % (inval, cpumax))
