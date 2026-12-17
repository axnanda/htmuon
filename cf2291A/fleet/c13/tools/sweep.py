#!/usr/bin/env python3
# sweep.py TAG JOBFILE CFGFILE [BIN]  -- run every (cfg, job) with TL=4.75 on 4 pinned workers, then paired gains vs cfg 'base'
import sys, os, subprocess, threading, queue, random, math, re, collections
W="/tmp/claude-0/s/426902832024/scratchpad"
tag,jobf,cfgf=sys.argv[1:4]; BIN=sys.argv[4] if len(sys.argv)>4 else W+"/bin/knob"
TLV=os.environ.get("STL","4.75")
jobs=[l.split() for l in open(jobf) if l.strip() and not l.startswith('#')]
cfgs=[]
for l in open(cfgf):
    if not l.strip() or l.startswith('#'): continue
    p=l.split(); cfgs.append((p[0],dict(x.split('=',1) for x in p[1:])))
od=os.path.join(W,"runs","sw",tag); os.makedirs(od,exist_ok=True)
def outp(c,inst,seed): return os.path.join(od,"%s__%s__%s.out"%(c,os.path.basename(inst)[:-4],seed))
work=[(c,e,inst,seed) for c,e in cfgs for inst,seed in jobs if not (os.path.exists(outp(c,inst,seed)) and os.path.getsize(outp(c,inst,seed))>0)]
random.Random(7).shuffle(work)
q=queue.Queue()
for w in work: q.put(w)
def worker(core):
    while True:
        try: c,e,inst,seed=q.get_nowait()
        except queue.Empty: return
        env=dict(os.environ); env.pop("TL",None); env.pop("MAXIT",None); env.update(e); env["SEED"]=seed; env["TL"]=env.get("TL",TLV)
        with open(inst,"rb") as fi, open(outp(c,inst,seed)+".tmp","wb") as fo:
            subprocess.run(["taskset","-c",str(core),BIN],stdin=fi,stdout=fo,stderr=subprocess.DEVNULL,env=env)
        os.rename(outp(c,inst,seed)+".tmp",outp(c,inst,seed))
ths=[threading.Thread(target=worker,args=(k,)) for k in range(int(os.environ.get("NW","4")))]
[t.start() for t in ths]; [t.join() for t in ths]
# score
logs={}
insts=sorted(set(i for i,s in jobs))
for inst in insts:
    outs=[outp(c,inst,s) for c,_ in cfgs for i,s in jobs if i==inst]
    r=subprocess.run([W+"/bin/ev",inst]+outs,capture_output=True,text=True).stdout
    for line in r.splitlines():
        if line.startswith('#'): continue
        f=line.split()[0]
        m=re.search(r"log=([-0-9.e]+)",line)
        logs[f]=float(m.group(1)) if m else None
def grp(inst):
    b=os.path.basename(inst)
    m=re.match(r"c13r(\d+)_",b)
    return ("r"+m.group(1)) if m else b.split('_')[0]
print("tag",tag,"jobs",len(jobs),"TL",TLV)
groups=sorted(set(grp(i) for i,s in jobs))
hdr="%-14s %5s %16s"%("cfg","n","all")+"".join(" %16s"%g for g in groups)
print(hdr)
inval=collections.Counter()
for c,_ in cfgs:
    if c=="base": continue
    row="%-14s"%c; allg=[]; gg=collections.defaultdict(list)
    for inst,s in jobs:
        a=logs.get(outp("base",inst,s)); b=logs.get(outp(c,inst,s))
        if b is None: inval[c]+=1; continue
        if a is None: continue
        d=100*(b-a); allg.append(d); gg[grp(inst)].append(d)
    def ms(x):
        n=len(x)
        if n<2: return "n/a"
        m=sum(x)/n; sd=math.sqrt(sum((y-m)**2 for y in x)/(n-1)); return "%+.3f±%.3f"%(m,sd/math.sqrt(n))
    row+=" %5d %16s"%(len(allg),ms(allg))+"".join(" %16s"%ms(gg[g]) for g in groups)
    if inval[c]: row+="  INVALID %d"%inval[c]
    print(row)
nb=sum(1 for inst,s in jobs if logs.get(outp("base",inst,s)) is None)
if nb: print("base invalid",nb)
