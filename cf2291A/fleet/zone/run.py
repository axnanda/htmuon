#!/usr/bin/env python3
"""run.py JOBS.txt OUT.tsv [P]: each JOBS line = 'arm<TAB>binary<TAB>ENV=V ENV2=V2<TAB>instance<TAB>seed'.
Runs P jobs at a time (default 3), scores with ../../scorer, appends 'arm inst seed points valid cpu' to OUT.tsv.
Arms of one (inst,seed) are interleaved by the caller's job order."""
import sys, os, subprocess, time
from concurrent.futures import ThreadPoolExecutor
D=os.path.dirname(os.path.abspath(__file__)); SC=os.path.join(D,'../../scorer')
jobs=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
out=sys.argv[2]; P=int(sys.argv[3]) if len(sys.argv)>3 else 3
tmp=os.path.join(os.environ.get('TMPD','/tmp/claude-0/s/585755774116/scratchpad'),'runpy'); os.makedirs(tmp,exist_ok=True)
def one(k):
    arm,binp,envs,inst,seed=jobs[k]
    env=dict(os.environ); env['SEED']=seed
    for kv in envs.split():
        a,b=kv.split('=',1); env[a]=b
    of=os.path.join(tmp,f'j{os.getpid()}_{k}.out')
    t0=time.time(); r0=os.times()
    with open(inst) as fi, open(of,'w') as fo:
        p=subprocess.run([binp],stdin=fi,stdout=fo,stderr=subprocess.DEVNULL,env=env)
    r1=os.times(); cpu=(r1.children_user+r1.children_system)-(r0.children_user+r0.children_system)
    s=subprocess.run([SC,inst,of],capture_output=True,text=True).stdout
    pts=0.0; valid='no'
    for line in s.splitlines():
        if line.startswith('points:'): pts=float(line.split()[1])
        if line.startswith('valid:'): valid=line.split()[1]
    os.remove(of)
    return f"{arm}\t{os.path.basename(inst)}\t{seed}\t{pts:.10f}\t{valid}\t{time.time()-t0:.2f}\n"
with ThreadPoolExecutor(P) as ex, open(out,'a') as fo:
    for res in ex.map(one,range(len(jobs))):
        fo.write(res); fo.flush()
