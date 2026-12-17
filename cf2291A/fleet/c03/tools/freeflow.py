import numpy as np, sys, time
from scipy.optimize import linprog
from scipy.sparse import lil_matrix, csr_matrix
sys.path.insert(0,'/tmp/claude-0/s/498143886067/scratchpad')
from anal import load, terms
def score(I,o):
    C,G,E,P=terms(I,o); return (np.log(P) if C<=I['B'] else -1e9)
def valid(I,o):
    n=I['n']; pos=np.empty(n,int); pos[o]=np.arange(1,n+1)
    if np.any(pos<I['lo']) or np.any(pos>I['hi']): return 'win'
    for u,v in I['E']:
        if pos[u]>=pos[v]: return 'prec'
    return 'ok'
def freeflow(I,order,maxper=1):
    n=I['n']; full=(I['lo']==1)&(I['hi']==n)
    C,G,E,_=terms(I,order); den=I['Q'].sum()+G; w=I['S']/den-0.002*I['R']; B=I['B']
    bb=[a for a in order if not full[a]]; fr=[a for a in order if full[a]]
    m=len(bb); K=len(fr); NG=m+1
    # current prefix O / pin by gap position (approx positions from current order)
    pos=np.empty(n,int); pos[order]=np.arange(n)
    Ocum=np.concatenate([[0],np.cumsum(I['O'][order])]); Pcum=np.concatenate([[0],np.cumsum(I['pin'][order])]); Ptot=Pcum[-1]
    # gap j sits right before backbone j (j<m) or at the end
    gpos=[pos[bb[j]] for j in range(m)]+[n]
    bidx={a:k for k,a in enumerate(bb)}
    # allowed gap ranges for each free agent from precedence with backbone agents
    lo_g=np.zeros(K,int); hi_g=np.full(K,m)
    predl={a:[] for a in range(n)}; succl={a:[] for a in range(n)}
    for u,v in I['E']: predl[v].append(u); succl[u].append(v)
    for i,f in enumerate(fr):
        for u in predl[f]:
            if u in bidx: lo_g[i]=max(lo_g[i],bidx[u]+1)
        for v in succl[f]:
            if v in bidx: hi_g[i]=min(hi_g[i],bidx[v])
    val=np.full((K,NG),-1e9)
    for i,f in enumerate(fr):
        for j in range(lo_g[i],hi_g[i]+1):
            v=0.0
            if j>0: v+=w[bb[j-1],f]
            if j<m: v+=w[f,bb[j]]
            if 0<j<m: v-=w[bb[j-1],bb[j]]
            gp=gpos[j]
            # cost vs others (excluding f itself), approx
            T=I['L0']+Ocum[gp]-(I['O'][f] if pos[f]<gp else 0)
            Pafter=Ptot-Pcum[gp]-(I['pin'][f] if pos[f]>=gp else 0)
            v-=(I['pin'][f]*T+I['O'][f]*Pafter)/B
            val[i,j]=v
    # LP: x_{i,j} for allowed pairs; y_j=sum_i x_ij <= maxper; prefix F_k = sum_{j<=k} y_j in [lo_k-(k+1), hi_k-(k+1)]
    idx=[(i,j) for i in range(K) for j in range(lo_g[i],hi_g[i]+1)]
    nv=len(idx); c=-np.array([val[i,j] for i,j in idx])
    A_eq=lil_matrix((K,nv)); 
    for t,(i,j) in enumerate(idx): A_eq[i,t]=1
    b_eq=np.ones(K)
    # prefix constraints: for backbone k: sum over pairs with j<=k
    rows=[];
    A_ub=lil_matrix((2*m+NG,nv)); b_ub=[]
    # per gap capacity
    for t,(i,j) in enumerate(idx): A_ub[j,t]=1
    b_ub=[maxper]*NG
    r=NG
    for k in range(m):
        a=bb[k]
        lo=I['lo'][a]-(k+1); hi=I['hi'][a]-(k+1)
        for t,(i,j) in enumerate(idx):
            if j<=k: A_ub[r,t]=1; A_ub[r+1,t]=-1
        b_ub+= [hi,-lo]; r+=2
    res=linprog(c,A_ub=csr_matrix(A_ub),b_ub=b_ub,A_eq=csr_matrix(A_eq),b_eq=b_eq,bounds=(0,1),method='highs')
    if res.status!=0: return None,res.message
    x=res.x; assign={}
    for t,(i,j) in enumerate(idx):
        if x[t]>0.5: assign.setdefault(j,[]).append(fr[i])
    frac=np.sum((x>1e-6)&(x<1-1e-6))
    new=[]
    for j in range(NG):
        for f in assign.get(j,[]): new.append(f)
        if j<m: new.append(bb[j])
    return np.array(new),frac
if __name__=="__main__":
    I=load(sys.argv[1]); o=np.array([int(x)-1 for x in open(sys.argv[2]).read().split()])
    t=time.time(); new,frac=freeflow(I,o, int(sys.argv[3]) if len(sys.argv)>3 else 1)
    if new is None: print('LP failed',frac); sys.exit()
    v=valid(I,new); s0=score(I,o); s1=score(I,new)
    print('%s: frac vars %d, valid %s, gain %+.3f%% (%.1fs)'%(sys.argv[2].split('/')[-1],frac,v,100*(s1-s0),time.time()-t))
