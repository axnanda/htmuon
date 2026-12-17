#!/usr/bin/env python3
"""mkdeliv.py: build the two single-engine deliverables from sol_final_full.cpp (readable, env knobs kept):
  sol_ptA_full.cpp  design A, parallel tempering (K=8 replicas from el 0.4, n >= 350 only)
  sol_ptB_full.cpp  design B, measured-melting sawtooth (4 cycles from el 0.4, n >= 350 only)
then compact.py makes sol_ptA.cpp / sol_ptB.cpp. Same engine code as sol_pt_full.cpp (PTK=8 PTMEM=2 / SAWO=4)."""
import subprocess
src = open('sol_final_full.cpp').read()
def rep(s, old, new):
    assert s.count(old) == 1, old[:80]; return s.replace(old, new)
INIT = "for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}\n"
ELB = "SA_START=tnow;SA_DUR=(TL-(SA_START-T_START))/runsLeft;if(SA_DUR<0.01)break;el=0;lastReb=0;adIt=-1;qDone=false;fqDone=false;pLq=pLq0;for(int t=0;t<2;t++)lsEP[t]=lsEA[t]=0;\n}\n"
MEM = "if(gS&&(int)(el*gSamp)!=lastEma){"
ADA = "}else{\nif(adIt<0||iters<adIt){adIt=iters;adAcc=acc;Tad=T0c;}"
# ---- A: parallel tempering
a = src
a = rep(a, "auto rebuildV=[&](){\ninvV=invQG;\nfloat iv=(float)invV,rm=0.002f;if(phase0){iv=0;rm=0;}\nif(relabel){",
        "bool ptOn=false;\nauto rebuildV=[&](){\ninvV=invQG;\nfloat iv=(float)invV,rm=0.002f;if(phase0){iv=0;rm=0;}\nif(ptOn){}else if(relabel){")
a = rep(a, INIT, INIT + r"""// parallel tempering (replica exchange) for the late run, n >= 350: at schedule fraction 0.4 the chain forks into ptK
// replicas on a geometric ladder [0.5,1.3]*T(fork); round-robin slices of 4 sweeps; after each round even/odd neighbour
// exchanges with the annealer's own linearised objective (memory bonus included; memory frozen at the fork); every 16
// rounds the log-spacings are rescaled by sqrt(acceptance+0.05); at 1-qF the coldest replica takes over and the final quench
// starts from the best order. A replica is its permutation and budget multiplier; switch-in rebuilds the rest (V/VT shared,
// labelling frozen at the fork).
const int ptK=min(8,getenv("PTK")?atoi(getenv("PTK")):n>=350?8:0);const double ptS=.4,ptHi=1.3,ptLo=.5,ptSw=4;
static int repP[8][MAXN+2];double repMu[8],repC[8],lad[8];int repAt[8],slotOf[8],cur=0,sAct=0;ll slStart=0,slLen=1,ptRound=0,exTw[8],exAw[8];bool ptDone=false;
auto ptSave=[&](){memcpy(repP[cur],p,sizeof(int)*(n+2));repMu[cur]=mu;repC[cur]=(double)curC;};
auto ptLoad=[&](int k){cur=k;memcpy(p,repP[k],sizeof(int)*(n+2));rebuildAll();
for(int x=0;x<=n+1;x++){POd[x]=(double)PO[x];PPd[x]=(double)PP[x];POf[x]=(float)PO[x];PPf[x]=(float)PP[x];pl[x]=lab[p[x]];}
for(int x=0;x<=n;x++)eV[x]=V[pl[x]*ST+pl[x+1]];mu=repMu[k];invQG=1.0/(Qsum+curG+1e-6);};
auto repF=[&](int k,double ib){const int*q=repP[k];double s=0;for(int x=0;x<=n;x++)s+=V[lab[q[x]]*ST+lab[q[x+1]]];return s-repC[k]*ib;};
auto ptInit=[&](){ptOn=true;cur=0;ptSave();
for(int s=0;s<ptK;s++){lad[s]=T*ptLo*pow(ptHi/ptLo,(double)s/(ptK-1));repAt[s]=slotOf[s]=s;exTw[s]=exAw[s]=0;
if(s){memcpy(repP[s],repP[0],sizeof(int)*(n+2));repMu[s]=repMu[0];repC[s]=repC[0];}}
sAct=0;ptLoad(0);slStart=iters;slLen=max(256LL,(ll)(ptSw*n));ptRound=0;};
auto ptNext=[&](double el){ptSave();
if(++sAct>=ptK){sAct=0;ptRound++;double ib=invB0*(lamL>0&&el<lamE?exp(el<lamP?lamL:lamL*(lamE-el)/(lamE-lamP)):1.0);
for(int s=(int)(ptRound&1);s+1<ptK;s+=2){int a=repAt[s],b=repAt[s+1];double d=(1.0/lad[s]-1.0/lad[s+1])*(repF(b,ib)-repF(a,ib));exTw[s]++;
if(d>=0||(double)(rnd()>>11)*(1.0/9007199254740992.0)<exp(d)){repAt[s]=b;repAt[s+1]=a;slotOf[a]=s+1;slotOf[b]=s;exAw[s]++;}}
if(ptRound%16==0){bool ok=true;for(int s=0;s+1<ptK;s++)ok=ok&&exTw[s]>=4;
if(ok){double w[8],tot=0,span=log(lad[ptK-1]/lad[0]);for(int s=0;s+1<ptK;s++){w[s]=log(lad[s+1]/lad[s])*sqrt((double)exAw[s]/exTw[s]+0.05);tot+=w[s];}
for(int s=1;s+1<ptK;s++)lad[s]=lad[s-1]*exp(w[s-1]*span/tot);for(int s=0;s+1<ptK;s++)exTw[s]=exAw[s]=0;}}}
ptLoad(repAt[sAct]);slStart=iters;};
""")
a = rep(a, ELB, ELB + """if(ptK>1){if(!ptOn&&!ptDone&&el>=ptS&&el<1.0-qF&&!phase0&&fast&&ada)ptInit();
else if(ptOn&&el>=1.0-qF){ptSave();ptOn=false;ptDone=true;ptLoad(repAt[0]);Tad=lad[0];adIt=iters;adAcc=acc;rebuildV();}
else if(ptOn&&iters-slStart>=slLen)ptNext(el);}
""")
a = rep(a, MEM, "if(gS&&(int)(el*gSamp)!=lastEma&&!ptOn){")
a = rep(a, ADA, "}else if(ptOn){T=lad[slotOf[cur]];\n" + ADA)
a = a.replace("// sol_final:", "// sol_ptA: design A of fleet/pt (parallel tempering for n >= 350) on sol_final. sol_final:", 1)
open('sol_ptA_full.cpp', 'w').write(a)
# ---- B: measured-melting sawtooth
b = src
b = rep(b, INIT, INIT + r"""// measured-melting sawtooth for the late run, n >= 350: sawO cycles between el 0.4 and 1-qF. Each cycle stores every
// agent's successor, heats (T*1.005 per 256 moves) until fewer than 80% of those edges survive (the measured melting
// point, capped at 4*T(fork)), then cools geometrically to 0.5*T(fork) at the cycle end.
const int sawO=getenv("SAWO")?atoi(getenv("SAWO")):n>=350?4:0;const double sawS=.4,sawOv=.8,sawH=1.005,sawMx=4,sawL=.5;
static int refS[MAXN+1];int sawCyc=-1,sawPh=0;double sawTop=0,sawEl0=0,sawT0=-1;
""")
b = rep(b, ADA, r"""}else if(sawO>0&&el>=sawS&&el<1.0-qF){
if(sawT0<0){sawT0=Tad;T=Tad;}int cy=(int)((el-sawS)/(1.0-qF-sawS)*sawO);
if(cy!=sawCyc){sawCyc=cy;sawPh=0;for(int x=1;x<=n;x++)refS[p[x]]=p[x+1];}
if(sawPh==0){int ov=0;for(int x=1;x<n;x++)ov+=refS[p[x]]==p[x+1];if(ov<sawOv*(n-1)||T>sawT0*sawMx){sawPh=1;sawTop=T;sawEl0=el;}else T*=sawH;}
else{double ce=sawS+(cy+1)*(1.0-qF-sawS)/sawO,f=(el-sawEl0)/max(1e-9,ce-sawEl0);if(f>1)f=1;T=sawTop*pow(sawT0*sawL/sawTop,f);}
Tad=T;adIt=iters;adAcc=acc;
""" + ADA)
b = b.replace("// sol_final:", "// sol_ptB: design B of fleet/pt (measured-melting sawtooth for n >= 350) on sol_final. sol_final:", 1)
open('sol_ptB_full.cpp', 'w').write(b)
for x in 'AB':
    subprocess.run(['python3', 'compact.py', f'sol_pt{x}_full.cpp', f'sol_pt{x}.cpp'], check=True)
