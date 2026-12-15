#!/usr/bin/env python3
# perf attribution by the INNERMOST frame inside SRC (inlined kernels count as kernels); usage: profi.py BIN DATA SRC
import sys, subprocess, collections, re
binary, data, src = sys.argv[1:4]
perf = '/usr/lib/linux-tools/6.8.0-155-generic/perf'
out = subprocess.run([perf, 'script', '-i', data, '-F', 'ip,dso'], capture_output=True, text=True).stdout
cnt = collections.Counter(); tot = 0
for line in out.splitlines():
    p = line.split()
    if not p: continue
    tot += 1
    if len(p) >= 2 and binary.split('/')[-1] in p[1]: cnt[p[0]] += 1
addrs = list(cnt)
res = subprocess.run(['addr2line', '-a', '-i', '-f', '-C', '-e', binary] + ['0x' + a for a in addrs], capture_output=True, text=True).stdout
info = {}; cur = None; fr = []
def flush():
    if cur is None: return
    fn, ln = '?', -1
    # frames come as (function, file:line) pairs, innermost first
    for k in range(0, len(fr) - 1, 2):
        m = re.match(r'.*' + re.escape(src) + r':(\d+)', fr[k + 1])
        if m: fn, ln = fr[k], int(m.group(1)); break
    info[cur] = (fn, ln)
for l in res.splitlines():
    if l.startswith('0x'): flush(); cur = l[2:].lstrip('0'); fr = []
    else: fr.append(l)
flush()
byfn = collections.Counter(); byln = collections.Counter()
for a, c in cnt.items():
    fn, ln = info.get(a.lstrip('0'), ('?', -1))
    byfn[fn.split('(')[0][:40]] += c; byln[ln] += c
for k, v in byfn.most_common(14): print(f'{100.0*v/tot:6.2f}%  {k}')
srcl = open(src).read().split('\n')
print('--- top lines')
for ln, v in byln.most_common(25):
    if ln > 0: print(f'{100.0*v/tot:6.2f}% {ln:5d} {srcl[ln-1][:120]}')
