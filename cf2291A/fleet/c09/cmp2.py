import sys, numpy as np
def load(fn):
    t=open(fn).read().split(); it=iter(t)
    n=int(next(it)); L0=int(next(it)); B=int(next(it))
    O=[];PI=[]
    for i in range(n): next(it);O.append(int(next(it)));PI.append(int(next(it)));next(it)
    for _ in range(2*n*n): next(it)
    m=int(next(it)); E=[(int(next(it))-1,int(next(it))-1) for _ in range(m)]
    lo=[];hi=[]
    for i in range(n): lo.append(int(next(it)));hi.append(int(next(it)))
    return n,np.array(O),np.array(PI),E,np.array(lo),np.array(hi)
n,O,PI,E,lo,hi=load(sys.argv[1])
A=[int(x)-1 for x in open(sys.argv[2]).read().split()]; Bo=[int(x)-1 for x in open(sys.argv[3]).read().split()]
pa=np.empty(n,int);pa[A]=np.arange(n);pb=np.empty(n,int);pb[Bo]=np.arange(n)
key=O/PI; sm=np.empty(n,int); sm[np.argsort(key,kind='stable')]=np.arange(n)
full=(lo==1)&(hi==n)
d=np.abs(pa-pb)
print('moved>0 %.2f  >5 %.2f  >20 %.3f  >50 %.3f | full agents: >20 %.3f (n=%d)  windowed: >20 %.3f'%(np.mean(d>0),np.mean(d>5),np.mean(d>20),np.mean(d>50),np.mean(d[full]>20),full.sum(),np.mean(d[~full]>20)))
ea=set(zip(A[:-1],A[1:])); eb=set(zip(Bo[:-1],Bo[1:]))
print('common edges %.3f'%(len(ea&eb)/(n-1)))
print('|pos-smith| full: A mean %.1f p90 %.0f ; B mean %.1f ; windowed A mean %.1f'%(np.mean(np.abs(pa-sm)[full]),np.percentile(np.abs(pa-sm)[full],90),np.mean(np.abs(pb-sm)[full]),np.mean(np.abs(pa-sm)[~full])))
