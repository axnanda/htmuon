#!/usr/bin/env python3
# cgdiff.py A.out B.out NAME_A NAME_B : per-source-line Ir difference between two callgrind runs of near-identical sources
import subprocess, re, collections, sys
def perline(f, name):
    out = subprocess.run(['callgrind_annotate', '--auto=yes', '--show-percs=no', '--context=0', f], capture_output=True, text=True).stdout
    res = collections.Counter(); cur = None
    for l in out.split('\n'):
        m = re.match(r'^-- Auto-annotated source: (.*)$', l)
        if m: cur = m.group(1).strip(); continue
        if cur is None: continue
        m = re.match(r'^\s*([0-9,]+|\.)\s+(.*)$', l)
        if m and m.group(1) != '.' and not m.group(2).strip().startswith('=>'):
            res[(cur.replace(name, 'X'), m.group(2).strip()[:200])] += int(m.group(1).replace(',', ''))
    return res
a, b = perline(sys.argv[1], sys.argv[3]), perline(sys.argv[2], sys.argv[4])
print('A total (self, annotated)', sum(a.values()), 'B', sum(b.values()), 'diff', sum(b.values()) - sum(a.values()))
keys = set(a) | set(b)
d = sorted(((b.get(k, 0) - a.get(k, 0), k) for k in keys), key=lambda x: -abs(x[0]))
for x, k in d[:int(sys.argv[5]) if len(sys.argv) > 5 else 25]:
    print('%+11d  A %11d  B %11d  %s: %s' % (x, a.get(k, 0), b.get(k, 0), k[0].split('/')[-1], k[1][:120]))
