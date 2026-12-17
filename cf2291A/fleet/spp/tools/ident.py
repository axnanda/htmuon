#!/usr/bin/env python3
"""ident.py CAND_BIN [BASE_BIN] : tier-1 identity check.
Runs MAXIT=300000 SEED=37 and MAXIT=3000000 SEED=5 on every identity input (68 stand-ins, mid/small sets, samples),
4 workers pinned to cores 0..3, compares stdout md5 with the base (cached in ident_base.json keyed by base binary md5)."""
import os, sys, json, hashlib, glob, subprocess
from concurrent.futures import ThreadPoolExecutor
S = '/tmp/claude-0/s/624953554141/scratchpad'
cand = sys.argv[1]; base = sys.argv[2] if len(sys.argv) > 2 else S + '/bin/base'
insts = sorted(glob.glob(S + '/inst/*.txt')) + sorted(glob.glob(S + '/mid/*.txt')) + sorted(glob.glob(S + '/small/*.txt'))
settings = [('300000', '37'), ('3000000', '5')]
def md5f(p): return hashlib.md5(open(p, 'rb').read()).hexdigest()
def run(binp, inst, mx, sd, core):
    env = dict(os.environ, MAXIT=mx, SEED=sd)
    with open(inst, 'rb') as f:
        r = subprocess.run(['taskset', '-c', str(core), binp], stdin=f, capture_output=True, env=env)
    return hashlib.md5(r.stdout).hexdigest() + ('' if r.returncode == 0 else f'!rc{r.returncode}')
jobs = [(i, mx, sd) for i in insts for mx, sd in settings]
cache_p = S + '/ident_base.json'
cache = json.load(open(cache_p)) if os.path.exists(cache_p) else {}
bkey = md5f(base)
bc = cache.setdefault(bkey, {})
def work(args):
    k, (inst, mx, sd) = args
    core = k % 4
    key = f'{os.path.basename(inst)}|{mx}|{sd}'
    b = bc.get(key)
    if b is None: b = run(base, inst, mx, sd, core)
    c = run(cand, inst, mx, sd, core)
    return key, b, c
bad = []
with ThreadPoolExecutor(4) as ex:
    for key, b, c in ex.map(work, enumerate(jobs)):
        bc[key] = b
        if b != c: bad.append(key)
json.dump(cache, open(cache_p, 'w'))
print(f'identity: {len(jobs) - len(bad)}/{len(jobs)} identical' + ('' if not bad else '  MISMATCH: ' + ' '.join(bad)))
sys.exit(1 if bad else 0)
