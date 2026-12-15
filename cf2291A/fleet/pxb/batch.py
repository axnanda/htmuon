#!/usr/bin/env python3
"""batch.py SPECFILE [seeds] : each line of SPECFILE: NAME N M full rho kappa [key=val ...]
Generates instances (cached in $G), runs $BIN (default sol_g4) with $P procs (default 4), env TL passes through,
prints per-model mean pts, C/B, S/e, R/e (and per-seed if VERB)."""
import sys, os, subprocess, itertools
from concurrent.futures import ThreadPoolExecutor
D=os.path.dirname(os.path.abspath(__file__)); H=os.path.abspath(D+'/../..')
G=os.environ.get('G','/tmp/claude-0/s/887862325672/scratchpad/g'); os.makedirs(G,exist_ok=True)
BIN=os.path.abspath(os.environ.get('BIN',H+'/sol_g4')); P=int(os.environ.get('P','4'))
TAG=os.environ.get('OUTTAG',os.path.basename(BIN)+'_'+os.environ.get('TL','d')+'_'+os.environ.get('SEED','0'))
seeds=(sys.argv[2] if len(sys.argv)>2 else '1 2').split()
specs=[l.split() for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
jobs=[]
for sp in specs:
    for s in seeds:
        f=f'{G}/{sp[0]}_s{s}.txt'; jobs.append((sp,s,f))
def gen(j):
    sp,s,f=j
    if not os.path.exists(f):
        r=subprocess.run(['python3',os.environ.get('GEN',D+'/gen4.py'),f]+sp[1:]+[f'seed={s}'],capture_output=True,text=True)
        open(f[:-4]+'.gen','w').write(r.stdout+r.stderr)
with ThreadPoolExecutor(4) as ex: list(ex.map(gen,jobs))
od=f'{G}/out_{TAG}'; os.makedirs(od,exist_ok=True)
def run(j):
    sp,s,f=j; o=f'{od}/{os.path.basename(f)[:-4]}.out'
    with open(f) as fi, open(o,'w') as fo: subprocess.run([BIN],stdin=fi,stdout=fo,stderr=subprocess.DEVNULL)
    r=subprocess.run([H+'/scorer',f,o],capture_output=True,text=True).stdout
    d={}
    for line in r.splitlines():
        k,_,v=line.partition(':'); d[k.strip()]=v.strip()
    n=int(open(f).readline().split()[0])
    if d.get('valid')!='yes': return (0,0,0,0)
    c,b=d['cost'].split(' / ')
    return (float(d['points']),int(c)/int(b),float(d['gain'])/(n-1),float(d['risk'])/(n-1))
with ThreadPoolExecutor(P) as ex: res=list(ex.map(run,jobs))
k=0
for sp in specs:
    rs=res[k:k+len(seeds)]; k+=len(seeds)
    m=[sum(x[i] for x in rs)/len(rs) for i in range(4)]
    extra=' '.join(sp[1:])
    print(f'{sp[0]:28s} pts {m[0]:7.3f} C/B {m[1]:.4f} S/e {m[2]:6.2f} R/e {m[3]:.4f}  ['+' '.join(f'{x[0]:.2f}' for x in rs)+']',flush=True)
