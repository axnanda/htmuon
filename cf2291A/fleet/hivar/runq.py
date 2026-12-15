#!/usr/bin/env python3
"""runq.py JOBFILE OUTDIR [CORES=0,1,2,3] : run solver jobs, one per pinned core.
JOBFILE lines: TAG BIN INSTANCE SEED [ENV=VAL ...]
Writes OUTDIR/TAG.out, OUTDIR/TAG.err and appends 'TAG points cpu' to OUTDIR/res.txt. Skips tags already in res.txt."""
import sys, os, subprocess, time, threading, queue, resource
H = os.path.dirname(os.path.abspath(__file__)); C = os.path.abspath(H + '/../..')
jf, out = sys.argv[1], sys.argv[2]
cores = [int(c) for c in (sys.argv[3] if len(sys.argv) > 3 else '0,1,2,3').split(',')]
os.makedirs(out, exist_ok=True)
done = set()
if os.path.exists(out + '/res.txt'):
    for l in open(out + '/res.txt'):
        if l.strip(): done.add(l.split()[0])
q = queue.Queue()
for l in open(jf):
    l = l.split()
    if not l or l[0].startswith('#') or l[0] in done: continue
    q.put(l)
lock = threading.Lock()
def worker(core):
    while True:
        try: j = q.get_nowait()
        except queue.Empty: return
        tag, b, f, sd = j[:4]; env = dict(os.environ); env['SEED'] = sd
        for kv in j[4:]: k, v = kv.split('=', 1); env[k] = v
        t0 = time.time()
        with open(f) as fi, open(f'{out}/{tag}.out', 'w') as fo, open(f'{out}/{tag}.err', 'w') as fe:
            p = subprocess.Popen(['taskset', '-c', str(core), b], stdin=fi, stdout=fo, stderr=fe, env=env)
            _, st, ru = os.wait4(p.pid, 0)
        cpu = ru.ru_utime + ru.ru_stime
        r = subprocess.run([C + '/scorer', f, f'{out}/{tag}.out'], capture_output=True, text=True).stdout.strip().splitlines()
        pts = r[-1].replace('points: ', '') if r else '0'
        with lock:
            with open(out + '/res.txt', 'a') as fr: fr.write(f'{tag} {pts} {cpu:.3f} {time.time()-t0:.3f}\n')
ths = [threading.Thread(target=worker, args=(c,)) for c in cores]
for t in ths: t.start()
for t in ths: t.join()
print('done', out)
