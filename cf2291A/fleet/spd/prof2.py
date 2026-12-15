#!/usr/bin/env python3
# usage: prof.py BINARY PERFDATA SECTIONS_SPEC
# Attribute task-clock samples to source sections of the solver using the OUTERMOST inline frame in the .cpp file.
import sys, subprocess, collections, re
binary, data, src = sys.argv[1], sys.argv[2], sys.argv[3]
perf = '/usr/lib/linux-tools/6.8.0-155-generic/perf'
out = subprocess.run([perf, 'script', '-i', data, '-F', 'ip,dso'], capture_output=True, text=True).stdout
cnt = collections.Counter(); other = 0; tot = 0
for line in out.splitlines():
    parts = line.split()
    if not parts: continue
    tot += 1
    if len(parts) < 2 or binary.split('/')[-1] not in parts[1]:
        other += 1; continue
    cnt[parts[0]] += 1
addrs = list(cnt)
res = subprocess.run(['addr2line', '-i', '-e', binary] + ['0x' + a for a in addrs], capture_output=True, text=True).stdout
# addr2line -i prints variable number of lines per address; use -a to delimit
res = subprocess.run(['addr2line', '-a', '-i', '-e', binary] + ['0x' + a for a in addrs], capture_output=True, text=True).stdout
lines = res.splitlines()
lineof = {}
cur = None; frames = []
def flush():
    if cur is None: return
    ln = -1
    for f in frames:
        m = re.match(r'.*' + re.escape(src) + r':(\d+)', f)
        if m: ln = int(m.group(1))  # keep last (outermost) match
    lineof[cur] = ln
for l in lines:
    if l.startswith('0x'):
        flush(); cur = l[2:].lstrip('0'); frames = []
    else: frames.append(l)
flush()
SECT = [(62,86,'filtInsR'),(87,111,'filtInsL'),(112,138,'sampleAvx'),(139,199,'scanSw'),(200,217,'precBounds'),(218,232,'sampleHB'),(233,260,'io/misc'),
(261,500,'startup'),(523,534,'rebuildV'),(550,564,'pickCut'),(569,569,'syncFast'),(601,614,'phase0ctl'),(615,673,'periodic'),
(674,681,'iterRNG'),(682,745,'skipIns'),(746,841,'fastIns'),(842,924,'exactIns'),(925,998,'swapHB'),(999,1140,'metro'),(1141,1300,'end')]
sec = collections.Counter()
for a, c in cnt.items():
    ln = lineof.get(a.lstrip('0'), -1)
    name = 'unknown'
    for lo, hi, nm in SECT:
        if lo <= ln <= hi: name = nm; break
    if ln in (25,26,41): name = 'rnd/setPos'
    sec[name] += c
sec['libs/kernel'] = other
for k, v in sorted(sec.items(), key=lambda x: -x[1]):
    print(f'{k:12s} {100.0*v/tot:6.2f}%')
