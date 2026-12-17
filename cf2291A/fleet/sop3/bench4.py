#!/usr/bin/env python3
# bench4.py OUTTSV SEEDS ARM1 ARM2 ARM3 ARM4 ; ARM = "name:binary:ENV=V,ENV2=V2"  (4 arms run concurrently per job, cores rotated)
import sys, os, subprocess, glob, re, time, math
out=sys.argv[1]; seeds=[int(s) for s in sys.argv[2].split(',')]; arms=[]
for a in sys.argv[3:7]:
    nm,b,e=(a.split(':')+[''])[:3]; env={}
    for kv in e.split(','):
        if '=' in kv: k,v=kv.split('=',1); env[k]=v
    arms.append((nm,b,env))
insts=sorted(glob.glob('inst/*.txt'))
if os.environ.get('INSTS'): insts=[i for i in insts if any(t in i for t in os.environ['INSTS'].split())]
fo=open(out,'a'); k=0
import tempfile; TD=tempfile.mkdtemp(prefix='b4_',dir='.')
for sd in seeds:
  for f in insts:
    procs=[]
    for ai,(nm,b,env) in enumerate(arms):
        core=(ai+k)%4; e=dict(os.environ); e.update(env); e['SEED']=str(sd)
        op=os.path.join(TD,'bo_%d.txt'%ai)
        p=subprocess.Popen(['taskset','-c',str(core),b],stdin=open(f),stdout=open(op,'w'),stderr=subprocess.DEVNULL,env=e)
        procs.append((p,op,nm))
    k+=1
    for p,op,nm in procs:
        p.wait()
        r=subprocess.run(['./scorer',f,op],capture_output=True,text=True).stdout
        m=re.findall(r'points:\s*([0-9.eE+-]+)',r); pts=float(m[-1]) if m else 0.0
        fo.write('%s\t%d\t%s\t%.10f\n'%(os.path.basename(f),sd,nm,pts)); fo.flush()
