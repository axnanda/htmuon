#!/usr/bin/env python3
"""Builds fleet/tune/sol_knob.cpp from sol_g4.cpp: every hand-set constant of the n>=200 path becomes an env knob.
With no knob set the program is identical to sol_g4 (checked by output identity at fixed MAXIT, see RESULT.md).
New knobs (existing sol_g4 env knobs keep their names):
  BASEM   multiplies `base` (initial T, T bounds, bonus magnitude)      CUT    candidate cutoff, -CUT*T   (14)
  ASTEP   clip of one controller step in log T (0.1)                   WALLCAP cap of the relaxed budget wall (0.05)
  LSDECAY decay of the long/short acceptance statistics (0.8)          TOURK  tournament size, now any k>=2 (2)
  persistence bonus: GMINN gate on n (200)  GSAMP samples per run (200)  GDEC presence decay (0.9)  GINC increment (1-GDEC)
     GREP replacement threshold (0.15)  GINIT presence of a new candidate (0.1)  GTHR presence threshold (0.4)
     GCAP cap * base (0.3)  GSTART schedule start (0.10)  GREF refresh step (0.05)  GEND removal = 1-GEND (0.13)
  class-default multipliers (value = round(default*factor)): TRYF TRYMAXF TFREQF EDGEF AWINF SKIPF
  TRYMID  pickCut tries on the non-open, non-mixed class (default 0 = off there)
  VERB additionally prints a CLASS line (n, openRoute, mixed, zero-S fraction, Q mean, restricted, deps).
"""
import sys, re
src = open(sys.argv[1]).read()
def rep(old, new, count=1):
    global src
    c = src.count(old)
    assert c == count, (old, c)
    src = src.replace(old, new)

rep('#define AVX2FN', 'static double KN_(const char*k,double d){const char*e=getenv(k);return e?atof(e):d;}\n#define AVX2FN')
# base multiplier
rep('if(base<1e-7)base=1e-7;', 'if(base<1e-7)base=1e-7;if(getenv("BASEM"))base*=atof(getenv("BASEM"));')
# class-dependent defaults with multiplicative overrides
rep('int tries=param("TRY",n<75?0:openRoute?24:mixed?9:0);',
    'int tries=param("TRY",n<75?0:openRoute?24:mixed?9:0);if(getenv("TRYF"))tries=(int)lround(tries*atof(getenv("TRYF")));')
rep('int tryMax=param("TRYMAX",openRoute?min(64,n/6):16);',
    'int tryMax=param("TRYMAX",openRoute?min(64,n/6):16);if(getenv("TRYMAXF"))tryMax=max(1,(int)lround(tryMax*atof(getenv("TRYMAXF"))));')
rep('int tryFreq=param("TFREQ",openRoute?81:56);',
    'int tryFreq=param("TFREQ",openRoute?81:56);if(getenv("TFREQF"))tryFreq=min(100,(int)lround(tryFreq*atof(getenv("TFREQF"))));')
rep('double weight=param("EDGE",openRoute?.46:.33);',
    'double weight=param("EDGE",openRoute?.46:.33);if(getenv("EDGEF"))weight*=atof(getenv("EDGEF"));')
rep('if(getenv("SKIPRATE"))skipRate=atoi(getenv("SKIPRATE"));',
    'if(getenv("SKIPRATE"))skipRate=atoi(getenv("SKIPRATE"));if(getenv("SKIPF"))skipRate=min(128,(int)lround(skipRate*atof(getenv("SKIPF"))));')
rep('if(getenv("AWIN"))adWin=atoll(getenv("AWIN"));',
    'if(getenv("AWIN"))adWin=atoll(getenv("AWIN"));if(getenv("AWINF"))adWin=max(64LL,(ll)llround(adWin*atof(getenv("AWINF"))));')
rep('double weight=param("EDGE",openRoute?.46:.33);', 'double weight=param("EDGE",openRoute?.46:.33);if(getenv("TRYMID")&&!openRoute&&!mixed&&n>=75)tries=atoi(getenv("TRYMID"));')
# long-segment statistics decay
rep('if(getenv("LSADA"))lsAda=atoi(getenv("LSADA"))!=0;', 'if(getenv("LSADA"))lsAda=atoi(getenv("LSADA"))!=0;if(getenv("LSDECAY"))lsDecay=atof(getenv("LSDECAY"));')
# controller step clip
rep('if(st>0.1)st=0.1;if(st<-0.1)st=-0.1;', 'if(st>aStep)st=aStep;if(st<-aStep)st=-aStep;')
rep('const double T0c=', 'const double aStep=KN_("ASTEP",0.1);const double T0c=')
# relaxed wall cap
rep('if(ex>0.05)ex=0.05;', 'if(ex>wallCap)ex=wallCap;')
rep('ll Bw=B;double wallW=50.0;', 'll Bw=B;double wallW=50.0;const double wallCap=KN_("WALLCAP",0.05);')
# candidate cutoff
rep('double cut=-14.0*T;', 'double cut=-cutK*T;', 4)
rep('const int pBlockEnd=', 'const double cutK=KN_("CUT",14.0);const int pBlockEnd=')
# tournament of any size (identical RNG use for k=2,3)
rep('if(tourK>2){a2=startAt(len);if(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1])a=a2;}}',
    'for(int t=2;t<tourK;t++){a2=startAt(len);if(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1])a=a2;}}')
rep('if(tourK>2){a2=startAt(1);if(eV[a2-1]+eV[a2]<eV[a-1]+eV[a])a=a2;}}',
    'for(int t=2;t<tourK;t++){a2=startAt(1);if(eV[a2-1]+eV[a2]<eV[a-1]+eV[a])a=a2;}}')
# persistence bonus
rep('int gS=n>=200&&haveStart,lastEma=-1;\ndouble gE2=.1,fU=.13;GB=.3*base;',
    'const int gMinN=(int)KN_("GMINN",200);const double gSamp=KN_("GSAMP",200),gRef=KN_("GREF",.05);\n'
    'const float gDec=(float)KN_("GDEC",.9),gInc=getenv("GINC")?(float)atof(getenv("GINC")):getenv("GDEC")?1.0f-gDec:.1f,'
    'gRep=(float)KN_("GREP",.15),gInit=(float)KN_("GINIT",.1),gThr=(float)KN_("GTHR",.4),gDen=getenv("GTHR")?1.0f-gThr:.6f;\n'
    'int gS=n>=gMinN&&haveStart,lastEma=-1;\ndouble gE2=KN_("GSTART",.1),fU=KN_("GEND",.13);GB=KN_("GCAP",.3)*base;')
rep('if(gS&&(int)(el*200)!=lastEma){lastEma=(int)(el*200);', 'if(gS&&(int)(el*gSamp)!=lastEma){lastEma=(int)(el*gSamp);')
rep('if(cand[u]==v)ema[u]=ema[u]*.9f+.1f;else{ema[u]*=.9f;if(ema[u]<.15f){cand[u]=v;ema[u]=.1f;}}}\nema[p[n]]*=.9f;}',
    'if(cand[u]==v)ema[u]=ema[u]*gDec+gInc;else{ema[u]*=gDec;if(ema[u]<gRep){cand[u]=v;ema[u]=gInit;}}}\nema[p[n]]*=gDec;}')
rep('if(cand[u]>=0&&ema[u]>=.4f){gn[u]=cand[u];gw[u]=(ema[u]-.4f)/.6f*.999f+.001f;}}',
    'if(cand[u]>=0&&ema[u]>=gThr){gn[u]=cand[u];gw[u]=(ema[u]-gThr)/gDen*.999f+.001f;}}')
rep('glueOn=true;rebuildV();gE2+=.05;', 'glueOn=true;rebuildV();gE2+=gRef;')
# class diagnostics (stderr only, no RNG use)
rep('int tries=param(', 'if(verbose){long zs=0;for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b&&W[a*ST+b].s==0)zs++;'
    'fprintf(stderr,"CLASS n=%d open=%d mixed=%d zeroS=%.3f Qmean=%.2f restricted=%d pinned=%d deps=%d m=%d initC/B=%.4f\\n",'
    'n,(int)openRoute,(int)mixed,(double)zs/((double)n*(n-1)),Qsum/n,restricted,pinned,dependencies,m,(double)curC/B);}\nint tries=param(')
open(sys.argv[2], 'w').write(src)
