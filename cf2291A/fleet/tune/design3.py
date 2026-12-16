#!/usr/bin/env python3
"""Foldover random-balance design on sol_merge v5 (v5knob2) around a per-class center, on the proxy v2.1 tuning instances.
usage: design3.py NAME TL UNITS_PER_INSTANCE SEED0 CENTER.json STEP @ACTIVE.json [rng] [instdir=proxy21t/inst]
Same conventions as design2.py; knob table = knobs5 (g4 knobs + GBS, LAM0, LAMP, THB)."""
import sys, os, json, glob, random
from knobs5 import NAMES5, env_for5
from knobs5m import env_for5m
from analyze import CLASS
H = os.path.dirname(os.path.abspath(__file__))
name, tl, m, seed0, cf, step, spec = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4]), sys.argv[5], float(sys.argv[6]), sys.argv[7]
rs = int(sys.argv[8]) if len(sys.argv) > 8 else 901
idir = sys.argv[9] if len(sys.argv) > 9 else H + '/proxy21t/inst'
actc = json.load(open(spec[1:])); center = json.load(open(cf))
classes = list(actc)
act = sorted(set(k for c in classes for k in actc[c])); assert all(k in NAMES5 for k in act), act
rng = random.Random(rs)
files = sorted(f for f in glob.glob(idir + '/*.txt') if CLASS.get(os.path.basename(f)[1:3]) in classes)
units = [f for rep in range(m) for f in files]; U = len(units)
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
            for k in actc[c]: xs[k] = xs.get(k, 0) + sign * step * z[k]
            env = (env_for5m if c == 'mid' else env_for5)(xs); env['TL'] = tl; env['SEED'] = sd
            fo.write(json.dumps({'id': f'{name}_{u}_{"p" if sign > 0 else "m"}', 'bin': H + '/v5knob2', 'inst': f, 'env': env}) + '\n')
json.dump(design, open(f'{H}/jobs/{name}.design.json', 'w'))
print(name, 'units', U, 'runs', 2 * U, 'active', len(act), 'files', len(files))
