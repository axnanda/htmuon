import sys, numpy as np, math
inst, outp = sys.argv[1], sys.argv[2]
f=open(inst); n,L0,B=[int(x) for x in f.readline().split()]
A=np.array([f.readline().split() for _ in range(n)],float); Q=A[:,0];O=A[:,1].astype(np.int64);P=A[:,2].astype(np.int64);PO=A[:,3].astype(np.int64)
S=np.array([f.readline().split() for _ in range(n)],float); R=np.array([f.readline().split() for _ in range(n)],float)
o=[int(x)-1 for x in open(outp).read().split()]
def score(o):
    G=sum(S[o[k],o[k+1]] for k in range(n-1)); E=sum(R[o[k],o[k+1]] for k in range(n-1))
    T=L0; c=0
    for i in o: c+=int(P[i])*T+int(PO[i])*int(O[i]); T+=int(O[i])
    return math.log(Q.sum()+G)-0.002*E-c/B, c/B
F0,c0=score(o); G0=sum(S[o[k],o[k+1]] for k in range(n-1))
v=[S[o[k],o[k+1]]/(Q.sum()+G0)-0.002*R[o[k],o[k+1]] for k in range(n-1)]
for q in (0.02,0.05,0.1,0.2):
    th=np.quantile(v,q); blocks=[[o[0]]]
    for k in range(n-1):
        if v[k]<=th: blocks.append([o[k+1]])
        else: blocks[-1].append(o[k+1])
    blocks.sort(key=lambda b: sum(O[i] for i in b)/max(1,sum(P[i] for i in b)))
    o2=[i for b in blocks for i in b]; F2,c2=score(o2)
    print(f"cut bottom {q:.0%} edges: {len(blocks)} blocks, C/B {c0:.4f}->{c2:.4f}, score change {100*(F2-F0):+.3f}%")
