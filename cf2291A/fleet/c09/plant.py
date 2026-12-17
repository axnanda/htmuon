#!/usr/bin/env python3
"""plant.py unc IN OUT                      -> same instance with M=0 and all windows [1,N]
   plant.py plant IN ORDER OUT key=val ...  -> same S,R,Q,O,pin,pout,L0,B; precedence and windows regenerated around ORDER
      keys: M full pin span wfrac wdist(u2|exp) seed      (gen6 'pairs' precedence + windows logic, hidden order := ORDER)"""
import sys, numpy as np
def tokens(fn): return open(fn).read().split()
mode=sys.argv[1]
t=tokens(sys.argv[2]); n=int(t[0]); head=3+4*n+2*n*n
body=t[:head]
def write(out,edges,l,r):
    with open(out,'w') as f:
        f.write(' '.join(body[:3])+'\n')
        for i in range(n): f.write(' '.join(body[3+4*i:3+4*i+4])+'\n')
        o=3+4*n
        for i in range(2*n): f.write(' '.join(body[o+i*n:o+(i+1)*n])+'\n')
        f.write('%d\n'%len(edges))
        for u,v in sorted(edges): f.write('%d %d\n'%(u+1,v+1))
        for i in range(n): f.write('%d %d\n'%(l[i],r[i]))
if mode=='unc':
    write(sys.argv[3],[],[1]*n,[n]*n); sys.exit(0)
order=[int(x)-1 for x in open(sys.argv[3]).read().split()]; assert sorted(order)==list(range(n))
out=sys.argv[4]; kw=dict(M='0',full='0.25',pin='0',span='1.0',wfrac='0.1',wdist='u2',seed='1')
for x in sys.argv[5:]: k,v=x.split('=',1); kw[k]=v
rng=np.random.default_rng(int(kw['seed'])*7919+n+424242)
hp=np.array(order); pos=np.empty(n,int); pos[hp]=np.arange(n)
M=int(kw['M']); spanN=max(1,int(float(kw['span'])*n)); E=set(); tries=0
while len(E)<M and tries<M*50:
    tries+=1; x=int(rng.integers(0,n)); d=int(rng.integers(1,spanN+1)); y=x+d
    if y<n: E.add((int(hp[x]),int(hp[y])))
w=float(kw['wfrac'])*n; wd=kw['wdist']
def ext():
    if wd=='u2': return int(rng.uniform(0,w+1))
    if wd=='exp': return int(rng.exponential(w/2))
    raise SystemExit('bad wdist')
l=np.ones(n,int); r=np.full(n,n)
isfull=rng.uniform(0,1,n)<float(kw['full']); nonfull=np.flatnonzero(~isfull)
npin=int(round(float(kw['pin'])*n))
pinned=set(rng.choice(nonfull,size=min(npin,len(nonfull)),replace=False).tolist()) if npin>0 else set()
for i in range(n):
    if not isfull[i]:
        if i in pinned: l[i]=r[i]=pos[i]+1
        else: l[i]=max(1,pos[i]+1-ext()); r[i]=min(n,pos[i]+1+ext())
write(out,E,l,r)
print(out,'M=%d full=%.3f pinned=%d meanW/N=%.3f'%(len(E),np.mean((l==1)&(r==n)),int(np.sum(l==r)),np.mean(r-l+1)/n))
