# v2 as a response model: per test, compare v2-predicted solver differences with the judge's.
import sys,os,math,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); from judge_hist import SOL,D1,S7,G4,PROBE
J={'sol':SOL,'d1':D1,'s7':S7,'g4':G4}
res=sys.argv[1]; ref=sys.argv[2] if len(sys.argv)>2 else 'g4'
pts=collections.defaultdict(dict)   # (test) -> {(inst,seed,solver):pts}
for l in open(res):
    b,s,v,p=l.strip().split(','); t=int(b[1:3]); pts[t][(b,int(s),v)]=float(p)
solvers=sorted({k[2] for t in pts for k in pts[t]})
LOOSE={1,2,6,10,11,14,15,19,23,24}; MID={3,4,8,16,17,21}
print(f"per test: v2 paired diff 100*ln(X/{ref}) (mean ± se over instance×seed pairs)  vs  judge 100*ln(X/{ref})  ->  mismatch = v2 - judge")
rows=[]
for t in sorted(pts):
    line=f"{t:2d} "
    for v in solvers:
        if v==ref: continue
        d=[100*math.log(pts[t][(b,s,v)]/pts[t][(b,s,ref)]) for (b,s,vv) in pts[t] if vv==v and (b,s,ref) in pts[t] and pts[t][(b,s,ref)]>0 and pts[t][(b,s,v)]>0]
        if not d: continue
        m=sum(d)/len(d); se=(sum((x-m)**2 for x in d)/max(1,len(d)-1))**.5/len(d)**.5
        if v in J and t in J[v] and t in J[ref]:
            jd=100*math.log(J[v][t]/J[ref][t]); mm=m-jd; rows.append((t,v,m,se,jd,mm))
            line+=f"| {v}: v2 {m:+6.2f}±{se:4.2f} judge {jd:+6.2f} mis {mm:+6.2f} "
        else: line+=f"| {v}: v2 {m:+6.2f}±{se:4.2f} "
    print(line)
print()
for v in [x for x in solvers if x!=ref and x in J]:
    for name,S in [('all',None),('loose',LOOSE),('mid',MID),('other',None)]:
        rr=[r for r in rows if r[1]==v and (S is None and name=='all' or (S is not None and r[0] in S) or (name=='other' and r[0] not in LOOSE|MID))]
        if not rr: continue
        mm=[r[5] for r in rr]; m=sum(mm)/len(mm); sd=(sum((x-m)**2 for x in mm)/max(1,len(mm)-1))**.5
        vm=sum(r[2] for r in rr)/len(rr); jm=sum(r[4] for r in rr)/len(rr)
        print(f"{v:4s} {name:5s} n={len(rr):2d}: v2 {vm:+.3f}  judge {jm:+.3f}  mismatch {m:+.3f} (sd over tests {sd:.3f}, se {sd/len(mm)**.5:.3f})")
# absolute residuals per solver (v2 mean / judge)
print("\nabsolute residual 100*ln(v2 mean / judge) per solver, per test:")
for t in sorted(pts):
    line=f"{t:2d}"
    for v in solvers:
        if v in J and t in J[v]:
            xs=[pts[t][k] for k in pts[t] if k[2]==v]
            if xs: line+=f"  {v}:{100*math.log(sum(xs)/len(xs)/J[v][t]):+6.2f}"
    print(line)
