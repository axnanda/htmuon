import sys, heapq
# narrow.py INST ASSIGN_SOURCE OUT [mode]
#   mode 'order': ASSIGN_SOURCE is a solution order; each free agent's window := its compartment (between pins) in that order
#   mode 'comp':  ASSIGN_SOURCE has one compartment index per agent (0-based agent order)
inp,src,out=sys.argv[1],sys.argv[2],sys.argv[3]; mode=sys.argv[4] if len(sys.argv)>4 else 'order'
tok=open(inp).read().split(); N=int(tok[0]); p=3+4*N+2*N*N; M=int(tok[p]); E=[(int(tok[p+1+2*e])-1,int(tok[p+2+2*e])-1) for e in range(M)]
q=p+1+2*M; l=[int(x) for x in tok[q:q+2*N:2]]; r=[int(x) for x in tok[q+1:q+2*N:2]]
pins=sorted(set(l[a] for a in range(N) if l[a]==r[a]))
bounds=[0]+pins+[N+1]   # compartment c = (bounds[c], bounds[c+1]) exclusive
def comp_of_pos(x):
    lo,hi=0,len(bounds)-1
    for c in range(len(bounds)-1):
        if bounds[c]<x<bounds[c+1]: return c
    return -1
if mode=='order':
    order=[int(x)-1 for x in open(src).read().split()]; pos=[0]*N
    for k,a in enumerate(order): pos[a]=k+1
    comp=[comp_of_pos(pos[a]) for a in range(N)]
else:
    comp=[int(x) for x in open(src).read().split()]
nl,nr=l[:],r[:]
for a in range(N):
    if l[a]==r[a] or comp[a]<0: continue
    c=comp[a]; nl[a]=max(l[a],bounds[c]+1); nr[a]=min(r[a],bounds[c+1]-1)
    if nl[a]>nr[a]: nl[a],nr[a]=l[a],r[a]
def feasible(L,R):
    pred=[[] for _ in range(N)]; succ=[[] for _ in range(N)]
    for u,v in E: pred[v].append(u); succ[u].append(v)
    indeg=[len(pred[v]) for v in range(N)]; topo=[v for v in range(N) if indeg[v]==0]; h=0
    while h<len(topo):
        u=topo[h]; h+=1
        for v in succ[u]:
            indeg[v]-=1
            if indeg[v]==0: topo.append(v)
    lm,rm=L[:],R[:]
    for u in topo:
        for v in succ[u]: lm[v]=max(lm[v],lm[u]+1)
    for u in reversed(topo):
        for v in succ[u]: rm[u]=min(rm[u],rm[v]-1)
    cnt=[len(pred[v]) for v in range(N)]; avail=[]; rel={}
    for v in range(N):
        if cnt[v]==0: rel.setdefault(lm[v],[]).append(v)
    placed=0
    for k in range(1,N+1):
        for v in rel.pop(k,[]): heapq.heappush(avail,(rm[v],v))
        for kk in [x for x in rel if x<k]:
            for v in rel.pop(kk): heapq.heappush(avail,(rm[v],v))
        if not avail: return False
        d,v=heapq.heappop(avail)
        if d<k: return False
        for w in succ[v]:
            cnt[w]-=1
            if cnt[w]==0: rel.setdefault(max(lm[w],k+1),[]).append(w)
    return True
ok=feasible(nl,nr); undone=0
if not ok:
    # undo narrowing for agents on violated free-free precedence (comp order), then recheck
    for u,v in E:
        if comp[u]>comp[v]:
            for a in (u,v): nl[a],nr[a]=l[a],r[a]; undone+=1
    ok=feasible(nl,nr)
    if not ok: nl,nr=l[:],r[:]; undone=-1
with open(out,'w') as f:
    f.write(' '.join(tok[:q]).replace(' ','\n',0)+'\n')
    for a in range(N): f.write('%d %d\n'%(nl[a],nr[a]))
print(out,'pins',len(pins),'feasible',ok,'undone',undone,'mean width %.1f -> %.1f'%(sum(r[a]-l[a]+1 for a in range(N))/N,sum(nr[a]-nl[a]+1 for a in range(N))/N))
