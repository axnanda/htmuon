#!/usr/bin/env python3
"""run.py JOBS.tsv RESULTS.tsv [P=4] [CORES=0,1,2,3]
Runs solver jobs in parallel (one per core, pinned with taskset), measures each job's CPU time (user+sys via wait4),
scores the output with ./scorer, and appends one line per job to RESULTS.tsv:
  tag  inst  bin  env  cpu_user  cpu_sys  wall  points  cost  B  gain  risk  N
JOBS.tsv lines: tag <TAB> inst_path <TAB> bin_path <TAB> env (space-separated K=V, may be empty)
Jobs already present in RESULTS.tsv (same tag, inst, bin, env) are skipped, so a run can be resumed.
"""
import os, sys, subprocess, time, threading, queue, re
H = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))  # cf2291A
SCORER = os.path.join(H, 'scorer')

def score(inst, out):
    r = subprocess.run([SCORER, inst, out], capture_output=True, text=True)
    t = r.stdout
    def g(p, cast=float, d=float('nan')):
        m = re.search(p, t)
        return cast(m.group(1)) if m else d
    pts = g(r'points:\s*([-\d.eE+]+)')
    m = re.search(r'cost:\s*(\d+)\s*/\s*(\d+)', t)
    cost, B = (int(m.group(1)), int(m.group(2))) if m else (-1, -1)
    return pts, cost, B, g(r'gain:\s*([-\d.eE+]+)'), g(r'risk:\s*([-\d.eE+]+)')

def main():
    jobs_path, res_path = sys.argv[1], sys.argv[2]
    kv = dict(a.split('=', 1) for a in sys.argv[3:])
    P = int(kv.get('P', 4)); cores = kv.get('CORES', '0,1,2,3').split(',')
    outdir = kv.get('OUTDIR', '/tmp/claude-0/s/547718303993/scratchpad/outs'); os.makedirs(outdir, exist_ok=True)
    done = set()
    if os.path.exists(res_path):
        for l in open(res_path):
            f = l.rstrip('\n').split('\t')
            if len(f) >= 4: done.add(tuple(f[:4]))
    jobs = []
    for l in open(jobs_path):
        if not l.strip() or l.startswith('#'): continue
        f = l.rstrip('\n').split('\t')
        while len(f) < 4: f.append('')
        if tuple(f[:4]) in done: continue
        jobs.append(f[:4])
    print('jobs to run:', len(jobs), file=sys.stderr)
    q = queue.Queue()
    for j in jobs: q.put(j)
    lock = threading.Lock()
    fo = open(res_path, 'a')
    cnt = [0]
    def worker(core):
        while True:
            try: j = q.get_nowait()
            except queue.Empty: return
            tag, inst, binp, envs = j
            env = dict(os.environ)
            for x in envs.split():
                k, v = x.split('=', 1); env[k] = v
            key = re.sub(r'[^A-Za-z0-9_.=-]', '_', '%s_%s_%s_%s' % (tag, os.path.basename(inst), os.path.basename(binp), envs))[:200]
            outp = os.path.join(outdir, key + '.out')
            t0 = time.time()
            with open(inst, 'rb') as fi, open(outp, 'wb') as fo2:
                p = subprocess.Popen(['taskset', '-c', core, binp], stdin=fi, stdout=fo2, stderr=subprocess.DEVNULL, env=env)
                _, status, ru = os.wait4(p.pid, 0)
            wall = time.time() - t0
            pts, cost, B, gain, risk = score(inst, outp)
            N = open(inst).readline().split()[0]
            line = '\t'.join([tag, inst, binp, envs, '%.3f' % ru.ru_utime, '%.3f' % ru.ru_stime, '%.3f' % wall,
                              '%.10f' % pts, str(cost), str(B), '%.6f' % gain, '%.6f' % risk, N])
            with lock:
                fo.write(line + '\n'); fo.flush(); cnt[0] += 1
                if cnt[0] % 50 == 0: print('done', cnt[0], '/', len(jobs), file=sys.stderr)
    ths = [threading.Thread(target=worker, args=(cores[i % len(cores)],)) for i in range(P)]
    for t in ths: t.start()
    for t in ths: t.join()
    fo.close()

if __name__ == '__main__':
    main()
