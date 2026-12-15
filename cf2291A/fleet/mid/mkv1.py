#!/usr/bin/env python3
# mkv1.py SRC DST : knob prototype from sol_g4 (defaults = g4 behaviour)
import sys
s = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a, s.count(a)); s = s.replace(a, b)
rep("int gS=n>=200&&haveStart,lastEma=-1;",
    "int gS=n>=(int)param(\"GMIN\",200)&&haveStart,lastEma=-1;const float emd=(float)param(\"EMD\",.9),emd1=getenv(\"EMD\")?1-emd:.1f,eDen=getenv(\"ETH\")?1-(float)param(\"ETH\",.4):.6f,eLo=(float)param(\"ELO\",.15),eTh=(float)param(\"ETH\",.4);const double gStep=param(\"GSTEP\",.05),eSamp=param(\"ESAMP\",200);")
rep("double gE2=.1,fU=.13;GB=.3*base;", "double gE2=param(\"GE2\",.1),fU=param(\"FU\",.13);GB=param(\"GBM\",.3)*base;")
rep("if(gS&&(int)(el*200)!=lastEma){lastEma=(int)(el*200);", "if(gS&&(int)(el*eSamp)!=lastEma){lastEma=(int)(el*eSamp);")
rep("for(int x=1;x<n;x++){int u=p[x],v=p[x+1];if(cand[u]==v)ema[u]=ema[u]*.9f+.1f;else{ema[u]*=.9f;if(ema[u]<.15f){cand[u]=v;ema[u]=.1f;}}}",
    "for(int x=1;x<n;x++){int u=p[x],v=p[x+1];if(cand[u]==v)ema[u]=ema[u]*emd+emd1;else{ema[u]*=emd;if(ema[u]<eLo){cand[u]=v;ema[u]=emd1;}}}")
rep("ema[p[n]]*=.9f;}", "ema[p[n]]*=emd;}")
rep("for(int u=0;u<n;u++){gn[u]=-1;if(cand[u]>=0&&ema[u]>=.4f){gn[u]=cand[u];gw[u]=(ema[u]-.4f)/.6f*.999f+.001f;}}",
    "for(int u=0;u<n;u++){gn[u]=-1;if(cand[u]>=0&&ema[u]>=eTh){gn[u]=cand[u];gw[u]=(ema[u]-eTh)/eDen*.999f+.001f;}}")
rep("glueOn=true;rebuildV();gE2+=.05;", "glueOn=true;rebuildV();gE2+=gStep;")
open(sys.argv[2], 'w').write(s)
