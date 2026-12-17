# chainbar.py INST ISFILE SNAPFILE: for IS transitions whose movers (agents with both neighbours changed) number 2-3,
# replay the movers one at a time (each inserted next to its B-neighbour) in the best order; barrier = worst intermediate drop.
import sys, itertools, numpy as np
sys.path.insert(0,__import__('os').path.dirname(__file__))
from instinfo import load
d=load(sys.argv[1]);n=d['n'];S=d['S'];R=d['R'];O=d['O'];PI=d['PI'];PO=d['PO'];B=d['B'];L0=d['L0'];Qs=d['Q'].sum()
def F(o):
    a=np.array(o)-1
    T=L0+np.concatenate(([0],np.cumsum(O[a])[:-1]))
    C=(PI[a]*T+PO[a]*O[a]).sum()
    G=S[a[:-1],a[1:]].sum();E=R[a[:-1],a[1:]].sum()
    return np.log(Qs+G)-C/B-0.002*E
rows=[[int(x) for x in l.split()[4:]] for l in open(sys.argv[2])]
Ts=[float(l.split()[1]) for l in open(sys.argv[3])];T=np.median(Ts)
def nb(o):
    pr={};su={};ext=[0]+o+[0]
    for k in range(1,len(ext)-1):pr[ext[k]]=ext[k-1];su[ext[k]]=ext[k+1]
    return pr,su
res=[];kinds={}
for k in range(1,len(rows)):
    A,Bo=rows[k-1],rows[k]
    if A==Bo:continue
    pa,sa=nb(A);pb,sb=nb(Bo)
    M=[v for v in A if pa[v]!=pb[v] and sa[v]!=sb[v]]
    if not 2<=len(M)<=3:kinds['movers=%d'%len(M) if len(M)<4 else 'movers>=4']=kinds.get('movers=%d'%len(M) if len(M)<4 else 'movers>=4',0)+1;continue
    fA=F(A);fB=F(Bo);best=None
    for perm in itertools.permutations(M):
        X=list(A);worst=0.0;ok=True
        for i,m in enumerate(perm):
            X.remove(m)
            if pb[m]==0:X.insert(0,m)
            elif pb[m] in X and pb[m] not in perm[i+1:]:X.insert(X.index(pb[m])+1,m)
            elif sb[m]==0:X.append(m)
            else:X.insert(X.index(sb[m]),m)
            if i<len(perm)-1:worst=max(worst,fA-F(X))
        if X!=Bo:continue
        if best is None or worst<best:best=worst
    if best is None:kinds['notchain']=kinds.get('notchain',0)+1;continue
    kinds['chain%d'%len(M)]=kinds.get('chain%d'%len(M),0)+1
    res.append((len(M),best/T,(fB-fA)/T))
print("T(median)=%.3e  transitions:"%T,kinds)
for L in (2,3):
    r=[x for x in res if x[0]==L]
    if not r:continue
    b=np.array([x[1] for x in r]);g=np.array([x[2] for x in r])
    print("chain of %d movers: n=%d  barrier/T quartiles %.1f %.1f %.1f  (mean %.1f); IS change dF/T quartiles %.1f %.1f %.1f"%(L,len(r),*np.percentile(b,[25,50,75]),b.mean(),*np.percentile(g,[25,50,75])))
