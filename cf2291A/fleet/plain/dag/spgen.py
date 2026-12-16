import sys, numpy as np
# spgen.py IN OUT P LEN seed : replace the precedence of IN (gen5 instance whose hidden order is given in HID file) by a
# fork-join series-parallel DAG: hidden order cut into stages of P*LEN agents; within a stage agents are dealt round-robin
# (in hidden order) into P chains; each chain is totally ordered (full transitive closure); fork-join edges: last of every
# chain of stage t -> first of every chain of stage t+1.
inp,hidf,out,P,LEN=sys.argv[1],sys.argv[2],sys.argv[3],int(sys.argv[4]),int(sys.argv[5])
tok=open(inp).read().split(); N=int(tok[0]); p=3+4*N+2*N*N
M=int(tok[p]); q=p+1+2*M
win=tok[q:q+2*N]
h=[int(x)-1 for x in open(hidf).read().split()]
E=[]
st=P*LEN
for s0 in range(0,N,st):
    stage=h[s0:s0+st]
    chains=[stage[c::P] for c in range(P)]
    for ch in chains:
        for i in range(len(ch)):
            for j in range(i+1,len(ch)): E.append((ch[i],ch[j]))
    if s0+st<N:
        nxt=h[s0+st:s0+2*st]; nch=[nxt[c::P] for c in range(P)]
        for ch in chains:
            for c2 in nch:
                if ch and c2: E.append((ch[-1],c2[0]))
E=sorted(set(E))
with open(out,'w') as f:
    f.write(' '.join(tok[:3])+'\n')
    for i in range(N): f.write(' '.join(tok[3+4*i:3+4*i+4])+'\n')
    for i in range(N): f.write(' '.join(tok[3+4*N+i*N:3+4*N+(i+1)*N])+'\n')
    for i in range(N): f.write(' '.join(tok[3+4*N+N*N+i*N:3+4*N+N*N+(i+1)*N])+'\n')
    f.write('%d\n'%len(E))
    for u,v in E: f.write('%d %d\n'%(u+1,v+1))
    for i in range(N): f.write(win[2*i]+' '+win[2*i+1]+'\n')
print(out,'M=',len(E))
