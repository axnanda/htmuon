import sys
# traj.py SNAPFILE FINALORDER : evolution of current state vs final order
def rd(fn):
    return [int(x) for x in open(fn).read().split()]
snaps=[]
for line in open(sys.argv[1]):
    t=line.split()
    hdr=t[:8];o=[int(x) for x in t[8:]]
    snaps.append((float(hdr[0]),float(hdr[1]),float(hdr[2]),o))
fin=rd(sys.argv[2]);n=len(fin)
pf={v:k for k,v in enumerate(fin)}
ef=set(zip(fin,fin[1:]))
step=int(sys.argv[3]) if len(sys.argv)>3 else 10
print("   el        T        f     common_edges  mean|dpos|  >20  >50")
for k,(el,T,f,o) in enumerate(snaps):
    if k%step and k!=len(snaps)-1: continue
    ce=sum(1 for e in zip(o,o[1:]) if e in ef)
    d=[abs(i-pf[v]) for i,v in enumerate(o)]
    print("%6.3f %9.3e %9.5f %5d %9.1f %5d %5d"%(el,T,f,ce,sum(d)/n,sum(1 for x in d if x>20),sum(1 for x in d if x>50)))
