#!/usr/bin/env python3
"""profile_patch.py IN.cpp OUT.cpp : add rdtsc time accounting to a copy of sol_g4.cpp (or sol_scan.cpp).
Prints at exit (stderr): share of time and cycles/call per move type, and for the fast segment heat-bath the shares of
tournament, pickCut, constraint limits, the AVX2 scan kernels (with gaps/call and cycles/gap), sampling and apply.
Build: g++ -O2 -std=c++20 -o prof OUT.cpp ; run: ./prof < instance > /dev/null"""
import sys
s=open(sys.argv[1]).read()
s=s.replace("static int*const pl=pl_+PADV;","static int*const pl=pl_+PADV;\n#include <x86intrin.h>\nstatic unsigned long long tAcc[12],tCnt[12],tScan=0,tPick=0,tLim=0,tTour=0,tSamp=0,tApply=0,nApply=0,nScanCalls=0,nGapsF=0,nCand=0,nNull=0;static int curType=11;static unsigned long long tLast=0;",1)
s=s.replace("iters++;\nbody:;","{unsigned long long tn=__rdtsc();if(tLast){tAcc[curType]+=tn-tLast;tCnt[curType]++;}tLast=tn;curType=11;}\niters++;\nbody:;",1)
for m,k in [("if(typ2<pHB&&lenSel==1&&useSkip&&(int)(r>>8&127)<skipRate){","0"),("if(fast&&typ2<pHB){","1"),("if(typ2<pHB){","2"),
            ("if(typ2<pHB+pHS){","3"),("if(typ<pBlockEnd){","4"),("}else if(typ<pBlockEnd+pCy){","5"),("}else if(typ<pBlockEnd+pCy+pSw){","6")]:
    assert m in s, m
    s=s.replace(m,m+"curType="+k+";",1)
s=s.replace("if(fast&&typ2<pHB){curType=1;\nint len=lenSel;","if(fast&&typ2<pHB){curType=1;unsigned long long tq0=__rdtsc();\nint len=lenSel;",1)
s=s.replace("pickCut(a,len);lsP[len>3]++;","unsigned long long tq1=__rdtsc();tTour+=tq1-tq0;pickCut(a,len);lsP[len>3]++;unsigned long long tq2=__rdtsc();tPick+=tq2-tq1;",1)
s=s.replace("double POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a];","tLim+=__rdtsc()-tq2;double POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a];",1)
import re
s=re.sub(r"(else if\(simd&&hard&&qmax-qstart>=simdMin\)\{double kk=bo\*aP-bp\*bO;)(nc=filtInsR\([^;]*\);)",
         r"\1unsigned long long t1=__rdtsc();\2tScan+=__rdtsc()-t1;nScanCalls++;nGapsF+=qmax-qstart+1;",s,count=1)
s=re.sub(r"(else if\(simd&&hard&&qstart-qmin>=simdMin\)\{double kk=bo\*aP-bp\*bO;)(nc=filtInsL\([^;]*\);)",
         r"\1unsigned long long t1=__rdtsc();\2tScan+=__rdtsc()-t1;nScanCalls++;nGapsF+=qstart-qmin+1;",s,count=1)
i=s.index("if(fast&&typ2<pHB){curType=1;")
j=s.index("if(nc==0)continue;\nint ch=sampleHB(nc,1.0/T,simd);\nif(ch<0)continue;",i)
s=s[:j]+"if(nc==0){nNull++;continue;}\nnCand+=nc;unsigned long long ts=__rdtsc();int ch=sampleHB(nc,1.0/T,simd);tSamp+=__rdtsc()-ts;\nif(ch<0){nNull++;continue;}unsigned long long ta=__rdtsc();nApply++;"+s[j+len("if(nc==0)continue;\nint ch=sampleHB(nc,1.0/T,simd);\nif(ch<0)continue;"):]
k=s.index("if(k-1!=s0+len-1)setE(k-1);",i)
s=s[:k]+"if(k-1!=s0+len-1)setE(k-1);tApply+=__rdtsc()-ta;"+s[k+len("if(k-1!=s0+len-1)setE(k-1);"):]
s=s.replace('if(verbose)fprintf(stderr,"iters=%lld acc=%lld best=%.6f pts=%.6f feasible=%d\\n"',
 '{const char*nm[12]={"skipHB","fastHB","exactHB","HBswap","block","cyc","swap","rev","","","","other"};double tot=0;for(int t=0;t<12;t++)tot+=tAcc[t];'
 'for(int t=0;t<12;t++)if(tCnt[t])fprintf(stderr,"%-8s %5.1f%% time %10llu calls %6.0f cyc/call\\n",nm[t],100*tAcc[t]/tot,tCnt[t],(double)tAcc[t]/tCnt[t]);'
 'fprintf(stderr,"fastHB: tour %.1f%% pick %.1f%% limits %.1f%% scan %.1f%% (%llu calls, %.1f gaps/call, %.2f cyc/gap) sample %.1f%% apply %.1f%% (%llu applied) null %llu\\n",'
 '100*tTour/tot,100*tPick/tot,100*tLim/tot,100*tScan/tot,nScanCalls,(double)nGapsF/max(1ULL,nScanCalls),(double)tScan/max(1ULL,nGapsF),100*tSamp/tot,100*tApply/tot,nApply,nNull);}\n'
 'if(verbose)fprintf(stderr,"iters=%lld acc=%lld best=%.6f pts=%.6f feasible=%d\\n"',1)
open(sys.argv[2],'w').write(s)
