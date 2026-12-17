# show5.py ISFILE [k]: print the first k single-cycle transitions of length 5/7: removed and added edges with positions
import sys
rows=[[int(x) for x in l.split()[4:]] for l in open(sys.argv[1])]
K=int(sys.argv[2]) if len(sys.argv)>2 else 6
shown=0
for k in range(1,len(rows)):
    A,B=rows[k-1],rows[k]
    if A==B:continue
    eA=set(zip([0]+A,A+[0]));eB=set(zip([0]+B,B+[0]))
    rem=sorted(eA-eB);add=sorted(eB-eA)
    if len(rem) not in (5,7):continue
    pa={v:i+1 for i,v in enumerate(A)};pb={v:i+1 for i,v in enumerate(B)};pa[0]=pb[0]=0
    # movers: agents with both neighbours changed
    nbA={};nbB={}
    for u,v in eA:nbA.setdefault(u,[None,None])[1]=v;nbA.setdefault(v,[None,None])[0]=u
    for u,v in eB:nbB.setdefault(u,[None,None])[1]=v;nbB.setdefault(v,[None,None])[0]=u
    mv=[v for v in A if nbA[v][0]!=nbB[v][0] and nbA[v][1]!=nbB[v][1]]
    print("transition %d: %d edges; movers %s"%(k,len(rem),[(v,pa[v],pb[v]) for v in mv]))
    print("   removed:",[(u,v,pa[u]) for u,v in rem]);print("   added:  ",[(u,v,pb[u]) for u,v in add])
    shown+=1
    if shown>=K:break
