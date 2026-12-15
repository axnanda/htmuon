#!/usr/bin/env python3
"""Parallel solver driver with resume.
usage: run.py JOBS.jsonl RESULTS.jsonl [workers=4]
JOBS lines: {"id": str, "bin": path, "inst": path, "env": {k: v}}   (env must include TL and SEED)
RESULTS lines: {"id", "pts", "wall"}  -- jobs whose id is already in RESULTS are skipped.
One solver process per core: worker w runs on core w (taskset). The scorer runs right after on the same core.
"""
import sys, os, json, subprocess, threading, time, queue
H = os.path.dirname(os.path.abspath(__file__))
SCORER = os.path.abspath(os.path.join(H, '..', '..', 'scorer'))
jobs_f, res_f = sys.argv[1], sys.argv[2]
W = int(sys.argv[3]) if len(sys.argv) > 3 else 4
done = set()
if os.path.exists(res_f):
    for l in open(res_f):
        try: done.add(json.loads(l)['id'])
        except Exception: pass
jobs = [json.loads(l) for l in open(jobs_f) if l.strip()]
jobs = [j for j in jobs if j['id'] not in done]
q = queue.Queue()
for j in jobs: q.put(j)
lock = threading.Lock(); out = open(res_f, 'a'); cnt = [0]; t0 = time.time(); N = len(jobs)
tmpd = '/dev/shm/tune_run'; os.makedirs(tmpd, exist_ok=True)
def worker(w):
    while True:
        try: j = q.get_nowait()
        except queue.Empty: return
        env = dict(os.environ); env.pop('VERB', None)
        env.update({k: str(v) for k, v in j['env'].items()})
        tl = float(j['env'].get('TL', 4.6))
        of = f'{tmpd}/w{w}.out'
        ts = time.time()
        try:
            with open(j['inst']) as fi, open(of, 'w') as fo:
                subprocess.run(['taskset', '-c', str(w), j['bin']], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL,
                               env=env, timeout=tl + 10)
            wall = time.time() - ts
            r = subprocess.run(['taskset', '-c', str(w), SCORER, j['inst'], of], capture_output=True, text=True, timeout=60)
            pts = 0.0
            for line in r.stdout.splitlines():
                if line.startswith('points:'): pts = float(line.split()[1])
        except subprocess.TimeoutExpired:
            wall = time.time() - ts; pts = 0.0
        if wall > tl + 0.25 and j.get('_retry', 0) < 3:   # disturbed run (another process on this core): redo it
            j['_retry'] = j.get('_retry', 0) + 1; q.put(j); continue
        with lock:
            out.write(json.dumps({'id': j['id'], 'pts': pts, 'wall': round(wall, 3)}) + '\n'); out.flush()
            cnt[0] += 1
            if cnt[0] % 100 == 0 or cnt[0] == N:
                el = time.time() - t0
                print(f'{cnt[0]}/{N} done, {el:.0f}s elapsed, eta {el / cnt[0] * (N - cnt[0]):.0f}s', flush=True)
th = [threading.Thread(target=worker, args=(w,)) for w in range(W)]
for t in th: t.start()
for t in th: t.join()
print('finished', len(jobs), 'jobs in', round(time.time() - t0), 's')
