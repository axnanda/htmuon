#!/usr/bin/env python3
# mkprof.py SRC OUT : rdtsc-instrumented profiling build of the r3 readable solver (not for upload)
import sys,re
s=open(sys.argv[1]).read()
def rep(old,new,cnt=1):
    global s
    c=s.count(old)
    assert c==cnt,(old,c)
    s=s.replace(old,new)
hdr='''#include <x86intrin.h>
static unsigned long long PC[64],PN[64],PE[64];static int lastTyp=-1;static unsigned long long lastT=0;
#define TB(k) unsigned long long _tb##k=__rdtsc();
#define TE(k) {PC[k]+=__rdtsc()-_tb##k;PN[k]++;}
#define TYP(k) {unsigned long long _t=__rdtsc();if(lastTyp>=0){PC[lastTyp]+=_t-lastT;PN[lastTyp]++;}lastT=_t;lastTyp=k;}
static void dumpProf(){const char*nm[64]={"skipIns","segFast","segSlow","c3swap","swapSimd","swapScal","mNb/or","mBlk","mCyc","mSw","mRev","periodic","phase0","","","","","","","","fInsR1","fInsL1","fInsRseg","fInsLseg","scanSwR","scanSwL","sampleHB","precB","sampleAvx","swPrecFilt","skipScalR","skipScalL"};
unsigned long long tot=0;for(int k=0;k<20;k++)tot+=PC[k];
for(int k=0;k<64;k++)if(PN[k])fprintf(stderr,"%-10s n=%11llu cyc=%13llu  %%=%6.2f  cyc/call=%8.1f  vec/call=%6.2f\\n",nm[k]?nm[k]:"?",PN[k],PC[k],100.0*PC[k]/tot,(double)PC[k]/PN[k],(double)PE[k]/PN[k]);
fprintf(stderr,"total loop cycles %llu\\n",tot);}
'''
rep('#include <immintrin.h>\n','#include <immintrin.h>\n'+hdr)
# kernel wrappers
for fn in ['filtInsR','filtInsL','scanSwR','scanSwL','sampleAvx']:
    rep('AVX2FN static int %s('%fn,'AVX2FN static int %s_('%fn)
# vector counters inside kernel loops
rep('for(;q<=qmax;q+=8){\n','for(;q<=qmax;q+=8){PE[KID]++;\n')
rep('for(;q>=qmin;q-=8){\nint b=q-7;','for(;q>=qmin;q-=8){PE[KID]++;\nint b=q-7;')
rep('for(;b<=bhi;b+=8){\n','for(;b<=bhi;b+=8){PE[24]++;\n')
rep('for(;bq>=blo;bq-=8){\n','for(;bq>=blo;bq-=8){PE[25]++;\n')
rep('AVX2FN static int filtInsR_(int q,','AVX2FN static int filtInsR_(int KID,int q,')
rep('AVX2FN static int filtInsL_(int q,','AVX2FN static int filtInsL_(int KID,int q,')
# wrappers after sampleAvx_ definition (before SW_GATHER)
wr='''static int filtInsR(int KID,int q,int qmax,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr){TB(0)int r=filtInsR_(KID,q,qmax,len,rowT,row,c0,aP,bO,lim,cut,ncr);TE(0);PC[KID]+=PC[0];PN[KID]++;PC[0]=0;PN[0]=0;return r;}
static int filtInsL(int KID,int q,int qmin,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr,int off){TB(0)int r=filtInsL_(KID,q,qmin,len,rowT,row,c0,aP,bO,lim,cut,ncr,off);TE(0);PC[KID]+=PC[0];PN[KID]++;PC[0]=0;PN[0]=0;return r;}
static int sampleAvx(int nc,double invT,double U){TB(28)int r=sampleAvx_(nc,invT,U);TE(28);PE[28]+=nc;return r;}
#define SW_GATHER'''
rep('#define SW_GATHER',wr)
wr2='''static int scanSwR(int a,int b,int bhi,const float*rA,const float*rB,const float*rC,const float*rD,double c0,double oxb,double pxb,double invB,double lim,double cut,int nc){TB(24)int r=scanSwR_(a,b,bhi,rA,rB,rC,rD,c0,oxb,pxb,invB,lim,cut,nc);TE(24);return r;}
static int scanSwL(int a,int bq,int blo,const float*rA,const float*rB,const float*rC,const float*rD,double c0,double oxb,double pxb,double invB,double lim,double cut,int nc){TB(25)int r=scanSwL_(a,bq,blo,rA,rB,rC,rD,c0,oxb,pxb,invB,lim,cut,nc);TE(25);return r;}
static int precOut[8];'''
rep('static int precOut[8];',wr2)
rep('static inline void precBounds(int a,int len){if(kSl==8)precBounds8(a,len);else precBounds16(a,len);}',
    'static inline void precBounds(int a,int len){TB(27)if(kSl==8)precBounds8(a,len);else precBounds16(a,len);TE(27)}')
rep('static inline int sampleHB(int nc,double invT,bool simd){','static inline int sampleHB_(int nc,double invT,bool simd){')
rep('static char*ibuf;','static int sampleHB(int nc,double invT,bool simd){TB(26)int r=sampleHB_(nc,invT,simd);TE(26);PE[26]+=nc;return r;}\nstatic char*ibuf;')
# call sites: KID
rep('const int qb=filtInsR(q,qmax,1,','const int qb=filtInsR(20,q,qmax,1,',2)
rep('const int qb=filtInsL(q-1,qmin-1,1,','const int qb=filtInsL(21,q-1,qmin-1,1,',2)
rep('filtInsR(qstart,qmax,len,','filtInsR(22,qstart,qmax,len,')
rep('filtInsL(qstart,qmin,len,','filtInsL(23,qstart,qmin,len,')
# move type markers
rep('if(typ2<pHB&&lenSel==1&&useSkip&&(int)(r>>8&127)<skipRate){\n','if(typ2<pHB&&lenSel==1&&useSkip&&(int)(r>>8&127)<skipRate){TYP(0)\n')
rep('if(fast&&typ2<pHB){\n','if(fast&&typ2<pHB){TYP(1)\n')
rep('if(typ2<pHB){\nint len=lenSel;','if(typ2<pHB){TYP(2)\nint len=lenSel;')
rep('if(c3F&&(int)rnk(100)<20){','if(c3F&&(int)rnk(100)<20){lastTyp=3;')
rep('if(typ2<pHB+pHS){\nint a=startAt(1);','if(typ2<pHB+pHS){TYP(4)\nint a=startAt(1);')
rep('}else{\nfor(int b=a+2;b<=bhi;b++){','}else{lastTyp=5;\nfor(int b=a+2;b<=bhi;b++){')
rep('if(typ<pBlockEnd){\n','if(typ<pBlockEnd){TYP(6)\n')
rep('}else if(typ<pBlockEnd+pBx){\n','}else if(typ<pBlockEnd+pBx){TYP(7)\n')
rep('}else if(typ<pBlockEnd+pCy){\n','}else if(typ<pBlockEnd+pCy){TYP(8)\n')
rep('}else if(typ<pBlockEnd+pCy+pSw){\n','}else if(typ<pBlockEnd+pCy+pSw){TYP(9)\n')
rep('}else{\nint L=3+rnk(4);if(L>n)continue;','}else{TYP(10)\nint L=3+rnk(4);if(L>n)continue;')
rep('if((iters&255)==0){\ndouble tnow=now();','if((iters&255)==0){TYP(11)\ndouble tnow=now();')
rep('while(true){\nif(phase0){','while(true){\nif(phase0){TYP(12)')
# swap precedence filter
rep('if(hasPrec&&nc){int w=0;','TB(29)if(hasPrec&&nc){int w=0;')
rep('nc=w;}\nif(nc==0)continue;\nch=sampleHB(nc,invTc,simd);','nc=w;}TE(29)\nif(nc==0)continue;\nch=sampleHB(nc,invTc,simd);')
# end: flush and dump
rep('if(n>=200&&haveBest){hH(0);','TYP(-1)dumpProf();\nif(n>=200&&haveBest){hH(0);')
open(sys.argv[2],'w').write(s)
