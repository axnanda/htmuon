#!/usr/bin/env python3
"""Run BIN over instances (P parallel, never more than cores), record per run: CPU user+sys (wait4), wall, validity, points.
usage: cpurun.py OUTCSV BIN 'K=V,..'|- P inst...   rows: inst,cpu,wall,valid,points,cost/B"""
import sys, os, subprocess, time, multiprocessing as mp
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
out, BIN, kv, P = sys.argv[1], os.path.abspath(sys.argv[2]), sys.argv[3], int(sys.argv[4]); insts = [os.path.abspath(x) for x in sys.argv[5:]]
env0 = dict(os.environ, **({} if kv == '-' else dict(x.split('=', 1) for x in kv.split(','))))
SCR = '/tmp/claude-0/s/780846748192/scratchpad/cpu'; os.makedirs(SCR, exist_ok=True)
def job(inst):
    o = '%s/%s_%d.out' % (SCR, os.path.basename(inst), os.getpid())
    t0 = time.time(); p = subprocess.Popen([BIN], stdin=open(inst), stdout=open(o, 'w'), stderr=subprocess.DEVNULL, env=env0)
    _, st, ru = os.wait4(p.pid, 0); wall = time.time() - t0; cpu = ru.ru_utime + ru.ru_stime
    r = subprocess.run([os.path.join(ROOT, 'scorer'), inst, o], capture_output=True, text=True).stdout
    valid = 'valid: yes' in r; pts = 0.0; cb = 0.0
    for l in r.splitlines():
        if l.startswith('points'): pts = float(l.split()[1])
        if l.startswith('cost:'): a, b = l.split()[1], l.split()[3]; cb = int(a) / int(b)
    if not valid: os.system('cp %s %s/INVALID_%s.out' % (o, SCR, os.path.basename(inst)))
    os.remove(o); return inst, cpu, wall, int(valid), pts, cb, os.WEXITSTATUS(st) if os.WIFEXITED(st) else -1
if __name__ == '__main__':
    with mp.Pool(P) as pool, open(out, 'a') as f:
        for r in pool.imap_unordered(job, insts): f.write('%s,%.3f,%.3f,%d,%.6f,%.6f,%d\n' % r); f.flush()
