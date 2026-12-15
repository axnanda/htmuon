# Patch 3 (exact): merged right+left insertion scan kernel (interleaved blocks, branch-free compaction,
# deferred exact double re-check), replaces separate filtInsR/filtInsL calls.
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
kernel = r"""static int bufQ_[2][MAXN+24];static float bufG_[2][MAXN+24];
alignas(16) static const int iota4[4]={0,1,2,3};
// right scan qR..qmaxR (ascending) and left scan qL..qminL (descending) of one segment orientation, interleaved;
// float prefilter (provably keeps every lane the double test keeps), branch-free compaction, exact double test at the end.
// Candidates are appended in the order of the separate scans: all right ones, then all left ones.
AVX2FN static int filtInsRL(int qR,int qmaxR,int qL,int qminL,int len,const float*rowT,const float*row,
double c0R,double limR,double c0L,double limL,double aP,double bO,double cut,int nc){
const double Tm=POd[n+1]*aP+PPd[n+1]*bO,bm=6.0*(double)vMaxAbs+8.0*Tm+fabs(cut);
const __m256i vlen=_mm256_set1_epi32(len);
const __m256 vaP=_mm256_set1_ps((float)aP),vbO=_mm256_set1_ps((float)bO);
const __m256 vcR=_mm256_set1_ps((float)c0R),vcutR=_mm256_set1_ps((float)(cut-1e-6*(3.0*fabs(c0R)+bm)-1e-30)),
vlimR=_mm256_set1_ps(limR>1e30?INFINITY:(float)(limR+1e-6*(Tm+fabs(limR))+1e-30));
const __m256 vcL=_mm256_set1_ps((float)c0L),vcutL=_mm256_set1_ps((float)(cut-1e-6*(3.0*fabs(c0L)+bm)-1e-30)),
vlimL=_mm256_set1_ps(limL>1e30?INFINITY:(float)(limL+1e-6*(Tm+fabs(limL))+1e-30));
int*const bqR=bufQ_[0],*const bqL=bufQ_[1];float*const bgR=bufG_[0],*const bgL=bufG_[1];
int nR=0,nL=0;bool aR=qR<=qmaxR,aL=qL>=qminL;
#define BLK_R { \
const __m256i i0=_mm256_loadu_si256((const __m256i*)(pl+qR)),i1=_mm256_loadu_si256((const __m256i*)(pl+qR+1)); \
const __m256 g=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT,i0,4),_mm256_i32gather_ps(row,i1,4)),_mm256_loadu_ps(eV+qR)); \
const int brk=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(vlen,_mm256_loadu_si256((const __m256i*)(sl+qR))))); \
const __m256 t=_mm256_sub_ps(_mm256_mul_ps(_mm256_loadu_ps(POf+qR+1),vaP),_mm256_mul_ps(_mm256_loadu_ps(PPf+qR+1),vbO)); \
const __m256 d=_mm256_sub_ps(_mm256_add_ps(vcR,g),t); \
int mk=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(d,vcutR,_CMP_GT_OQ),_mm256_cmp_ps(t,vlimR,_CMP_LE_OQ))); \
const int rem=qmaxR-qR;mk&=(2<<(rem<7?rem:7))-1;mk&=(brk&-brk)-1; \
const int m0=mk&15,m1=mk>>4; \
__m128i qv=_mm_add_epi32(_mm_set1_epi32(qR),_mm_load_si128((const __m128i*)iota4)); \
__m128i pm=_mm_load_si128((const __m128i*)cmpA4[m0]); \
_mm_storeu_si128((__m128i*)(bqR+nR),_mm_castps_si128(_mm_permutevar_ps(_mm_castsi128_ps(qv),pm))); \
_mm_storeu_ps(bgR+nR,_mm_permutevar_ps(_mm256_castps256_ps128(g),pm));nR+=cnt4[m0]; \
qv=_mm_add_epi32(qv,_mm_set1_epi32(4));pm=_mm_load_si128((const __m128i*)cmpA4[m1]); \
_mm_storeu_si128((__m128i*)(bqR+nR),_mm_castps_si128(_mm_permutevar_ps(_mm_castsi128_ps(qv),pm))); \
_mm_storeu_ps(bgR+nR,_mm_permutevar_ps(_mm256_extractf128_ps(g,1),pm));nR+=cnt4[m1]; \
aR=!brk&&rem>=8;qR+=8; }
#define BLK_L { \
const int b=qL-7; \
const __m256i i0=_mm256_loadu_si256((const __m256i*)(pl+b)),i1=_mm256_loadu_si256((const __m256i*)(pl+b+1)); \
const __m256 g=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT,i0,4),_mm256_i32gather_ps(row,i1,4)),_mm256_loadu_ps(eV+b)); \
const int brk=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(vlen,_mm256_loadu_si256((const __m256i*)(sr+b+1))))); \
const __m256 t=_mm256_sub_ps(_mm256_mul_ps(_mm256_loadu_ps(POf+b+1),vaP),_mm256_mul_ps(_mm256_loadu_ps(PPf+b+1),vbO)); \
const __m256 d=_mm256_sub_ps(_mm256_add_ps(vcL,g),t); \
int mk=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(d,vcutL,_CMP_GT_OQ),_mm256_cmp_ps(t,vlimL,_CMP_LE_OQ))); \
const int cutl=qminL-b;mk&=-(1<<(cutl>0?cutl:0));mk&=aboveTop[brk]; \
const int m0=mk&15,m1=mk>>4; \
__m128i qv=_mm_add_epi32(_mm_set1_epi32(b+4),_mm_load_si128((const __m128i*)iota4)); \
__m128i pm=_mm_load_si128((const __m128i*)cmpD4[m1]); \
_mm_storeu_si128((__m128i*)(bqL+nL),_mm_castps_si128(_mm_permutevar_ps(_mm_castsi128_ps(qv),pm))); \
_mm_storeu_ps(bgL+nL,_mm_permutevar_ps(_mm256_extractf128_ps(g,1),pm));nL+=cnt4[m1]; \
qv=_mm_sub_epi32(qv,_mm_set1_epi32(4));pm=_mm_load_si128((const __m128i*)cmpD4[m0]); \
_mm_storeu_si128((__m128i*)(bqL+nL),_mm_castps_si128(_mm_permutevar_ps(_mm_castsi128_ps(qv),pm))); \
_mm_storeu_ps(bgL+nL,_mm_permutevar_ps(_mm256_castps256_ps128(g),pm));nL+=cnt4[m0]; \
aL=!brk&&cutl<0;qL-=8; }
while(aR&&aL){BLK_R BLK_L}
while(aR)BLK_R
while(aL)BLK_L
#undef BLK_R
#undef BLK_L
for(int c=0;c<nR;c++){const int q=bqR[c];const double tt=POd[q+1]*aP-PPd[q+1]*bO,dd=(c0R+(double)bgR[c])-tt;if(dd>cut&&tt<=limR){cq[nc]=q;cF[nc]=dd;nc++;}}
for(int c=0;c<nL;c++){const int q=bqL[c];const double tt=POd[q+1]*aP-PPd[q+1]*bO,dd=(c0L+(double)bgL[c])-tt;if(dd>cut&&tt<=limL){cq[nc]=q;cF[nc]=dd;nc++;}}
return nc;
}
"""
i = src.index("AVX2FN static int filtInsR(")
j = src.index("AVX2FN static int sampleAvx(")
src = src[:i] + kernel + src[j:]
rep("""const float*rowT=VT+lab[f2]*ST,*row=V+lab[l2]*ST;
double bV=baseV+iV-iCt;
{int qmax=min(min(n,succMin-1),a+len-1+rSr);
double bo=POd[a+len],bp=PPd[a+len];
int qstart=a+len;if(rSl<0)qstart=max(qstart,a+len-1-rSl);
bool blocked=false;for(int q=a+len;q<qstart&&q<=qmax;q++)if(sl[q]<len){blocked=true;break;}
if(blocked){}
else if(simd&&hard&&qmax-qstart>=simdMin){double kk=bo*aP-bp*bO;nc=filtInsR(qstart,qmax,len,rowT,row,bV+kk,aP,bO,overNow?1e300:slackB-iCt+kk,cut,nc);}
else for(int q=qstart;q<=qmax;q++){
if(sl[q]<len)break;
double ct=(POd[q+1]-bo)*aP-(PPd[q+1]-bp)*bO;
double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(hard){if(ct+iCt>slackB&&!overNow)continue;}else if(ct+iCt>slackB||overNow)dF-=(ct+iCt>slackB?PEN*(ct+iCt-slackB)+1e-3:0.0)-penCur;
if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}
}}
{int qmin=max(predMax,a-1-rSl);
double bo=POd[a],bp=PPd[a];
int qstart=a-2;if(rSr<0)qstart=min(qstart,a-1+rSr);
bool blocked=false;for(int q=a-2;q>qstart&&q>=qmin;q--)if(sr[q+1]<len){blocked=true;break;}
if(blocked){}
else if(simd&&hard&&qstart-qmin>=simdMin){double kk=bo*aP-bp*bO;nc=filtInsL(qstart,qmin,len,rowT,row,bV+kk,aP,bO,overNow?1e300:slackB-iCt+kk,cut,nc);}
else for(int q=qstart;q>=qmin;q--){
if(sr[q+1]<len)break;
double ct=(bp-PPd[q+1])*bO-(bo-POd[q+1])*aP;
double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(hard){if(ct+iCt>slackB&&!overNow)continue;}else if(ct+iCt>slackB||overNow)dF-=(ct+iCt>slackB?PEN*(ct+iCt-slackB)+1e-3:0.0)-penCur;
if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}
}}
}""", """const float*rowT=VT+lab[f2]*ST,*row=V+lab[l2]*ST;
double bV=baseV+iV-iCt;
const int qmaxR=min(min(n,succMin-1),a+len-1+rSr);
const double boR=POd[a+len],bpR=PPd[a+len];
int qstR=a+len;if(rSl<0)qstR=max(qstR,a+len-1-rSl);
bool blkR=false;for(int q=a+len;q<qstR&&q<=qmaxR;q++)if(sl[q]<len){blkR=true;break;}
const int qminL=max(predMax,a-1-rSl);
const double boL=POd[a],bpL=PPd[a];
int qstL=a-2;if(rSr<0)qstL=min(qstL,a-1+rSr);
bool blkL=false;for(int q=a-2;q>qstL&&q>=qminL;q--)if(sr[q+1]<len){blkL=true;break;}
const bool sR=!blkR&&simd&&qmaxR-qstR>=simdMin,sL=!blkL&&simd&&qstL-qminL>=simdMin;
if(!blkR&&!sR)for(int q=qstR;q<=qmaxR;q++){
if(sl[q]<len)break;
double ct=(POd[q+1]-boR)*aP-(PPd[q+1]-bpR)*bO;
double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(ct+iCt>slackB&&!overNow)continue;
if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}
}
if(sR||sL){const double kkR=boR*aP-bpR*bO,kkL=boL*aP-bpL*bO;
nc=filtInsRL(sR?qstR:1,sR?qmaxR:0,sL?qstL:0,sL?qminL:1,len,rowT,row,bV+kkR,overNow?1e300:slackB-iCt+kkR,bV+kkL,overNow?1e300:slackB-iCt+kkL,aP,bO,cut,nc);}
if(!blkL&&!sL)for(int q=qstL;q>=qminL;q--){
if(sr[q+1]<len)break;
double ct=(bpL-PPd[q+1])*bO-(boL-POd[q+1])*aP;
double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(ct+iCt>slackB&&!overNow)continue;
if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}
}
}""")
open(sys.argv[2], 'w').write(src)
print('ok')
