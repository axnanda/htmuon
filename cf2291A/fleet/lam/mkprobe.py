#!/usr/bin/env python3
"""Builds fleet/lam/probe.cpp from sol_g4.cpp: a fixed-temperature staircase probe of the annealing engine.

Env (probe mode is on when PROBE is set):
  PT0, PT1, PNL : geometric ladder of T/base from PT0 down to PT1 with PNL levels
  PUP=1         : after the ladder, heat back up through the same levels (hysteresis check)
  PLEV          : explicit comma list of T/base levels (overrides PT0/PT1/PNL/PUP)
  PIT           : iterations per level (rounded to 256)
  PSNAP         : number of permutation snapshots per level (default 400)
  PFILE         : binary dump file (one record per level, see analysis script)
Bonus, controller and final quench are off; everything else (moves, budget multiplier, relaxed wall,
adaptive long-segment share, rebuilds) is the unchanged sol_g4 engine.
"""
import sys, os
here = os.path.dirname(os.path.abspath(__file__))
src = open(os.path.join(here, '..', '..', 'sol_g4.cpp')).read()

def rep(old, new, cnt=1):
    global src
    k = src.count(old)
    assert k == cnt, (old, k)
    src = src.replace(old, new)

# 1. probe setup after the bonus initialisation
rep("for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}\n",
"""for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}
bool probe=getenv("PROBE")!=nullptr;vector<double>plev;ll pIt=20000000,pSnapI=256,pLevStart=0,pLastAcc=0;int pLevI=0;double pCpu0=0,pF0=0;FILE*pf=nullptr;
vector<float>pFv;vector<unsigned short>pAv,pSv;
if(probe){gS=0;
if(getenv("PLEV")){string s=getenv("PLEV");size_t st=0;while(st<s.size()){size_t e=s.find(',',st);if(e==string::npos)e=s.size();plev.push_back(atof(s.substr(st,e-st).c_str()));st=e+1;}}
else{double a=param("PT0",1.0),b=param("PT1",0.03);int L=(int)param("PNL",20);for(int i=0;i<L;i++)plev.push_back(a*pow(b/a,L>1?(double)i/(L-1):0.0));
if(getenv("PUP")&&atoi(getenv("PUP"))){for(int i=L-2;i>=0;i--)plev.push_back(plev[i]);}}
pIt=(ll)param("PIT",2e7);pIt=(pIt+255)/256*256;int ns=(int)param("PSNAP",400);pSnapI=max(256LL,(pIt/ns)/256*256);
pf=fopen(getenv("PFILE")?getenv("PFILE"):"probe.bin","wb");pCpu0=now();pLevStart=iters;pF0=scoreOf(curG,curE,curC);T=plev[0]*base;
fprintf(stderr,"probe n=%d base=%.4e levels=%d pIt=%lld snapI=%lld\\n",n,base,(int)plev.size(),pIt,pSnapI);}
""")

# 2. record at every check; level switch
rep("double el=maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR;\n",
"""double el=maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR;
if(probe){
double Fc=scoreOf(curG,curE,curC);pFv.push_back((float)(Fc-pF0));pAv.push_back((unsigned short)min<ll>(65535,acc-pLastAcc));pLastAcc=acc;
if(((iters-pLevStart)%pSnapI)==0){for(int x=1;x<=n;x++)pSv.push_back((unsigned short)p[x]);}
if(iters-pLevStart>=pIt){
double cpu=tnow-pCpu0;int mg=0x4C414D31;ll li=iters-pLevStart,nF=pFv.size(),nS=pSv.size()/n;double tb=plev[pLevI],sl=(double)(B-curC)*invB0,cb=(double)curC*invB0;
fwrite(&mg,4,1,pf);fwrite(&pLevI,4,1,pf);fwrite(&tb,8,1,pf);fwrite(&base,8,1,pf);fwrite(&n,4,1,pf);fwrite(&li,8,1,pf);fwrite(&cpu,8,1,pf);
fwrite(&nF,8,1,pf);fwrite(&pSnapI,8,1,pf);fwrite(&nS,8,1,pf);fwrite(&pF0,8,1,pf);fwrite(&mu,8,1,pf);fwrite(&sl,8,1,pf);fwrite(&bestF,8,1,pf);
fwrite(&curG,8,1,pf);fwrite(&curE,8,1,pf);fwrite(&cb,8,1,pf);
fwrite(pFv.data(),4,nF,pf);fwrite(pAv.data(),2,nF,pf);fwrite(pSv.data(),2,pSv.size(),pf);fflush(pf);
{double s=0,s2=0;ll h=nF/2,c=0;for(ll i=h;i<nF;i++){s+=pFv[i];s2+=(double)pFv[i]*pFv[i];c++;}double mF=s/c,vF=s2/c-mF*mF;ll aS=0;for(ll i=h;i<nF;i++)aS+=pAv[i];
fprintf(stderr,"lev %2d T/base=%.4f it/s=%.3e Fmean=%.6f sdF=%.3e acc=%.5f mu=%.3f slack=%.4f best=%.6f\\n",pLevI,tb,li/cpu,pF0+mF,sqrt(max(0.0,vF)),(double)aS/(256.0*c),mu,sl,bestF);}
pLevI++;if(pLevI>=(int)plev.size())break;
pFv.clear();pAv.clear();pSv.clear();pLevStart=iters;pF0=Fc;pCpu0=now();
}
el=(double)(iters-pLevStart)/(double)pIt;
}
""")

# 3. temperature: fixed per level in probe mode
rep("if(!ada){\n", "if(probe){T=plev[pLevI]*base;}else if(!ada){\n")

# 4. close the dump
rep("if(verbose){double g=curG,e=curE;ll c=curC;rebuildAll();",
    "if(pf)fclose(pf);\nif(verbose){double g=curG,e=curE;ll c=curC;rebuildAll();")

open(os.path.join(here, 'probe.cpp'), 'w').write(src)
print('wrote probe.cpp', len(src))

# ---- second build: trace mode for normal (non-probe) runs: TRACE=k prints every 1/k of the schedule
src2 = src
def rep2(old, new):
    global src2
    assert src2.count(old) == 1, old
    src2 = src2.replace(old, new)
rep2("if(probe){T=plev[pLevI]*base;}else if(!ada){\n",
"""static int trLast=-1;static ll trIt=0,trAcc=0;static int trK=getenv("TRACE")?atoi(getenv("TRACE")):0;
if(trK>0&&(int)(el*trK)!=trLast){trLast=(int)(el*trK);fprintf(stderr,"TR %.4f %.4f %.6f %.6f %.6f %d %.4f\\n",el,T/base,(double)(acc-trAcc)/max(1LL,iters-trIt),scoreOf(curG,curE,curC),bestF,(int)glueOn,now()-T_START);trIt=iters;trAcc=acc;}
if(probe){T=plev[pLevI]*base;}else if(!ada){
""")
open(os.path.join(here, 'trace.cpp'), 'w').write(src2)
print('wrote trace.cpp', len(src2))
