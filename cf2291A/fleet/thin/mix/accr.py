#!/usr/bin/env python3
# accr.py RESULTS.jsonl tag-substring... : acceptance per iteration of B relative to A in each schedule eighth (pooled pairs),
# i.e. how much the controller's targets would have to move to keep B on A's temperature trajectory
import sys, json, collections
rs = [json.loads(l) for l in open(sys.argv[1]) if l.strip()]
for flt in sys.argv[2:]:
    for cls, tests in (('loose', {'01','02','06','10','11','13','14','15','19','23'}), ('mid', {'03','04','08','16','17','21'})):
        iA = [0]*8; aA = [0]*8; iB = [0]*8; aB = [0]*8; n = 0
        for d in rs:
            if flt not in d['tag'] or not d.get('bA') or not d.get('bB'): continue
            if d['file'].split('/')[-1][1:3] not in tests: continue
            n += 1
            for k in range(8): iA[k] += d['bA'][k]; aA[k] += d['bA'][8+k]; iB[k] += d['bB'][k]; aB[k] += d['bB'][8+k]
        if n: print(f"{flt:28s} {cls:5s} n={n:3d} accB/accA per it by eighth: " + ' '.join(f"{(aB[k]/max(1,iB[k]))/max(1e-12,aA[k]/max(1,iA[k])):.3f}" for k in range(8)))
