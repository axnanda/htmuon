# altcyc.py A B: alternating-cycle decomposition of the edge difference between two orders (directed, with sentinel)
# sigma(u) = predB(succA(u)); a cycle of length k = k A-edges replaced by k B-edges (k=1: shared edge).
import sys
from collections import Counter
def rd(fn): return [int(x) for x in open(fn).read().split()]
A=rd(sys.argv[1]);B=rd(sys.argv[2]);n=len(A)
A=[0]+A+[0];B=[0]+B+[0]   # sentinel 0 at both ends (agents are 1..n)
sA={A[k]:A[k+1] for k in range(n+1)}; pB={B[k+1]:B[k] for k in range(n+1)}
sig={u:pB[sA[u]] for u in sA}
seen=set();cyc=[]
for u in sig:
    if u in seen:continue
    L=0;v=u
    while v not in seen:seen.add(v);v=sig[v];L+=1
    cyc.append(L)
c=Counter(cyc)
diff=sum(L for L in cyc if L>1)
print("shared edges %d; differing edges %d in %d cycles; cycle lengths (len:count):"%(c[1],diff,sum(v for k,v in c.items() if k>1)),
      " ".join("%d:%d"%(k,v) for k,v in sorted(c.items()) if k>1))
big=sorted([L for L in cyc if L>1],reverse=True)[:5]
print("largest cycles:",big," share of differing edges in largest cycle: %.2f"%(big[0]/diff if diff else 0))
