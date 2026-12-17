#!/usr/bin/env python3
# det vs time-based r2 at equal CPU: per job, det run (round-8 budget of the test via JF) measures its CPU; then the time-based
# r2 build (CPU clock, wallSlack=100) runs with TL = that CPU. 4 jobs at once. gain = 100 ln(det/time), paired.
import subprocess, os, re, sys, json, math, concurrent.futures as cf, statistics as S
W = '/tmp/claude-0/s/426902832024/scratchpad'; SL = '/home/user/htmuon/cf2291A/seedlog'
sys.path.insert(0, SL); import mk_seed as M
st = json.load(open(SL + '/seedstate.json')); rd8 = st['rounds'][-1]
K = M.knowledge(dict(rounds=[r for r in st['rounds'] if r.get('base') in (None, '988a83e53c17')]), M.readlog(SL + '/seedlog.tsv'))
mul = {}
for i, T in K.items():
    for r in rd8['rows']:
        if r[0] == T['b1'] and r[1] == T['b2']: mul[i] = r[4]
det = W + '/v5m/r2det_o5'; tb = W + '/bin/base'
od = W + '/dvt'; os.makedirs(od, exist_ok=True)
def job(j):
    i, sd = j; f = W + '/sib/p%02d_s2.txt' % i
    e = dict(os.environ, SEED=str(sd), JF='%.6f' % mul[i], SDV='1'); e.pop('MAXIT', None); e.pop('TL', None)
    o1 = od + '/det_%d_%d.out' % (i, sd); o2 = od + '/tb_%d_%d.out' % (i, sd)
    with open(f, 'rb') as fi, open(o1, 'wb') as fo:
        p = subprocess.run([det], stdin=fi, stdout=fo, stderr=subprocess.PIPE, env=e)
    cpu = float(re.search(r'cpu=([0-9.]+)', p.stderr.decode()).group(1))
    e2 = dict(os.environ, SEED=str(sd), TL='%.3f' % cpu); e2.pop('MAXIT', None)
    with open(f, 'rb') as fi, open(o2, 'wb') as fo:
        subprocess.run([tb], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=e2)
    r = subprocess.run([W + '/bin/ev', f, o1, o2], capture_output=True, text=True).stdout.splitlines()[1:]
    l1 = float(re.search(r'log=([-0-9.]+)', r[0]).group(1)); l2 = float(re.search(r'log=([-0-9.]+)', r[1]).group(1))
    return i, sd, cpu, 100 * (l1 - l2)
jobs = [(i, sd) for i in range(1, 26) for sd in (31, 32)]
res = []
with cf.ThreadPoolExecutor(4) as ex:
    for i, sd, cpu, g in ex.map(job, jobs): res.append(g); print('%2d %d cpu %.2f det-time %+.3f%%' % (i, sd, cpu, g), flush=True)
m = S.mean(res); se = S.stdev(res) / math.sqrt(len(res))
print('det - time-based at equal CPU: %+.4f +- %.4f %% over %d jobs' % (m, se, len(res)))
