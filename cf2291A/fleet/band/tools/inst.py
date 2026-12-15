import numpy as np
def load(path):
    toks=open(path).read().split()
    it=iter(toks)
    n=int(next(it)); L0=int(next(it)); B=int(next(it))
    Q=np.zeros(n);O=np.zeros(n,dtype=np.int64);pin=np.zeros(n,dtype=np.int64);pout=np.zeros(n,dtype=np.int64)
    for i in range(n):
        Q[i]=float(next(it));O[i]=int(next(it));pin[i]=int(next(it));pout[i]=int(next(it))
    S=np.array([float(next(it)) for _ in range(n*n)]).reshape(n,n)
    R=np.array([float(next(it)) for _ in range(n*n)]).reshape(n,n)
    m=int(next(it)); E=[(int(next(it))-1,int(next(it))-1) for _ in range(m)]
    lo=np.zeros(n,dtype=int);hi=np.zeros(n,dtype=int)
    for i in range(n): lo[i]=int(next(it));hi[i]=int(next(it))
    return dict(n=n,L0=L0,B=B,Q=Q,O=O,pin=pin,pout=pout,S=S,R=R,E=E,lo=lo,hi=hi)
def cost(d,order):
    T=d['L0'];c=0
    for i in order:
        c+=int(d['pin'][i])*T+int(d['pout'][i])*int(d['O'][i]);T+=int(d['O'][i])
    return c
def score(d,order):
    import math
    G=sum(d['S'][order[k],order[k+1]] for k in range(len(order)-1))
    E=sum(d['R'][order[k],order[k+1]] for k in range(len(order)-1))
    C=cost(d,order);n=d['n']
    U=d['Q'].sum()+100*(n-1)
    return 100*(d['Q'].sum()+G)/U*math.exp(-C/d['B'])*math.exp(-0.002*E),G,E,C
