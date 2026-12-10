#!/usr/bin/env python3
"""Interleaved paired benchmark for CF2291A solvers (integrate agent's gate harness).

Why not benchp.sh: on the cloud containers the throughput of memory-bound code (N>=300: 6 MB of matrices > L2)
varies by up to 2x per core over seconds (host L3 contention; pure ALU work is stable to 5 %).  Running variant A
for all instances and then variant B exposes the two to different machine states.  This runner puts all variants
of the same (instance, seed) next to each other in the job queue, so they run at the same time on neighbouring
cores, randomises the order inside each group, and records per-run iteration counts (VERB=1) and wall time, so that
a comparison can be checked for fairness afterwards (cmp.py prints the mean iteration ratio).

usage:
  bench.py OUT [-P 4] [--sets main,small,tight,pinned] [--seeds 1,2] [--tl 4.6] [--maxit N] [--extra DIR ...]
           label=BIN[,ENV=VAL,...] [label=BIN ...]
    OUT        result directory; results are appended to OUT/results.jsonl (re-running resumes: finished jobs skipped)
    --sets     any of main small tight pinned (big is the N>=300 subset of main, computed by cmp.py); also
               'big' alone = only those 28 files; or name:GLOB for ad-hoc sets (e.g. broad:inst_broad/*.txt)
    --seeds    comma list; seed 'd' = no SEED variable (the judge configuration)
    --maxit    deterministic iteration-based runs (MAXIT=N) instead of wall-clock TL
    label=BIN  variant; extra env after commas, e.g. t0=./sol,T0M=2
"""
import argparse, glob, json, os, random, re, subprocess, sys, threading, time
from concurrent.futures import ThreadPoolExecutor

H = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SETDIRS = {'main': 'inst', 'small': 'insts', 'tight': 'inst2', 'pinned': 'inst3'}


def files_of(setname):
    if ':' in setname:
        name, pat = setname.split(':', 1)
        return name, sorted(glob.glob(pat if os.path.isabs(pat) else os.path.join(H, pat)))
    if setname == 'big':
        fs = sorted(glob.glob(os.path.join(H, 'inst', '*.txt')))
        return 'main', [f for f in fs if int(re.search(r'_n(\d+)', f).group(1)) >= 300]
    return setname, sorted(glob.glob(os.path.join(H, SETDIRS[setname], '*.txt')))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out')
    ap.add_argument('-P', type=int, default=4)
    ap.add_argument('--sets', default='main,small,tight,pinned')
    ap.add_argument('--seeds', default='1,2')
    ap.add_argument('--tl', default=None)
    ap.add_argument('--maxit', default=None)
    ap.add_argument('--order-seed', type=int, default=12345)
    ap.add_argument('--timeout', type=float, default=60.0)
    ap.add_argument('variants', nargs='+')
    a = ap.parse_args()

    variants = []
    for v in a.variants:
        label, rest = v.split('=', 1)
        parts = rest.split(',')
        env = dict(kv.split('=', 1) for kv in parts[1:])
        variants.append((label, os.path.abspath(parts[0]), env))
    os.makedirs(a.out, exist_ok=True)
    resfile = os.path.join(a.out, 'results.jsonl')
    done = set()
    if os.path.exists(resfile):
        for line in open(resfile):
            try:
                r = json.loads(line)
            except Exception:
                continue
            done.add((r['label'], r['set'], r['inst'], str(r['seed']), r.get('mode', 'tl')))
    mode = 'it%s' % a.maxit if a.maxit else 'tl%s' % (a.tl or 'def')
    groups = []
    for s in a.sets.split(','):
        setname, fs = files_of(s)
        for f in fs:
            for seed in a.seeds.split(','):
                groups.append((setname, f, seed))
    rng = random.Random(a.order_seed)
    rng.shuffle(groups)
    jobs = []
    for (setname, f, seed) in groups:
        vs = variants[:]
        rng.shuffle(vs)
        for (label, binp, env) in vs:
            inst = os.path.basename(f)[:-4]
            if (label, setname, inst, seed, mode) in done:
                continue
            jobs.append((label, binp, env, setname, f, inst, seed))
    lock = threading.Lock()
    fout = open(resfile, 'a')
    scorer = os.path.join(H, 'scorer')
    t_begin = time.time()
    cnt = [0]

    def run(job):
        label, binp, env, setname, f, inst, seed = job
        od = os.path.join(a.out, label, 's%s' % seed)
        os.makedirs(od, exist_ok=True)
        outp = os.path.join(od, inst + '.out')
        e = dict(os.environ)
        e['VERB'] = '1'
        if seed != 'd':
            e['SEED'] = seed
        if a.tl:
            e['TL'] = a.tl
        if a.maxit:
            e['MAXIT'] = a.maxit
        e.update(env)
        t0 = time.perf_counter()
        rc = None
        err = b''
        try:
            with open(f, 'rb') as fi, open(outp, 'wb') as fo:
                pr = subprocess.run([binp], stdin=fi, stdout=fo, stderr=subprocess.PIPE, env=e, timeout=a.timeout)
            rc = pr.returncode
            err = pr.stderr
        except subprocess.TimeoutExpired:
            rc = -999
        wall = time.perf_counter() - t0
        sc = subprocess.run([scorer, f, outp], stdout=subprocess.PIPE, stderr=subprocess.PIPE).stdout.decode()
        valid = sc.startswith('valid: yes')
        m = re.search(r'points: ([0-9.]+)', sc)
        pts = float(m.group(1)) if m else 0.0
        it = re.findall(rb'iters=(\d+)', err)
        rec = dict(label=label, set=setname, inst=inst, seed=seed, mode=mode, pts=pts, valid=valid, rc=rc,
                   wall=round(wall, 4), iters=int(it[-1]) if it else None)
        dm = re.search(rb'drift G (\S+) E (\S+) C (-?\d+)', err)   # solver's own bookkeeping vs full recomputation
        if dm:
            rec['driftG'] = float(dm.group(1)); rec['driftE'] = float(dm.group(2)); rec['driftC'] = int(dm.group(3))
        rec['inv'] = err.count(b'INVALID-BEST')                     # output safety net triggered (must never happen)
        pm = re.findall(rb'pts=([0-9.]+)', err)
        if pm:
            rec['selfpts'] = float(pm[-1])                          # points the solver believes it has
        with lock:
            fout.write(json.dumps(rec) + '\n')
            fout.flush()
            cnt[0] += 1
            if not valid or rc != 0:
                print('!! INVALID/ERROR', rec, sc.strip().replace('\n', ' | '), flush=True)
            if rec.get('driftC') or rec['inv'] or abs(rec.get('driftG') or 0) > 0.05 or abs(rec.get('driftE') or 0) > 0.005 \
                    or ('selfpts' in rec and abs(rec['selfpts'] - pts) > 2e-3 * max(1.0, pts)):
                print('!! BOOKKEEPING', rec, flush=True)
            if cnt[0] % 100 == 0:
                print('  %d/%d jobs, %.0fs' % (cnt[0], len(jobs), time.time() - t_begin), flush=True)

    with ThreadPoolExecutor(max_workers=a.P) as ex:
        list(ex.map(run, jobs))
    print('done: %d jobs in %.0fs -> %s' % (len(jobs), time.time() - t_begin, resfile))


if __name__ == '__main__':
    main()
