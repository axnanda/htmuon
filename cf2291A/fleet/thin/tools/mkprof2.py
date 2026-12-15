#!/usr/bin/env python3
# mkprof2.py SRC OUT : sampling profiler (SIGPROF every 50 us records the current move type / sub-phase) + per-type counters.
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    assert c == cnt, (old, c)
    src = src.replace(old, new)
rep('#include <immintrin.h>\n', '#include <immintrin.h>\n#include <signal.h>\n#include <sys/time.h>\n'
    'static volatile int pcTy,pcPh;static unsigned long long pcH[16],pcHp[8],pcN[16],pcA[16],pcStay[16],pcNone[16];static long long pcLastAcc;\n'
    'static void pcSig(int){pcH[pcTy]++;if(pcTy==2)pcHp[pcPh]++;}\n'
    'static const char*pcName[16]={"ctrl","skipins1","hbIns1","hbIns23","hbInsLong","hbInsSlow","hbSwap","exOrOpt","exBlock","exXchg","ex3cyc","exSwap","exRev","?13","misc","?15"};\n')
rep('while(true){\nif(phase0){', '{signal(SIGPROF,pcSig);itimerval tv{{0,50},{0,50}};setitimer(ITIMER_PROF,&tv,nullptr);}\n'
    'while(true){\n{pcN[pcTy]++;if(acc!=pcLastAcc){pcA[pcTy]++;pcLastAcc=acc;}pcTy=0;}\nif(phase0){')
rep('body:;\n', 'body:;\npcTy=14;\n')
rep('if(typ2<pHB&&lenSel==1&&useSkip&&(int)(r>>8&127)<skipRate){\n', 'if(typ2<pHB&&lenSel==1&&useSkip&&(int)(r>>8&127)<skipRate){pcTy=1;\n')
rep('if(fast&&typ2<pHB){\nint len=lenSel;\n', 'if(fast&&typ2<pHB){\nint len=lenSel;pcTy=len==1?2:len<=3?3:4;pcPh=0;\n')
rep('if(typ2<pHB){\nint len=lenSel;\n', 'if(typ2<pHB){\nint len=lenSel;pcTy=5;\n')
rep('if(typ2<pHB+pHS){\nint a=startAt(1);', 'if(typ2<pHB+pHS){pcTy=6;\nint a=startAt(1);')
rep('if(typ<pNb&&KN>0){\n', 'if(typ<pNb&&KN>0){pcTy=7;\n')
rep('int la=1+(int)(r&3);if(la==4)la=1;r>>=2;\nint lb;', 'pcTy=8;int la=1+(int)(r&3);if(la==4)la=1;r>>=2;\nint lb;')
rep('}else if(typ<pBlockEnd+pBx){\n', '}else if(typ<pBlockEnd+pBx){pcTy=9;\n')
rep('}else if(typ<pBlockEnd+pCy){\n', '}else if(typ<pBlockEnd+pCy){pcTy=10;\n')
rep('}else if(typ<pBlockEnd+pCy+pSw){\n', '}else if(typ<pBlockEnd+pCy+pSw){pcTy=11;\n')
rep('}else{\nint L=3+rnk(4);if(L>n)continue;', '}else{pcTy=12;\nint L=3+rnk(4);if(L>n)continue;')
rep('pickCut(a,len);lsP[len>3]++;\nint fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];\nprecBounds(a,len);',
    'pcPh=1;pickCut(a,len);lsP[len>3]++;if(len!=1&&pcTy==2)pcTy=len<=3?3:4;\nint fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];\npcPh=2;precBounds(a,len);')
rep('double slackB=(double)(Bw-curC)*invB;\nint nc=0,ncO0=0;double cut=-14.0*T;\n',
    'double slackB=(double)(Bw-curC)*invB;\nint nc=0,ncO0=0;double cut=-14.0*T;pcPh=3;\n')
rep('}}\n}\nif(nc==0)continue;\nint ch=sampleHB(nc,invTc,simd);\nif(ch<0)continue;\nint q=cq[ch],ori=ch>=ncO0;',
    '}}\n}\npcPh=4;\nif(nc==0){pcNone[pcTy]++;continue;}\nint ch=sampleHB(nc,invTc,simd);\nif(ch<0){pcStay[pcTy]++;continue;}\npcPh=5;int q=cq[ch],ori=ch>=ncO0;')
rep('if(verbose)fprintf(stderr,"rebuilds=%lld\\n",nRebuild);',
    'if(verbose)fprintf(stderr,"rebuilds=%lld\\n",nRebuild);\n'
    '{unsigned long long tot=0,tn=0;for(int t=0;t<16;t++){tot+=pcH[t];if(t)tn+=pcN[t];}fprintf(stderr,"PROF samples %llu iters %llu\\n",tot,tn);'
    'for(int t=0;t<16;t++)if(pcN[t]||pcH[t])fprintf(stderr,"PROF %-10s share %5.1f%%  n %5.1f%%  rel.cost/it %6.2f  acc %6.3f%%  none %6.2f%% stay %6.2f%%\\n",pcName[t],100.0*pcH[t]/tot,100.0*pcN[t]/tn,(100.0*pcH[t]/tot)/(100.0*pcN[t]/tn+1e-9),100.0*pcA[t]/(pcN[t]+1e-9),100.0*pcNone[t]/(pcN[t]+1e-9),100.0*pcStay[t]/(pcN[t]+1e-9));'
    'unsigned long long hp=0;for(int k=0;k<8;k++)hp+=pcHp[k];if(hp)fprintf(stderr,"PROF hbIns1 phases: rng/tour %.1f%% pickCut %.1f%% precBounds+setup %.1f%% scan %.1f%% sample %.1f%% apply %.1f%%\\n",100.0*pcHp[0]/hp,100.0*pcHp[1]/hp,100.0*pcHp[2]/hp,100.0*pcHp[3]/hp,100.0*pcHp[4]/hp,100.0*pcHp[5]/hp);}')
open(sys.argv[2], 'w').write(src)
