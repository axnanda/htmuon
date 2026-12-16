# instance copy with every agent's window narrowed to [pos-w,pos+w] (intersected with its own window), pos from a solution
import sys
inst,sol,w,out=sys.argv[1],sys.argv[2],int(sys.argv[3]),sys.argv[4]
tok=open(inst).read().split()
n=int(tok[0]);i=3+4*n+2*n*n;M=int(tok[i]);i+=1+2*M
perm=[int(x) for x in open(sol).read().split()]
pos=[0]*(n+1)
for k,a in enumerate(perm):pos[a]=k+1
for a in range(1,n+1):
    l,r=int(tok[i+2*(a-1)]),int(tok[i+2*(a-1)+1])
    l2,r2=max(l,pos[a]-w),min(r,pos[a]+w)
    assert l2<=pos[a]<=r2
    tok[i+2*(a-1)]=str(l2);tok[i+2*(a-1)+1]=str(r2)
open(out,'w').write(' '.join(tok)+'\n')
