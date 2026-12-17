import sys, math
def load(f):
    d={}
    for l in open(f):
        p=l.split()
        if len(p)>=2:
            try: d[p[0]]=float(p[1])
            except: pass
    return d
b=load(sys.argv[1]); c=load(sys.argv[2])
ks=sorted(set(b)&set(c)); g=[]
fam={}
for k in ks:
    if b[k]<=0 or c[k]<=0: print("ZERO",k,b[k],c[k]); continue
    r=100*math.log(c[k]/b[k]); g.append(r); fam.setdefault(k[:3],[]).append(r)
if g:
    m=sum(g)/len(g); sd=(sum((x-m)**2 for x in g)/max(1,len(g)-1))**.5
    print("n=%d mean gain %+.3f%% se %.3f"%(len(g),m,sd/len(g)**.5))
    print(" ".join("%s:%+.2f"%(f,sum(v)/len(v)) for f,v in sorted(fam.items())))
