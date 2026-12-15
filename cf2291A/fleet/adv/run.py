#!/usr/bin/env python3
# Run solver jobs with at most NCORE concurrent processes, each pinned to its own core; score with ../../scorer.
# job file lines: tag<TAB>binary<TAB>instance<TAB>ENV=V ENV2=V2 ...   -> prints tag inst points stderr-last-line (TSV)
import sys, os, subprocess, threading, queue, re
ROOT=os.path.dirname(os.path.abspath(__file__)); TOP=os.path.abspath(os.path.join(ROOT,'..','..'))
jobs=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
outdir=sys.argv[2]; os.makedirs(outdir,exist_ok=True)
NC=int(os.environ.get('NCORE','4')); cores=[int(c) for c in os.environ.get('CORES',','.join(map(str,range(NC)))).split(',')]
q=queue.Queue()
for i,j in enumerate(jobs): q.put((i,j))
res=[None]*len(jobs); lock=threading.Lock()
def worker(core):
    while True:
        try: i,j=q.get_nowait()
        except queue.Empty: return
        tag,binary,inst=j[0],j[1],j[2]; envs=j[3] if len(j)>3 else ''
        env=dict(os.environ)
        for kv in envs.split():
            k,v=kv.split('=',1); env[k]=v
        base=f"{outdir}/{tag}__{os.path.basename(inst).replace('.txt','')}"
        with open(inst) as fi, open(base+'.out','w') as fo, open(base+'.err','w') as fe:
            subprocess.run(['taskset','-c',str(core),binary],stdin=fi,stdout=fo,stderr=fe,env=env)
        sc=subprocess.run([TOP+'/scorer',inst,base+'.out'],capture_output=True,text=True).stdout
        m=re.search(r'points:\s*([0-9.eE+-]+)',sc); pts=float(m.group(1)) if m and 'valid: yes' in sc else 0.0
        n_=int(open(inst).readline().split()[0]); g=re.search(r'gain:\s*([0-9.eE+-]+)',sc); r_=re.search(r'risk:\s*([0-9.eE+-]+)',sc); c=re.search(r'cost:\s*(\d+)\s*/\s*(\d+)',sc)
        extra=f"Se={float(g.group(1))/(n_-1):.2f} Re={float(r_.group(1))/(n_-1):.4f} CB={int(c.group(1))/int(c.group(2)):.4f}" if g and r_ and c else ''
        err=open(base+'.err').read().strip().split('\n')[-1] if os.path.getsize(base+'.err') else ''
        line=f"{tag}\t{os.path.basename(inst)}\t{pts:.6f}\t{extra}\t{err}"
        with lock:
            print(line,flush=True); res[i]=line
ts=[threading.Thread(target=worker,args=(c,)) for c in cores]
[t.start() for t in ts]; [t.join() for t in ts]
