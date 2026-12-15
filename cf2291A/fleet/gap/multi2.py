#!/usr/bin/env python3
"""Run BIN on instances x seeds in parallel, record points per run.
usage: multi.py OUTCSV BIN 'K=V,K=V' SEEDS(comma or a-b) P inst1 inst2 ...   (env TL etc. via K=V list; '-' for none)"""
import sys, os, subprocess, multiprocessing as mp
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
out, BIN, kv, seeds, P = sys.argv[1], os.path.abspath(sys.argv[2]), sys.argv[3], sys.argv[4], int(sys.argv[5])
insts = [os.path.abspath(x) for x in sys.argv[6:]]
extra = {} if kv == '-' else dict(x.split('=', 1) for x in kv.split(','))
if '-' in seeds and ',' not in seeds: a, b = map(int, seeds.split('-')); SEEDS = list(range(a, b + 1))
else: SEEDS = [int(x) for x in seeds.split(',')]
SCR = os.environ.get('SCR', '/tmp/claude-0/s/780846748192/scratchpad/multi'); os.makedirs(SCR, exist_ok=True)
def job(t):
    inst, s = t
    o = os.path.join(SCR, '%s_%d_%d.out' % (os.path.basename(inst)[:-4], s, os.getpid()))
    env = dict(os.environ, SEED=str(s), **{k: v.replace('{inst}', os.path.basename(inst)[:-4]) for k, v in extra.items()})
    with open(inst) as fi, open(o, 'w') as fo: subprocess.run([BIN], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=env)
    r = subprocess.run([os.path.join(ROOT, 'scorer'), inst, o], capture_output=True, text=True).stdout
    d = {}
    for line in r.splitlines():
        if ':' in line: k, v = line.split(':', 1); d[k.strip()] = v.strip()
    perm = open(o).read().split(); os.remove(o)
    return (os.path.basename(inst)[:-4], s, float(d.get('points', 0)), d.get('cost', '').split('/')[0].strip(), d.get('gain', ''), d.get('risk', ''), ' '.join(perm))
if __name__ == '__main__':
    tasks = [(i, s) for i in insts for s in SEEDS]
    with mp.Pool(P) as pool, open(out, 'a') as f:
        for r in pool.imap_unordered(job, tasks):
            f.write('%s,%d,%.10f,%s,%s,%s,%s\n' % r); f.flush()
