#!/usr/bin/env python3
"""Time-sensitivity calibration of proxy v2 against the judge (fleet/pv2, 2026-12-15).

Judge data (tjudge.py): sol_g4 at TL 1.0 s (one run) and 4.6 s (three runs) per test; probe solver at 0.2 s
(probes/decoded.json col 12).  v2 data (runs/, not committed; regenerate with the commands below):
  g4  TL 0.4 0.6 0.8 1.0 1.25 1.6 2.2 4.6 7.8 s, solver seeds 1,2, all 100 instances  -> runs/tl<T>_s<seed>
      (TL 1.0 = runs/t1_g4_s*, TL 4.6 = runs/fin2_g4_s*)    e.g.  TL=1.6 SEED=1 P=4 ./benchp.sh ./sol_g4 DIR proxy2/inst/*.txt
  probe solver = probes/probe5.cpp with  TL=0.2;}  ->  TL=getenv("PTL")?atof(getenv("PTL")):0.2;}  and its CPU burn
      removed (while(cpuNow()<tg) -> while(false&&...)), PTL 0.15 0.2 0.3 0.4 0.6 -> runs/pr<T>_s<seed>
Model per test: v2 mean log score L(T) = Linf - A*T^-b fitted to the g4 sweep.  Noise per test: single 1.0 s run sd
(pooled over TL 0.8-2.2), 4.6 s run sd, instance-to-instance sd of the gain (run noise removed), curve-fit residual.
Speed mapping judge TL t -> local TL: (a) pure scale T = a*t;  (b) setup + speed  T = o + s*(t - r*o), o = measured
local setup time of the test (sol_g4 TL=0.001 wall), fitted jointly with the 0.2 s probe data.
"""
import math,os,json
import numpy as np
H=os.path.dirname(os.path.abspath(__file__)); R=H+'/runs'
exec(open(H+'/tjudge.py').read())
dec={int(r[0]):r for r in json.load(open(H+'/../../probes/decoded.json'))}
G4={0.4:'tl0.4_s',0.6:'tl0.6_s',0.8:'tl0.8_s',1.0:'t1_g4_s',1.25:'tl1.25_s',1.6:'tl1.6_s',2.2:'tl2.2_s',4.6:'fin2_g4_s',7.8:'tl7.8_s'}
POOL=[0.8,1.0,1.25,1.6,2.2]; PT=[0.15,0.2,0.3,0.4,0.6]
o={1:.072,2:.081,3:.100,4:.076,5:.085,6:.096,7:.033,8:.073,9:.079,10:.096,11:.065,12:.079,13:.096,14:.077,15:.094,16:.061,
   17:.081,18:.092,19:.071,20:.015,21:.075,22:.084,23:.096,24:.033,25:.083}
def pts(d,t,k,s): return float(open(f'{R}/{d}{s}/p{t:02d}_s{k}.pts').read())
def curve(d,t):   # mean over instances of log(mean over seeds) (%), per-instance values, seed-pair log diffs (%)
    v=[];dd=[]
    for k in (1,2,3,4):
        a=[pts(d,t,k,s) for s in (1,2)]; v.append(100*math.log(sum(a)/2)); dd.append(100*math.log(a[0]/a[1]))
    return sum(v)/4,v,dd
T={}
for t in range(1,26):
    c={x:curve(d,t) for x,d in G4.items()}
    Ts=np.array(sorted(G4)); y=np.array([c[x][0] for x in Ts]); best=None
    for b in np.linspace(0.05,4,400):
        X=np.stack([np.ones_like(Ts),-Ts**-b],1); cf=np.linalg.lstsq(X,y,rcond=None)[0]
        if cf[1]<0: continue
        e=float(np.sum((X@cf-y)**2))
        if best is None or e<best[0]: best=(e,b,cf)
    e,b,cf=best
    d1=[x for P in POOL for x in c[P][2]]; s1=math.sqrt(sum(x*x for x in d1)/len(d1)/2)
    s4=math.sqrt(sum(x*x for x in c[4.6][2])/4/2)
    gi=[c[4.6][1][k]-c[1.0][1][k] for k in range(4)]; gm=sum(gi)/4
    si=math.sqrt(max(0,sum((x-gm)**2 for x in gi)/3-(s1*s1+s4*s4)/2))
    J=[r1[t-1],r2[t-1],r3[t-1]]; jm=sum(J)/3; jg=100*math.log(jm/j1[t-1])
    js4=100*math.sqrt(sum((math.log(x/jm))**2 for x in J)/2)      # judge 4.6 s run sd from its 3 runs
    se=math.sqrt(si*si+s1*s1+s4*s4/3+e/max(1,len(Ts)-3))
    p=[curve(f'pr{x}_s',t) for x in PT]
    p02=math.sqrt(sum(x*x for x in p[1][2])/4/2); pi=[p[1][1][k] for k in range(4)]; pm=sum(pi)/4
    psi=math.sqrt(max(0,sum((x-pm)**2 for x in pi)/3-p02**2/2))
    pg=100*math.log(jm/dec[t][12])
    T[t]=dict(Li=cf[0],A=cf[1],b=b,jg=jg,js4=js4,s1=s1,s4=s4,si=si,se=se,raw=gm,pl=[x[0] for x in p],pg=pg,
              pse=math.sqrt(psi**2+p02**2+s4**2/3+e/max(1,len(Ts)-3)))
def L(t,x): d=T[t]; return d['Li']-d['A']*x**-d['b']
def zg(t,lo,hi): d=T[t]; return (d['jg']-(L(t,hi)-L(t,lo)))/d['se']
def zp(t,lo,hi):
    d=T[t]; y=np.interp(math.log(lo),[math.log(x) for x in PT],d['pl']); return (d['pg']-(L(t,hi)-y))/d['pse']
XG={4:'starved',22:'starved?',20:'solved'}; XP={20:'solved',13:'judge start worse'}
UG=[t for t in range(1,26) if t not in XG]; UP=[t for t in range(1,26) if t not in XP]
grid=np.exp(np.linspace(math.log(0.5),math.log(6),700))
def fit1(ts):
    cs=np.array([sum(zg(t,a,4.6*a)**2 for t in ts) for a in grid]); i=int(np.argmin(cs))
    ci=grid[cs<=cs[i]+1]; return grid[i],ci.min(),ci.max(),cs[i],sum(zg(t,1,4.6)**2 for t in ts)
a,alo,ahi,ca,c1=fit1(UG)
Teq=lambda t,x,s,r: max(0.02,o[t]+s*(x-r*o[t]))
best=None
for s in np.linspace(0.8,4.0,161):
    for r in np.linspace(0.0,3.0,121):
        c=sum(zg(t,Teq(t,1,s,r),Teq(t,4.6,s,r))**2 for t in UG)+sum(zp(t,Teq(t,.2,s,r),Teq(t,4.6,s,r))**2 for t in UP)
        if best is None or c<best[0]: best=(c,s,r)
cj,sj,rj=best
c11=sum(zg(t,1,4.6)**2 for t in UG)+sum(zp(t,.2,4.6)**2 for t in UP)
if __name__=='__main__':
    print(f"(a) pure scale, g4 1.0/4.6 data: a = {a:.2f} (68% CI {alo:.2f}-{ahi:.2f}), chi2 {ca:.1f} on {len(UG)-1} dof; a=1: chi2 {c1:.1f}")
    for k,ts in (('loose',[1,2,6,10,11,13,14,15,19,23,24]),('mid/constrained',[3,5,7,8,9,12,16,17,18,21,25])):
        f=fit1(ts); print(f"    family {k}: a = {f[0]:.2f} ({f[1]:.2f}-{f[2]:.2f}), chi2 {f[3]:.1f} on {len(ts)-1} dof")
    print(f"(b) setup+speed, g4 1.0/4.6 + probe 0.2 s: s = {sj:.2f}, r = {rj:.2f}, chi2 {cj:.1f} on {len(UG)+len(UP)-2} dof;"
          f" identical machines chi2 {c11:.1f};  judge 0.2/1.0/4.6 s -> local {Teq(10,.2,sj,rj):.2f}/{Teq(10,1,sj,rj):.2f}/{Teq(10,4.6,sj,rj):.2f} s (n=500)")
    print()
    print("| test | judge gain 1.0→4.6 s | judge 4.6 s sd (3 runs) / v2 | v2 gain, same TL | v2 1-run sd | z (a=1) | v2 gain, TL×%.2f | z | local s = judge 1.0 s | z probe 0.2 s (b) | verdict |"%a)
    print("|---|---|---|---|---|---|---|---|---|---|---|")
    for t in range(1,26):
        d=T[t]; z1=zg(t,1,4.6); va=L(t,4.6*a)-L(t,a); za=zg(t,a,4.6*a); zb=zp(t,Teq(t,.2,sj,rj),Teq(t,4.6,sj,rj))
        x=d['jg']/d['A']+(4.6*a)**-d['b'] if d['A']>0 else -1; ts=x**(-1/d['b']) if x>0 else float('inf')
        v='ok' if abs(za)<2 else ('v2 converges too fast (marginal)' if za>0 else 'v2 too slow')
        if t in XG: v={'starved':'judge run CPU-starved (v2 says ≈0.45 local s of search)','starved?':'ok (judge run possibly starved)','solved':'solved, no information'}[XG[t]]
        pz='–' if t in XP else f'{zb:+.1f}'
        if t==13: pz='judge 0.2 s score below v2\'s zero-search start'
        print(f"| {t} | {d['jg']:+.2f} % | {d['js4']:.2f} / {d['s4']:.2f} | {d['raw']:+.2f} % | {d['s1']:.2f} | {z1:+.1f} | {va:+.2f} % | {za:+.1f} | {ts:.2f} | {pz} | {v} |")
