# step "fus" text (imported by mkspk.py)
FUS_KERN = r'''alignas(32) static int tqL[4*MAXN+16];alignas(32) static double tFL[4*MAXN+16];
AVX2FN static int exactA(int base,__m256 g,int mk,__m256d daP,__m256d dbO,__m256d dc,__m256d dcut,__m256d dlim,int*oq,double*oF,int nn){
const __m256d tl=_mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd+base+1),daP),_mm256_mul_pd(_mm256_loadu_pd(PPd+base+1),dbO));
const __m256d th=_mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd+base+5),daP),_mm256_mul_pd(_mm256_loadu_pd(PPd+base+5),dbO));
const __m256d dl=_mm256_sub_pd(_mm256_add_pd(dc,_mm256_cvtps_pd(_mm256_castps256_ps128(g))),tl);
const __m256d dh=_mm256_sub_pd(_mm256_add_pd(dc,_mm256_cvtps_pd(_mm256_extractf128_ps(g,1))),th);
mk&=_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dl,dcut,_CMP_GT_OQ),_mm256_cmp_pd(tl,dlim,_CMP_LE_OQ)))
|_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dh,dcut,_CMP_GT_OQ),_mm256_cmp_pd(th,dlim,_CMP_LE_OQ)))<<4;
const __m256i vq=_mm256_add_epi32(_mm256_set1_epi32(base),_mm256_setr_epi32(0,1,2,3,4,5,6,7));const int m0=mk&15,m1=mk>>4;
_mm256_storeu_pd(oF+nn,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dl),LUTV(lutPdA[m0]))));
_mm_storeu_si128((__m128i*)(oq+nn),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQA[0][m0]))));nn+=lutPc[m0];
_mm256_storeu_pd(oF+nn,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dh),LUTV(lutPdA[m1]))));
_mm_storeu_si128((__m128i*)(oq+nn),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQA[1][m1]))));nn+=lutPc[m1];
return nn;}
AVX2FN static int exactD(int base,__m256 g,int mk,__m256d daP,__m256d dbO,__m256d dc,__m256d dcut,__m256d dlim,int*oq,double*oF,int nn){
const __m256d tl=_mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd+base+1),daP),_mm256_mul_pd(_mm256_loadu_pd(PPd+base+1),dbO));
const __m256d th=_mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd+base+5),daP),_mm256_mul_pd(_mm256_loadu_pd(PPd+base+5),dbO));
const __m256d dl=_mm256_sub_pd(_mm256_add_pd(dc,_mm256_cvtps_pd(_mm256_castps256_ps128(g))),tl);
const __m256d dh=_mm256_sub_pd(_mm256_add_pd(dc,_mm256_cvtps_pd(_mm256_extractf128_ps(g,1))),th);
mk&=_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dl,dcut,_CMP_GT_OQ),_mm256_cmp_pd(tl,dlim,_CMP_LE_OQ)))
|_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dh,dcut,_CMP_GT_OQ),_mm256_cmp_pd(th,dlim,_CMP_LE_OQ)))<<4;
const __m256i vq=_mm256_add_epi32(_mm256_set1_epi32(base),_mm256_setr_epi32(0,1,2,3,4,5,6,7));const int m0=mk&15,m1=mk>>4;
_mm256_storeu_pd(oF+nn,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dh),LUTV(lutPdD[m1]))));
_mm_storeu_si128((__m128i*)(oq+nn),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQD[1][m1]))));nn+=lutPc[m1];
_mm256_storeu_pd(oF+nn,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dl),LUTV(lutPdD[m0]))));
_mm_storeu_si128((__m128i*)(oq+nn),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQD[0][m0]))));nn+=lutPc[m0];
return nn;}
#define RL_HEAD const __m256i vlen=_mm256_set1_epi32(len),iota=_mm256_setr_epi32(0,1,2,3,4,5,6,7),vqx=_mm256_set1_epi32(qmaxR),vqn=_mm256_set1_epi32(qminL); \
const __m256d daP=_mm256_set1_pd(aP),dbO=_mm256_set1_pd(bO),dcut=_mm256_set1_pd(cut),dcR=_mm256_set1_pd(c0R),dlR=_mm256_set1_pd(limR),dcL=_mm256_set1_pd(c0L),dlL=_mm256_set1_pd(limL); \
int nc=ncr,nl=0,aR=1,aL=1;
#define RL_GATHER const int q=qR,b=qL-7; \
__m256i i0=_mm256_loadu_si256((const __m256i*)(pl+q)),i1=_mm256_loadu_si256((const __m256i*)(pl+q+1)),j0=_mm256_loadu_si256((const __m256i*)(pl+b)),j1=_mm256_loadu_si256((const __m256i*)(pl+b+1)); \
const __m256 g=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT,i0,4),_mm256_i32gather_ps(row,i1,4)),_mm256_loadu_ps(eV+q)); \
const __m256 h=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT,j0,4),_mm256_i32gather_ps(row,j1,4)),_mm256_loadu_ps(eV+b)); \
const int brk=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_or_si256(_mm256_cmpgt_epi32(vlen,_mm256_loadu_si256((const __m256i*)(sl+q))),_mm256_cmpgt_epi32(_mm256_add_epi32(_mm256_set1_epi32(q),iota),vqx)))); \
const int brl=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_or_si256(_mm256_cmpgt_epi32(vlen,_mm256_loadu_si256((const __m256i*)(sr+b+1))),_mm256_cmpgt_epi32(vqn,_mm256_add_epi32(_mm256_set1_epi32(b),iota)))));
#define RL_TAIL aR&=(brk==0)&(q+8<=qmaxR);aL&=(brl==0)&(b-1>=qminL);qR+=8&-aR;qL-=8&-aL;
#define RL_END {int i=0;do{_mm256_storeu_pd(cF+nc+i,_mm256_load_pd(tFL+i));_mm_storeu_si128((__m128i*)(cq+nc+i),_mm_load_si128((const __m128i*)(tqL+i)));i+=4;}while(i<nl);}ncr=nc+nl;
AVX2FN static void filtInsRLh(int qR,int qmaxR,double c0R,double limR,int qL,int qminL,double c0L,double limL,int len,const float*rowT,const float*row,double aP,double bO,double cut,int&ncr){
RL_HEAD
const double Tm=POd[n+1]*aP+PPd[n+1]*bO,vm=6.0*(double)vMaxAbs+8.0*Tm+fabs(cut);
const __m256 vaP=_mm256_set1_ps((float)aP),vbO=_mm256_set1_ps((float)bO),
vcR=_mm256_set1_ps((float)c0R),vcutR=_mm256_set1_ps((float)(cut-(1e-6*(3.0*fabs(c0R)+vm)+1e-30))),vlimR=_mm256_set1_ps(limR>1e30?INFINITY:(float)(limR+1e-6*(Tm+fabs(limR))+1e-30)),
vcL=_mm256_set1_ps((float)c0L),vcutL=_mm256_set1_ps((float)(cut-(1e-6*(3.0*fabs(c0L)+vm)+1e-30))),vlimL=_mm256_set1_ps(limL>1e30?INFINITY:(float)(limL+1e-6*(Tm+fabs(limL))+1e-30));
do{
RL_GATHER
const __m256 t=_mm256_sub_ps(_mm256_mul_ps(_mm256_loadu_ps(POf+q+1),vaP),_mm256_mul_ps(_mm256_loadu_ps(PPf+q+1),vbO));
const __m256 u=_mm256_sub_ps(_mm256_mul_ps(_mm256_loadu_ps(POf+b+1),vaP),_mm256_mul_ps(_mm256_loadu_ps(PPf+b+1),vbO));
const int mk=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(_mm256_add_ps(vcR,g),t),vcutR,_CMP_GT_OQ),_mm256_cmp_ps(t,vlimR,_CMP_LE_OQ)))&((brk&-brk)-1)&-aR;
const int ml=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(_mm256_add_ps(vcL,h),u),vcutL,_CMP_GT_OQ),_mm256_cmp_ps(u,vlimL,_CMP_LE_OQ)))&aboveTop[brl]&-aL;
if(mk)nc=exactA(q,g,mk,daP,dbO,dcR,dcut,dlR,cq,cF,nc);
if(ml)nl=exactD(b,h,ml,daP,dbO,dcL,dcut,dlL,tqL,tFL,nl);
RL_TAIL
}while(aR|aL);
RL_END
}
AVX2FN static void filtInsRLd(int qR,int qmaxR,double c0R,double limR,int qL,int qminL,double c0L,double limL,int len,const float*rowT,const float*row,double aP,double bO,double cut,int&ncr){
RL_HEAD
do{
RL_GATHER
nc=exactA(q,g,((brk&-brk)-1)&-aR&255,daP,dbO,dcR,dcut,dlR,cq,cF,nc);
nl=exactD(b,h,aboveTop[brl]&-aL,daP,dbO,dcL,dcut,dlL,tqL,tFL,nl);
RL_TAIL
}while(aR|aL);
RL_END
}
static inline void filtInsRL(int qR,int qmaxR,double c0R,double limR,int qL,int qminL,double c0L,double limL,int len,const float*rowT,const float*row,double aP,double bO,double cut,int&ncr){
if(kDense)filtInsRLd(qR,qmaxR,c0R,limR,qL,qminL,c0L,limL,len,rowT,row,aP,bO,cut,ncr);else filtInsRLh(qR,qmaxR,c0R,limR,qL,qminL,c0L,limL,len,rowT,row,aP,bO,cut,ncr);}
'''

FUS_SITE_OLD = r'''{int qmax=min(min(n,succMin-1),a+len-1+rSr);
double bo=POd[a+len],bp=PPd[a+len];
int qstart=a+len;if(rSl<0)qstart=max(qstart,a+len-1-rSl);
bool blocked=false;for(int q=a+len;q<qstart&&q<=qmax;q++)if(sl[q]<len){blocked=true;break;}
if(blocked){}
else if(simd&&hard&&qmax-qstart>=simdMin){double kk=bo*aP-bp*bO;filtInsR(qstart,qmax,len,rowT,row,bV+kk,aP,bO,overNow?1e300:slackB-iCt+kk,cut,nc);}
else for(int q=qstart;q<=qmax;q++){
if(sl[q]<len)break;
double ct=(POd[q+1]-bo)*aP-(PPd[q+1]-bp)*bO;
double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(ct+iCt>slackB&&!overNow)continue;
if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}
}}
{int qmin=max(predMax,a-1-rSl);
double bo=POd[a],bp=PPd[a];
int qstart=a-2;if(rSr<0)qstart=min(qstart,a-1+rSr);
bool blocked=false;for(int q=a-2;q>qstart&&q>=qmin;q--)if(sr[q+1]<len){blocked=true;break;}
if(blocked){}
'''
FUS_SITE_NEW = r'''{int qmax=min(min(n,succMin-1),a+len-1+rSr);
double bo=POd[a+len],bp=PPd[a+len];
int qstart=a+len;if(rSl<0)qstart=max(qstart,a+len-1-rSl);
bool blocked=false;for(int q=a+len;q<qstart&&q<=qmax;q++)if(sl[q]<len){blocked=true;break;}
const int qminL=max(predMax,a-1-rSl);
const double boL=POd[a],bpL=PPd[a];
int qsL=a-2;if(rSr<0)qsL=min(qsL,a-1+rSr);
bool blL=false;for(int q=a-2;q>qsL&&q>=qminL;q--)if(sr[q+1]<len){blL=true;break;}
if(!blocked&&!blL&&simd&&hard&&qmax-qstart>=simdMin&&qsL-qminL>=simdMin){double kk=bo*aP-bp*bO,kkL=boL*aP-bpL*bO;
filtInsRL(qstart,qmax,bV+kk,overNow?1e300:slackB-iCt+kk,qsL,qminL,bV+kkL,overNow?1e300:slackB-iCt+kkL,len,rowT,row,aP,bO,cut,nc);}
else{
if(blocked){}
else if(simd&&hard&&qmax-qstart>=simdMin){double kk=bo*aP-bp*bO;filtInsR(qstart,qmax,len,rowT,row,bV+kk,aP,bO,overNow?1e300:slackB-iCt+kk,cut,nc);}
else for(int q=qstart;q<=qmax;q++){
if(sl[q]<len)break;
double ct=(POd[q+1]-bo)*aP-(PPd[q+1]-bp)*bO;
double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(ct+iCt>slackB&&!overNow)continue;
if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}
}
{int qmin=qminL;
double bo=boL,bp=bpL;
int qstart=qsL;
bool blocked=blL;
if(blocked){}
'''
FUS_SITE_OLD2 = r'''else for(int q=qstart;q>=qmin;q--){
if(sr[q+1]<len)break;
double ct=(bp-PPd[q+1])*bO-(bo-POd[q+1])*aP;
double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(ct+iCt>slackB&&!overNow)continue;
if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}
}}
}'''
FUS_SITE_NEW2 = r'''else for(int q=qstart;q>=qmin;q--){
if(sr[q+1]<len)break;
double ct=(bp-PPd[q+1])*bO-(bo-POd[q+1])*aP;
double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(ct+iCt>slackB&&!overNow)continue;
if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}
}}}}
}'''
