#!/usr/bin/env python3
"""screen.py TAG 'arm1:K=V,K=V' 'arm2:...' ... -- INST... [-s SEEDS] [-b BIN] [-t TL]
Runs every (instance, seed) job with all arms (<=4) at the same time, one per core, arm->core rotated per job:
core=(i+k+k//nfiles)%4 for arm i, job k. Then prints paired gain 100*(F_arm-F_arm0) per family with se (arm0 = first arm).
Each arm may set BIN=path to use another binary. Outputs: out/screen/TAG/ARM/INST_kSEED.out; log TAG.log"""
import sys,os,subprocess,time,threading,numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from ana import load,readorder,evaluate,valid
a=sys.argv[1:]; tag=a[0]; i=a.index('--'); arms=a[1:i]; rest=a[i+1:]
seeds=[1,2]; binp='bin/v1'; tl='4.75'; insts=[]
j=0
while j<len(rest):
    if rest[j]=='-s': seeds=[int(x) for x in rest[j+1].split(',')]; j+=2
    elif rest[j]=='-b': binp=rest[j+1]; j+=2
    elif rest[j]=='-t': tl=rest[j+1]; j+=2
    else: insts.append(rest[j]); j+=1
armd=[]
for s in arms:
    nm,_,kv=s.partition(':'); env={}
    for x in kv.split(','):
        if x: k,v=x.split('=',1); env[k]=v
    armd.append((nm,env))
assert len(armd)<=4
od=f'out/screen/{tag}'
for nm,_ in armd: os.makedirs(f'{od}/{nm}',exist_ok=True)
jobs=[(inst,sd) for sd in seeds for inst in insts]
nf=len(insts)
def runone(nm,env,inst,sd,core):
    out=f'{od}/{nm}/{os.path.basename(inst)[:-4]}_k{sd}.out'
    if os.path.exists(out) and os.path.getsize(out)>0: return
    e=dict(os.environ); e['TL']=tl; e['SEED']=str(sd); b=env.get('BIN',binp)
    for k,v in env.items():
        if k!='BIN': e[k]=v
    t0=time.time()
    with open(inst) as fi, open(out+'.tmp','w') as fo:
        p=subprocess.Popen(['taskset','-c',str(core),b],stdin=fi,stdout=fo,env=e)
        _,st,ru=os.wait4(p.pid,0)
    os.rename(out+'.tmp',out)
    with open(f'{od}.log','a') as f: f.write(f'{nm} {inst} {sd} {ru.ru_utime:.3f} {os.waitstatus_to_exitcode(st)} {time.time()-t0:.2f} core{core}\n')
for k,(inst,sd) in enumerate(jobs):
    th=[]
    for ai,(nm,env) in enumerate(armd):
        core=(ai+k+k//nf)%4
        t=threading.Thread(target=runone,args=(nm,env,inst,sd,core)); t.start(); th.append(t)
    for t in th: t.join()
# evaluate
res={}
for inst,sd in jobs:
    I=load(inst); fam=os.path.basename(inst)[:3]
    F=[]
    for nm,_ in armd:
        o=readorder(f'{od}/{nm}/{os.path.basename(inst)[:-4]}_k{sd}.out')
        if not valid(I,o): print('INVALID',nm,inst,sd); F.append(-1e9)
        else: F.append(evaluate(I,o)['F'])
    res.setdefault(fam,[]).append(F)
allr=[]
for fam,rows in sorted(res.items()):
    r=np.array(rows); allr+=rows
    print(f'{tag} {fam} n={len(r)}: '+'  '.join(f'{armd[i][0]} {100*np.mean(r[:,i]-r[:,0]):+.3f}±{100*np.std(r[:,i]-r[:,0],ddof=1)/np.sqrt(len(r)):.3f}' for i in range(1,len(armd))))
r=np.array(allr)
print(f'{tag} ALL n={len(r)}: '+'  '.join(f'{armd[i][0]} {100*np.mean(r[:,i]-r[:,0]):+.3f}±{100*np.std(r[:,i]-r[:,0],ddof=1)/np.sqrt(len(r)):.3f}' for i in range(1,len(armd))))
