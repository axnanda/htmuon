# groups.py SNAP lag [thr]: agents moving > thr positions between snapshots k and k+lag; do they move as contiguous groups?
import sys
from collections import Counter
rows=[[int(x) for x in l.split()[8:]] for l in open(sys.argv[1])]
lag=int(sys.argv[2]);thr=int(sys.argv[3]) if len(sys.argv)>3 else 20
n=len(rows[0]);gs=Counter();nm=0;pairs=0;sizes=[]
for k in range(0,len(rows)-lag,lag):
    a,b=rows[k],rows[k+lag]
    pa={v:i for i,v in enumerate(a)};pb={v:i for i,v in enumerate(b)}
    mv=[abs(pa[v]-pb[v])>thr for v in a]   # indexed by position in a
    nm+=sum(mv);pairs+=1
    i=0
    while i<n:
        if not mv[i]:i+=1;continue
        j=i
        # extend group while next agent in a also moved and is adjacent (next) in b too
        while j+1<n and mv[j+1] and pb[a[j+1]]==pb[a[j]]+1: j+=1
        gs[j-i+1]+=1;i=j+1
tot=sum(s*c for s,c in gs.items())
print("snap pairs %d, movers/pair %.1f; movers by group size (agents in groups of size s):"%(pairs,nm/max(pairs,1)))
for s in sorted(gs):
    print("  size %3d: groups %4d  agents %5d (%.1f%%)"%(s,gs[s],s*gs[s],100*s*gs[s]/tot))
