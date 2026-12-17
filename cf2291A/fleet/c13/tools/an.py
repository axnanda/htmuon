import sys, numpy as np
def load(fn):
    t=open(fn).read().split(); it=iter(t)
    N=int(next(it)); L0=int(next(it)); B=int(next(it))
    A=np.array([[float(next(it)) for _ in range(4)] for _ in range(N)])
    S=np.array([float(next(it)) for _ in range(N*N)]).reshape(N,N)
    R=np.array([float(next(it)) for _ in range(N*N)]).reshape(N,N)
    M=int(next(it)); E=[(int(next(it))-1,int(next(it))-1) for _ in range(M)]
    W=np.array([[int(next(it)) for _ in range(2)] for _ in range(N)])
    return N,L0,B,A[:,0],A[:,1].astype(np.int64),A[:,2].astype(np.int64),A[:,3].astype(np.int64),S,R,E,W
def cost(o,L0,O,pin,pout):
    oo=O[o]; T=L0+np.cumsum(oo)-oo
    return float(np.sum(pin[o].astype(float)*T)+np.sum(pout[o].astype(float)*oo))
if __name__=="__main__":
    fn=sys.argv[1]; outs=sys.argv[2:]
    N,L0,B,Q,O,pin,pout,S,R,E,W=load(fn)
    Qs=Q.sum(); key=(O+1e-9)/pin; sm=np.argsort(key,kind='stable')
    print("Qsum",Qs,"B",B,"smith/B",cost(sm,L0,O,pin,pout)/B)
    den=Qs+55*(N-1)
    V=S/den-0.002*R; np.fill_diagonal(V,np.nan)
    print("v mean %.3e sd %.3e ; x sd %.3e y sd %.3e"%(np.nanmean(V),np.nanstd(V),np.nanstd(S/den),np.nanstd(0.002*R)))
    # smith-adjacent inversion weights
    ws=[abs(O[a]*pin[b]-O[b]*pin[a])/B for a,b in zip(sm[:-1],sm[1:])]
    print("smith-adjacent swap cost/B: median %.3e mean %.3e  p90 %.3e"%(np.median(ws),np.mean(ws),np.percentile(ws,90)))
    for d in (2,5,10,20,50):
        wd=[abs(O[a]*pin[b]-O[b]*pin[a])/B for a,b in zip(sm[:-d],sm[d:])]
        print(" pair at smith distance %d: median %.3e"%(d,np.median(wd)))
    for fo in outs:
        o=np.array([int(x)-1 for x in open(fo).read().split()])
        pos=np.empty(N,int); pos[o]=np.arange(N); rk=np.empty(N,int); rk[sm]=np.arange(N)
        disp=np.abs(pos-rk)
        v=V[o[:-1],o[1:]]
        print(fo,"C/B %.5f  pair sum %.5f  disp median %d mean %.1f p90 %d max %d"%(cost(o,L0,O,pin,pout)/B, np.sum(v), np.median(disp), disp.mean(), np.percentile(disp,90), disp.max()))
