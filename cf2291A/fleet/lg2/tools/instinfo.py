import sys, numpy as np
def load(fn):
    t=open(fn).read().split()
    i=0
    n=int(t[0]);L0=int(t[1]);B=int(t[2]);i=3
    Q=[];O=[];PI=[];PO=[]
    for k in range(n):
        Q.append(float(t[i]));O.append(int(t[i+1]));PI.append(int(t[i+2]));PO.append(int(t[i+3]));i+=4
    S=np.array(t[i:i+n*n],dtype=float).reshape(n,n);i+=n*n
    R=np.array(t[i:i+n*n],dtype=float).reshape(n,n);i+=n*n
    m=int(t[i]);i+=1
    E=[]
    for k in range(m):E.append((int(t[i])-1,int(t[i+1])-1));i+=2
    lo=[];hi=[]
    for k in range(n):lo.append(int(t[i]));hi.append(int(t[i+1]));i+=2
    return dict(n=n,L0=L0,B=B,Q=np.array(Q),O=np.array(O),PI=np.array(PI),PO=np.array(PO),S=S,R=R,E=E,lo=np.array(lo),hi=np.array(hi))
if __name__=="__main__":
    for fn in sys.argv[1:]:
        d=load(fn);n=d['n']
        w=d['hi']-d['lo']+1
        full=(w>=n).sum()
        offd=~np.eye(n,dtype=bool)
        S=d['S'][offd];R=d['R'][offd]
        sym=np.corrcoef(d['S'][np.triu_indices(n,1)],d['S'].T[np.triu_indices(n,1)])[0,1]
        print(fn.split('/')[-1],"n",n,"M",len(d['E']),"full",full,"meanw",w.mean().round(1),"pinned",(w<=4).sum(),
              "S0frac",(S==0).mean().round(3),"Smean",S.mean().round(2),"Rmean",R.mean().round(3),"symS",round(sym,3),"Q",d['Q'].sum().round(0))
