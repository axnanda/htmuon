# instance loader + evaluator (numpy). perms are 0-based agent arrays of length n (positions 1..n -> index 0..n-1)
import numpy as np, os, math
_cache={}
class Inst:
    pass
def load(path):
    if path in _cache: return _cache[path]
    tok=open(path).read().split()
    it=0
    def nxt(k=1):
        nonlocal it
        v=tok[it:it+k]; it+=k; return v
    I=Inst(); I.path=path
    n,L0,B=int(tok[0]),int(tok[1]),int(tok[2]); it=3
    I.n,I.L0,I.B=n,L0,B
    a=np.array(nxt(4*n),dtype=float).reshape(n,4)
    I.Q=a[:,0]; I.O=a[:,1].astype(np.int64); I.pin=a[:,2].astype(np.int64); I.pout=a[:,3].astype(np.int64)
    I.S=np.array(nxt(n*n),dtype=float).reshape(n,n)
    I.R=np.array(nxt(n*n),dtype=float).reshape(n,n)
    m=int(nxt()[0]); I.m=m
    e=np.array(nxt(2*m),dtype=np.int64).reshape(m,2)-1 if m else np.zeros((0,2),dtype=np.int64)
    I.prec=e
    w=np.array(nxt(2*n),dtype=np.int64).reshape(n,2)
    I.lo=w[:,0]; I.hi=w[:,1]
    I.Qsum=I.Q.sum(); I.U=I.Qsum+100*(n-1)
    # Smith order key O/pin ascending (O_i*pin_j < O_j*pin_i -> i first)
    key=I.O/np.maximum(I.pin,1e-9)
    I.smith=np.argsort(key,kind='stable')
    I.srank=np.empty(n,dtype=np.int64); I.srank[I.smith]=np.arange(n)
    I.smithC=cost(I,I.smith)
    _cache[path]=I
    return I
def readperm(path,n=None):
    v=open(path).read().split()
    if n is None: n=len(v)
    return np.array([int(x)-1 for x in v[:n]],dtype=np.int64)
def cost(I,p):
    O=I.O[p]; T=I.L0+np.concatenate(([0],np.cumsum(O)[:-1]))
    return int((I.pin[p]*T).sum()+(I.pout[p]*O).sum())
def evalp(I,p):
    s=I.S[p[:-1],p[1:]]; r=I.R[p[:-1],p[1:]]
    G=s.sum(); E=r.sum(); C=cost(I,p)
    F=math.log(I.Qsum+G)-C/I.B-0.002*E
    pts=100*(I.Qsum+G)/I.U*math.exp(-C/I.B)*math.exp(-0.002*E)
    return dict(G=G,E=E,C=C,F=F,pts=pts,lnQG=math.log(I.Qsum+G),cb=C/I.B,re=0.002*E)
def posof(p):
    q=np.empty(len(p),dtype=np.int64); q[p]=np.arange(len(p)); return q
def edges(p):
    return set(zip(p[:-1].tolist(),p[1:].tolist()))
def overlap(p,q):
    return len(edges(p)&edges(q))/(len(p)-1)
def uoverlap(p,q):  # undirected
    a={(min(x,y),max(x,y)) for x,y in edges(p)}; b={(min(x,y),max(x,y)) for x,y in edges(q)}
    return len(a&b)/(len(p)-1)
def excess_by_dist(I,p,bins=(1,9,17,33,65,129,257,10**9)):
    # excess cost over Smith = sum over inverted pairs (i before j, j should be first) of O_i pin_j - O_j pin_i, by position distance
    n=I.n; O=I.O[p].astype(float); P=I.pin[p].astype(float)
    # pairwise matrix d[a,b] = O_a P_b - O_b P_a for a<b (positions)
    D=np.outer(O,P)-np.outer(P,O)
    iu=np.triu_indices(n,1)
    d=D[iu]; dist=(iu[1]-iu[0])
    pos=d>0
    out=[]
    for lo_,hi_ in zip(bins[:-1],bins[1:]):
        msk=pos&(dist>=lo_)&(dist<hi_)
        out.append(d[msk].sum()/I.B)
    return out
