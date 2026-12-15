#!/usr/bin/env python3
"""Drop results of disturbed runs (wall > TL+0.25 s) so that run.py redoes them. usage: clean.py RESULTS JOBS"""
import sys, json
res, jobs = sys.argv[1], sys.argv[2]
tl = {}
for l in open(jobs):
    j = json.loads(l); tl[j['id']] = float(j['env'].get('TL', 4.6))
keep = []; drop = 0
for l in open(res):
    d = json.loads(l)
    if d['id'] in tl and d['wall'] > tl[d['id']] + 0.25: drop += 1; continue
    keep.append(l)
open(res, 'w').writelines(keep); print('dropped', drop)
