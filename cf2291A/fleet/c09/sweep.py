#!/usr/bin/env python3
"""sweep.py OUT.tsv INSTGLOB SEEDS ARM1 ARM2 ARM3 ARM4
ARM = name:binary[:ENV=VAL,ENV=VAL...]   (binary relative names resolved in ../bin)
Each job (instance, seed) runs the 4 arms at once, one per core, arm->core rotated per job.
Rows: arm inst seed pts cost budget gain risk user wall rc"""
import os, sys, subprocess, time, re, glob
out=sys.argv[1]; insts=sorted(glob.glob(sys.argv[2])); seeds=[int(s) for s in sys.argv[3].split(',')]
D=os.path.dirname(os.path.abspath(__file__)); BIN=os.path.join(D,'..','bin'); SC=os.path.join(BIN,'scorer')
arms=[]
for a in sys.argv[4:]:
    parts=a.split(':'); name=parts[0]; b=parts[1]; env={}
    if len(parts)>2 and parts[2]:
        for kv in parts[2].split(','): k,v=kv.split('=',1); env[k]=v
    arms.append((name,b if os.path.isabs(b) else os.path.join(BIN,b),env))
assert len(arms)<=4
OD=os.path.join(os.path.dirname(os.path.abspath(out)),'outs_'+os.path.basename(out)); os.makedirs(OD,exist_ok=True)
cores=sorted(os.sched_getaffinity(0))[:4]
def score(inst,op):
    r=subprocess.run([SC,inst,op],capture_output=True,text=True).stdout
    g=lambda k:(re.findall(k+r':\s*([0-9.eE+-]+)',r) or ['0'])[-1]
    m=re.findall(r'cost:\s*(\d+)\s*/\s*(\d+)',r); c,b=(m[-1] if m else ('0','1'))
    return float(g('points')),int(c),int(b),float(g('gain')),float(g('risk'))
jobs=[(f,s) for s in seeds for f in insts]
k=0
for inst,seed in jobs:
    procs=[]
    for i,(name,binp,env) in enumerate(arms):
        core=cores[(i+k)%len(cores)]
        e=dict(os.environ); e.pop('TL',None); e.pop('MAXIT',None); e.update(env); e['SEED']=str(seed)
        op=os.path.join(OD,'%s_%s_%d.out'%(name,os.path.basename(inst)[:-4],seed))
        fi=open(inst,'rb'); fo=open(op,'wb')
        p=subprocess.Popen([binp],stdin=fi,stdout=fo,stderr=subprocess.DEVNULL,env=e,preexec_fn=(lambda c=core:os.sched_setaffinity(0,{c})))
        procs.append((p,fi,fo,op,time.time(),name))
    rows=[]
    for p,fi,fo,op,t0,name in procs:
        _,st,ru=os.wait4(p.pid,0); wall=time.time()-t0; fi.close(); fo.close()
        rc=os.waitstatus_to_exitcode(st)
        pts,c,b,gn,rk=score(inst,op) if rc==0 else (0,0,1,0,0)
        rows.append([name,os.path.basename(inst)[:-4],seed,pts,c,b,gn,rk,'%.3f'%ru.ru_utime,'%.3f'%wall,rc])
    with open(out,'a') as f:
        for r in rows: f.write('\t'.join(map(str,r))+'\n')
    k+=1
