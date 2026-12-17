#!/usr/bin/env python3
"""mk_soft3.py SRC OUT [cpu]: mk_soft2 (distance-penalty soft phase) + phase 1 = constraints switched off.
Env: SOFT=1 enables. SE0 = end of phase 1 (0 = none): windows [1,n], no precedence, r2's own fast moves, no records,
no harvest. Phase 2 (SE0 <= el < SE): exact distance-penalty soft move (mk_soft2), wP ramps geometrically from
base*SW0 to base*SW1. Phase 3: r2 hard mode once the violation amount is 0 (wP x1.5 per check until then; after SE+SX
fall back to the feasible record)."""
import sys, subprocess, os
here = os.path.dirname(os.path.abspath(__file__))
tmp = sys.argv[2] + '.s2.cpp'
subprocess.run([sys.executable, os.path.join(here, 'mk_soft2.py'), sys.argv[1], tmp] + sys.argv[3:], check=True)
src = open(tmp).read(); os.remove(tmp)
def rep(a, b, cnt=1):
    global src
    assert src.count(a) == cnt, (a[:70], src.count(a))
    src = src.replace(a, b)
# phase-1 knob and the relax/restore helpers (helpers need vioCount, defined in the soft knob block)
rep("const int sR=(int)knS(\"SR\",64),sL=(int)knS(\"SL\",4);double wP=base*sW0;",
    "const int sR=(int)knS(\"SR\",64),sL=(int)knS(\"SL\",4);double wP=base*sW0;const double sE0=knS(\"SE0\",0.0);bool ph1=softOn&&sE0>0;")
rep("gw[u]=ema[u]=0;}\nwhile(true){",
    "gw[u]=ema[u]=0;}\n"
    "static int lo0[MAXN+2],hi0[MAXN+2],refOff0[MAXN+2];static vector<int>succ0[MAXN],pred0[MAXN];\n"
    "auto relax=[&](){memcpy(lo0,lo,sizeof(int)*(n+1));memcpy(hi0,hi,sizeof(int)*(n+1));for(int x=0;x<n;x++){succ0[x]=succ[x];pred0[x]=pred[x];succ[x].clear();pred[x].clear();lo[x]=1;hi[x]=n;}"
    "memcpy(refOff0,refOff,sizeof(refOff));for(int v=0;v<MAXN+2;v++)refOff[v]=0;for(int i=0;i<MAXN*KSL;i++){sPP[i]=16384;pPP[i]=-16384;}vio=1;rebuildAll();};\n"
    "auto restore=[&](){memcpy(lo,lo0,sizeof(int)*(n+1));memcpy(hi,hi0,sizeof(int)*(n+1));for(int x=0;x<n;x++){succ[x]=succ0[x];pred[x]=pred0[x];}memcpy(refOff,refOff0,sizeof(refOff));rebuildAll();vio=vioCount();};\n"
    "if(ph1){relax();rebuildV();PF}\n"
    "while(true){")
# no harvest while the state may be infeasible or the structures relaxed
rep("if(n>=200&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);",
    "if(n>=200&&!vio&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);\n"
    "if(ph1&&el>=sE0){ph1=false;restore();rebuildV();PF if(getenv(\"STR\"))fprintf(stderr,\"PH1 end el %.3f vio %lld G %.0f E %.1f C/B %.5f\\n\",el,vio,curG,curE,(double)curC/B);}")
# phase-2 ramp starts at SE0
rep("if(softOn){if(el<sE)wP=base*sW0*pow(sW1/sW0,el/sE);",
    "if(softOn&&!ph1){if(el<sE)wP=base*sW0*pow(sW1/sW0,max(0.0,(el-sE0)/(sE-sE0)));")
rep("if(softOn&&!phase0){int len=min(lenSel,sL);", "if(softOn&&!phase0&&!ph1){int len=min(lenSel,sL);")
open(sys.argv[2], "w").write(src)
