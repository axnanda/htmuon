#!/usr/bin/env python3
"""trajcorr.py RUNDIR [prefix] : from VERB stderr (el=.. cur=.. best=..) of runs TAG.err (or RUNDIR/traj.txt), per instance: correlation of
cur / best at each el with the final log points; also T/base and accRate means."""
import sys, os, re, math, collections
rd = sys.argv[1]; pre = sys.argv[2] if len(sys.argv) > 2 else ''
res = {}
for l in open(rd + '/res.txt'):
    t = l.split(); res[t[0]] = float(t[1])
per = collections.defaultdict(list)
lines = collections.defaultdict(list)
for f in sorted(os.listdir(rd)):
    if f.endswith('.err') and f.startswith(pre): lines[f[:-4]] = open(f'{rd}/{f}').read().splitlines()
if not lines and os.path.exists(rd + '/traj.txt'):   # committed summary (tag + VERB el= lines) when .err files are absent
    for l in open(rd + '/traj.txt'):
        t, rest = l.split(' ', 1)
        if t.startswith(pre): lines[t].append(rest.rstrip())
for tag in sorted(lines):
    if tag not in res or res[tag] <= 0: continue
    m = re.match(r'(.+?)_(p\d+[a-z]?_s\d+)_(\d+)$', tag); inst = m.group(2)
    tr = {}
    for l in lines[tag]:
        mm = re.match(r'el=([\d.]+) T/base=([\d.]+) accRate=([\d.]+) cur=([\d.-]+) best=([\d.-]+)', l)
        if mm: tr[round(float(mm.group(1)), 2)] = tuple(map(float, mm.groups()[1:]))
    per[inst].append((math.log(res[tag]), tr))
def corr(a, b):
    ma = sum(a) / len(a); mb = sum(b) / len(b)
    sa = sum((x - ma) ** 2 for x in a) ** .5; sb = sum((x - mb) ** 2 for x in b) ** .5
    return sum((x - ma) * (y - mb) for x, y in zip(a, b)) / (sa * sb + 1e-30)
def sd(a):
    m = sum(a) / len(a); return (sum((x - m) ** 2 for x in a) / max(1, len(a) - 1)) ** .5
for inst, v in sorted(per.items()):
    fin = [x[0] for x in v]
    print(f"== {inst} n={len(v)} sd(final ln pts)={100*sd(fin):.3f}%")
    print("  el   corr(cur,fin) corr(best,fin) sd(cur)% sd(best)%  T/base  acc")
    els = sorted(set.intersection(*[set(x[1]) for x in v]))
    for e in els:
        cu = [x[1][e][2] for x in v]; be = [x[1][e][3] for x in v]
        tb = sum(x[1][e][0] for x in v) / len(v); ac = sum(x[1][e][1] for x in v) / len(v)
        print(f"  {e:.2f}   {corr(cu, fin):+.2f}          {corr(be, fin):+.2f}        {100*sd(cu):.3f}   {100*sd(be):.3f}   {tb:.3f}  {ac:.4f}")
