#!/usr/bin/env python3
"""decomp.py RUNDIR [INSTDIR] : per (bin,instance) group, split the run-to-run variance of log(points) into
ln(Q+G), -C/B, -0.002E components (sd in % units) and their correlation; uses ./scorer output."""
import sys, os, re, math, subprocess, collections
H = os.path.dirname(os.path.abspath(__file__)); C = os.path.abspath(H + '/../..')
rd = sys.argv[1]; idir = sys.argv[2] if len(sys.argv) > 2 else C + '/proxy2/inst'
Qs = {}
def qsum(inst):
    if inst not in Qs:
        t = open(inst).read().split(); n = int(t[0]); Qs[inst] = sum(float(t[3 + 4 * i]) for i in range(n))
    return Qs[inst]
g = collections.defaultdict(list)
cache = rd + '/decomp.cache'
cc = {}
if os.path.exists(cache):
    for l in open(cache):
        k, *v = l.split(); cc[k] = list(map(float, v))
fo = open(cache, 'a')
for f in sorted(os.listdir(rd)):
    if not f.endswith('.out'): continue
    tag = f[:-4]; m = re.match(r'(.+?)_(p\d+[a-z]?_s\d+)_(\d+)$', tag)
    if not m: continue
    b, inst, sd = m.groups(); ip = f'{idir}/{inst}.txt'
    if tag not in cc:
        o = subprocess.run([C + '/scorer', ip, f'{rd}/{f}'], capture_output=True, text=True).stdout
        try:
            c1, c2 = re.search(r'cost: (\d+) / (\d+)', o).groups(); G = float(re.search(r'gain: ([\d.]+)', o).group(1))
            E = float(re.search(r'risk: ([\d.]+)', o).group(1)); P = float(re.search(r'points: ([\d.]+)', o).group(1))
        except Exception: continue
        cc[tag] = [int(c1) / int(c2), G, E, P]; fo.write(tag + ' ' + ' '.join(map(str, cc[tag])) + '\n')
    cb, G, E, P = cc[tag]
    g[(b, inst)].append((math.log(qsum(ip) + G), -cb, -0.002 * E, math.log(P) if P > 0 else -99, G, E, cb))
def sd(v):
    m = sum(v) / len(v); return (sum((x - m) ** 2 for x in v) / max(1, len(v) - 1)) ** .5, m
def corr(a, b):
    ma = sum(a) / len(a); mb = sum(b) / len(b)
    sa = sum((x - ma) ** 2 for x in a) ** .5; sb = sum((x - mb) ** 2 for x in b) ** .5
    return sum((x - ma) * (y - mb) for x, y in zip(a, b)) / (sa * sb + 1e-30)
print(f"{'bin':5s} {'inst':8s} {'n':>3s} {'sdTot%':>7s} {'sdlnG%':>7s} {'sdC%':>6s} {'sdE%':>6s} {'corrGC':>6s} {'G/edge':>7s} {'C/B':>7s} {'R/edge':>7s}")
for (b, inst), v in sorted(g.items(), key=lambda x: (x[0][1], x[0][0])):
    cols = list(zip(*v)); n = len(v)
    s0, _ = sd(cols[3]); s1, _ = sd(cols[0]); s2, mc = sd(cols[1]); s3, _ = sd(cols[2])
    N = int(open(f'{idir}/{inst}.txt').readline().split()[0])
    print(f"{b:5s} {inst:8s} {n:3d} {100*s0:7.3f} {100*s1:7.3f} {100*s2:6.3f} {100*s3:6.3f} {corr(cols[0], cols[1]):6.2f} {sum(cols[4])/n/(N-1):7.2f} {-mc:7.4f} {sum(cols[5])/n/(N-1):7.4f}")
