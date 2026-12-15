#!/usr/bin/env python3
# Fixed-time paired benchmark: for each (proxy, seed) run A and B back-to-back on the same core (order alternates),
# default TL, VERB=1 to record iterations. usage: bench_ft.py A B SEEDS CORES OUT.tsv
import sys, os, subprocess, threading, queue, re, glob
A, B, seeds, cores, out = sys.argv[1], sys.argv[2], sys.argv[3].split(','), sys.argv[4].split(','), sys.argv[5]
H = os.path.dirname(os.path.abspath(__file__)) + '/../..'
SCR = '/tmp/claude-0/s/171399615621/scratchpad/ft'; os.makedirs(SCR, exist_ok=True)
files = sorted(glob.glob(H + '/proxy/inst/*.txt'))
q = queue.Queue(); k = 0
for s in seeds:
    for f in files: q.put((f, s, k)); k += 1
lock = threading.Lock(); fo = open(out, 'a')
def run(binp, f, s, core, tag):
    b = os.path.basename(f)[:-4]; of = f'{SCR}/{b}.{s}.{tag}.{core}'
    env = dict(os.environ, SEED=s, VERB='1')
    with open(f) as fi, open(of, 'w') as fout:
        r = subprocess.run(['taskset', '-c', core, os.path.abspath(binp)], stdin=fi, stdout=fout, stderr=subprocess.PIPE, env=env, text=True)
    m = re.search(r'iters=(\d+)', r.stderr); it = int(m.group(1)) if m else -1
    sc = subprocess.run([H + '/scorer', f, of], capture_output=True, text=True).stdout.strip().split('\n')[-1].replace('points: ', '')
    return float(sc), it
def worker(core):
    while True:
        try: f, s, k = q.get_nowait()
        except queue.Empty: return
        if k % 2 == 0: ra = run(A, f, s, core, 'A'); rb = run(B, f, s, core, 'B')
        else: rb = run(B, f, s, core, 'B'); ra = run(A, f, s, core, 'A')
        with lock:
            fo.write(f'{os.path.basename(f)[:-4]}\t{s}\t{ra[0]:.10f}\t{rb[0]:.10f}\t{ra[1]}\t{rb[1]}\n'); fo.flush()
ths = [threading.Thread(target=worker, args=(c,)) for c in cores]
for t in ths: t.start()
for t in ths: t.join()
