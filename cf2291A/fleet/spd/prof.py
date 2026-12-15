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
SECT = [(60,87,"filtInsR"),(88,115,"filtInsL"),(116,138,"sampleAvx"),(139,202,"scanSw"),(203,223,"precBounds"),(224,232,"sampleHB"),(208,232,'io/misc'),
(233,465,'startup'),(495,504,'rebuildV'),(521,535,'pickCut'),(540,540,'syncFast'),(572,585,'phase0ctl'),(586,644,'periodic'),
(645,652,'iterRNG'),(653,718,'skipIns'),(719,817,'fastIns'),(818,900,'exactIns'),(901,976,'swapHB'),(977,1114,'metro'),(1115,1200,'end')]
sec = collections.Counter()
for a, c in cnt.items():
    ln = lineof.get(a.lstrip('0'), -1)
    name = 'unknown'
    for lo, hi, nm in SECT:
        if lo <= ln <= hi: name = nm; break
    if ln == 25 or ln == 26: name = 'rnd()'
    sec[name] += c
sec['libs/kernel'] = other
for k, v in sorted(sec.items(), key=lambda x: -x[1]):
    print(f'{k:12s} {100.0*v/tot:6.2f}%')
