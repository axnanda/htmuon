# istrans.py ISFILE: consecutive inherent-structure transitions: how many edges differ, alternating-cycle sizes, agents moved
import sys
from collections import Counter
rows=[]
for l in open(sys.argv[1]):
    t=l.split();rows.append((int(t[0]),float(t[1]),float(t[2]),[int(x) for x in t[4:]]))
def cycles(A,B):
    n=len(A);A=[0]+A+[0];B=[0]+B+[0]
    sA={A[k]:A[k+1] for k in range(n+1)};pB={B[k+1]:B[k] for k in range(n+1)}
    sig={u:pB[sA[u]] for u in sA};seen=set();cyc=[]
    for u in sig:
        if u in seen:continue
        L=0;v=u
        while v not in seen:seen.add(v);v=sig[v];L+=1
        if L>1:cyc.append(L)
    return sorted(cyc,reverse=True)
same=0;tr=[];fis=[r[2] for r in rows]
for k in range(1,len(rows)):
    a=rows[k-1][3];b=rows[k][3]
    if a==b:same+=1;continue
    cy=cycles(a,b);pa={v:i for i,v in enumerate(a)};pb={v:i for i,v in enumerate(b)}
    far=sum(1 for v in a if abs(pa[v]-pb[v])>20)
    tr.append((sum(cy),cy,far,100*(rows[k][2]-rows[k-1][2])))
print("IS pairs %d: identical %d, changed %d"%(len(rows)-1,same,len(tr)))
de=Counter()
for d,cy,far,df in tr:
    b=d if d<=8 else (16 if d<=16 else (32 if d<=32 else 999))
    de[b]+=1
print("differing edges per transition (binned):"," ".join("%s:%d"%(k if k<999 else '>32',v) for k,v in sorted(de.items())))
print("cycle structure of small transitions (<=12 edges):",Counter(tuple(c) for d,c,f,_ in tr if d<=12).most_common(12))
print("agents moved >20 per transition: mean %.1f; transitions with a far mover: %d"%(sum(t[2] for t in tr)/max(len(tr),1),sum(1 for t in tr if t[2]>0)))
print("IS score: first %.5f last %.5f max %.5f"%(fis[0],fis[-1],max(fis)))
