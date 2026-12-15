import sys, numpy as np
# clus.py IN OUT K SD seed : add a double-centred KxK cluster effect (sd SD) to S, clip to [0,100]
inp,out,K,SD,seed=sys.argv[1],sys.argv[2],int(sys.argv[3]),float(sys.argv[4]),int(sys.argv[5])
tok=open(inp).read().split(); N=int(tok[0]); p=3
head=tok[:3]; agents=tok[3:3+4*N]; p=3+4*N
S=np.array(tok[p:p+N*N],dtype=float).reshape(N,N); p+=N*N
R=np.array(tok[p:p+N*N],dtype=float).reshape(N,N); p+=N*N
rest=tok[p:]
rng=np.random.default_rng(seed); c=rng.integers(0,K,N)
A=rng.normal(0,SD,(K,K)); A-=A.mean(1,keepdims=True); A-=A.mean(0,keepdims=True)
S2=np.clip(S+A[c][:,c],0,100); np.fill_diagonal(S2,0)
with open(out,'w') as f:
    f.write(' '.join(head)+'\n')
    for i in range(N): f.write(' '.join(agents[4*i:4*i+4])+'\n')
    np.savetxt(f,S2,fmt='%.3f'); np.savetxt(f,R,fmt='%.3f')
    M=int(rest[0]); f.write(rest[0]+'\n'); q=1
    for e in range(M): f.write(rest[q]+' '+rest[q+1]+'\n'); q+=2
    for i in range(N): f.write(rest[q]+' '+rest[q+1]+'\n'); q+=2
print(out,'mean S %.2f -> %.2f'%(S.mean(),S2.mean()))
