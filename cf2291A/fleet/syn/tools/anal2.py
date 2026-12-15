# v2 as a response model, judge noise on both sides (g4 = 3-run judge mean; sol/d1/s7 single runs; g4@1.0s single run)
import sys,os,math,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); from judge_hist import SOL,D1,S7,G4M,G4SD,G4TL1
J={'sol':SOL,'d1':D1,'s7':S7}
P=collections.defaultdict(dict)
for l in open(sys.argv[1]):
    b,s,v,p=l.strip().split(','); P[(int(b[1:3]),b)][(int(s),v)]=float(p)
for l in open(sys.argv[2]):
    b,s,v,p=l.strip().split(','); P[(int(b[1:3]),b)][(int(s),v)]=float(p)
LOOSE={1,2,6,10,11,14,15,19,23,24}; MID={3,4,8,16,17,21}
def fam(t): return 'loose' if t in LOOSE else 'mid' if t in MID else 'other'
def runsd(insts,v):
    r=[100*math.log(P[k][(1,v)]/P[k][(2,v)])/math.sqrt(2) for k in insts]; return (sum(x*x for x in r)/len(r))**.5
out=collections.defaultdict(list); rows=[]
print("test | local g4 run sd vs judge 3-run sd | per solver: v2 diff, judge diff (vs 3-run g4 mean), z")
for t in range(1,26):
    insts=[k for k in P if k[0]==t]
    sg_loc=runsd(insts,'g4'); sg=max(sg_loc,G4SD[t])
    line=f"{t:2d} | g4 sd {sg_loc:.2f} vs J {G4SD[t]:.2f} |"
    for v in ['sol','d1','s7','g4tl1']:
        if v!='g4tl1' and t not in J[v]: continue
        dm=[sum(100*math.log(P[k][(s,v)]/P[k][(s,'g4')]) for s in (1,2))/2 for k in insts]
        m=sum(dm)/len(dm); sdi=(sum((x-m)**2 for x in dm)/(len(dm)-1))**.5
        sx=runsd(insts,v)
        vi=max(0.0,sdi**2-(sx**2+sg_loc**2)/2)
        jx=J[v][t] if v!='g4tl1' else G4TL1[t-1]
        jd=100*math.log(jx/G4M[t])
        sdp=max(0.05,math.sqrt(vi+sx**2+sg**2/3+sdi**2/len(dm)))
        z=(m-jd)/sdp
        out[v].append((t,m,jd,z)); line+=f" {v} {m:+5.2f}/{jd:+5.2f} z{z:+5.1f} |"
    print(line)
print()
for v in ['sol','d1','s7','g4tl1']:
    for f in ['loose','mid','other']:
        rr=[r for r in out[v] if fam(r[0])==f and not (v=='g4tl1' and r[0] in (4,22))]
        zs=[r[3] for r in rr]
        if not zs: continue
        mm=[r[1]-r[2] for r in rr]
        print(f"{v:5s} {f:5s} n={len(zs):2d}: mean mismatch {sum(mm)/len(mm):+.2f}  chi2 {sum(z*z for z in zs):5.1f} (df {len(zs)})  |z|>2.5: {[ (r[0],round(r[3],1)) for r in rr if abs(r[3])>2.5]}")
