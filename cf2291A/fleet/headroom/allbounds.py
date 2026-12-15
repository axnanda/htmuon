#!/usr/bin/env python3
"""Bounds for the 20 large v2 proxies (s1) vs achieved points at 4.6/8.8 s (and 300 s if present)."""
import csv, subprocess, collections, json, os
J = {('%02d' % r[0]): r[11] for r in json.load(open('../../probes/decoded.json'))}
ach = collections.defaultdict(dict); G = {}
for f, tag in [('r46.csv', '4.6'), ('r88.csv', '8.8'), ('r300.csv', '300')]:
    if not os.path.exists(f): continue
    for r in csv.reader(open(f)):
        if not r[0].startswith('p') or r[0].startswith('pa'): continue
        ach[r[0]].setdefault(tag, []).append(float(r[2]))
        if r[0] not in G or float(r[2]) > G[r[0]][0]: G[r[0]] = (float(r[2]), float(r[4]))
rows = []
for k in sorted(ach):
    out = subprocess.run(['python3', 'apbound.py', '../final100/inst_v2/%s.txt' % k, str(G[k][1])], capture_output=True, text=True).stdout.split()
    b0, b1 = float(out[2]), float(out[4]); a = ach[k]; m46 = sum(a['4.6']) / len(a['4.6']); m88 = sum(a['8.8']) / len(a['8.8']); b300 = max(a['300']) if '300' in a else None
    best = max(max(v) for v in a.values())
    rows.append((k[1:3], b0, b1, m46, m88, b300, best))
print('| test | bound B0 | bound B1 (inversion-charged) | g4/merge 4.6 s | 8.8 s | 300 s | B1 gap vs 4.6 s | B1 gap vs best | judge pts of B1 gap vs best |')
print('|---|---|---|---|---|---|---|---|---|')
for t, b0, b1, m46, m88, b300, best in rows:
    print('| %s | %.3f | %.3f | %.3f | %.3f | %s | %+.2f%% | %+.2f%% | %.2f |' % (t, b0, b1, m46, m88, '%.3f' % b300 if b300 else '-', 100 * (b1 / m46 - 1), 100 * (b1 / best - 1), (b1 / best - 1) * J[t]))
