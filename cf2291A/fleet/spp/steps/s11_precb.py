#!/usr/bin/env python3
"""S11: legal-range bounds (precBounds) returned by value instead of through the static array precOut[], plus a
specialised single-element version for the skip-insertion and swap moves (len == 1 is a compile-time constant there).
Same arithmetic: for len == 1 the base's min-reductions start from all-ones / 1<<30 and see one element, so they equal
that element; the 16-bit minpos reductions and the overflow loop are kept as they are. Values are identical; the
callers get them in registers instead of a store/reload through memory."""
import sys, os; sys.path.insert(0, os.path.dirname(__file__)); from common import *
s = load()
funcs = r'''
struct PB{int sMin,pMax,mSr,mSl,mSrR,mSlR,noIn;};
AVX2FN static PB precBv(int a,int len){
PB r;int succMin,predMax,minAll;int mSr=1<<30,mSl=1<<30,mSrR=1<<30,mSlR=1<<30;
if(kSl==8){
const __m128i bS=_mm_set1_epi16((short)(a+len)),bP=_mm_set1_epi16((short)(a-1));
__m128i mS=_mm_set1_epi16(-1),mP=mS,mA=mS;
for(int t=0;t<len;t++){int x=a+t,u=p[x];
mSr=min(mSr,sr[x]);mSl=min(mSl,sl[x]);mSrR=min(mSrR,sr[x]+2*t);mSlR=min(mSlR,sl[x]-2*t);
const __m128i vs=_mm_load_si128((const __m128i*)(sPP+u*8));
mA=_mm_min_epu16(mA,vs);
mS=_mm_min_epu16(mS,_mm_sub_epi16(vs,bS));
mP=_mm_min_epu16(mP,_mm_sub_epi16(bP,_mm_load_si128((const __m128i*)(pPP+u*8))));}
unsigned dS=(unsigned)_mm_extract_epi16(_mm_minpos_epu16(mS),0),dP=(unsigned)_mm_extract_epi16(_mm_minpos_epu16(mP),0);
succMin=dS<=(unsigned)(n+1-(a+len))?a+len+(int)dS:n+1;
predMax=dP<(unsigned)(a-1)?a-1-(int)dP:0;
minAll=(int)(unsigned)_mm_extract_epi16(_mm_minpos_epu16(mA),0);
}else{
const __m256i bS=_mm256_set1_epi16((short)(a+len)),bP=_mm256_set1_epi16((short)(a-1));
__m256i mS=_mm256_set1_epi16(-1),mP=mS,mA=mS;
for(int t=0;t<len;t++){int x=a+t,u=p[x];
mSr=min(mSr,sr[x]);mSl=min(mSl,sl[x]);mSrR=min(mSrR,sr[x]+2*t);mSlR=min(mSlR,sl[x]-2*t);
const __m256i vs=_mm256_load_si256((const __m256i*)(sPP+u*KSL));
mA=_mm256_min_epu16(mA,vs);
mS=_mm256_min_epu16(mS,_mm256_sub_epi16(vs,bS));
mP=_mm256_min_epu16(mP,_mm256_sub_epi16(bP,_mm256_load_si256((const __m256i*)(pPP+u*KSL))));}
__m128i s_=_mm_min_epu16(_mm256_castsi256_si128(mS),_mm256_extracti128_si256(mS,1));
__m128i q_=_mm_min_epu16(_mm256_castsi256_si128(mP),_mm256_extracti128_si256(mP,1));
__m128i w_=_mm_min_epu16(_mm256_castsi256_si128(mA),_mm256_extracti128_si256(mA,1));
unsigned dS=(unsigned)_mm_extract_epi16(_mm_minpos_epu16(s_),0),dP=(unsigned)_mm_extract_epi16(_mm_minpos_epu16(q_),0);
succMin=dS<=(unsigned)(n+1-(a+len))?a+len+(int)dS:n+1;
predMax=dP<(unsigned)(a-1)?a-1-(int)dP:0;
minAll=(int)(unsigned)_mm_extract_epi16(_mm_minpos_epu16(w_),0);
if(anyOvf)for(int t=0;t<len;t++){int u=p[a+t];
for(size_t k=KSL;k<succ[u].size();k++){int ps=pos[succ[u][k]];if(ps<minAll)minAll=ps;if(ps>=a+len&&ps<succMin)succMin=ps;}
for(size_t k=KSL;k<pred[u].size();k++){int ps=pos[pred[u][k]];if(ps<a&&ps>predMax)predMax=ps;}}
}
r.sMin=succMin;r.pMax=predMax;r.mSr=mSr;r.mSl=mSl;r.mSrR=mSrR-(len-1);r.mSlR=mSlR+(len-1);r.noIn=minAll>=a+len;
return r;}
AVX2FN static PB precB1(int a){
PB r;const int u=p[a];int succMin,predMax,minAll;
if(kSl==8){
const __m128i vs=_mm_load_si128((const __m128i*)(sPP+u*8));
unsigned dS=(unsigned)_mm_extract_epi16(_mm_minpos_epu16(_mm_sub_epi16(vs,_mm_set1_epi16((short)(a+1)))),0),
dP=(unsigned)_mm_extract_epi16(_mm_minpos_epu16(_mm_sub_epi16(_mm_set1_epi16((short)(a-1)),_mm_load_si128((const __m128i*)(pPP+u*8)))),0);
succMin=dS<=(unsigned)(n+1-(a+1))?a+1+(int)dS:n+1;
predMax=dP<(unsigned)(a-1)?a-1-(int)dP:0;
minAll=(int)(unsigned)_mm_extract_epi16(_mm_minpos_epu16(vs),0);
}else{
const __m256i vs=_mm256_load_si256((const __m256i*)(sPP+u*KSL));
const __m256i mS=_mm256_sub_epi16(vs,_mm256_set1_epi16((short)(a+1))),mP=_mm256_sub_epi16(_mm256_set1_epi16((short)(a-1)),_mm256_load_si256((const __m256i*)(pPP+u*KSL)));
__m128i s_=_mm_min_epu16(_mm256_castsi256_si128(mS),_mm256_extracti128_si256(mS,1));
__m128i q_=_mm_min_epu16(_mm256_castsi256_si128(mP),_mm256_extracti128_si256(mP,1));
__m128i w_=_mm_min_epu16(_mm256_castsi256_si128(vs),_mm256_extracti128_si256(vs,1));
unsigned dS=(unsigned)_mm_extract_epi16(_mm_minpos_epu16(s_),0),dP=(unsigned)_mm_extract_epi16(_mm_minpos_epu16(q_),0);
succMin=dS<=(unsigned)(n+1-(a+1))?a+1+(int)dS:n+1;
predMax=dP<(unsigned)(a-1)?a-1-(int)dP:0;
minAll=(int)(unsigned)_mm_extract_epi16(_mm_minpos_epu16(w_),0);
if(anyOvf){
for(size_t k=KSL;k<succ[u].size();k++){int ps=pos[succ[u][k]];if(ps<minAll)minAll=ps;if(ps>=a+1&&ps<succMin)succMin=ps;}
for(size_t k=KSL;k<pred[u].size();k++){int ps=pos[pred[u][k]];if(ps<a&&ps>predMax)predMax=ps;}}
}
r.sMin=succMin;r.pMax=predMax;r.mSr=sr[a];r.mSl=sl[a];r.mSrR=sr[a];r.mSlR=sl[a];r.noIn=minAll>=a+1;
return r;}
'''
s = rep(s, 'static inline void precBounds(int a,int len){', funcs + 'static inline void precBounds(int a,int len){')
# skip insertion and swap: len == 1
s = rep(s, 'precBounds(a,1);int succMin=precOut[0],predMax=precOut[1];', 'const PB pb1=precB1(a);int succMin=pb1.sMin,predMax=pb1.pMax;', 2)
# insertion
s = rep(s, 'precBounds(a,len);\nint mSr=precOut[2],mSl=precOut[3],succMin=precOut[0],predMax=precOut[1],mSrR=precOut[4],mSlR=precOut[5];',
        'const PB pbv=precBv(a,len);\nint mSr=pbv.mSr,mSl=pbv.mSl,succMin=pbv.sMin,predMax=pbv.pMax,mSrR=pbv.mSrR,mSlR=pbv.mSlR;')
s = rep(s, 'ok=precOut[6]!=0;', 'ok=pbv.noIn!=0;')
# segment exchange
s = rep(s, 'precBounds(a,L);int b1=min(min(a+precOut[2],precOut[0]-L),n-L+1),b0=max(max(a-precOut[3],precOut[1]+1),1)',
        'const PB pbc=precBv(a,L);int b1=min(min(a+pbc.mSr,pbc.sMin-L),n-L+1),b0=max(max(a-pbc.mSl,pbc.pMax+1),1)')
save(s)
