import math,os
__file__j=os.path.abspath('judge.py');exec(compile(open(__file__j).read().replace("'__file__' in dir()",'True').replace('__file__',repr(__file__j)),__file__j,'exec'))
def cb(t,S,R):
    p=P[t];N=p['N']-2 if p['N']>=300 else p['N'];Q=p['Q']*N;U=Q+100*(N-1);G=S*(N-1);E=R*(N-1)
    return math.log(100*(Q+G)/U*math.exp(-0.002*E)/score[t])
print("test smith/B | implied C/B: center  [Slo,Rhi]..[Shi,Rlo]  | feasible?")
for t in range(1,26):
    if t not in B: continue
    (sl,sh),(rl,rh)=B[t]
    if t in (9,22): sl=66
    c=cb(t,(sl+sh)/2,(rl+rh)/2);lo=cb(t,sl,rh);hi=cb(t,sh,rl)
    print(f"{t:3d}  {P[t]['smith']:.3f} | {c:.3f}  [{lo:.3f} .. {hi:.3f}] | {'OK' if hi>=P[t]['smith'] else 'INCONSISTENT'}{'  (center<smith)' if c<P[t]['smith'] else ''}")
