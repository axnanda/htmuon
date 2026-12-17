#!/usr/bin/env python3
"""mk_iknob.py SRC OUT [cpu]: r3 + generic env knobs for the instance x knob interaction study (inert when unset).
Applied right before the main loop, i.e. after every family-specific setting, on ALL instances:
 IA   acceptance targets adA0, adA1 multiplier          IGB  glue strength GB multiplier
 IGT  glue presence threshold gThr (gDen follows if it was 1-gThr)
 ILT  1 = toggle the cost-weight schedule (lamL -> 0 where on, log 1.5 where off)
 IHS  pHS (heat-bath swap share; pHB unchanged)        ITK  tourK
 IQF  final quench fraction qF (quench from el 1-qF)
 IHB  pHB   IA1  adA1 multiplier only   IFU  glue end fU (glue off after el 1-fU)"""
import sys
src = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global src
    assert src.count(a) == cnt, (a[:70], src.count(a))
    src = src.replace(a, b)
if 'cpu' in sys.argv[3:]:
    rep("wallSlack=3.75", "wallSlack=100")
rep("const float gThr=", "float gThr=")
rep("for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}",
    "for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}\n"
    "{auto kI=[&](const char*k,double d){const char*v=getenv(k);return v?atof(v):d;};"
    "adA0*=kI(\"IA\",1);adA1*=kI(\"IA\",1);GB*=(float)kI(\"IGB\",1);"
    "if(getenv(\"IGT\")){float g0=gThr;gThr=(float)kI(\"IGT\",g0);if(fabs(gDen-(1.0f-g0))<1e-6f)gDen=1.0f-gThr;}"
    "if(kI(\"ILT\",0)>0)lamL=lamL>0?0.0:log(1.5);"
    "pHS=(int)kI(\"IHS\",pHS);tourK=(int)kI(\"ITK\",tourK);qF=kI(\"IQF\",qF);pHB=(int)kI(\"IHB\",pHB);adA1*=kI(\"IA1\",1);fU=kI(\"IFU\",fU);}\n")
open(sys.argv[2], "w").write(src)
