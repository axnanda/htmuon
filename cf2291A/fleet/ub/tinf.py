# g4's infinite-time total on the judge, redone with the judge/local speed factor (pv2/timecal.py: judge t s = local a*t s).
# Judge-scaled total at local time T = sum_t J_t * v2_t(T) / v2_t(4.6*a), J_t = judge g4 4.6 s (mean of 3 runs), v2 on
# instance s1 (4.6/7.8 s: mean of solver seeds 1,2; 18.4/60/300 s: one run). v2_t(4.6a) from the 7.8 s runs + fitted curve.
import math,os,sys
import numpy as np
P='../pv2'
exec(open(P+'/tjudge.py').read())
G={'__file__':os.path.abspath(P+'/timecal.py'),'__name__':'timecal'}; exec(open(P+'/timecal.py').read(),G); L=G['L']
J={t:(r1[t-1]+r2[t-1]+r3[t-1])/3 for t in range(1,26)}
def v(path): return float(open(path).read())
def v2(t,T):
    b=f'p{t:02d}_s1.pts'
    if T==4.6: return sum(v(f'{P}/runs/fin2_g4_s{s}/{b}') for s in (1,2))/2
    if T==7.8: return sum(v(f'{P}/runs/tl7.8_s{s}/{b}') for s in (1,2))/2
    return v({18.4:f'runs/l18_s1/{b}',60:f'{P}/runs/h60_s1/{b}',300:f'runs/l300_s1/{b}'}[T])
def den(t,a):   # v2 at local 4.6*a s
    x=4.6*a
    if abs(x-4.6)<1e-9: return v2(t,4.6)
    return v2(t,7.8)*math.exp((L(t,x)-L(t,7.8))/100)
def fitinf(ts,tot):
    best=None
    for b in np.linspace(0.1,2.0,191):
        X=np.stack([np.ones(len(ts)),-np.array(ts)**-b],1); c=np.linalg.lstsq(X,np.array(tot),rcond=None)[0]
        e=float(np.sum((X@c-np.array(tot))**2))
        if c[1]>0 and (best is None or e<best[0]): best=(e,b,c[0])
    return best
for a,lab in ((1.0,'a=1 (old assumption; J = 3-run mean)'),(1.54,'a=1.54 (CI low)'),(1.86,'a=1.86 (fit)'),(2.32,'a=2.32 (CI high)')):
    tots=[sum(J.values())]; ts=[4.6]
    for T in (18.4,60,300):
        tots.append(sum(J[t]*v2(t,T)/den(t,a) for t in range(1,26))); ts.append(T/a)
    e,b,Ti=fitinf(ts,tots)
    print(f"{lab:38s} judge-equiv s {ts[1]:6.1f} {ts[2]:6.1f} {ts[3]:6.1f}: totals {tots[0]:.2f} {tots[1]:.2f} {tots[2]:.2f} {tots[3]:.2f}  -> T_inf {Ti:.2f} (b {b:.2f}, sse {e:.2f})")
a=1.86
print("\nper test at a=1.86: judge 4.6 s (3-run mean), judge-scaled 300 s local (= judge 161 s), gain %")
for t in range(1,26):
    x=J[t]*v2(t,300)/den(t,a); print(f"{t:3d} {J[t]:7.3f} {x:7.3f} {100*math.log(x/J[t]):+6.2f}")

# asymptote with the decay exponent fixed (4 points cannot fix b), and per-test curves on instance s1 over 0.4..300 s
print("\nT_inf with b fixed (judge-equivalent seconds as x):")
for a in (1.0,1.86):
    tots=[sum(J.values())]+[sum(J[t]*v2(t,T)/den(t,a) for t in range(1,26)) for T in (18.4,60,300)]; ts=[4.6]+[T/a for T in (18.4,60,300)]
    out=[]
    for b in (0.3,0.5,0.58,0.8):
        X=np.stack([np.ones(4),-np.array(ts)**-b],1); c=np.linalg.lstsq(X,np.array(tots),rcond=None)[0]
        out.append(f"b={b}: {c[0]:.1f} (rms {math.sqrt(np.mean((X@c-np.array(tots))**2)):.2f})")
    print(f"  a={a}: "+"   ".join(out))
TS=[0.4,0.6,0.8,1.0,1.25,1.6,2.2,4.6,7.8]; D={0.4:'tl0.4_s',0.6:'tl0.6_s',0.8:'tl0.8_s',1.0:'t1_g4_s',1.25:'tl1.25_s',1.6:'tl1.6_s',2.2:'tl2.2_s',4.6:'fin2_g4_s',7.8:'tl7.8_s'}
tot={};
for a in (1.0,1.86):
    s_inf=0; s_300=0
    for t in range(1,26):
        b_=f'p{t:02d}_s1.pts'
        xs=TS+[18.4,60,300]; ys=[100*math.log(sum(v(f'{P}/runs/{D[T]}{s}/{b_}') for s in (1,2))/2) for T in TS]+[100*math.log(v2(t,T)) for T in (18.4,60,300)]
        best=None
        for bb in np.linspace(0.05,3,296):
            X=np.stack([np.ones(len(xs)),-np.array(xs)**-bb],1); c=np.linalg.lstsq(X,np.array(ys),rcond=None)[0]
            e=float(np.sum((X@c-np.array(ys))**2))
            if c[1]>=0 and (best is None or e<best[0]): best=(e,bb,c)
        e,bb,c=best; Lx=lambda x: c[0]-c[1]*x**-bb
        s_inf+=J[t]*math.exp((c[0]-Lx(4.6*a))/100); s_300+=J[t]*math.exp((Lx(300)-Lx(4.6*a))/100)
    print(f"per-test power-law curves on instance s1 (0.4-300 s), a={a}: judge-scaled local 300 s {s_300:.2f}, asymptote {s_inf:.2f}")
