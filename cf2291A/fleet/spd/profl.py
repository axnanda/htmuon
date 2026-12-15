#!/usr/bin/env python3
# per-line (outermost inline frame) attribution; usage: profl.py BIN DATA SRC LO HI
import sys, subprocess, collections, re
binary, data, src, lo, hi = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4]), int(sys.argv[5])
perf = '/usr/lib/linux-tools/6.8.0-155-generic/perf'
out = subprocess.run([perf, 'script', '-i', data, '-F', 'ip,dso'], capture_output=True, text=True).stdout
cnt = collections.Counter(); tot = 0
for line in out.splitlines():
    parts = line.split()
    if not parts: continue
    tot += 1
    if len(parts) >= 2 and binary.split('/')[-1] in parts[1]: cnt[parts[0]] += 1
addrs = list(cnt)
res = subprocess.run(['addr2line', '-a', '-i', '-e', binary] + ['0x' + a for a in addrs], capture_output=True, text=True).stdout
lineof = {}; cur = None; frames = []
def flush():
    if cur is None: return
    ln = -1
    for f in frames:
        m = re.match(r'.*' + re.escape(src) + r':(\d+)', f)
        if m: ln = int(m.group(1))
    lineof[cur] = ln
for l in res.splitlines():
    if l.startswith('0x'): flush(); cur = l[2:].lstrip('0'); frames = []
    else: frames.append(l)
flush()
per = collections.Counter()
for a, c in cnt.items():
    ln = lineof.get(a.lstrip('0'), -1)
    if lo <= ln <= hi: per[ln] += c
srcl = open(src).read().split('\n')
for ln, c in sorted(per.items()):
    if 100.0*c/tot >= 0.15: print(f'{ln:5d} {100.0*c/tot:6.2f}%  {srcl[ln-1][:110]}')
