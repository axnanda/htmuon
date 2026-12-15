import sys, numpy as np
inst=sys.argv[1]; sols=sys.argv[2:]
tok=open(inst).read().split(); it=iter(tok)
N=int(next(it)); L0=int(next(it)); B=int(next(it))
A=np.array([[float(next(it)) for _ in range(4)] for _ in range(N)])
Q,O,pin,pout=A[:,0],A[:,1],A[:,2],A[:,3]
S=np.array([float(next(it)) for _ in range(N*N)]).reshape(N,N)
R=np.array([float(next(it)) for _ in range(N*N)]).reshape(N,N)
M=int(next(it)); E=[(int(next(it))-1,int(next(it))-1) for _ in range(M)]
W=[(int(next(it)),int(next(it))) for _ in range(N)]
key=O/pin; smith=np.argsort(key,kind='stable'); srank=np.empty(N,int); srank[smith]=np.arange(N)
for f in sols:
    p=np.array([int(x)-1 for x in open(f).read().split()])
    pos=np.empty(N,int); pos[p]=np.arange(N)
    s=S[p[:-1],p[1:]]; r=R[p[:-1],p[1:]]
    T=L0+np.concatenate([[0],np.cumsum(O[p])[:-1]]); C=(pin[p]*T+pout[p]*O[p]).sum()
    G=s.sum(); Ee=r.sum(); w=1/(Q.sum()+G)
    comb=s-0.002/w*r
    disp=pos-srank
    print(f"{f.split('/')[-1]}: C/B={C/B:.4f} G/e={G/(N-1):.2f} E/e={Ee/(N-1):.4f} comb/e={comb.mean():.2f}  comb pct 1,5,10,25,50: {np.percentile(comb,[1,5,10,25,50]).round(1)}")
    print(f"   |disp| mean {np.abs(disp).mean():.1f} p50 {np.percentile(np.abs(disp),50):.0f} p90 {np.percentile(np.abs(disp),90):.0f} max {np.abs(disp).max()}; pin-weighted |disp| {np.average(np.abs(disp),weights=pin):.1f}; count comb<50: {(comb<50).sum()}, <70: {(comb<70).sum()}")
