#!/usr/bin/env python3
"""Knob build of sol_merge v5 (claude/fleet-mid 96d86d8, readable sol_merge_full.cpp): same extra env knobs as mkknob.py for g4.
usage: mkknob5.py sol_merge_full.cpp v5knob.cpp      (no knob set -> identical to v5 at fixed MAXIT)
New knobs: BASEM CUT ASTEP WALLCAP LSDECAY GSAMP GDEC GINC GREP GINIT GTHR GCAP (non-sparse; sparse keeps v5's GBS) GSTART GREF GEND,
TOURK any k, multipliers TRYF TRYMAXF TFREQF EDGEF AWINF SKIPF (on v5's class defaults)."""
import sys
src = open(sys.argv[1]).read()
def rep(old, new, count=1):
    global src
    c = src.count(old); assert c == count, (old, c); src = src.replace(old, new)
rep('#define AVX2FN', 'static double KN_(const char*k,double d){const char*e=getenv(k);return e?atof(e):d;}\n#define AVX2FN')
rep('if(base<1e-7)base=1e-7;', 'if(base<1e-7)base=1e-7;if(getenv("BASEM"))base*=atof(getenv("BASEM"));')
rep('int tries=param("TRY",n<75?0:openRoute?24:mixed?(scanDef?5:9):0);',
    'int tries=param("TRY",n<75?0:openRoute?24:mixed?(scanDef?5:9):0);if(getenv("TRYF"))tries=(int)lround(tries*atof(getenv("TRYF")));')
rep('int tryMax=param("TRYMAX",openRoute?min(64,n/6):16);',
    'int tryMax=param("TRYMAX",openRoute?min(64,n/6):16);if(getenv("TRYMAXF"))tryMax=max(1,(int)lround(tryMax*atof(getenv("TRYMAXF"))));')
rep('int tryFreq=param("TFREQ",openRoute?81:56);',
    'int tryFreq=param("TFREQ",openRoute?81:56);if(getenv("TFREQF"))tryFreq=min(100,(int)lround(tryFreq*atof(getenv("TFREQF"))));')
rep('double weight=param("EDGE",openRoute?.46:.33);', 'double weight=param("EDGE",openRoute?.46:.33);if(getenv("EDGEF"))weight*=atof(getenv("EDGEF"));')
rep('if(getenv("SKIPRATE"))skipRate=atoi(getenv("SKIPRATE"));',
    'if(getenv("SKIPRATE"))skipRate=atoi(getenv("SKIPRATE"));if(getenv("SKIPF"))skipRate=min(128,(int)lround(skipRate*atof(getenv("SKIPF"))));')
rep('if(getenv("AWIN"))adWin=atoll(getenv("AWIN"));', 'if(getenv("AWIN"))adWin=atoll(getenv("AWIN"));if(getenv("AWINF"))adWin=max(64LL,(ll)llround(adWin*atof(getenv("AWINF"))));')
rep('if(getenv("LSADA"))lsAda=atoi(getenv("LSADA"))!=0;', 'if(getenv("LSADA"))lsAda=atoi(getenv("LSADA"))!=0;if(getenv("LSDECAY"))lsDecay=atof(getenv("LSDECAY"));')
rep('if(st>0.1)st=0.1;if(st<-0.1)st=-0.1;', 'if(st>aStep)st=aStep;if(st<-aStep)st=-aStep;')
rep('const double T0c=', 'const double aStep=KN_("ASTEP",0.1);const double T0c=')
rep('if(ex>0.05)ex=0.05;', 'if(ex>wallCap)ex=wallCap;')
rep('ll Bw=B;double wallW=50.0;', 'll Bw=B;double wallW=50.0;const double wallCap=KN_("WALLCAP",0.05);')
rep('double cut=-14.0*T;', 'double cut=-cutK*T;', 4)
rep('const int pBlockEnd=', 'const double cutK=KN_("CUT",14.0);const int pBlockEnd=')
rep('if(tourK>2){a2=startAt(len);', 'for(int t=2;t<tourK;t++){a2=startAt(len);')
rep('if(tourK>2){a2=startAt(1);', 'for(int t=2;t<tourK;t++){a2=startAt(1);')
rep('int gS=n>=200&&haveStart,lastEma=-1;\ndouble gE2=.1,fU=midF?.06:.13;GB=.3*base;',
    'const double gSamp=KN_("GSAMP",200),gRef=KN_("GREF",.05);\n'
    'const float gDec=(float)KN_("GDEC",.9),gInc=getenv("GINC")?(float)atof(getenv("GINC")):getenv("GDEC")?1.0f-gDec:.1f,'
    'gRep=(float)KN_("GREP",.15),gInit=(float)KN_("GINIT",.1),gThr=(float)KN_("GTHR",.4),gDen=getenv("GTHR")?1.0f-gThr:.6f;\n'
    'int gS=n>=200&&haveStart,lastEma=-1;\ndouble gE2=KN_("GSTART",.1),fU=getenv("GEND")?atof(getenv("GEND")):midF?.06:.13;GB=KN_("GCAP",.3)*base;')
rep('if(gS&&(int)(el*200)!=lastEma){lastEma=(int)(el*200);', 'if(gS&&(int)(el*gSamp)!=lastEma){lastEma=(int)(el*gSamp);')
rep('if(cand[u]==v)ema[u]=ema[u]*.9f+.1f;else{ema[u]*=.9f;if(ema[u]<.15f){cand[u]=v;ema[u]=.1f;}}}\nema[p[n]]*=.9f;}',
    'if(cand[u]==v)ema[u]=ema[u]*gDec+gInc;else{ema[u]*=gDec;if(ema[u]<gRep){cand[u]=v;ema[u]=gInit;}}}\nema[p[n]]*=gDec;}')
rep('if(cand[u]>=0&&ema[u]>=.4f){gn[u]=cand[u];gw[u]=(ema[u]-.4f)/.6f*.999f+.001f;}}',
    'if(cand[u]>=0&&ema[u]>=gThr){gn[u]=cand[u];gw[u]=(ema[u]-gThr)/gDen*.999f+.001f;}}')
rep('glueOn=true;rebuildV();gE2+=.05;', 'glueOn=true;rebuildV();gE2+=gRef;')
rep('thB=.2*base;', 'thB=KN_("THB",.2)*base;')   # gap60 thermal-set bonus scale
open(sys.argv[2], 'w').write(src)
print(sys.argv[2], len(src.encode()), 'bytes')
