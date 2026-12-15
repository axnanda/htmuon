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
SECT = [(62,86,'filtInsR'),(87,111,'filtInsL'),(112,138,'sampleAvx'),(139,201,'scanSw'),(202,223,'precBounds'),(224,232,'sampleHB'),(233,384,'io/misc'),
(385,528,'startup'),(529,555,'rebuildV'),(556,584,'pickCut'),(585,585,'syncFast'),(617,630,'phase0ctl'),(631,691,'periodic'),
(692,699,'iterRNG'),(700,763,'skipIns'),(764,858,'fastIns'),(859,941,'exactIns'),(942,1015,'swapHB'),(1016,1154,'metro'),(1155,1300,'end')]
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
