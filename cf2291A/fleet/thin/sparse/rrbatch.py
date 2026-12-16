#!/usr/bin/env python3
# rrbatch.py MODE OUT : rr (exact ruin-and-recreate) MODE on every stalled order of opt's trap set, 4 in parallel
import sys, glob, os, subprocess
from concurrent.futures import ThreadPoolExecutor
S = '/tmp/claude-0/s/985769807510/scratchpad'; T = f'{S}/cf2291A/fleet/opt/sparse_traps/set'
mode, out = sys.argv[1], sys.argv[2]
jobs = sorted(glob.glob(f'{T}/*.stalled_*.txt'))
def run(f):
    b = os.path.basename(f)[:-4]; i = b.split('.stalled')[0]
    r = subprocess.run([f'{S}/rr', f'{T}/{i}.txt', f, f'{T}/{i}.opt.txt', mode], capture_output=True, text=True).stdout.strip()
    return f'{b} {r}'
with ThreadPoolExecutor(4) as ex: res = list(ex.map(run, jobs))
open(out, 'w').write('\n'.join(res) + '\n')
ok = [r for r in res if ' tries -1 ' not in r and 'tries' in r]; tr = sorted(int(r.split(' tries ')[1].split()[0]) for r in ok)
print(f'{mode}: reached optimum {len(ok)}/{len(res)}; tries median {tr[len(tr)//2] if tr else -1} max {tr[-1] if tr else -1}')
