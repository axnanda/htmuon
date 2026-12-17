#!/usr/bin/env python3
"""Referee harness for the CF2291A engine tournament. Usage: see README.md.
Protocol = fleet/merge/q4.sh (audit 2): every job (instance, seed) runs 4 arms at once, one per core, arm->core assignment
rotated per job: baseline, candidate, baseline duplicate, candidate duplicate. gain = 100*ln(cand/base) paired per job."""
import os, sys, math, subprocess, hashlib, time, glob, re, shutil, signal

D = os.path.dirname(os.path.abspath(__file__))
CACHE = os.environ.get("REF_CACHE", os.path.join(D, ".cache"))
CAND_ENV = os.environ.get("CAND_ENV", "")      # e.g. "TL=4.75 FOO=1": extra env for the two candidate arms
BASE_ENV = os.environ.get("BASE_ENV", "")
CPU_FLAG = 4.9
WALL_KILL = 9.0
TESTS = "02 03 04 05 06 09 10 12 13 14 15 17 18 21 22 23 25".split()


def die(m):
    print("ref.sh: " + m, file=sys.stderr); sys.exit(2)


def sh(cmd, **kw):
    return subprocess.run(cmd, shell=True, **kw)


def build(src, out, sed=None):
    os.makedirs(os.path.dirname(out), exist_ok=True)
    s = src
    if sed:
        txt = open(src).read()
        new = txt.replace(sed[0], sed[1])
        if new == txt:
            die("baseline patch %r not found" % sed[0])
        s = out + ".cpp"
        open(s, "w").write(new)
    r = subprocess.run(["g++", "-O2", "-std=gnu++20", "-o", out, s], capture_output=True, text=True)
    if r.returncode:
        sys.stderr.write(r.stderr[-3000:]); die("compile failed: " + src)


def prep_instances(mode):
    d = os.path.join(CACHE, "inst"); os.makedirs(d, exist_ok=True)
    names = sorted(os.path.basename(f)[:-3] for f in glob.glob(os.path.join(D, "inst", "*.txt.xz")))
    if mode == "quick":
        names = [n for n in names if n.endswith("_s1.txt")]
    for n in names:
        p = os.path.join(d, n)
        if not os.path.exists(p) or os.path.getsize(p) == 0:
            sh("xz -dc %s > %s.tmp && mv %s.tmp %s" % (os.path.join(D, "inst", n + ".xz"), p, p, p), check=True)
    return [os.path.join(d, n) for n in names]


def prep_small():
    d = os.path.join(CACHE, "small"); os.makedirs(d, exist_ok=True)
    gen = os.path.join(CACHE, "bin", "gen")
    if not os.path.exists(gen):
        r = subprocess.run(["g++", "-O2", "-std=c++17", "-o", gen, os.path.join(D, "small", "gen.cpp")])
        if r.returncode: die("gen build failed")
    spec = []  # (name, id, n, fam)   ids as in cf2291A/mkinst.sh
    i = 500
    for fam in range(7):
        for n in (10, 20, 30, 45, 60, 90, 140):
            if n in (20, 60, 90) and not (fam == 6 and n == 90):
                spec.append(("s%d_n%d" % (fam, n), i, n, fam))
            i += 1
    i = 200
    for fam in (7, 8):
        for n in (8, 50, 200, 500):
            spec.append(("t%d_n%d" % (fam, n), i, n, fam)); i += 1
    i = 300
    for n in (20, 100, 300, 500):
        for k in (1, 2):
            spec.append(("t9_n%d_%d" % (n, k), i, n, 9)); i += 1
    i = 700
    for fam in (10, 11, 12):
        for n in (25, 80, 200, 400):
            for k in (1, 2):
                spec.append(("c%d_n%d_%d" % (fam, n, k), i, n, fam)); i += 1
    out = []
    for name, i, n, fam in spec:
        p = os.path.join(d, name + ".txt")
        if not os.path.exists(p) or os.path.getsize(p) == 0:
            with open(p, "w") as f:
                subprocess.run([gen, str(i), str(n), str(fam)], stdout=f, check=True)
        out.append(p)
    return out


def score(scorer, inst, out):
    try:
        r = subprocess.run([scorer, inst, out], capture_output=True, text=True, timeout=30)
        m = re.findall(r"points:\s*([0-9.eE+-]+)", r.stdout)
        return float(m[-1]) if m else 0.0
    except Exception:
        return 0.0


def run_job(arms, inst, seed, cores, k, outdir, scorer):
    """arms: list of (name, envdict, binary). Returns list of dict per arm."""
    n = len(arms); procs = []
    for i, (name, env, binp) in enumerate(arms):
        core = cores[(i + k) % n]
        e = dict(os.environ); e.pop("TL", None); e.pop("MAXIT", None); e.update(env); e["SEED"] = str(seed)
        base = os.path.splitext(os.path.basename(inst))[0] + "_s%d" % seed
        op = os.path.join(outdir, "%s_%s.out" % (name, base))
        fin = open(inst, "rb"); fo = open(op, "wb")
        t0 = time.time()
        p = subprocess.Popen([binp], stdin=fin, stdout=fo, stderr=subprocess.DEVNULL, env=e,
                             preexec_fn=(lambda c=core: os.sched_setaffinity(0, {c})))
        procs.append((p, fin, fo, op, t0, core))
    res = [None] * n; left = set(range(n))
    while left:
        for i in list(left):
            p, fin, fo, op, t0, core = procs[i]
            try:
                pid, st, ru = os.wait4(p.pid, os.WNOHANG)
            except ChildProcessError:
                pid, st, ru = p.pid, 0, None
            if pid:
                p.returncode = 0
                res[i] = dict(user=ru.ru_utime, sys=ru.ru_stime, rss=ru.ru_maxrss / 1024.0, wall=time.time() - t0,
                              rc=(os.waitstatus_to_exitcode(st)), core=core, killed=False)
                left.discard(i)
            elif time.time() - t0 > WALL_KILL:
                p.kill()
        time.sleep(0.01)
    for i, (p, fin, fo, op, t0, core) in enumerate(procs):
        fin.close(); fo.close()
        res[i]["pts"] = score(scorer, inst, op) if res[i]["rc"] == 0 else 0.0
        res[i]["name"] = arms[i][0]
        if res[i]["wall"] > WALL_KILL:
            res[i]["pts"] = 0.0; res[i]["killed"] = True
    return res


def cpu_busy(dt=1.0):
    def rd():
        v = [int(x) for x in open("/proc/stat").readline().split()[1:]]
        return sum(v), v[3] + v[4]
    t0, i0 = rd(); time.sleep(dt); t1, i1 = rd()
    return 1.0 - (i1 - i0) / max(1, t1 - t0)


def mse(xs):
    n = len(xs)
    if n == 0: return float("nan"), float("nan")
    m = sum(xs) / n
    if n < 2: return m, float("nan")
    v = sum((x - m) ** 2 for x in xs) / (n - 1)
    return m, math.sqrt(v / n)


def fmt(m, s):
    return "%+.3f ± %.3f" % (m, s) if s == s else "%+.3f ± n/a" % m


def fam_of(inst):
    b = os.path.basename(inst)
    return b[1:3] if re.match(r"p\d\d_s\d+\.txt", b) else b[:-4]


def main():
    args = sys.argv[1:]
    if not args: die("usage: ref.sh CAND.cpp [quick|full|small|SEEDS]")
    cand = os.path.abspath(args[0]); mode = args[1] if len(args) > 1 else "default"
    if not os.path.exists(cand): die("no such file " + cand)
    if mode == "full": seeds = 3
    elif mode.isdigit(): seeds = int(mode); mode = "default"
    else: seeds = 1
    if mode not in ("default", "quick", "full", "small"): die("bad mode " + mode)
    cores = sorted(os.sched_getaffinity(0))
    if len(cores) < 4: die("need 4 cores, have %d" % len(cores))
    cores = cores[:4]
    os.makedirs(os.path.join(CACHE, "bin"), exist_ok=True)
    scorer = os.path.join(CACHE, "bin", "scorer")
    if not os.path.exists(scorer):
        r = subprocess.run(["g++", "-O2", "-std=c++17", "-o", scorer, os.path.join(D, "small", "local_scorer.cpp")])
        if r.returncode: die("scorer build failed")
    shaB = hashlib.sha1(open(os.path.join(D, "base", "sol_final.cpp"), "rb").read()).hexdigest()[:8]
    base_bin = os.path.join(CACHE, "bin", "base_" + shaB)
    if not os.path.exists(base_bin):
        build(os.path.join(D, "base", "sol_final.cpp"), base_bin, ("wallSlack=3.75", "wallSlack=100"))
    shaC = hashlib.sha1(open(cand, "rb").read()).hexdigest()[:8]
    cand_bin = os.path.join(CACHE, "bin", "cand_" + shaC)
    build(cand, cand_bin)
    print("candidate %s sha1 %s (%d bytes); baseline sol_final.cpp %s (wallSlack=100, CPU clock)" %
          (os.path.basename(cand), shaC, os.path.getsize(cand), shaB))
    if os.path.getsize(cand) > 60000: print("NOTE: candidate is > 60,000 bytes")

    def envd(s):
        return dict(kv.split("=", 1) for kv in s.split() if "=" in kv)
    arms = [("base", envd(BASE_ENV), base_bin), ("cand", envd(CAND_ENV), cand_bin),
            ("base2", envd(BASE_ENV), base_bin), ("cand2", envd(CAND_ENV), cand_bin)]
    if CAND_ENV: print("CAND_ENV:", CAND_ENV)
    insts = prep_small() if mode == "small" else prep_instances(mode)
    jobs = [(f, 1000 + s) for s in range(1, seeds + 1) for f in insts] if mode != "small" else [(f, 1001) for f in insts]
    tag = time.strftime("%m%d_%H%M%S") + "_" + shaC + "_" + mode
    outdir = os.path.join(CACHE, "runs", tag); os.makedirs(outdir, exist_ok=True)
    busy = cpu_busy()
    if busy > 0.08: print("WARNING: machine is %.0f%% busy before the run: other processes may be using cores; results are suspect" % (100 * busy))
    print("mode %s: %d jobs x 4 arms, ~%.1f min; outputs in %s" % (mode, len(jobs), len(jobs) * 5.1 / 60, outdir), flush=True)
    rows = []
    t00 = time.time()
    for k, (f, sd) in enumerate(jobs):
        r = run_job(arms, f, sd, cores, k, outdir, scorer)
        rows.append((f, sd, r))
        if (k + 1) % 10 == 0 or k + 1 == len(jobs):
            print("  %d/%d jobs, %.1f min" % (k + 1, len(jobs), (time.time() - t00) / 60), file=sys.stderr, flush=True)
    with open(os.path.join(outdir, "results.tsv"), "w") as fo:
        fo.write("inst\tseed\tarm\tpts\tuser\tsys\trss_mb\twall\trc\tcore\n")
        for f, sd, r in rows:
            for a in r:
                fo.write("%s\t%d\t%s\t%.10f\t%.3f\t%.3f\t%.1f\t%.2f\t%d\t%d\n" % (os.path.basename(f), sd, a["name"], a["pts"], a["user"], a["sys"], a["rss"], a["wall"], a["rc"], a["core"]))
    report(rows, mode, seeds, outdir)


def report(rows, mode, seeds, outdir):
    # per-job gains. arm order: 0 base, 1 cand, 2 base2, 3 cand2
    fams = {}
    inval = {"base": 0, "cand": 0, "base2": 0, "cand2": 0}
    cpumax = {}; rssmax = {}; flags = []
    for f, sd, r in rows:
        p = [a["pts"] for a in r]
        for a in r:
            n = a["name"]; inval[n] += a["pts"] <= 0
            cpumax[n] = max(cpumax.get(n, 0), a["user"]); rssmax[n] = max(rssmax.get(n, 0), a["rss"])
            if a["user"] > CPU_FLAG or a["user"] + a["sys"] > CPU_FLAG + 0.05:
                flags.append("%s seed %d %s user %.2f sys %.2f" % (os.path.basename(f), sd, n, a["user"], a["sys"]))
            if a["rc"] != 0: flags.append("%s seed %d %s exit code %d" % (os.path.basename(f), sd, n, a["rc"]))
        fam = fam_of(f)
        g = fams.setdefault(fam, dict(g=[], g2=[], fb=[], fc=[], b=[], c=[]))
        if min(p) > 0:
            L = [100 * math.log(x) for x in p]
            g["g"].append(L[1] - L[0]); g["g2"].append((L[1] + L[3] - L[0] - L[2]) / 2)
            g["fb"].append(L[2] - L[0]); g["fc"].append(L[3] - L[1])
            g["b"].append((p[0] + p[2]) / 2); g["c"].append((p[1] + p[3]) / 2)
    print()
    hdr = "%-8s %3s %9s %9s  %-17s %-17s %-17s %-17s" % ("family", "n", "base pts", "cand pts", "gain% cand-base", "gain% 2+2 arms", "floor base2-base", "floor cand2-cand")
    print(hdr); print("-" * len(hdr))
    tot = dict(g=[], g2=[], fb=[], fc=[], b=[], c=[])
    nid = 0
    for fam in sorted(fams):
        g = fams[fam]
        for k in tot: tot[k] += g[k]
        mb = sum(g["b"]) / max(1, len(g["b"])); mc = sum(g["c"]) / max(1, len(g["c"]))
        if mode == "small" and all(abs(x) < 0.02 for x in g["g"] + g["g2"] + g["fb"] + g["fc"]):
            nid += 1; continue
        print("%-8s %3d %9.3f %9.3f  %-17s %-17s %-17s %-17s" % (fam, len(g["g"]), mb, mc, fmt(*mse(g["g"])), fmt(*mse(g["g2"])), fmt(*mse(g["fb"])), fmt(*mse(g["fc"]))))
    if nid: print("(%d small instances with |all columns| < 0.02 omitted; all are in the TOTAL)" % nid)
    print("-" * len(hdr))
    mb = sum(tot["b"]) / max(1, len(tot["b"])); mc = sum(tot["c"]) / max(1, len(tot["c"]))
    print("%-8s %3d %9.3f %9.3f  %-17s %-17s %-17s %-17s" % ("TOTAL", len(tot["g"]), mb, mc, fmt(*mse(tot["g"])), fmt(*mse(tot["g2"])), fmt(*mse(tot["fb"])), fmt(*mse(tot["fc"]))))
    m, s = mse(tot["g"])
    if s == s and s > 0: print("total gain (cand vs base) = %+.3f%% = %.1f se;  both-copies estimate %s" % (m, m / s, fmt(*mse(tot["g2"]))))
    wins = sum(1 for x in tot["g"] if x > 0)
    print("jobs where cand > base: %d/%d" % (wins, len(tot["g"])))
    print("invalid outputs (points = 0, crash, or killed at %.0f s wall): base %d, cand %d, base2 %d, cand2 %d   %s" % (
        WALL_KILL, inval["base"], inval["cand"], inval["base2"], inval["cand2"], "<<< INVALID CANDIDATE OUTPUT" if inval["cand"] + inval["cand2"] else "OK"))
    print("max user CPU s: base %.2f cand %.2f base2 %.2f cand2 %.2f   max RSS MB: base %.1f cand %.1f" % (
        cpumax["base"], cpumax["cand"], cpumax["base2"], cpumax["cand2"], max(rssmax["base"], rssmax["base2"]), max(rssmax["cand"], rssmax["cand2"])))
    if flags:
        print("FLAGS (CPU > %.1f s or nonzero exit): %d" % (CPU_FLAG, len(flags)))
        for x in flags[:20]: print("  " + x)
    else:
        print("no run above %.1f s CPU" % CPU_FLAG)
    print("per-run data: %s/results.tsv" % outdir)


if __name__ == "__main__":
    main()
