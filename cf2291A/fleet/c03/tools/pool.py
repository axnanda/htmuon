#!/usr/bin/env python3
"""pool.py JOBS.tsv OUT.tsv [CORES]  -- run solver jobs, one per core, pinned.
JOBS.tsv lines: tag<TAB>binary<TAB>instance<TAB>seed<TAB>env (env = 'K=V K2=V2' or '-')
OUT.tsv: tag inst seed pts cost B gain risk user wall rc"""
import os, sys, subprocess, time, re
jobs = [l.rstrip("\n").split("\t") for l in open(sys.argv[1]) if l.strip() and not l.startswith("#")]
outp = sys.argv[2]
cores = [int(c) for c in (sys.argv[3] if len(sys.argv) > 3 else "0,1,2,3").split(",")]
SC = os.path.join(os.path.dirname(os.path.abspath(__file__)), "bin", "scorer")
OD = outp + ".d"; os.makedirs(OD, exist_ok=True)
def score(inst, out):
    r = subprocess.run([SC, inst, out], capture_output=True, text=True)
    t = r.stdout
    def g(k):
        m = re.search(k + r":\s*([0-9.eE+-]+)", t); return float(m.group(1)) if m else float("nan")
    m = re.search(r"cost:\s*(\d+)\s*/\s*(\d+)", t)
    c, b = (int(m.group(1)), int(m.group(2))) if m else (0, 1)
    return g("points"), c, b, g("gain"), g("risk")
free = list(cores); running = []; done = 0
fo = open(outp, "a")
q = list(enumerate(jobs))
while q or running:
    while q and free:
        k, (tag, binp, inst, seed, env) = q.pop(0); core = free.pop(0)
        e = dict(os.environ); e.pop("TL", None); e.pop("MAXIT", None)
        if env != "-":
            e.update(dict(kv.split("=", 1) for kv in env.split()))
        e["SEED"] = seed
        op = os.path.join(OD, "%s_%s_%s.out" % (tag, os.path.basename(inst)[:-4], seed))
        fin = open(inst, "rb"); fout = open(op, "wb")
        p = subprocess.Popen([binp], stdin=fin, stdout=fout, stderr=subprocess.DEVNULL, env=e,
                             preexec_fn=(lambda c=core: os.sched_setaffinity(0, {c})))
        running.append((p, fin, fout, op, time.time(), core, tag, inst, seed))
    time.sleep(0.02)
    for x in list(running):
        p, fin, fout, op, t0, core, tag, inst, seed = x
        pid, st, ru = os.wait4(p.pid, os.WNOHANG)
        if pid:
            fin.close(); fout.close(); running.remove(x); free.append(core)
            rc = os.waitstatus_to_exitcode(st)
            pts, c, b, g, r = score(inst, op) if rc == 0 else (0, 0, 1, 0, 0)
            fo.write("%s\t%s\t%s\t%.10f\t%d\t%d\t%.6f\t%.6f\t%.3f\t%.2f\t%d\n" % (tag, os.path.basename(inst), seed, pts, c, b, g, r, ru.ru_utime, time.time() - t0, rc))
            fo.flush(); done += 1
print("done", done, file=sys.stderr)
