# edgeage.py SHORTFINAL SHORTSNAP LONG1 LONG2: occupancy and formation time (last el at which the edge appears for good) of the short final's edges,
# split by whether both / one / neither long run has them
import sys
def rd(fn): return [int(x) for x in open(fn).read().split()]
sh=rd(sys.argv[1]);l1=rd(sys.argv[3]);l2=rd(sys.argv[4])
E=lambda o:set(zip(o,o[1:]))
es,e1,e2=E(sh),E(l1),E(l2)
snaps=[];els=[]
for line in open(sys.argv[2]):
    t=line.split();els.append(float(t[0]));snaps.append(E([int(x) for x in t[8:]]))
def stats(group):
    occ=[];born=[]
    for e in group:
        pres=[e in s for s in snaps]
        occ.append(sum(pres)/len(pres))
        # formation: first el after which the edge is present in all later snapshots
        k=len(pres)
        while k>0 and pres[k-1]:k-=1
        born.append(els[k] if k<len(els) else 1.0)
    occ.sort();born.sort();m=len(occ)
    return m,sum(occ)/m,born[m//4],born[m//2],born[3*m//4]
for name,g in [("in both long",es&e1&e2),("in one long",(es&(e1|e2))-(e1&e2)),("in neither",es-(e1|e2))]:
    print("%-14s n=%3d occupancy %.3f  stable-since el quartiles %.2f %.2f %.2f"%((name,)+stats(g)))
