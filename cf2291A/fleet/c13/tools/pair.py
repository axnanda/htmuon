#!/usr/bin/env python3
# pair.py TAG JOBFILE ARMFILE : every job runs all arms (<=4) at once, one per core, core assignment rotated per job.
# ARMFILE lines: name BIN [ENV=V ...]; first arm is the reference. Gains 100 ln(arm/ref) per job, mean ± se; per group.
import sys, os, subprocess, time, math, re, collections
W="/tmp/claude-0/s/426902832024/scratchpad"
tag,jobf,armf=sys.argv[1:4]; TLV=os.environ.get("STL","4.75")
jobs=[l.split() for l in open(jobf) if l.strip() and not l.startswith('#')]
arms=[]
for l in open(armf):
    if not l.strip() or l.startswith('#'): continue
    p=l.split(); arms.append((p[0],p[1],dict(x.split('=',1) for x in p[2:])))
od=os.path.join(W,"runs","pr",tag); os.makedirs(od,exist_ok=True)
def outp(a,inst,seed): return os.path.join(od,"%s__%s__%s.out"%(a,os.path.basename(inst)[:-4],seed))
cores=[0,1,2,3]
for k,(inst,seed) in enumerate(jobs):
    if all(os.path.exists(outp(a[0],inst,seed)) and os.path.getsize(outp(a[0],inst,seed))>0 for a in arms): continue
    ps=[]
    for i,(name,binp,env) in enumerate(arms):
        core=cores[(i+k)%len(arms)]
        e=dict(os.environ); e.pop("TL",None); e.pop("MAXIT",None); e.update(env); e["SEED"]=seed; e.setdefault("TL",TLV)
        fi=open(inst,"rb"); fo=open(outp(name,inst,seed),"wb")
        ps.append((subprocess.Popen(["taskset","-c",str(core),binp],stdin=fi,stdout=fo,stderr=subprocess.DEVNULL,env=e),fi,fo))
    for p,fi,fo in ps: p.wait(); fi.close(); fo.close()
logs={}
for inst in sorted(set(i for i,s in jobs)):
    outs=[outp(a[0],inst,s) for a in arms for i,s in jobs if i==inst]
    r=subprocess.run([W+"/bin/ev",inst]+outs,capture_output=True,text=True).stdout
    for line in r.splitlines():
        if line.startswith('#'): continue
        m=re.search(r"log=([-0-9.e]+)",line); logs[line.split()[0]]=float(m.group(1)) if m else None
def grp(inst):
    b=os.path.basename(inst); m=re.match(r"c13r(\d+)_",b)
    return ("r"+m.group(1)) if m else b.split('_')[0]
def ms(x):
    n=len(x)
    if n<2: return "n/a"
    m=sum(x)/n; sd=math.sqrt(sum((y-m)**2 for y in x)/(n-1)); return "%+.3f±%.3f"%(m,sd/math.sqrt(n))
groups=sorted(set(grp(i) for i,s in jobs))
print("tag",tag,"jobs",len(jobs),"TL",TLV,"ref",arms[0][0])
print("%-12s %5s %16s"%("arm","n","all")+"".join(" %16s"%g for g in groups))
ref=arms[0][0]
for name,_,_ in arms[1:]:
    allg=[];gg=collections.defaultdict(list);inv=0
    for inst,s in jobs:
        a=logs.get(outp(ref,inst,s)); b=logs.get(outp(name,inst,s))
        if b is None: inv+=1; continue
        if a is None: continue
        d=100*(b-a); allg.append(d); gg[grp(inst)].append(d)
    print("%-12s %5d %16s"%(name,len(allg),ms(allg))+"".join(" %16s"%ms(gg[g]) for g in groups)+("  INVALID %d"%inv if inv else ""))
