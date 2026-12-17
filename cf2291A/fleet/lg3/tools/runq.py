#!/usr/bin/env python3
"""runq.py JOBFILE [NCORES]: run jobs 'tag bin inst out TL SEED [extra env k=v ...]' one per core (taskset), log CPU time.
Appends 'tag inst out tl seed user sys rc wall' to JOBFILE.log. Skips jobs whose out file already exists and is non-empty."""
import sys, os, subprocess, time, resource, threading, queue
jobfile=sys.argv[1]; ncores=int(sys.argv[2]) if len(sys.argv)>2 else 4
jobs=[l.split() for l in open(jobfile) if l.strip() and not l.startswith('#')]
q=queue.Queue()
for j in jobs: q.put(j)
lock=threading.Lock()
def worker(core):
    while True:
        try: j=q.get_nowait()
        except queue.Empty: return
        tag,binp,inst,out,tl,seed=j[:6]; extra=j[6:]
        if os.path.exists(out) and os.path.getsize(out)>0: continue
        env=dict(os.environ); env['TL']=tl; env['SEED']=seed
        for kv in extra:
            k,v=kv.split('=',1); env[k]=v
        t0=time.time()
        with open(inst) as fi, open(out+'.tmp','w') as fo:
            p=subprocess.Popen(['taskset','-c',str(core),binp],stdin=fi,stdout=fo,env=env)
            _,status,ru=os.wait4(p.pid,0)
        rc=os.waitstatus_to_exitcode(status); wall=time.time()-t0
        os.rename(out+'.tmp',out)
        with lock:
            with open(jobfile+'.log','a') as f:
                f.write(f"{tag} {inst} {out} {tl} {seed} {ru.ru_utime:.3f} {ru.ru_stime:.3f} {rc} {wall:.2f} core{core}\n")
ths=[threading.Thread(target=worker,args=(c,)) for c in range(ncores)]
for t in ths: t.start()
for t in ths: t.join()
