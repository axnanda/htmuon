#!/usr/bin/env python3
# prun.py JOBS.jsonl RESULTS.jsonl [BIN] : concurrent paired runs. Each job {tag,file,seed,tl,envA,envB[,binA,binB]}.
# Two pairs at a time: slot 0 uses cores 0/1, slot 1 cores 2/3; A/B core order alternates with the job index.
# Skips jobs already present in RESULTS (same tag,file,seed,tl). Records points, iterations, accepted moves (from AOUT).
import sys, json, os, subprocess, threading, tempfile, time
H = '/home/user/htmuon/cf2291A'
jobs = [json.loads(l) for l in open(sys.argv[1]) if l.strip()]
out = sys.argv[2]; BIN = sys.argv[3] if len(sys.argv) > 3 else '/tmp/claude-0/s/985769807510/scratchpad/mix'
done = set()
if os.path.exists(out):
    for l in open(out):
        try: d = json.loads(l); done.add((d['tag'], d['file'], d['seed'], d['tl']))
        except Exception: pass
todo = [j for j in jobs if (j['tag'], j['file'], j['seed'], j['tl']) not in done]
lock = threading.Lock(); tmp = tempfile.mkdtemp(prefix='prun', dir='/tmp/claude-0/s/985769807510/scratchpad')
def score(f, o):
    r = subprocess.run([H + '/scorer', f, o], capture_output=True, text=True).stdout.strip().splitlines()
    try: return float(r[-1].split()[-1])
    except Exception: return 0.0
def one(j, slot, idx):
    cores = (2 * slot, 2 * slot + 1) if idx % 2 == 0 else (2 * slot + 1, 2 * slot)
    procs = []; res = {}
    for arm, core in (('A', cores[0]), ('B', cores[1])):
        env = dict(os.environ); env.pop('VERB', None)
        env.update({'SEED': str(j['seed']), 'TL': str(j['tl'])}); env.update({k: str(v) for k, v in j.get('env' + arm, {}).items()})
        ao = f'{tmp}/{slot}{arm}.ao'; env['AOUT'] = ao; o = f'{tmp}/{slot}{arm}.out'
        b = j.get('bin' + arm, BIN)
        p = subprocess.Popen(['taskset', '-c', str(core), b], stdin=open(j['file']), stdout=open(o, 'w'), stderr=subprocess.DEVNULL, env=env)
        procs.append((arm, p, o, ao))
    for arm, p, o, ao in procs:
        p.wait(); it = ac = 0; bins = []
        try:
            for l in open(ao): a, c = l.split(); it += int(a); ac += int(c); bins.append((int(a), int(c)))
        except Exception: pass
        res[arm] = (score(j['file'], o), it, ac, bins)
    d = {'tag': j['tag'], 'file': j['file'], 'seed': j['seed'], 'tl': j['tl'], 'a': res['A'][0], 'b': res['B'][0],
         'ia': res['A'][1], 'ib': res['B'][1], 'aa': res['A'][2], 'ab': res['B'][2],
         'bA': [sum(x[0] for x in res['A'][3][k:k+8]) for k in range(0, 64, 8)] + [sum(x[1] for x in res['A'][3][k:k+8]) for k in range(0, 64, 8)] if len(res['A'][3]) == 64 else [],
         'bB': [sum(x[0] for x in res['B'][3][k:k+8]) for k in range(0, 64, 8)] + [sum(x[1] for x in res['B'][3][k:k+8]) for k in range(0, 64, 8)] if len(res['B'][3]) == 64 else []}
    with lock:
        with open(out, 'a') as f: f.write(json.dumps(d) + '\n')
def worker(slot, items):
    for idx, j in items: one(j, slot, idx)
t0 = time.time()
items = list(enumerate(todo)); th = [threading.Thread(target=worker, args=(s, items[s::2])) for s in range(2)]
for t in th: t.start()
for t in th: t.join()
print(f'prun: {len(todo)} pairs in {time.time() - t0:.0f} s -> {out}')
