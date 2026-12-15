#!/usr/bin/env python3
"""pairq.py OUTDIR "SEEDS" BIN_A BIN_B [--envA K=V,..] [--envB K=V,..] files... :
paired interleaved A/B: A and B run at the same time on neighbouring pinned cores (slot k: A on core 2k, B on 2k+1),
same file, same seed; two slots. Appends 'tag ptsA ptsB cpuA cpuB' to OUTDIR/pairs.txt (skips done tags).
Order of A/B cores alternates per job to cancel any core bias."""
import sys, os, subprocess, threading, queue, time
H = os.path.dirname(os.path.abspath(__file__)); C = os.path.abspath(H + '/../..')
a = sys.argv[1:]
def popopt(k):
    if k in a:
        i = a.index(k); v = a[i + 1]; del a[i:i + 2]; return dict(x.split('=', 1) for x in v.split(',') if x)
    return {}
envA = popopt('--envA'); envB = popopt('--envB')
out, seeds, BA, BB = a[0], a[1].split(), os.path.abspath(a[2]), os.path.abspath(a[3]); files = a[4:]
os.makedirs(out + '/A', exist_ok=True); os.makedirs(out + '/B', exist_ok=True)
done = set()
if os.path.exists(out + '/pairs.txt'):
    done = {l.split()[0] for l in open(out + '/pairs.txt') if l.strip()}
q = queue.Queue(); k = 0
for sd in seeds:
    for f in files:
        tag = os.path.basename(f)[:-4] + '_' + sd
        if tag not in done: q.put((tag, f, sd, k % 2)); k += 1
lock = threading.Lock()
def run1(b, f, sd, core, env, o):
    e = dict(os.environ); e['SEED'] = sd; e.update(env)
    with open(f) as fi, open(o + '.out', 'w') as fo, open(o + '.err', 'w') as fe:
        p = subprocess.Popen(['taskset', '-c', str(core), b], stdin=fi, stdout=fo, stderr=fe, env=e)
        _, st, ru = os.wait4(p.pid, 0)
    r = subprocess.run([C + '/scorer', f, o + '.out'], capture_output=True, text=True).stdout.strip().splitlines()
    return (r[-1].replace('points: ', '') if r else '0'), ru.ru_utime + ru.ru_stime
def slot(s):
    while True:
        try: tag, f, sd, flip = q.get_nowait()
        except queue.Empty: return
        ca, cb = (2 * s, 2 * s + 1) if not flip else (2 * s + 1, 2 * s)
        res = {}
        ta = threading.Thread(target=lambda: res.__setitem__('A', run1(BA, f, sd, ca, envA, f'{out}/A/{tag}')))
        tb = threading.Thread(target=lambda: res.__setitem__('B', run1(BB, f, sd, cb, envB, f'{out}/B/{tag}')))
        ta.start(); tb.start(); ta.join(); tb.join()
        with lock:
            with open(out + '/pairs.txt', 'a') as fo:
                fo.write(f"{tag} {res['A'][0]} {res['B'][0]} {res['A'][1]:.3f} {res['B'][1]:.3f}\n")
ths = [threading.Thread(target=slot, args=(s,)) for s in range(2)]
for t in ths: t.start()
for t in ths: t.join()
print('pair done', out)
