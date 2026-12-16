#!/usr/bin/env python3
"""Sparse trap statistics from runs/traps: per N and effort k, trap rate (run below the exact optimum), mean gap, share of
instances where the best of the 4 k=3000 seeds is still trapped; per N, for trapped runs, the share escapable by each move type
(some improving move of that type followed by insertion/swap descent reaches the optimum) and the share with any improving move.
usage: trapstat.py [runs/traps]"""
import sys, os, collections, re
D = sys.argv[1] if len(sys.argv) > 1 else 'runs/traps'
rows = [l.strip().split(',') for l in open(os.path.join(D, 'traps.csv')) if l.count(',') == 6]
by = collections.defaultdict(list); best4 = collections.defaultdict(lambda: collections.defaultdict(list))
for N, i, k, s, p, opt, gap in rows:
    by[(int(N), int(k))].append(float(gap))
    if k == '3000': best4[int(N)][i].append(float(gap))
print('N     k      runs  trap-rate  mean-gap%  mean-gap-trapped%  max%   | inst trapped in all 4 k=3000 seeds')
for key in sorted(by):
    g = by[key]; t = [x for x in g if x > 1e-7]
    extra = ''
    if key[1] == 3000:
        b = best4[key[0]]; allt = sum(1 for v in b.values() if min(v) > 1e-7); extra = '%d/%d (best-of-4 mean gap %.3f%%)' % (allt, len(b), sum(min(v) for v in b.values()) / len(b))
    print('%-5d %-6d %4d   %6.1f%%   %7.3f    %9.3f        %6.2f  | %s' % (key[0], key[1], len(g), 100 * len(t) / len(g), sum(g) / len(g), sum(t) / len(t) if t else 0, max(g), extra))
cls = collections.defaultdict(list)
if os.path.exists(os.path.join(D, 'trapclass.txt')):
    for l in open(os.path.join(D, 'trapclass.txt')):
        t = l.split(); N, k = int(t[0]), int(t[2]); d = {}
        for kv in t[4:]:
            if '=' not in kv: continue
            a, b = kv.split('=', 1); d[a] = b
        cls[N].append(d)
types = ['INS', 'SWP', 'SEG', 'SEGR', 'REV', 'BX', 'PP', 'ROT3', 'INS2', 'WIN6', 'WIN8', 'WIN10', 'WIN12', 'WIN14', 'WIN16', 'WIN6it', 'WIN8it', 'WIN10it', 'WIN12it', 'WIN14it', 'WIN16it']
print('\ntrapped runs: share with an improving move / share escaping to the optimum, by move type')
for N in sorted(cls):
    L = cls[N]; out = []
    for ty in types:
        v = [d[ty].split('/') for d in L if ty in d]
        if not v: continue
        imp = sum(1 for x in v if int(x[0]) > 0); esc = sum(1 for x in v if len(x) > 2 and x[2] == '1')
        out.append('%s %d/%d' % (ty, imp, esc))
    pd = [int(d['posdiff']) for d in L if 'posdiff' in d]; ed = [int(d['edgediff']) for d in L if 'edgediff' in d]; ru = [int(d['ruin']) for d in L if 'ruin' in d]
    print('N=%d trapped=%d  mean posdiff %.1f edgediff %.1f ruin(n-LCS) %.1f [min %s max %s] | %s' % (N, len(L), sum(pd) / max(1, len(pd)), sum(ed) / max(1, len(ed)), sum(ru) / max(1, len(ru)), min(ru) if ru else '-', max(ru) if ru else '-', '  '.join(out)))
