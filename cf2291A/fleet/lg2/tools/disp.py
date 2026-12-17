# disp.py INST SHORT LONG [LONG2]: which agents are displaced (>20 positions) between short and long; input/short-order features.
import sys, numpy as np
sys.path.insert(0,__import__('os').path.dirname(__file__))
from instinfo import load
d=load(sys.argv[1]);n=d['n'];S=d['S'];R=d['R'];O=d['O'];PI=d['PI'];B=d['B']
def rd(fn): return [int(x)-1 for x in open(fn).read().split()]
sh=rd(sys.argv[2]);lg=rd(sys.argv[3])
ps=np.zeros(n,int);pl=np.zeros(n,int)
for k,v in enumerate(sh):ps[v]=k
for k,v in enumerate(lg):pl[v]=k
disp=np.abs(ps-pl)
QG=d['Q'].sum()+np.mean([S[a,b] for a,b in zip(sh,sh[1:])])*(n-1)
# features
ratio=O/PI; rrank=np.argsort(np.argsort(ratio))/n
w=d['hi']-d['lo']+1
deg=np.zeros(n);
for u,v in d['E']:deg[u]+=1;deg[v]+=1
V=S/QG-0.002*R  # edge value
np.fill_diagonal(V,-1)
top=np.sort(V,axis=1)[:,-5:].mean(1)+np.sort(V,axis=0)[-5:,:].mean(0)
# edge value in the short order
ev=np.zeros(n)
for k,v in enumerate(sh):
    a=V[sh[k-1],v] if k>0 else 0; b=V[v,sh[k+1]] if k<n-1 else 0
    ev[v]=a+b
evl=np.zeros(n)
for k,v in enumerate(lg):
    a=V[lg[k-1],v] if k>0 else 0; b=V[v,lg[k+1]] if k<n-1 else 0
    evl[v]=a+b
big=disp>20
def corr(x,y): return np.corrcoef(x,y)[0,1]
print("displaced>20: %d  mean disp %.1f"%(big.sum(),disp.mean()))
for name,x in [("smith rank",rrank),("O",O),("PI",PI),("window",w),("prec deg",deg),("top5 in+out V",top),("short edge value",ev),("long edge value",evl),("gain edge value",evl-ev),("short pos",ps/n)]:
    print("%-18s corr(disp) %+.3f   mean displaced %.4g  mean others %.4g"%(name,corr(x,disp),x[big].mean(),x[~big].mean()))
# signed displacement vs position: do agents move earlier or later?
sd=pl-ps
print("signed displacement of displaced: mean %+.1f ; fraction moving later %.2f"%(sd[big].mean(),(sd[big]>0).mean()))
# is the edge gain concentrated on displaced agents? sum of (evl-ev) over displaced vs others (each edge counted twice)
print("sum edge value gain: displaced %.4f%%  others %.4f%%  (half of these sums = edge contribution in log-%%)"%(50*(evl-ev)[big].sum()*1,50*(evl-ev)[~big].sum()))
if len(sys.argv)>4:
    l2=rd(sys.argv[4]);p2=np.zeros(n,int)
    for k,v in enumerate(l2):p2[v]=k
    d2=np.abs(p2-pl);ds2=np.abs(p2-ps)
    print("long2 vs long: disp>20 %d; long2 vs short: %d; overlap of displaced sets (long-short & long2-short): %d"%((d2>20).sum(),(ds2>20).sum(),(big&(ds2>20)).sum()))
