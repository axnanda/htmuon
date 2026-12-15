#!/usr/bin/env python3
"""Screening design: foldover pairs of random-balance 5-level configurations.
usage: design.py NAME TL UNITS_PER_INSTANCE SEED0 [bin] [rng_seed] [unit_offset]
Each unit = (training instance, run seed, level vector x in {-2..2}^K); runs x and -x with the same SEED (common random numbers).
Levels of every knob are balanced over the units (shuffled balanced lists), so knob columns are nearly orthogonal.
Writes jobs/NAME.jsonl and jobs/NAME.design.json (unit -> instance, seed, x).
"""
import sys, os, json, glob, random
from knobs import KNOBS, NAMES, env_for
H = os.path.dirname(os.path.abspath(__file__))
name, tl, m, seed0 = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4])
binp = sys.argv[5] if len(sys.argv) > 5 else H + '/sol_knob'
rs = int(sys.argv[6]) if len(sys.argv) > 6 else 12345
off = int(sys.argv[7]) if len(sys.argv) > 7 else 0
rng = random.Random(rs)
train = sorted(f for f in glob.glob(H + '/inst/*.txt') if int(f.split('_s')[1][:-4]) < 20)
units = []
for rep in range(m):
    for f in train:
        units.append(f)
U = len(units)
# balanced levels per knob
cols = {}
for k in NAMES:
    lv = [(-2, -1, 0, 1, 2)[i % 5] for i in range(U)]
    rng.shuffle(lv); cols[k] = lv
# instance order: interleave so that partial results are already balanced
order = list(range(U))
design = []
with open(f'{H}/jobs/{name}.jsonl', 'w') as fo:
    for u in order:
        f = units[u]; b = os.path.basename(f)[:-4]
        x = {k: cols[k][u] for k in NAMES}
        sd = seed0 + u
        design.append({'unit': u + off, 'inst': b, 'seed': sd, 'x': x})
        for sign in (1, -1):
            xs = {k: sign * v for k, v in x.items()}
            env = env_for(xs); env['TL'] = tl; env['SEED'] = sd
            fo.write(json.dumps({'id': f'{name}_{u + off}_{"p" if sign > 0 else "m"}', 'bin': binp, 'inst': f, 'env': env}) + '\n')
json.dump(design, open(f'{H}/jobs/{name}.design.json', 'w'))
print(name, 'units', U, 'runs', 2 * U)
