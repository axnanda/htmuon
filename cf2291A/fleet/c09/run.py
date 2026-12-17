#!/usr/bin/env python3
"""run.py JOBFILE OUTTSV [P=4]
JOBFILE lines: tag binary instance seed [ENV=VAL ...]
Runs P jobs at a time, each pinned to its own core; appends rows to OUTTSV:
tag inst seed env pts cost budget gain risk user wall rc"""
import os, sys, subprocess, time, re, threading, queue
jobs=[l.split() for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
out=sys.argv[2]; P=int(sys.argv[3]) if len(sys.argv)>3 else 4
SC=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','bin','scorer')
OD=os.path.join(os.path.dirname(os.path.abspath(out)),'outs'); os.makedirs(OD,exist_ok=True)
q=queue.Queue()
for j in jobs: q.put(j)
lock=threading.Lock()
def score(inst,op):
    r=subprocess.run([SC,inst,op],capture_output=True,text=True).stdout
    g=lambda k:(re.findall(k+r':\s*([0-9.eE+-]+)',r) or ['0'])[-1]
    m=re.findall(r'cost:\s*(\d+)\s*/\s*(\d+)',r)
    c,b=(m[-1] if m else ('0','1'))
    return float(g('points')),int(c),int(b),float(g('gain')),float(g('risk'))
def worker(core):
    while True:
        try: j=q.get_nowait()
        except queue.Empty: return
        tag,binp,inst,seed=j[:4]; envs=j[4:]
        e=dict(os.environ); e.pop('TL',None); e.pop('MAXIT',None)
        for kv in envs: k,v=kv.split('=',1); e[k]=v
        e['SEED']=seed
        op=os.path.join(OD,'%s_%s_%s_%s.out'%(tag,os.path.basename(inst)[:-4],seed,'_'.join(envs).replace('=','')))
        t0=time.time()
        with open(inst,'rb') as fi, open(op,'wb') as fo:
            p=subprocess.Popen([binp],stdin=fi,stdout=fo,stderr=subprocess.DEVNULL,env=e,preexec_fn=lambda:os.sched_setaffinity(0,{core}))
            _,st,ru=os.wait4(p.pid,0)
        wall=time.time()-t0; rc=os.waitstatus_to_exitcode(st)
        pts,c,b,gn,rk=score(inst,op) if rc==0 else (0,0,1,0,0)
        with lock:
            with open(out,'a') as f:
                f.write('\t'.join(map(str,[tag,os.path.basename(inst)[:-4],seed,'_'.join(envs) or '-',pts,c,b,gn,rk,'%.3f'%ru.ru_utime,'%.3f'%wall,rc]))+'\n')
cores=sorted(os.sched_getaffinity(0))[:P]
ts=[threading.Thread(target=worker,args=(c,)) for c in cores]
for t in ts: t.start()
for t in ts: t.join()
