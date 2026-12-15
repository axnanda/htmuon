import sys,numpy as np,math
sys.path.insert(0,'/tmp/claude-0/s/762452622791/scratchpad/tools')
from inst import *
d=load(sys.argv[1]); order=[int(x)-1 for x in open(sys.argv[2]).read().split()]
n=d['n'];O=d['O'];pin=d['pin'];B=d['B'];Qs=d['Q'].sum()
sc,G,E,C=score(d,order);QG=Qs+G
V=d['S']/QG-0.002*d['R']
F=lambda o: math.log(score(d,o)[0])
F0=F(order)
ev=np.array([V[order[k],order[k+1]] for k in range(n-1)])
succ=[[] for _ in range(n)]
for u,v in d['E']: succ[u].append(v)
print('F0',F0,'edge V mean %.2e'%ev.mean(), 'weakest 10%% mean %.2e'%np.sort(ev)[:n//10].mean())
for k in [10,20,40,80,160]:
    cut=set(np.argsort(ev)[:k])
    chains=[];cur=[order[0]]
    for t in range(n-1):
        if t in cut: chains.append(cur);cur=[order[t+1]]
        else: cur.append(order[t+1])
    chains.append(cur)
    # sort chains by ratio, respecting precedence greedily (topological with smith priority)
    cid={};[cid.__setitem__(a,i) for i,c in enumerate(chains) for a in c]
    import heapq
    nc=len(chains);indeg=[0]*nc;cs=[set() for _ in range(nc)]
    for u,v in d['E']:
        a,b=cid[u],cid[v]
        if a!=b and b not in cs[a]: cs[a].add(b);indeg[b]+=1
    ratio=[sum(O[c])/max(1,sum(pin[c])) for c in chains]
    h=[(ratio[i],i) for i in range(nc) if indeg[i]==0];heapq.heapify(h);no=[]
    while h:
        _,i=heapq.heappop(h);no+=chains[i]
        for j in cs[i]:
            indeg[j]-=1
            if indeg[j]==0: heapq.heappush(h,(ratio[j],j))
    if len(no)<n: print(k,'cycle in chain graph');continue
    s2,G2,E2,C2=score(d,no)
    print('k=%d chains=%d: cost %.4f -> %.4f  edges G %.0f->%.0f E %.1f->%.1f  dF %+.4f'%(k,nc,C/B,C2/B,G,G2,E,E2,math.log(s2)-F0))
