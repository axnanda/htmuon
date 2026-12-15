# noise model for the mismatch: the judge observes ONE instance, ONE run per solver.
# expected sd of judge diff ln(X/g4) around the family mean = sqrt(var_inst(diff) + var_run(X) + var_run(g4))
import sys,os,math,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); from judge_hist import SOL,D1,S7,G4
J={'sol':SOL,'d1':D1,'s7':S7,'g4':G4}
P=collections.defaultdict(dict)
for l in open(sys.argv[1]):
    b,s,v,p=l.strip().split(','); P[(int(b[1:3]),b)][(int(s),v)]=float(p)
tests=sorted({k[0] for k in P})
LOOSE={1,2,6,10,11,14,15,19,23,24}; MID={3,4,8,16,17,21}
out=collections.defaultdict(list)
print("test solver | v2 mean diff | sd_inst(diff) sd_run(X) sd_run(g4) -> sd_pred | judge diff | z")
for t in tests:
    insts=[k for k in P if k[0]==t]
    for v in ['sol','d1','s7']:
        if t not in J[v]: continue
        dm=[];rx=[];rg=[]
        for k in insts:
            d=[100*math.log(P[k][(s,v)]/P[k][(s,'g4')]) for s in (1,2)]
            dm.append(sum(d)/2)
            rx.append(100*math.log(P[k][(1,v)]/P[k][(2,v)])/math.sqrt(2)); rg.append(100*math.log(P[k][(1,'g4')]/P[k][(2,'g4')])/math.sqrt(2))
        m=sum(dm)/len(dm); sdi=(sum((x-m)**2 for x in dm)/(len(dm)-1))**.5
        sdx=(sum(x*x for x in rx)/len(rx))**.5; sdg=(sum(x*x for x in rg)/len(rg))**.5
        # instance-level sd of the 2-run mean diff contains run noise/2; remove it
        vi=max(0.0,sdi**2-(sdx**2+sdg**2)/2)
        sdp=max(0.05,math.sqrt(vi+sdx**2+sdg**2+sdi**2/len(dm)))
        jd=100*math.log(J[v][t]/J['g4'][t]); z=(m-jd)/sdp
        out[v].append((t,m,jd,sdp,z))
        print(f"{t:2d} {v:3s} | {m:+6.2f} | {math.sqrt(vi):5.2f} {sdx:5.2f} {sdg:5.2f} -> {sdp:5.2f} | {jd:+6.2f} | z {z:+5.2f}")
print()
for v in ['sol','d1','s7']:
    for name,S in [('loose',LOOSE),('mid',MID),('other',None)]:
        rr=[r for r in out[v] if (S is not None and r[0] in S) or (S is None and r[0] not in LOOSE|MID)]
        zs=[r[4] for r in rr]; 
        print(f"{v:3s} {name:5s}: n={len(zs)} mean z {sum(zs)/len(zs):+.2f}  sum z/sqrt(n) {sum(zs)/math.sqrt(len(zs)):+.2f}  chi2 {sum(z*z for z in zs):.1f} (df {len(zs)})  |z|>2: {[r[0] for r in rr if abs(r[4])>2]}")
