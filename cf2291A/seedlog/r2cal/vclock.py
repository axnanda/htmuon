#!/usr/bin/env python3
# vclock.py A.cpp B.cpp TAG : replace the process clocks of both sources with the same deterministic virtual clock
# (cpuNow advances 2e-4 s per call, wallNow 0), so the TIME-BASED path (no MAXIT, no table row) becomes reproducible,
# then run both, no env, on sib/ + small/ + samples and compare outputs byte for byte.
import sys, os, subprocess, glob, concurrent.futures as cf
W = '/tmp/claude-0/s/426902832024/scratchpad'; a, b, tag = sys.argv[1:4]; D = W + '/vc_' + tag; os.makedirs(D, exist_ok=True)
CPU = 'static double cpuNow(){timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return t.tv_sec+t.tv_nsec*1e-9;}'
WALL = 'static double wallNow(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}'
for name, src in (('A', a), ('B', b)):
    s = open(src).read(); assert s.count(CPU) == 1 and s.count(WALL) == 1, name
    s = s.replace(CPU, 'static double vC=0;static double cpuNow(){return vC+=2e-4;}').replace(WALL, 'static double wallNow(){return 0;}')
    open(D + '/' + name + '.cpp', 'w').write(s)
    subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', D + '/' + name, D + '/' + name + '.cpp'], check=True)
insts = sorted(glob.glob(W + '/sib/*.txt')) + sorted(glob.glob(W + '/small/*.txt')) + ['/home/user/htmuon/cf2291A/s1.txt', '/home/user/htmuon/cf2291A/s2.txt']
def run(exe, f):
    e = dict(os.environ); [e.pop(k, None) for k in ('SEED', 'MAXIT', 'JF', 'VR', 'TL', 'SDV')]
    with open(f, 'rb') as fi: return subprocess.run([exe], stdin=fi, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, env=e).stdout
def job(f):
    x = run(D + '/A', f); y = run(D + '/B', f); return os.path.basename(f), x == y and len(x) > 0
bad = []; n = 0
with cf.ThreadPoolExecutor(4) as ex:
    for name, same in ex.map(job, insts):
        n += 1
        if not same: bad.append(name)
print('%s: time-based path (virtual clock) identical %d/%d %s' % (tag, n - len(bad), n, ('DIFFER: ' + ' '.join(bad)) if bad else ''))
