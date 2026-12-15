# Brief 5(b): v2 0.2s->4.6s time gain vs judge (submit7 / 0.2s probe) on tests 5,9,12,18,22,25; calibrated on loose+mid
import collections,math,os,sys
HERE=os.path.dirname(os.path.abspath(__file__)); DATA=HERE+'/../data'
sys.path.insert(0,HERE); from judge_hist import S7,PROBE,G4M
P=collections.defaultdict(dict)   # (b,seed) -> {key:pts}
for l in open(DATA+'/v2_4solvers_seeds12.csv'):
    b,s,v,p=l.strip().split(','); P[(b,int(s))][v+'_4.6']=float(p)
for l in open(DATA+'/b5b_runs.csv'):
    b,s,v,p=l.strip().split(','); P[(b,int(s))][v]=float(p)
for l in open(DATA+'/b5b_s8_short.csv'):   # s8 at TL 0.1/0.15/0.25
    b,s,v,p=l.strip().split(','); P[(b,int(s))][v]=float(p)
LOOSE=[1,2,6,10,11,14,15,19,23,24]; MID=[3,4,8,16,17,21]; SIX=[5,9,12,18,22,25]
def gain(t,ks,ke):
    d=[100*math.log(P[k][ke]/P[k][ks]) for k in P if int(k[0][1:3])==t and ks in P[k] and ke in P[k] and P[k][ks]>0]
    if not d: return None,None
    m=sum(d)/len(d); sd=(sum((x-m)**2 for x in d)/max(1,len(d)-1))**.5
    return m,sd/len(d)**.5
jg={t:100*math.log(S7[t]/PROBE[t]) for t in range(1,26)}
print("calibration on loose+mid (16 tests): mean of (v2 gain - judge gain), judge gain = 100 ln(submit7 / 0.2s probe)")
best=[]
for ts in ['0.1','0.15','0.25','0.38']:
    for te in ['4.6','8.8']:
        ks='s8_'+ts; ke='s7_'+te
        r=[gain(t,ks,ke)[0]-jg[t] for t in LOOSE+MID if gain(t,ks,ke)[0] is not None]
        if len(r)<16: continue
        m=sum(r)/len(r); sd=(sum((x-m)**2 for x in r)/(len(r)-1))**.5
        print(f"  s8@{ts:4s} -> s7@{te}: mean {m:+.2f}  sd over tests {sd:.2f}")
        best.append((abs(m),ts,te))
best.sort()
print()
for _,ts,te in best[:3]:
    ks='s8_'+ts; ke='s7_'+te
    print(f"six tests at calibration s8@{ts} -> s7@{te}:")
    for t in SIX:
        m,se=gain(t,ks,ke)
        flag='  <-- proxy gain < half judge gain' if m is not None and m<0.5*jg[t] else ''
        print(f"   test {t:2d}: v2 gain {m:+.2f} (se {se:.2f})  judge gain {jg[t]:+.2f}  ratio {m/jg[t]:.2f}{flag}")
