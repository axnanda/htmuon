#!/usr/bin/env python3
"""b6sum.py RUNDIR : BRIEF 6 step 1 summary from sol_b6 stderr (HIST=1 VERB=1): share of accepted moves by |dF|/T per
el decile and the controller's distance to its clamps (T/thi, T/tlo)."""
import os, re, sys, collections
rd = sys.argv[1]
H = collections.defaultdict(lambda: [[0] * 9 for _ in range(10)]); C = collections.defaultdict(list); nr = collections.Counter()
for f in sorted(os.listdir(rd)):
    if not f.endswith('.err'): continue
    tl = re.match(r'b6tl([\d.]+)_', f).group(1); nr[tl] += 1
    for l in open(f'{rd}/{f}'):
        m = re.match(r'HIST d=(\d) n=(\d+) (.*)', l)
        if m:
            d = int(m.group(1)); n = int(m.group(2)); fr = list(map(float, m.group(3).split()))
            for b in range(9): H[tl][d][b] += fr[b] * n
        m = re.match(r'CLAMP el=([\d.]+) T/base=([\d.]+) thi/base=([\d.]+) tlo/base=([\d.]+)', l)
        if m: C[(tl, round(float(m.group(1)), 2))].append(tuple(map(float, m.groups()[1:])))
edges = ['<.05', '<.1', '<.2', '<.5', '<1', '<2', '<4', '<8', '>=8']
for tl in sorted(H):
    print(f'TL {tl} ({nr[tl]} runs): share of accepted moves by |dF|/T ({" ".join(edges)}) | <0.2T | <0.5T')
    for d in range(10):
        row = H[tl][d]; t = sum(row)
        print(f'  el {d/10:.1f}-{(d+1)/10:.1f} acc/run={t/nr[tl]:7.0f} ' + ' '.join(f'{x/t:.3f}' for x in row) + f' | {sum(row[:3])/t:.3f} | {sum(row[:4])/t:.3f}')
    print('  el    T/base  thi/base  tlo/base  T/thi  T/tlo')
    for el in [0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.85, 0.9, 0.95]:
        v = C.get((tl, el))
        if v:
            T = sum(x[0] for x in v) / len(v); th = sum(x[1] for x in v) / len(v); tlo = sum(x[2] for x in v) / len(v)
            print(f'  {el:.2f}  {T:.3f}   {th:.3f}    {tlo:.4f}    {T/th:.2f}  {T/tlo:5.1f}')
