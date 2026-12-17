#!/usr/bin/env python3
# pairrate.py OLD NEW SIBDIR OUT : per judge test, old and new det binaries run SIMULTANEOUSLY on two cores at the test's frozen
# v5 budget (JF = eff/4), 4 siblings x 2 seeds, two pairs at a time (cores 0,1 and 2,3), old/new core swapped by parity.
# ratio = cpu_old/cpu_new = rate_new/rate_old per pair; machine-wide speed drift is common to both members and cancels.
import sys, os, re, json, subprocess, threading, queue, statistics as S, collections
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog')
import mk_seed as M
old, new, sib, out = sys.argv[1:5]
SL = '/home/user/htmuon/cf2291A/seedlog'
K = M.knowledge(json.load(open(SL + '/seedstate.json')), M.readlog(SL + '/seedlog.tsv'))
jobs = []
for i, T in sorted(K.items()):
    for sb in (1, 2, 3, 4):
        for sd in (10, 11):
            jobs.append((i, sb, sd, T['eff'] / 4.0))
q = queue.Queue(); [q.put((k, j)) for k, j in enumerate(jobs)]
res = []; lock = threading.Lock()
def one(exe, f, sd, jf, core):
    e = dict(os.environ, SEED=str(sd), JF='%.6f' % jf, SDV='1'); e.pop('MAXIT', None); e.pop('TL', None)
    with open(f, 'rb') as fi:
        p = subprocess.Popen(['taskset', '-c', str(core), exe], stdin=fi, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, env=e)
    return p
def worker(cores):
    while True:
        try: k, (i, sb, sd, jf) = q.get_nowait()
        except queue.Empty: return
        f = os.path.join(sib, 'p%02d_s%d.txt' % (i, sb))
        co, cn = (cores[0], cores[1]) if k % 2 == 0 else (cores[1], cores[0])
        po = one(old, f, sd, jf, co); pn = one(new, f, sd, jf, cn)
        eo = po.communicate()[1].decode(); en = pn.communicate()[1].decode()
        to = float(re.search(r'cpu=([0-9.]+)', eo).group(1)); tn = float(re.search(r'cpu=([0-9.]+)', en).group(1))
        io = int(re.search(r'iters=(\d+)', eo).group(1)); inn = int(re.search(r'iters=(\d+)', en).group(1))
        with lock:
            res.append((i, sb, sd, to, tn, io, inn))
            open(out + '.raw', 'a').write('%d %d %d %.4f %.4f %d %d\n' % (i, sb, sd, to, tn, io, inn))
open(out + '.raw', 'w').write('# test sib seed cpu_old cpu_new iters_old iters_new\n')
ths = [threading.Thread(target=worker, args=(c,)) for c in ((0, 1), (2, 3))]; [t.start() for t in ths]; [t.join() for t in ths]
per = collections.defaultdict(list)
for i, sb, sd, to, tn, io, inn in res: per[i].append(to / tn)
with open(out, 'w') as fo:
    fo.write('# test median_ratio(rate_new/rate_old) sd n se\n')
    for i in sorted(per):
        x = per[i]; sd = S.stdev(x); fo.write('%d %.4f %.4f %d %.4f\n' % (i, S.median(x), sd, len(x), 1.25 * sd / len(x) ** 0.5))
print(open(out).read())
