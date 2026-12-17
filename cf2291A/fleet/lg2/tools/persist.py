# persist.py SNAP [step]: persistence of edges and positions relative to the first snapshot; drift statistics
import sys
rows=[]
for line in open(sys.argv[1]):
    t=line.split();rows.append((float(t[0]),float(t[1]),float(t[2]),int(t[6]),[int(x) for x in t[8:]]))
step=int(sys.argv[2]) if len(sys.argv)>2 else 5
t0,_,f0,_,o0=rows[0];n=len(o0)
p0={v:k for k,v in enumerate(o0)};e0=set(zip(o0,o0[1:]))
print("   time      iters      f    df%%   edges_kept  mean|dpos|  >20  >50   Smith-profile-shift")
for k,(t,T,f,it,o) in enumerate(rows):
    if k%step and k!=len(rows)-1:continue
    ek=sum(1 for e in zip(o,o[1:]) if e in e0)
    d=[abs(i-p0[v]) for i,v in enumerate(o)]
    print("%7.2f %10d %.5f %+6.3f %5d %9.1f %5d %5d"%(t,it,f,100*(f-f0),ek,sum(d)/n,sum(1 for x in d if x>20),sum(1 for x in d if x>50)))
