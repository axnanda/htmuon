import numpy as np, sys, time
from scipy.optimize import linprog
from scipy.sparse import lil_matrix, csr_matrix, coo_matrix
sys.path.insert(0,'/tmp/claude-0/s/498143886067/scratchpad')
from anal import load, terms
from freeflow import score, valid
def freeflow2(I,order):
    n=I['n']; full=(I['lo']==1)&(I['hi']==n)
    C,G,E,_=terms(I,order); den=I['Q'].sum()+G; w=I['S']/den-0.002*I['R']; B=I['B']
    bb=[a for a in order if not full[a]]; m=len(bb); NG=m+1
    units=[]; cur=[]
    for a in order:
        if full[a]: cur.append(a)
        else:
            if cur: units.append(cur); cur=[]
    if cur: units.append(cur)
    K=len(units)
    pos=np.empty(n,int); pos[order]=np.arange(n)
    Ocum=np.concatenate([[0],np.cumsum(I['O'][order])]); Pcum=np.concatenate([[0],np.cumsum(I['pin'][order])]); Ptot=Pcum[-1]
    gpos=[pos[bb[j]] for j in range(m)]+[n]
    bidx={a:k for k,a in enumerate(bb)}
    predl={a:[] for a in range(n)}; succl={a:[] for a in range(n)}
    for u,v in I['E']: predl[v].append(u); succl[u].append(v)
    lo_g=np.zeros(K,int); hi_g=np.full(K,m)
    for i,U in enumerate(units):
        for f in U:
            for u in predl[f]:
                if u in bidx: lo_g[i]=max(lo_g[i],bidx[u]+1)
            for v in succl[f]:
                if v in bidx: hi_g[i]=min(hi_g[i],bidx[v])
    rows=[];cols=[];vals=[]; idx=[]; c=[]
    for i,U in enumerate(units):
        f0,f1=U[0],U[-1]; inner=sum(w[U[t],U[t+1]] for t in range(len(U)-1))
        Osum=I['O'][U].sum(); Psum=I['pin'][U].sum()
        # internal cost of unit (pairs inside) constant; cost vs others approx
        for j in range(lo_g[i],hi_g[i]+1):
            v=inner
            if j>0: v+=w[bb[j-1],f0]
            if j<m: v+=w[f1,bb[j]]
            if 0<j<m: v-=w[bb[j-1],bb[j]]
            gp=gpos[j]
            Tb=I['L0']+Ocum[gp]-sum(I['O'][f] for f in U if pos[f]<gp)
            Pa=Ptot-Pcum[gp]-sum(I['pin'][f] for f in U if pos[f]>=gp)
            v-=(Psum*Tb+Osum*Pa)/B
            idx.append((i,j)); c.append(-v)
    nv=len(idx); c=np.array(c)
    ar=[];ac=[]
    for t,(i,j) in enumerate(idx): ar.append(i); ac.append(t)
    A_eq=coo_matrix((np.ones(nv),(ar,ac)),shape=(K,nv)).tocsr(); b_eq=np.ones(K)
    # inequality: gap capacity 1 (NG rows); prefix length sums via cumulative: use rows for each backbone k
    L=np.array([len(U) for U in units])
    ur=[];uc=[];uv=[]; b_ub=[]
    for t,(i,j) in enumerate(idx): ur.append(j); uc.append(t); uv.append(1.0)
    b_ub+=[1.0]*NG
    # prefix: sum_{t: j<=k} L_i x_t <= hi_k-(k+1); -sum <= -(lo_k-(k+1))
    # build efficiently: for each var t (gap j), it appears in rows k>=j
    r0=NG
    for t,(i,j) in enumerate(idx):
        for k in range(j,m):
            ur.append(r0+2*k); uc.append(t); uv.append(float(L[i]))
            ur.append(r0+2*k+1); uc.append(t); uv.append(-float(L[i]))
    for k in range(m):
        a=bb[k]; b_ub+=[I['hi'][a]-(k+1), -(I['lo'][a]-(k+1))]
    A_ub=coo_matrix((uv,(ur,uc)),shape=(NG+2*m,nv)).tocsr()
    res=linprog(c,A_ub=A_ub,b_ub=b_ub,A_eq=A_eq,b_eq=b_eq,bounds=(0,1),method='highs')
    if res.status!=0: return None,res.message
    x=res.x; assign={}
    frac=int(np.sum((x>1e-6)&(x<1-1e-6)))
    for t,(i,j) in enumerate(idx):
        if x[t]>0.5: assign.setdefault(j,[]).append(i)
    new=[]
    for j in range(NG):
        for i in assign.get(j,[]): new+=units[i]
        if j<m: new.append(bb[j])
    return np.array(new),(frac,K,-res.fun)
if __name__=="__main__":
    I=load(sys.argv[1]); o=np.array([int(x)-1 for x in open(sys.argv[2]).read().split()])
    t=time.time(); new,info=freeflow2(I,o)
    if new is None: print('LP failed',info); sys.exit()
    v=valid(I,new); s0=score(I,o); s1=score(I,new)
    print('%s: frac %d units %d, valid %s, gain %+.3f%% (%.1fs)'%(sys.argv[2].split('/')[-1],info[0],info[1],v,100*(s1-s0),time.time()-t))
