#!/usr/bin/env python3
"""Foldover random-balance design around a per-class center.
usage: design2.py NAME TL UNITS_PER_INSTANCE SEED0 CENTER.json STEP [knobs=all|k1,k2,..|@ACTIVE.json] [rng] [classes=ld,mid,ls]
@ACTIVE.json = {class: [knobs]} (per-class active sets; a class missing there is not run)
CENTER.json: {"ld": {knob: x}, "ls": {...}, "mid": {...}}  (x in screening level units, may be fractional)
Run u uses x = center[class] + STEP*z and x = center[class] - STEP*z, z in {-2..2} balanced; knobs not listed stay at center.
"""
import sys, os, json, glob, random
from knobs import KNOBS, NAMES, env_for
from analyze import CLASS
H = os.path.dirname(os.path.abspath(__file__))
name, tl, m, seed0, cf, step = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4]), sys.argv[5], float(sys.argv[6])
spec = sys.argv[7] if len(sys.argv) > 7 else 'all'
rs = int(sys.argv[8]) if len(sys.argv) > 8 else 777
classes = sys.argv[9].split(',') if len(sys.argv) > 9 else ['ld', 'mid', 'ls']
if spec.startswith('@'): actc = json.load(open(spec[1:]))
else: actc = {c: (NAMES if spec == 'all' else spec.split(',')) for c in classes}
classes = [c for c in classes if c in actc]
act = sorted(set(k for c in classes for k in actc[c]))
rng = random.Random(rs)
center = json.load(open(cf))
train = sorted(f for f in glob.glob(H + '/inst/*.txt') if int(f.split('_s')[1][:-4]) < 20 and CLASS[os.path.basename(f)[1:3]] in classes)
units = [f for rep in range(m) for f in train]
U = len(units)
cols = {}
for k in act:
    lv = [(-2, -1, 0, 1, 2)[i % 5] for i in range(U)]; rng.shuffle(lv); cols[k] = lv
design = []
with open(f'{H}/jobs/{name}.jsonl', 'w') as fo:
    for u in range(U):
        f = units[u]; b = os.path.basename(f)[:-4]; c = CLASS[b[1:3]]
        z = {k: (cols[k][u] if k in actc[c] else 0) for k in act}
        sd = seed0 + u
        design.append({'unit': u, 'inst': b, 'seed': sd, 'x': z})
        for sign in (1, -1):
            xs = dict(center.get(c, {}))
            for k in actc[c]:
                xs[k] = xs.get(k, 0) + sign * step * z[k]
            env = env_for(xs); env['TL'] = tl; env['SEED'] = sd
            fo.write(json.dumps({'id': f'{name}_{u}_{"p" if sign > 0 else "m"}', 'bin': H + '/sol_knob', 'inst': f, 'env': env}) + '\n')
json.dump(design, open(f'{H}/jobs/{name}.design.json', 'w'))
print(name, 'units', U, 'runs', 2 * U, 'active', len(act))
