#!/usr/bin/env python3
"""instr.py SRC OUT : add per-iteration rdtsc accounting (bucket = move type x outcome) to a solver source.
Outcome 0 = left before sampling / acceptance test, 1 = reached sampling or the Metropolis test, 2 = moved.
Prints a table to stderr at exit. Anchors are exact strings of sol_final_r3_readable.cpp (and derived files)."""
import sys, re
src = open(sys.argv[1]).read()
hdr = r'''
#include <x86intrin.h>
static unsigned long long prT0,prCyc[16][3],prCnt[16][3],prStart,prLoop0,prLoop1;static int prBr=0,prMv=0;
#define PR_TICK {unsigned long long t_=__rdtsc();prCyc[prBr][prMv]+=t_-prT0;prCnt[prBr][prMv]++;prT0=t_;prBr=0;prMv=0;}
#define PR_BR(x) prBr=(x);
#define PR_MV(x) prMv=(x);
static const char*prName[16]={"top/other","skipIns","fastIns","slowIns","swapHB","c3Fexch","metro.orOpt","-","metro.blkSwap","metro.cycle3","metro.swap","metro.reverse","-","-","-","controller"};
static unsigned long long prSub[8],prSubN[8];static const char*prSubName[8]={"rebuildV","hH","EMA","glueSet","thC","rebuildAll","evaluateOrder","now"};
static void prDump(){for(int i=0;i<8;i++)if(prSubN[i])fprintf(stderr,"PRSUB %-14s n %8llu cyc %12llu avg %9.0f\n",prSubName[i],prSubN[i],prSub[i],(double)prSub[i]/prSubN[i]);unsigned long long tot=0,it=0;for(int b=0;b<16;b++)for(int o=0;o<3;o++){tot+=prCyc[b][o];if(b!=15)it+=prCnt[b][o];}
fprintf(stderr,"PR total_loop_cyc %llu iters %llu setup_cyc %llu final_cyc %llu\n",tot,it,prLoop0-prStart,prLoop1?__rdtsc()-prLoop1:0ULL);
for(int b=0;b<16;b++){unsigned long long c=0,n=0;for(int o=0;o<3;o++){c+=prCyc[b][o];n+=prCnt[b][o];}if(!n)continue;
fprintf(stderr,"PR %-14s n %10llu (%5.2f%%) cyc %5.1f%%  avg %7.1f | o0 n %10llu avg %7.1f | o1 n %9llu avg %7.1f | o2 n %8llu avg %7.1f\n",prName[b],n,100.0*n/it,100.0*c/tot,(double)c/n,
prCnt[b][0],prCnt[b][0]?(double)prCyc[b][0]/prCnt[b][0]:0.0,prCnt[b][1],prCnt[b][1]?(double)prCyc[b][1]/prCnt[b][1]:0.0,prCnt[b][2],prCnt[b][2]?(double)prCyc[b][2]/prCnt[b][2]:0.0);}}
'''
def rep(old, new, count=1):
    global src
    n = src.count(old)
    if n != count: sys.exit(f'anchor count {n} != {count}: {old[:60]!r}')
    src = src.replace(old, new)
src = src.replace('using namespace std;', 'using namespace std;' + hdr, 1)
rep('int main(int argc,char**argv){\n', 'int main(int argc,char**argv){prStart=__rdtsc();atexit(prDump);\n')
rep('while(true){\nif(phase0){', 'prLoop0=__rdtsc();prT0=prLoop0;\nwhile(true){\nif(phase0){')
rep('if((iters&255)==0){\ndouble tnow=now();', 'if((iters&255)==0){PR_TICK PR_BR(15)\ndouble tnow=now();')
rep('body:;\n', 'body:;PR_TICK\n')
rep('if(typ2<pHB&&lenSel==1&&useSkip&&(int)(r>>8&127)<skipRate){', 'if(typ2<pHB&&lenSel==1&&useSkip&&(int)(r>>8&127)<skipRate){PR_BR(1)')
rep('if(fast&&typ2<pHB){', 'if(fast&&typ2<pHB){PR_BR(2)')
rep('if(typ2<pHB){\nint len=lenSel;', 'if(typ2<pHB){PR_BR(3)\nint len=lenSel;')
rep('if(typ2<pHB+pHS){', 'if(typ2<pHB+pHS){PR_BR(4)')
rep('if(c3F&&(int)rnk(100)<20){', 'if(c3F&&(int)rnk(100)<20){PR_BR(5)')
rep('int i,j,k;const double thr=T*logtab[thrI];', 'PR_BR(6)int i,j,k;const double thr=T*logtab[thrI];')
rep('}else if(typ<pBlockEnd+pBx){', '}else if(typ<pBlockEnd+pBx){PR_BR(8)')
rep('}else if(typ<pBlockEnd+pCy){', '}else if(typ<pBlockEnd+pCy){PR_BR(9)')
rep('}else if(typ<pBlockEnd+pCy+pSw){', '}else if(typ<pBlockEnd+pCy+pSw){PR_BR(10)')
rep('}else{\nint L=3+rnk(4);', '}else{PR_BR(11)\nint L=3+rnk(4);')
src = re.sub(r'(int ch=sampleHB\()', r'PR_MV(1)\1', src)
src = re.sub(r'(\nch=sampleHB\()', r'\nPR_MV(1)ch=sampleHB(', src)
src = src.replace('if(!nc)continue;int ch=sampleHB(', 'if(!nc)continue;PR_MV(1)int ch=sampleHB(')
src = src.replace('if(dF<thr)continue;', 'PR_MV(1)if(dF<thr)continue;')
src = src.replace('bool rej=dF<thr;', 'PR_MV(1)bool rej=dF<thr;')
src = re.sub(r'acc\+\+;', 'acc++;PR_MV(2)', src)
rep('if(n>=200&&haveBest){hH(0);', 'prLoop1=__rdtsc();if(n>=200&&haveBest){hH(0);')
rep('auto rebuildV=[&](){', 'auto rebuildV_=[&](){')
rep('{rebuildV();PF}\nint lastReb=0;', 'auto rebuildV=[&](){unsigned long long t_=__rdtsc();rebuildV_();prSub[0]+=__rdtsc()-t_;prSubN[0]++;};\n{rebuildV();PF}\nint lastReb=0;')
rep('auto hH=[&](int x){', 'auto hH_=[&](int x){')
rep('consider();\n{\nint proposal[MAXN+2];', 'auto hH=[&](int x){unsigned long long t_=__rdtsc();hH_(x);prSub[1]+=__rdtsc()-t_;prSubN[1]++;};\nconsider();\n{\nint proposal[MAXN+2];')
rep('if(gS&&(int)(el*gSamp)!=lastEma){lastEma=(int)(el*gSamp);', 'if(gS&&(int)(el*gSamp)!=lastEma){unsigned long long t_=__rdtsc();lastEma=(int)(el*gSamp);')
rep('ema[p[n]]*=.9f;}', 'ema[p[n]]*=.9f;prSub[2]+=__rdtsc()-t_;prSubN[2]++;}')
rep('static bool evaluateOrder(const int*route,double&f,ll&c){', 'static bool evaluateOrder_(const int*route,double&f,ll&c);\nstatic bool evaluateOrder(const int*route,double&f,ll&c){unsigned long long t_=__rdtsc();bool r=evaluateOrder_(route,f,c);prSub[6]+=__rdtsc()-t_;prSubN[6]++;return r;}\nstatic bool evaluateOrder_(const int*route,double&f,ll&c){')
rep('double tnow=now();', 'unsigned long long tn_=__rdtsc();double tnow=now();prSub[7]+=__rdtsc()-tn_;prSubN[7]++;')
open(sys.argv[2], 'w').write(src)
