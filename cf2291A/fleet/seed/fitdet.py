import numpy as np, collections
rate={}
for fn in ['seed/detrate.txt','seed/detrate_b.txt']:
    for l in open(fn):
        f=l.split(); v=dict(x.split('=',1) for x in f[1:] if '=' in x)
        if int(v['iters'])>=int(v['maxIt']): rate[f[0]]=int(v['iters'])/float(v['cpu'])
rows=[]
for name,r in sorted(rate.items()):
    t=open('v21/inst/%s.txt'%name).read().split(); N=int(t[0]); p=3+4*N+2*N*N; M=int(t[p]); w=t[p+1+2*M:p+1+2*M+2*N]
    full=sum(1 for i in range(N) if int(w[2*i])<=1 and int(w[2*i+1])>=N)/N
    S=np.array(t[3+4*N:3+4*N+N*N],float).reshape(N,N); z0=(S[~np.eye(N,dtype=bool)]==0).mean()
    rows.append((name,N,M,full,z0,np.log2(r)))
X=np.array([[1,np.log2(r[1]),r[3],np.log2(1+r[2]/r[1]),float(r[4]>=0.3)] for r in rows]); y=np.array([r[5] for r in rows])
c=np.linalg.lstsq(X,y,rcond=None)[0]; pred=X@c; res=y-pred
print('n=%d coef [1,log2N,full,log2(1+M/N),sparse]:'%len(rows),' '.join('%.4f'%x for x in c))
print('resid sd %.3f  max %.3f  min %.3f'%(res.std(),res.max(),res.min()))
for r,e in zip(rows,res):
    if abs(e)>0.2: print('  ',r[0],'resid %+.3f'%e)
