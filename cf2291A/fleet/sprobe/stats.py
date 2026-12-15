#!/usr/bin/env python3
"""stats.py INST [INST...] : candidate structure statistics for the judge structure probe (same definitions as sol_sprobe).
 rcS / rcR : share of the variance of S (R) over off-diagonal pairs explained by additive row + column effects
             (two-way fit r_i + c_j - m); printed also relative to the iid expectation 2/N.
 svS       : share of the residual (after removing row+column effects) variance carried by the top singular value
 symS      : corr(S_ij, S_ji) over i<j
 corrSR    : corr(S_ij, R_ij)
 t90       : share of pairs with S > 90;  z0 : share of S == 0
 pathS/pathR : mean S (R) over consecutive agents when the narrow-window agents (window width < 0.5N) are sorted by window
             centre, minus the global mean (planted-order test); npath = number of such pairs
 oCV, pCV  : coefficient of variation of O and pin;  oMed : median(O)/mean(O);  corrOP : corr(O, pin)
"""
import sys, numpy as np
def stats(path):
    tok=open(path).read().split(); n=int(tok[0]); p=3
    A=np.array(tok[p:p+4*n],dtype=float).reshape(n,4); p+=4*n
    S=np.array(tok[p:p+n*n],dtype=float).reshape(n,n); p+=n*n
    R=np.array(tok[p:p+n*n],dtype=float).reshape(n,n); p+=n*n
    m=int(tok[p]); p+=1+2*m
    W=np.array(tok[p:p+2*n],dtype=float).reshape(n,2)
    off=~np.eye(n,dtype=bool)
    def rc(X):
        Xo=np.where(off,X,np.nan); mm=np.nanmean(Xo); r=np.nanmean(Xo,axis=1); c=np.nanmean(Xo,axis=0)
        F=r[:,None]+c[None,:]-mm; v=np.nanvar(Xo); fv=np.nanmean(np.where(off,(F-mm)**2,np.nan))
        res=np.where(off,X-F,0.0)
        sv=np.linalg.svd(res,compute_uv=False); svs=sv[0]**2/np.sum(sv**2)
        return fv/v, svs
    rcS,svS=rc(S); rcR,svR=rc(R)
    iu=np.triu_indices(n,1); symS=np.corrcoef(S[iu],S.T[iu])[0,1]
    s=S[off]; r=R[off]; corrSR=np.corrcoef(s,r)[0,1]
    t90=np.mean(s>90); z0=np.mean(s==0)
    lo,hi=W[:,0],W[:,1]; nar=np.flatnonzero((hi-lo+1)<0.5*n); cen=(lo+hi)/2
    o=nar[np.argsort(cen[nar],kind='stable')]
    if len(o)>1:
        pathS=np.mean(S[o[:-1],o[1:]])-s.mean(); pathR=np.mean(R[o[:-1],o[1:]])-r.mean(); npath=len(o)-1
    else: pathS=pathR=0.0; npath=0
    O=A[:,1]; P=A[:,2]
    return dict(n=n,rcS=rcS,rcSx=rcS*n/2,svS=svS,svSx=svS*n/4,rcR=rcR,rcRx=rcR*n/2,svR=svR,symS=symS,corrSR=corrSR,t90=t90,z0=z0,
                pathS=pathS,pathR=pathR,npath=npath,oCV=O.std()/O.mean(),pCV=P.std()/P.mean(),oMed=np.median(O)/O.mean(),corrOP=np.corrcoef(O,P)[0,1])
if __name__=='__main__':
    keys=['rcSx','svSx','rcRx','symS','corrSR','t90','z0','pathS','pathR','npath','oCV','pCV','oMed','corrOP']
    print('file '+' '.join(keys))
    for f in sys.argv[1:]:
        d=stats(f); print(f.split('/')[-1]+' '+' '.join(f'{d[k]:.3f}' if isinstance(d[k],float) else str(d[k]) for k in keys),flush=True)
