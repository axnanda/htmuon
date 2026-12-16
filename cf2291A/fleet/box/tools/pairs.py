#!/usr/bin/env python3
# paired concurrent A/B: for each (instance, seed) run A and B at the same time on two dedicated cores, score both.
# usage: pairs.py OUTDIR "ENV_A" BIN_A "ENV_B" BIN_B SEEDS FILE...   (ENV strings like "TL=4.0 UNION=1"; SEEDS like 1,2)
import sys,os,subprocess,threading,queue,math,re,collections,time
out,envA,binA,envB,binB,seeds=sys.argv[1:7];files=sys.argv[7:]
H=os.path.dirname(os.path.abspath(__file__));SC=os.path.abspath(os.path.join(H,'../../../scorer'))
os.makedirs(out,exist_ok=True)
def env(s,seed):
    e=dict(os.environ);e['SEED']=str(seed)
    for kv in s.split():
        k,v=kv.split('=',1);e[k]=v
    return e
jobs=queue.Queue()
for sd in seeds.split(','):
    for f in files: jobs.put((f,int(sd)))
NS=int(os.environ.get('SLOTS','2'))
lock=threading.Lock()
def score(inst,o):
    r=subprocess.run([SC,inst,o],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    return float(r.split()[-1]) if r.startswith('points') else 0.0
def worker(slot):
    ca,cb=2*slot,2*slot+1
    while True:
        try:f,sd=jobs.get_nowait()
        except queue.Empty:return
        b=os.path.basename(f)[:-4]
        oa,ob=f'{out}/{b}_{sd}.A',f'{out}/{b}_{sd}.B'
        if not(os.path.exists(oa+'.pts') and os.path.exists(ob+'.pts')):
            pa=subprocess.Popen(['taskset','-c',str(ca),binA],stdin=open(f),stdout=open(oa,'w'),stderr=subprocess.DEVNULL,env=env(envA,sd))
            pb=subprocess.Popen(['taskset','-c',str(cb),binB],stdin=open(f),stdout=open(ob,'w'),stderr=subprocess.DEVNULL,env=env(envB,sd))
            pa.wait();pb.wait()
            open(oa+'.pts','w').write('%.10f\n'%score(f,oa));open(ob+'.pts','w').write('%.10f\n'%score(f,ob))
ts=[threading.Thread(target=worker,args=(s,)) for s in range(NS)]
[t.start() for t in ts];[t.join() for t in ts]
