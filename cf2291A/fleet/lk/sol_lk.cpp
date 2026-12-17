
#include <bits/stdc++.h>
#include <immintrin.h>
#pragma GCC target("avx2")
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static const int MAXN=502,ST=512;
static int n;static ll L0,B;
static ll Ov[MAXN],PIv[MAXN],POUTv[MAXN];
static double Qsum;
struct SR{float s,r;};
static SR W[MAXN*ST],WT[MAXN*ST];
static int cq[4*MAXN+16];static char cOri[4*MAXN+16];static double cF[4*MAXN+16],cG[4*MAXN],cE[4*MAXN];static ll cC[4*MAXN];
static int lo[MAXN],hi[MAXN];
static vector<int>succ[MAXN],pred[MAXN];
static bitset<MAXN>reach[MAXN],anc[MAXN];
static const int PADV=16;
static int p_[MAXN+2+2*PADV],pos[MAXN];
static int*const p=p_+PADV;
static int sl_[MAXN+2+2*PADV],sr_[MAXN+2+2*PADV];
static int*const sl=sl_+PADV,*const sr=sr_+PADV;
static ll PO[MAXN+3],PP[MAXN+3];
static float eS[MAXN+2],eR[MAXN+2];
static double curG,curE;static ll curC;
static ull rs=0x9E3779B97F4A7C15ULL;
static inline ull rnd(){rs^=rs<<7;rs^=rs>>9;return rs;}
static inline unsigned rnk(unsigned m){return(unsigned)(((rnd()&0xffffffffULL)*m)>>32);}
static float logtab[65536];
static float exptab[2048];
static float V[MAXN*ST],VT[MAXN*ST],eV_[MAXN+2+2*PADV];
static float*const eV=eV_+PADV;
static double POd_[MAXN+3+2*PADV],PPd_[MAXN+3+2*PADV];
static double*const POd=POd_+PADV,*const PPd=PPd_+PADV;
static float POf_[MAXN+3+2*PADV],PPf_[MAXN+3+2*PADV];
static float*const POf=POf_+PADV,*const PPf=PPf_+PADV;
static float vMaxAbs=1.0f;
static const int KSL=16;static int kSl=16;
alignas(32) static short PPs[2*MAXN*KSL];
static short*const sPP=PPs,*const pPP=PPs+MAXN*KSL;
static vector<int>refIdx;static int refOff[MAXN+2];static bool anyOvf=false;
static inline void setPos(int v,int x){pos[v]=x;const int*r=refIdx.data();for(int k=refOff[v],e=refOff[v+1];k<e;k++)PPs[r[k]]=(short)x;}
static int lab[MAXN],labInv[MAXN],pl_[MAXN+2+2*PADV];
static int*const pl=pl_+PADV;
#ifdef _WIN32
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess(void);
extern "C" __declspec(dllimport) int __stdcall GetProcessTimes(void*,unsigned long long*,unsigned long long*,unsigned long long*,unsigned long long*);
static double cpuNow(){unsigned long long c,e,k,u;GetProcessTimes(GetCurrentProcess(),&c,&e,&k,&u);return (double)(k+u)*1e-7;}
#else
#include <time.h>
static double cpuNow(){timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return t.tv_sec+t.tv_nsec*1e-9;}
#endif
static double wallNow(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
static const double WALL0=wallNow();static double wallSlack=3.75;
static double now(){double c=cpuNow(),w=wallNow()-WALL0-wallSlack;return c>w?c:w;}
#define AVX2FN __attribute__((target("avx2"),always_inline)) inline
static unsigned char aboveTop[256];
AVX2FN static int filtInsR(int q,int qmax,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr){
int nc=ncr,qb=qmax+1;
const double Tm=POd[n+1]*aP+PPd[n+1]*bO,M=1e-6*(3.0*fabs(c0)+6.0*(double)vMaxAbs+8.0*Tm+fabs(cut))+1e-30;
const __m256i vlen=_mm256_set1_epi32(len);
const __m256 vaP=_mm256_set1_ps((float)aP),vbO=_mm256_set1_ps((float)bO),vc=_mm256_set1_ps((float)c0),vcut=_mm256_set1_ps((float)(cut-M)),
vlim=_mm256_set1_ps(lim>1e30?INFINITY:(float)(lim+1e-6*(Tm+fabs(lim))+1e-30));
for(;q<=qmax;q+=8){
__m256i i0=_mm256_loadu_si256((const __m256i*)(pl+q)),i1=_mm256_loadu_si256((const __m256i*)(pl+q+1));
__m256 g=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT,i0,4),_mm256_i32gather_ps(row,i1,4)),_mm256_loadu_ps(eV+q));
int brk=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(vlen,_mm256_loadu_si256((const __m256i*)(sl+q)))));
__m256 t=_mm256_sub_ps(_mm256_mul_ps(_mm256_loadu_ps(POf+q+1),vaP),_mm256_mul_ps(_mm256_loadu_ps(PPf+q+1),vbO));
__m256 d=_mm256_sub_ps(_mm256_add_ps(vc,g),t);
int mk=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(d,vcut,_CMP_GT_OQ),_mm256_cmp_ps(t,vlim,_CMP_LE_OQ)));
int rem=qmax-q;mk&=(2<<(rem<7?rem:7))-1;
mk&=(brk&-brk)-1;
if(mk){
float gs[8];_mm256_storeu_ps(gs,g);
do{int j=__builtin_ctz(mk);mk&=mk-1;
double tt=POd[q+j+1]*aP-PPd[q+j+1]*bO,dd=(c0+(double)gs[j])-tt;
if(dd>cut&&tt<=lim){cq[nc]=q+j;cF[nc]=dd;nc++;}}while(mk);
}
if(brk){const int j0=__builtin_ctz(brk);if(q+j0<=qmax)qb=q+j0;break;}
}
ncr=nc;return qb;
}
AVX2FN static int filtInsL(int q,int qmin,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr,int off){
int nc=ncr,qb=qmin-1;
const double Tm=POd[n+1]*aP+PPd[n+1]*bO,M=1e-6*(3.0*fabs(c0)+6.0*(double)vMaxAbs+8.0*Tm+fabs(cut))+1e-30;
const __m256i vlen=_mm256_set1_epi32(len);
const __m256 vaP=_mm256_set1_ps((float)aP),vbO=_mm256_set1_ps((float)bO),vc=_mm256_set1_ps((float)c0),vcut=_mm256_set1_ps((float)(cut-M)),
vlim=_mm256_set1_ps(lim>1e30?INFINITY:(float)(lim+1e-6*(Tm+fabs(lim))+1e-30));
for(;q>=qmin;q-=8){
int b=q-7;
__m256i i0=_mm256_loadu_si256((const __m256i*)(pl+b)),i1=_mm256_loadu_si256((const __m256i*)(pl+b+1));
__m256 g=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT,i0,4),_mm256_i32gather_ps(row,i1,4)),_mm256_loadu_ps(eV+b));
int brk=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(vlen,_mm256_loadu_si256((const __m256i*)(sr+b+1)))));
__m256 t=_mm256_sub_ps(_mm256_mul_ps(_mm256_loadu_ps(POf+b+1),vaP),_mm256_mul_ps(_mm256_loadu_ps(PPf+b+1),vbO));
__m256 d=_mm256_sub_ps(_mm256_add_ps(vc,g),t);
int mk=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(d,vcut,_CMP_GT_OQ),_mm256_cmp_ps(t,vlim,_CMP_LE_OQ)));
int cutl=qmin-b;mk&=-(1<<(cutl>0?cutl:0));
mk&=aboveTop[brk];
if(mk){
float gs[8];_mm256_storeu_ps(gs,g);
do{int j=31-__builtin_clz(mk);mk^=1<<j;
double tt=POd[b+j+1]*aP-PPd[b+j+1]*bO,dd=(c0+(double)gs[j])-tt;
if(dd>cut&&tt<=lim){cq[nc]=b+j+off;cF[nc]=dd;nc++;}}while(mk);
}
if(brk){const int j1=31-__builtin_clz(brk);if(b+j1>=qmin)qb=b+j1;break;}
}
ncr=nc;return qb;
}
AVX2FN static int sampleAvx(int nc,double invT,double U){
for(int c=nc;c<nc+4;c++)cF[c]=-1e300;
__m256d vm=_mm256_setzero_pd();
for(int c=0;c<nc;c+=4)vm=_mm256_max_pd(vm,_mm256_loadu_pd(cF+c));
__m128d m2=_mm_max_pd(_mm256_castpd256_pd128(vm),_mm256_extractf128_pd(vm,1));
double mx=_mm_cvtsd_f64(_mm_max_sd(m2,_mm_unpackhi_pd(m2,m2)));
double tot0=mx*invT>=15.9?0.0:(double)exptab[(int)(mx*invT*128.0)];
const __m256d vmx=_mm256_set1_pd(mx),vs=_mm256_set1_pd(invT),vlim=_mm256_set1_pd(15.9),v128=_mm256_set1_pd(128.0),vcap=_mm256_set1_pd(2047.0);
__m256d acc=_mm256_setzero_pd();
for(int c=0;c<nc;c+=4){
__m256d z=_mm256_mul_pd(_mm256_sub_pd(vmx,_mm256_loadu_pd(cF+c)),vs);
__m256d ok=_mm256_cmp_pd(z,vlim,_CMP_LT_OQ);
__m128i idx=_mm256_cvttpd_epi32(_mm256_min_pd(_mm256_mul_pd(z,v128),vcap));
__m256d w=_mm256_and_pd(_mm256_cvtps_pd(_mm_i32gather_ps(exptab,idx,4)),ok);
_mm256_storeu_pd(cF+c,w);acc=_mm256_add_pd(acc,w);
}
__m128d a2=_mm_add_pd(_mm256_castpd256_pd128(acc),_mm256_extractf128_pd(acc,1));
double S=_mm_cvtsd_f64(_mm_add_sd(a2,_mm_unpackhi_pd(a2,a2)));
double u=U*(tot0+S);
if(u>=S)return-1;
for(int c=0;c<nc;c++){u-=cF[c];if(u<0)return c;}
return-1;
}
#define SW_GATHER(b) \
__m256i iy=_mm256_loadu_si256((const __m256i*)(pl+(b))),ip=_mm256_loadu_si256((const __m256i*)(pl+(b)-1)),in=_mm256_loadu_si256((const __m256i*)(pl+(b)+1)); \
__m256 g=_mm256_add_ps(_mm256_add_ps(_mm256_i32gather_ps(rA,iy,4),_mm256_i32gather_ps(rB,iy,4)),_mm256_add_ps(_mm256_i32gather_ps(rC,ip,4),_mm256_i32gather_ps(rD,in,4))); \
g=_mm256_sub_ps(g,_mm256_add_ps(_mm256_loadu_ps(eV+(b)-1),_mm256_loadu_ps(eV+(b))));
static inline double swMargin(double c0,double oxb,double pxb,double invB,double lim,double cut){
const double Pm=POd[n+1],Qm=PPd[n+1];
return 1e-6*(fabs(c0)+4.0*(double)vMaxAbs+Pm*pxb+oxb*Qm+8.0*Pm*Qm*invB+fabs(cut)+fabs(lim>1e30?0.0:lim))+1e-30;}
AVX2FN static int scanSwR(int a,int b,int bhi,const float*rA,const float*rB,const float*rC,const float*rD,double c0,double oxb,double pxb,double invB,double lim,double cut,int nc){
const double M=swMargin(c0,oxb,pxb,invB,lim,cut);
const __m256 vox=_mm256_set1_ps((float)oxb),vpx=_mm256_set1_ps((float)pxb),vib=_mm256_set1_ps((float)invB),vc=_mm256_set1_ps((float)c0),vcut=_mm256_set1_ps((float)(cut-M)),
vlim=_mm256_set1_ps(lim>1e30?INFINITY:(float)(lim+M));
const double Pa=POd[a+1],Qa=PPd[a+1];
const __m256 vPa=_mm256_set1_ps((float)Pa),vQa=_mm256_set1_ps((float)Qa);
const __m256i iota=_mm256_setr_epi32(0,1,2,3,4,5,6,7);
for(;b<=bhi;b+=8){
SW_GATHER(b)
__m256i dv=_mm256_add_epi32(_mm256_set1_epi32(b-a),iota);
int skip=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(dv,_mm256_loadu_si256((const __m256i*)(sl+b)))));
__m256 P0=_mm256_loadu_ps(POf+b),P1=_mm256_loadu_ps(POf+b+1),Q0=_mm256_loadu_ps(PPf+b),Q1=_mm256_loadu_ps(PPf+b+1);
__m256 cr=_mm256_sub_ps(_mm256_mul_ps(_mm256_sub_ps(P1,P0),_mm256_sub_ps(Q0,vQa)),_mm256_mul_ps(_mm256_sub_ps(P0,vPa),_mm256_sub_ps(Q1,Q0)));
__m256 ct=_mm256_add_ps(_mm256_sub_ps(_mm256_mul_ps(_mm256_sub_ps(P1,vPa),vpx),_mm256_mul_ps(vox,_mm256_sub_ps(Q1,vQa))),_mm256_mul_ps(cr,vib));
__m256 d=_mm256_sub_ps(_mm256_add_ps(vc,g),ct);
int mk=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(d,vcut,_CMP_GT_OQ),_mm256_cmp_ps(ct,vlim,_CMP_LE_OQ)));
mk&=~skip;
int rem=bhi-b;mk&=(2<<(rem<7?rem:7))-1;
if(mk){
float gs[8];_mm256_storeu_ps(gs,g);
do{const int jl=__builtin_ctz(mk);mk&=mk-1;const int q=b+jl;
const double p0=POd[q],p1=POd[q+1],q0=PPd[q],q1=PPd[q+1];
const double crd=(p1-p0)*(q0-Qa)-(p0-Pa)*(q1-q0);
const double ctd=((p1-Pa)*pxb-oxb*(q1-Qa))+crd*invB;
const double dd=(c0+(double)gs[jl])-ctd;
if(dd>cut&&ctd<=lim){cq[nc]=q;cF[nc]=dd;nc++;}}while(mk);
}
}
return nc;
}
AVX2FN static int scanSwL(int a,int bq,int blo,const float*rA,const float*rB,const float*rC,const float*rD,double c0,double oxb,double pxb,double invB,double lim,double cut,int nc){
const double M=swMargin(c0,oxb,pxb,invB,lim,cut);
const __m256 vox=_mm256_set1_ps((float)oxb),vpx=_mm256_set1_ps((float)pxb),vib=_mm256_set1_ps((float)invB),vc=_mm256_set1_ps((float)c0),vcut=_mm256_set1_ps((float)(cut-M)),
vlim=_mm256_set1_ps(lim>1e30?INFINITY:(float)(lim+M));
const double Pa=POd[a],Qa=PPd[a];
const __m256 vPa=_mm256_set1_ps((float)Pa),vQa=_mm256_set1_ps((float)Qa);
const __m256i iota=_mm256_setr_epi32(0,1,2,3,4,5,6,7);
for(;bq>=blo;bq-=8){
int b=bq-7;
SW_GATHER(b)
__m256i dv=_mm256_sub_epi32(_mm256_set1_epi32(a-b),iota);
int skip=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(dv,_mm256_loadu_si256((const __m256i*)(sr+b)))));
__m256 P0=_mm256_loadu_ps(POf+b),P1=_mm256_loadu_ps(POf+b+1),Q0=_mm256_loadu_ps(PPf+b),Q1=_mm256_loadu_ps(PPf+b+1);
__m256 cr=_mm256_sub_ps(_mm256_mul_ps(_mm256_sub_ps(vPa,P1),_mm256_sub_ps(Q1,Q0)),_mm256_mul_ps(_mm256_sub_ps(P1,P0),_mm256_sub_ps(vQa,Q1)));
__m256 ct=_mm256_add_ps(_mm256_sub_ps(_mm256_mul_ps(vox,_mm256_sub_ps(vQa,Q0)),_mm256_mul_ps(vpx,_mm256_sub_ps(vPa,P0))),_mm256_mul_ps(cr,vib));
__m256 d=_mm256_sub_ps(_mm256_add_ps(vc,g),ct);
int mk=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(d,vcut,_CMP_GT_OQ),_mm256_cmp_ps(ct,vlim,_CMP_LE_OQ)));
mk&=~skip&0xff;
int cutl=blo-b;mk&=-(1<<(cutl>0?cutl:0));
if(mk){
float gs[8];_mm256_storeu_ps(gs,g);
do{const int jl=31-__builtin_clz(mk);mk^=1<<jl;const int q=b+jl;
const double p0=POd[q],p1=POd[q+1],q0=PPd[q],q1=PPd[q+1];
const double crd=(Pa-p1)*(q1-q0)-(p1-p0)*(Qa-q1);
const double ctd=(oxb*(Qa-q0)-pxb*(Pa-p0))+crd*invB;
const double dd=(c0+(double)gs[jl])-ctd;
if(dd>cut&&ctd<=lim){cq[nc]=q;cF[nc]=dd;nc++;}}while(mk);
}
}
return nc;
}
static int precOut[8];
AVX2FN static void precBounds8(int a,int len){
const __m128i bS=_mm_set1_epi16((short)(a+len)),bP=_mm_set1_epi16((short)(a-1));
__m128i mS=_mm_set1_epi16(-1),mP=mS,mA=mS;
int mSr=1<<30,mSl=1<<30,mSrR=1<<30,mSlR=1<<30;
for(int t=0;t<len;t++){int x=a+t,u=p[x];
mSr=min(mSr,sr[x]);mSl=min(mSl,sl[x]);mSrR=min(mSrR,sr[x]+2*t);mSlR=min(mSlR,sl[x]-2*t);
const __m128i vs=_mm_load_si128((const __m128i*)(sPP+u*8));
mA=_mm_min_epu16(mA,vs);
mS=_mm_min_epu16(mS,_mm_sub_epi16(vs,bS));
mP=_mm_min_epu16(mP,_mm_sub_epi16(bP,_mm_load_si128((const __m128i*)(pPP+u*8))));}
unsigned dS=(unsigned)_mm_extract_epi16(_mm_minpos_epu16(mS),0),dP=(unsigned)_mm_extract_epi16(_mm_minpos_epu16(mP),0);
int succMin=dS<=(unsigned)(n+1-(a+len))?a+len+(int)dS:n+1;
int predMax=dP<(unsigned)(a-1)?a-1-(int)dP:0;
int minAll=(int)(unsigned)_mm_extract_epi16(_mm_minpos_epu16(mA),0);
precOut[0]=succMin;precOut[1]=predMax;precOut[2]=mSr;precOut[3]=mSl;precOut[4]=mSrR-(len-1);precOut[5]=mSlR+(len-1);precOut[6]=minAll>=a+len;
}
AVX2FN static void precBounds16(int a,int len){
const __m256i bS=_mm256_set1_epi16((short)(a+len)),bP=_mm256_set1_epi16((short)(a-1));
__m256i mS=_mm256_set1_epi16(-1),mP=mS,mA=mS;
int mSr=1<<30,mSl=1<<30,mSrR=1<<30,mSlR=1<<30;
for(int t=0;t<len;t++){int x=a+t,u=p[x];
mSr=min(mSr,sr[x]);mSl=min(mSl,sl[x]);mSrR=min(mSrR,sr[x]+2*t);mSlR=min(mSlR,sl[x]-2*t);
const __m256i vs=_mm256_load_si256((const __m256i*)(sPP+u*KSL));
mA=_mm256_min_epu16(mA,vs);
mS=_mm256_min_epu16(mS,_mm256_sub_epi16(vs,bS));
mP=_mm256_min_epu16(mP,_mm256_sub_epi16(bP,_mm256_load_si256((const __m256i*)(pPP+u*KSL))));}
__m128i s=_mm_min_epu16(_mm256_castsi256_si128(mS),_mm256_extracti128_si256(mS,1));
__m128i q=_mm_min_epu16(_mm256_castsi256_si128(mP),_mm256_extracti128_si256(mP,1));
__m128i w=_mm_min_epu16(_mm256_castsi256_si128(mA),_mm256_extracti128_si256(mA,1));
unsigned dS=(unsigned)_mm_extract_epi16(_mm_minpos_epu16(s),0),dP=(unsigned)_mm_extract_epi16(_mm_minpos_epu16(q),0);
int succMin=dS<=(unsigned)(n+1-(a+len))?a+len+(int)dS:n+1;
int predMax=dP<(unsigned)(a-1)?a-1-(int)dP:0;
int minAll=(int)(unsigned)_mm_extract_epi16(_mm_minpos_epu16(w),0);
if(anyOvf)for(int t=0;t<len;t++){int u=p[a+t];
for(size_t k=KSL;k<succ[u].size();k++){int ps=pos[succ[u][k]];if(ps<minAll)minAll=ps;if(ps>=a+len&&ps<succMin)succMin=ps;}
for(size_t k=KSL;k<pred[u].size();k++){int ps=pos[pred[u][k]];if(ps<a&&ps>predMax)predMax=ps;}}
precOut[0]=succMin;precOut[1]=predMax;precOut[2]=mSr;precOut[3]=mSl;precOut[4]=mSrR-(len-1);precOut[5]=mSlR+(len-1);precOut[6]=minAll>=a+len;
}
static inline void precBounds(int a,int len){if(kSl==8)precBounds8(a,len);else precBounds16(a,len);}
static inline int sampleHB(int nc,double invT,bool simd){
if(simd&&nc>=8)return sampleAvx(nc,invT,(double)(rnd()>>11)*(1.0/9007199254740992.0));
double mx=0;for(int c=0;c<nc;c++)if(cF[c]>mx)mx=cF[c];
double tot=mx*invT>=15.9?0.0:(double)exptab[(int)(mx*invT*128.0)];
for(int c=0;c<nc;c++){double z=(mx-cF[c])*invT;cF[c]=z>=15.9?0.0:(double)exptab[(int)(z*128.0)];tot+=cF[c];}
double u=(double)(rnd()>>11)*(1.0/9007199254740992.0)*tot;
for(int c=0;c<nc;c++){u-=cF[c];if(u<0)return c;}
return-1;
}
static char*ibuf;static size_t ilen,ipos;
static inline void skipws(){while(ipos<ilen&&(unsigned char)ibuf[ipos]<=' ')ipos++;}
static ll readInt(){skipws();ll v=0;while(ipos<ilen&&ibuf[ipos]>='0')v=v*10+(ibuf[ipos++]-'0');return v;}
static double readReal(){
skipws();ll v=0;while(ipos<ilen&&ibuf[ipos]>='0'&&ibuf[ipos]<='9')v=v*10+(ibuf[ipos++]-'0');
double r=(double)v;
if(ipos<ilen&&ibuf[ipos]=='.'){ipos++;double f=0.1;while(ipos<ilen&&ibuf[ipos]>='0'&&ibuf[ipos]<='9'){r+=f*(ibuf[ipos++]-'0');f*=0.1;}}
return r;
}
static void rebuildAll(){
p[0]=p[n+1]=n;
PO[0]=PP[0]=0;PO[1]=PP[1]=0;
curG=curE=0;curC=0;
ll ctx=L0;
for(int x=1;x<=n;x++){
int a=p[x];setPos(a,x);sl[x]=x-lo[a];sr[x]=hi[a]-x;
PO[x+1]=PO[x]+Ov[a];PP[x+1]=PP[x]+PIv[a];
curC+=PIv[a]*ctx+POUTv[a]*Ov[a];ctx+=Ov[a];
}
for(int x=0;x<=n;x++){SR w=W[p[x]*ST+p[x+1]];eS[x]=w.s;eR[x]=w.r;curG+=w.s;curE+=w.r;}
}
static double PEN=30.0;
static inline double lg(double x){return fabs(x)<0.01?x:(x<=-1.0?-1e9:log1p(x));}
static inline double penOf(ll C){return C>B?PEN*(double)(C-B)/(double)B+1e-3:0.0;}
static inline double scoreOf(double G,double E,ll C){return log(Qsum+G+1e-9)-(double)C/(double)B-0.002*E;}
static bool evaluateOrder(const int*route,double&f,ll&c){
int loc[MAXN]={};
double g=0,e=0;
ll context=L0;
c=0;
for(int k=1;k<=n;k++){
int u=route[k];
if(u<0||u>=n||loc[u]||k<lo[u]||k>hi[u])return false;
for(int v:pred[u])if(!loc[v])return false;
loc[u]=k;
c+=context*PIv[u]+Ov[u]*POUTv[u];
context+=Ov[u];
if(k>1){SR w=W[route[k-1]*ST+u];g+=w.s;e+=w.r;}
}
f=scoreOf(g,e,c);
return true;
}
static bool deadlineOrder(int*out,bool backwards){
int due[MAXN]={},deg[MAXN],seq[MAXN];bool used[MAXN]={};
auto release=[&](int i){return backwards?n+1-hi[i]:lo[i];};
auto limit=[&](int i){return backwards?n+1-lo[i]:hi[i];};
for(int i=0;i<n;i++){
seq[i]=i;due[limit(i)]++;
deg[i]=backwards?succ[i].size():pred[i].size();
}
stable_sort(seq,seq+n,[&](int i,int j){
ll diff=Ov[i]*PIv[j]-Ov[j]*PIv[i];
if(!diff)return limit(i)<limit(j);
return backwards?diff>0:diff<0;
});
for(int k=1;k<=n;k++){
int last=k,cnt=due[k];
while(last<n&&cnt<last-k+1)cnt+=due[++last];
int x=-1;
for(int h=0;h<n;h++){
int i=seq[h];
if(!used[i]&&!deg[i]&&release(i)<=k&&limit(i)<=last){x=i;break;}
}
if(x<0)return false;
used[x]=true;due[limit(x)]--;
out[backwards?n+1-k:k]=x;
for(int y:(backwards?pred[x]:succ[x]))deg[y]--;
}
return true;
}
static bool mergeChains(int*out){
struct Block{ll o,pi;int start,len;};
vector<Block>blocks;
int sequence[MAXN],total=0;
auto lessCost=[](Block a,Block b){return a.o*b.pi<b.o*a.pi;};
for(int i=0;i<n;i++)if(pred[i].size()>1||succ[i].size()>1)return false;
for(int i=0;i<n;i++)if(pred[i].empty()){
int k=blocks.size();
for(int u=i;;u=succ[u][0]){
Block b{Ov[u],PIv[u],total,1};
sequence[total++]=u;
while((int)blocks.size()>k&&lessCost(b,blocks.back())){
auto a=blocks.back();blocks.pop_back();
b.o+=a.o;b.pi+=a.pi;b.start=a.start;b.len+=a.len;
}
blocks.push_back(b);
if(succ[u].empty())break;
}
}
stable_sort(blocks.begin(),blocks.end(),lessCost);
total=0;
for(auto b:blocks)for(int k=0;k<b.len;k++)out[++total]=sequence[b.start+k];
return total==n;
}
static bool assignment(int*out,double riskPrice,double deadline){
static double am[MAXN][MAXN];
for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
SR w=W[i*ST+j];
bool allowed=i!=j;
if(i==n)allowed=allowed&&lo[j]==1;
else if(j==n)allowed=hi[i]==n;
else allowed=allowed&&!reach[j][i]&&hi[i]+1>=lo[j]&&lo[i]<hi[j]&&
(!reach[i][j]||!(reach[i]&anc[j]).any());
am[i][j]=allowed?riskPrice*w.r-w.s:1e9;
}
int root=n+1,owner[MAXN],prev[MAXN],next[MAXN],component[MAXN];
double u[MAXN]={},v[MAXN]={},d[MAXN];
fill(owner,owner+MAXN,-1);
for(int i=0;i<=n;i++){
if(!(i&15)&&now()>deadline)return false;
bool visited[MAXN]={};
fill(d,d+MAXN,1e20);
owner[root]=i;
int j=root;
do{
visited[j]=true;
int a=owner[j],b=-1;
double dx=1e30;
for(int t=0;t<=n;t++)if(!visited[t]){
double f=am[a][t]-u[a]-v[t];
if(f<d[t]){d[t]=f;prev[t]=j;}
if(d[t]<dx||(d[t]==dx&&owner[t]<0)){dx=d[t];b=t;}
}
for(int t=0;t<=root;t++){
if(visited[t]){u[owner[t]]+=dx;v[t]-=dx;}
else d[t]-=dx;
}
j=b;
}while(owner[j]!=-1);
while(j!=root){int k=prev[j];owner[j]=owner[k];j=k;}
}
for(int j=0;j<=n;j++)next[owner[j]]=j;
for(;;){
if(now()>deadline)return false;
int count=0;
fill(component,component+MAXN,-1);
for(int i=0;i<=n;i++)if(component[i]<0){
for(int j=i;component[j]<0;j=next[j])component[j]=count;
count++;
}
if(count==1)break;
double best=1e30;int a=-1,b=-1;
for(int i=0;i<=n;i++)for(int j=0;j<i;j++)if(component[i]!=component[j]){
double f=am[i][next[j]]+am[j][next[i]]-am[i][next[i]]-am[j][next[j]];
if(f<best){best=f;a=i;b=j;}
}
swap(next[a],next[b]);
}
int curr=n;
for(int k=1;k<=n;k++)out[k]=curr=next[curr];
return true;
}
int main(int argc,char**argv){
double T_START=now();
double TL=4.75;if(getenv("TL"))TL=atof(getenv("TL"));double TLtot=TL,LKF=0.10;if(getenv("LKF"))LKF=atof(getenv("LKF"));
double T0m=1.0,T1m=1.0;
int Dshort=12;
int pNb=25;
int pSw=15;
int pRv=10;
int pLong=15;
int KN=8;
int pHB=70;
int pHS=12;
const bool xfix=true;
int lenMax=30;
if(getenv("SEED")){rs^=(ull)atoll(getenv("SEED"))*0x2545F4914F6CDD1DULL;for(int i=0;i<10;i++)rnd();}
{
size_t cap=1<<22;ibuf=(char*)malloc(cap);ilen=0;
while(true){size_t g=fread(ibuf+ilen,1,cap-ilen,stdin);ilen+=g;if(ilen<cap)break;cap*=2;ibuf=(char*)realloc(ibuf,cap);}
}
n=(int)readInt();L0=readInt();B=readInt();
Qsum=0;
for(int i=0;i<n;i++){Qsum+=readReal();Ov[i]=readInt();PIv[i]=readInt();POUTv[i]=readInt();}
for(int i=0;i<n;i++)for(int j=0;j<n;j++)W[i*ST+j].s=(float)readReal();
for(int i=0;i<n;i++)for(int j=0;j<n;j++)W[i*ST+j].r=(float)readReal();
int m=(int)readInt();
vector<vector<int>>rs0(n),rp0(n);
for(int e=0;e<m;e++){int u=(int)readInt()-1,v=(int)readInt()-1;rs0[u].push_back(v);rp0[v].push_back(u);}
for(int i=0;i<n;i++){lo[i]=(int)readInt();hi[i]=(int)readInt();}
int fullW=0;for(int i=0;i<n;i++)if(lo[i]<=1&&hi[i]>=n)fullW++;
ll smithC=0;{vector<int>id(n);for(int i=0;i<n;i++)id[i]=i;stable_sort(id.begin(),id.end(),[](int i,int j){return Ov[i]*PIv[j]<Ov[j]*PIv[i];});
ll ctx=L0;for(int i:id){smithC+=PIv[i]*ctx+POUTv[i]*Ov[i];ctx+=Ov[i];}}
bool looseF=n>=350&&fullW*10>=6*n&&m<=2*n&&(double)smithC<=0.75*(double)B;
if(looseF){double a1=0,b1=0,a2=0,b2=0,ab=0;int c=0;for(int i=0;i<n;i++)for(int k=1;k<=8;k++){int j=(i+k*37)%n;if(j==i)continue;double s=W[i*ST+j].s,r=W[i*ST+j].r;a1+=s;b1+=r;a2+=s*s;b2+=r*r;ab+=s*r;c++;}
double vs=a2/c-(a1/c)*(a1/c),vr=b2/c-(b1/c)*(b1/c),cv=ab/c-(a1/c)*(b1/c);if(vs>0&&vr>0&&cv/sqrt(vs*vr)>0.15)looseF=false;}
double lamL=looseF?log(1.5):0.0,lamP=0.4,lamE=0.8;
int midF=0;{int fu=0,nw=0;double ws=0;for(int i=0;i<n;i++){if(lo[i]<=1&&hi[i]>=n)fu++;else{nw++;ws+=hi[i]-lo[i]+1;}}
vector<int>ord(n);for(int i=0;i<n;i++)ord[i]=i;sort(ord.begin(),ord.end(),[](int i,int j){return Ov[i]*PIv[j]<Ov[j]*PIv[i];});
ll Tk=L0,c=0;for(int i:ord){c+=PIv[i]*Tk+POUTv[i]*Ov[i];Tk+=Ov[i];}
double ff=(double)fu/n,nwm=nw?ws/nw/n:0,mr=(double)m/n,sb=(double)c/(double)B;
midF=n>=150&&ff>=.12&&ff<.6&&nwm>=.03&&nwm<=.25&&mr>=.5&&((1)||(mr<=4.&&(ff>=.375||sb<.87)));
}
if(n==1){printf("1\n");return 0;}
const bool lkOn=n>=200&&LKF>0;if(lkOn)TL=TLtot*(1.0-LKF);
vector<int>topo;{vector<int>deg(n);for(int i=0;i<n;i++)deg[i]=rp0[i].size();for(int i=0;i<n;i++)if(!deg[i])topo.push_back(i);
for(size_t h=0;h<topo.size();h++)for(int v:rs0[topo[h]])if(--deg[v]==0)topo.push_back(v);}
for(int t=n-1;t>=0;t--){int u=topo[t];for(int v:rs0[u]){reach[u]|=reach[v];reach[u][v]=1;}}
for(int t=0;t<n;t++){int v=topo[t];for(int u:rp0[v]){anc[v]|=anc[u];anc[v][u]=1;}}
for(int u=0;u<n;u++){bitset<MAXN>ds;for(int v:rs0[u])ds[v]=1;
for(int v:rs0[u])if(!(ds&anc[v]).any()){succ[u].push_back(v);pred[v].push_back(u);}}
for(int t=0;t<n;t++){int v=topo[t];lo[v]=max(lo[v],(int)anc[v].count()+1);for(int u:rp0[v])lo[v]=max(lo[v],lo[u]+1);}
for(int t=n-1;t>=0;t--){int u=topo[t];hi[u]=min(hi[u],n-(int)reach[u].count());for(int v:rs0[u])hi[u]=min(hi[u],hi[v]-1);}
{for(int i=0;i<MAXN*KSL;i++){sPP[i]=16384;pPP[i]=-16384;}
int mxd=0;for(int u=0;u<n;u++)mxd=max(mxd,(int)max(succ[u].size(),pred[u].size()));
kSl=mxd<=8?8:16;
vector<vector<int>>rf(n);
for(int u=0;u<n;u++){
if((int)succ[u].size()>KSL||(int)pred[u].size()>KSL)anyOvf=true;
for(int k=0;k<(int)succ[u].size()&&k<kSl;k++)rf[succ[u][k]].push_back(u*kSl+k);
for(int k=0;k<(int)pred[u].size()&&k<kSl;k++)rf[pred[u][k]].push_back(MAXN*KSL+u*kSl+k);}
refOff[0]=0;for(int v=0;v<n;v++){for(int x:rf[v])refIdx.push_back(x);refOff[v+1]=(int)refIdx.size();}
for(int v=n;v<MAXN+1;v++)refOff[v+1]=refOff[v];}
{
vector<int>deg(n);vector<char>done(n,0);for(int i=0;i<n;i++)deg[i]=pred[i].size();
for(int k=1;k<=n;k++){
int best=-1;
for(int i=0;i<n;i++)if(!done[i]&&deg[i]==0&&lo[i]<=k){
if(best<0){best=i;continue;}
if(hi[i]!=hi[best]){if(hi[i]<hi[best])best=i;continue;}
if(Ov[i]*PIv[best]<Ov[best]*PIv[i])best=i;
}
if(best<0){for(int i=0;i<n;i++)if(!done[i]&&deg[i]==0){if(best<0||hi[i]<hi[best])best=i;}}
done[best]=1;p[k]=best;for(int v:succ[best])deg[v]--;
}
}
for(int j=0;j<=n;j++){W[n*ST+j].s=W[n*ST+j].r=0;W[j*ST+n].s=W[j*ST+n].r=0;}
for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)WT[j*ST+i]=W[i*ST+j];
Ov[n]=0;PIv[n]=0;lo[n]=0;hi[n]=n+1;
for(int i=0;i<MAXN+2+2*PADV;i++)pl_[i]=n;
for(int i=0;i<MAXN+2+2*PADV;i++)if(i<PADV+1||i>PADV+n)p_[i]=n;
rebuildAll();
for(int i=0;i<256;i++){int h=-1;for(int j=0;j<8;j++)if(i>>j&1)h=j;aboveTop[i]=(unsigned char)(h<0?0xff:0xff&~((2<<h)-1));}
for(int i=0;i<2048;i++)exptab[i]=(float)exp(-(i+0.5)/128.0);
for(int i=0;i<65536;i++)logtab[i]=(float)log((i+0.5)/65536.0);
double qg0=Qsum+60.0*(n-1);
KN=min(KN,n-1);
vector<int>nbS(n*max(KN,1)),nbP(n*max(KN,1));
{
vector<pair<float,int>>tmp;
for(int i=0;i<n;i++){
tmp.clear();for(int j=0;j<n;j++)if(j!=i&&!reach[j][i])tmp.push_back({-(float)(W[i*ST+j].s/qg0-0.002*W[i*ST+j].r),j});
sort(tmp.begin(),tmp.end());for(int k=0;k<KN;k++)nbS[i*KN+k]=k<(int)tmp.size()?tmp[k].second:-1;
tmp.clear();for(int j=0;j<n;j++)if(j!=i&&!reach[i][j])tmp.push_back({-(float)(W[j*ST+i].s/qg0-0.002*W[j*ST+i].r),j});
sort(tmp.begin(),tmp.end());for(int k=0;k<KN;k++)nbP[i*KN+k]=k<(int)tmp.size()?tmp[k].second:-1;
}
}
static int bestP[MAXN+2];double bestF=-1e300;bool haveBest=false;
auto consider=[&](){
if(curC>B)return;
double f=scoreOf(curG,curE,curC);
if(f>bestF){bestF=f;haveBest=true;memcpy(bestP,p,sizeof(int)*(n+2));}
};
consider();
{
int proposal[MAXN+2];
auto tryOrder=[&](){
double f;ll c;
if(!evaluateOrder(proposal,f,c))return;
if((c<=B&&f>bestF)||(curC>B&&c<curC)){
copy(proposal+1,proposal+n+1,p+1);
rebuildAll();consider();
}
};
if(curC>B){
copy(p+1,p+n+1,proposal+1);
stable_sort(proposal+1,proposal+n+1,[](int i,int j){
return Ov[i]*PIv[j]<Ov[j]*PIv[i];
});
tryOrder();
if(curC>B&&deadlineOrder(proposal,false))tryOrder();
if(curC>B&&deadlineOrder(proposal,true))tryOrder();
}
if(mergeChains(proposal))tryOrder();
double bound=Qsum;
for(int i=0;i<n;i++){
double mx=0;for(int j=0;j<n;j++)mx=max(mx,(double)W[i*ST+j].s);
bound+=mx;
}
double stop=now()+min(0.06,0.035*TL);
if(curC<=B&&assignment(proposal,0.002*bound,stop))tryOrder();
}
const double invB0=1.0/(double)B;double invB=invB0,mu=1.0;
double muR=0.002,zLo=3.0,zHi=10.0,muMax=1e4;
ll Bw=B;double wallW=50.0;
double base=0;double sdK=0.75;double gFloor=0.5;
int p0Len=n-1;int p0Lev=1;while((4<<(p0Lev-1))<p0Len)p0Lev++;int revMax=8;
{double sS=0,sR=0;int cnt=0;for(int t=0;t<2000;t++){int a=rnk(n),b=rnk(n);if(a==b)continue;sS+=W[a*ST+b].s;sR+=W[a*ST+b].r;cnt++;}
double mS=sS/max(cnt,1),mR=sR/max(cnt,1);double vS=0,vR=0,qS=0,qR=0;
for(int t=0;t<2000;t++){int a=rnk(n),b=rnk(n);if(a==b)continue;vS+=fabs(W[a*ST+b].s-mS);vR+=fabs(W[a*ST+b].r-mR);qS+=(W[a*ST+b].s-mS)*(W[a*ST+b].s-mS);qR+=(W[a*ST+b].r-mR)*(W[a*ST+b].r-mR);}
vS/=max(cnt,1);vR/=max(cnt,1);
qS=sdK*sqrt(qS/max(cnt,1));qR=sdK*sqrt(qR/max(cnt,1));if(vS<qS)vS=qS;if(vR<qR)vR=qR;
double ub=0;for(int i=0;i<n;i++){float mx=0;const SR*w=W+i*ST;for(int j=0;j<n;j++)if(w[j].s>mx)mx=w[j].s;ub+=mx;}
double den=Qsum+curG,denF=gFloor*(Qsum+ub);if(den<denF)den=denF;
base=vS/(den+1e-9)+0.002*vR;}
if(base<1e-7)base=1e-7;
bool sparseS=false;{long long z=0;for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j&&W[i*ST+j].s==0.0f)z++;sparseS=z*2>(long long)n*(n-1)&&!midF;}
bool tl6=true;if(sparseS&&tl6){base*=1.25;lenMax=32;pHB=66;if(looseF)lamL=log(1.40825);}
double t0Big=0.6;
double T0=base*0.5*T0m*(n>=200?t0Big:1.0),T1=base*0.016*T1m;
double T=T0,invTc=1.0/T0;double invQG=1.0/(Qsum+curG+1e-6);
int fastN=100;
bool fast=n>=fastN&&Qsum+curG>8000.0;double invV=0;
constexpr bool hard=true,swLin=true;const bool hasPrec=m>0;
__builtin_cpu_init();
bool relabel=true;
int simdMin=3;
bool simd=__builtin_cpu_supports("avx2");
bool phase0=hard&&curC>B;double gm=phase0?0.0:1.0;
double P0_START=now();ll minC=curC;static int minCP[MAXN+2];memcpy(minCP,p,sizeof(int)*(n+2));
double Tc0=0.5/((double)n*n),cyc=n>=200?0.25:0.08;
static int gn[MAXN+1],cand[MAXN+1];static float gw[MAXN+1],ema[MAXN+1];bool glueOn=false;float GB=0;static unsigned short thC[MAXN*MAXN];int thN=0,thL=-1;bool thOn=false;double thB=0;
double maxSabs=0,maxRabs=0;for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){maxSabs=max(maxSabs,fabs((double)W[i*ST+j].s));maxRabs=max(maxRabs,fabs((double)W[i*ST+j].r));}
auto rebuildV=[&](){
invV=invQG;
float iv=(float)invV,rm=0.002f;if(phase0){iv=0;rm=0;}
if(relabel){for(int x=1;x<=n;x++){lab[p[x]]=x-1;labInv[x-1]=p[x];}}else for(int i=0;i<n;i++)lab[i]=labInv[i]=i;
lab[n]=labInv[n]=n;
for(int x=0;x<=n+1;x++)pl[x]=lab[p[x]];
for(int i=0;i<=n;i++){const SR*w=W+labInv[i]*ST,*wt=WT+labInv[i]*ST;float*v=V+i*ST,*vt=VT+i*ST;for(int j=0;j<=n;j++){int c=labInv[j];v[j]=w[c].s*iv-rm*w[c].r;vt[j]=wt[c].s*iv-rm*wt[c].r;}}
if(glueOn)for(int u=0;u<n;u++)if(gn[u]>=0){float b=GB*gw[u];V[lab[u]*ST+lab[gn[u]]]+=b;VT[lab[gn[u]]*ST+lab[u]]+=b;}
if(thOn)for(int u=0;u<n;u++)for(int v=0;v<n;v++){unsigned c=thC[u*MAXN+v];if(c&&c*20>=(unsigned)thN){float b=(float)(thB*c/thN);V[lab[u]*ST+lab[v]]+=b;VT[lab[v]*ST+lab[u]]+=b;}}
for(int x=0;x<=n;x++)eV[x]=V[pl[x]*ST+pl[x+1]];
vMaxAbs=(float)(maxSabs*fabs((double)iv)+(double)rm*maxRabs+(glueOn?(double)GB:0.0)+(thOn?thB:0.0))*1.001f+1e-30f;
};
{rebuildV();for(int x=0;x<=n+1;x++){POd[x]=(double)PO[x];PPd[x]=(double)PP[x];POf[x]=(float)PO[x];PPf[x]=(float)PP[x];}}
int lastReb=0;
int restricted=0,pinned=0,dependencies=0;
for(int i=0;i<n;i++){
restricted+=hi[i]-lo[i]+1<.70*n;
pinned+=hi[i]-lo[i]<=3;
dependencies+=int(succ[i].size());
}
bool openRoute=restricted*12<=n&&pinned*100<=n&&dependencies*4<3*n;
bool mixed=restricted*2<=n&&dependencies*2<3*n&&pinned*25<=n;
const bool scanDef=(true)&&(openRoute||mixed)&&n>=200&&!midF;
int tries=(n<75?0:openRoute?24:mixed?(scanDef?5:9):0);
int tryMax=(openRoute?min(64,n/6):16);
int tryFreq=(openRoute?81:56);if(sparseS&&tl6)tryFreq=min(100,(int)lround(tryFreq*0.946772));
double weight=(openRoute?.46:.33);if(sparseS&&tl6)weight*=1.29255;
auto startAt=[&](int length){return 1+(int)rnk(n-length+1);};
auto pickCut=[&](int&aR,int&lenR){
if(phase0||tries<=0||(int)rnk(100)>=tryFreq)return;
auto val=[&](int x,int y){return V[pl[x-1]*ST+pl[y]]-weight*(eV[x-1]+eV[y-1]);};
int a=aR,len=lenR;
double h=val(a,a+len);
const int limit=min(tryMax,n-1);
ull s=rs;
if(openRoute){
for(int t=0;t<tries;t++){
s^=s<<7;s^=s>>9;const ull code=s;
const int l=1+((unsigned(code)*ull(limit))>>32);
const int x=1+(((code>>32&65535)*(n-l+1))>>16),y=x+l;
const double z=val(x,y);
const int bm=-(int)(z>h);h=_mm_cvtsd_f64(_mm_max_sd(_mm_set_sd(h),_mm_set_sd(z)));a=(x&bm)|(a&~bm);len=(l&bm)|(len&~bm);
}}else{
for(int t=0;t<tries;t++){
s^=s<<7;s^=s>>9;const ull code=s;
const int l=1+((unsigned(code)*ull(limit))>>32);
const int x=1+(((code>>32&65535)*(n-l+1))>>16),y=x+l;
if(!((y<=n&&sl[y]>=l&&sr[x]&&sr[y-1])||(x>1&&sr[x-1]>=l&&sl[x]&&sl[y-1])))continue;
const double z=val(x,y);
const int bm=-(int)(z>h);h=_mm_cvtsd_f64(_mm_max_sd(_mm_set_sd(h),_mm_set_sd(z)));a=(x&bm)|(a&~bm);len=(l&bm)|(len&~bm);
}}
rs=s;aR=a;lenR=len;
};
double rebTh=0.02;
int runsLeft=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;
static int startP[MAXN+2];bool haveStart=false;
if(curC<=B){memcpy(startP,p,sizeof(int)*(n+2));haveStart=true;}
auto syncFast=[&](int i,int k){for(int x=i;x<k;x++)pl[x]=lab[p[x]];for(int x=i-1;x<k;x++)eV[x]=V[pl[x]*ST+pl[x+1]];for(int x=i;x<k;x++){POd[x+1]=(double)PO[x+1];PPd[x+1]=(double)PP[x+1];POf[x+1]=(float)PO[x+1];PPf[x+1]=(float)PP[x+1];}};
int skMin=7;bool useSkip=!scanDef;
int skipRate=26;{int tight=0;for(int i=0;i<n;i++)if(hi[i]-lo[i]<=3)tight++;if(tight*50>=n)skipRate=128;}
static int naR[MAXN+2],naL[MAXN+2],tmpP[MAXN+2];
ll nRebuild=0;ll maxIt=0;if(getenv("MAXIT"))maxIt=atoll(getenv("MAXIT"));
ll lsP[2]={0,0},lsA[2]={0,0},lsP0[2]={0,0},lsA0[2]={0,0},lsPw[2]={0,0},lsAw[2]={0,0};double lsEP[2]={0,0},lsEA[2]={0,0};
int pLq=128;double rhoRef=0.28,rhoPow=4.0,pLmin=0.04,lsDecay=0.8;bool lsAda=true;
const int pLq0=pLq;
ll iters=0,acc=0;int dbgLast=-1;ll dbgAcc=0,dbgIt=0;
double SA_START=now();double SA_DUR=TL-(SA_START-T_START);if(SA_DUR<0.05)SA_DUR=0.05;
SA_DUR/=runsLeft;
static float tmpS[MAXN+2],tmpR[MAXN+2];
int pCy=20;
int tourP=128;
int tourK=scanDef?3:2;bool tourHop=false;
double tEndM=6.0,qFrac=0.1;
int adaN=200;
bool ada=n>=adaN;
int tourN=0;if(n<tourN)tourP=0;
double adA0=0.03,adA1=0.004,adG=0.1,adHi=2.0,adHi1=16.0,adLo=0.1,adLo1=0.5;ll adWin=openRoute||mixed?3072:12288;double qF=0.03,qM=0.2;bool qDone=false;bool fqDone=false;int fqOn=1,fqMu=1;ll adIt=-1,adAcc=0;double Tad=T0;
if(midF){adA0=0.07;pHB=82;pHS=18;{int t=0;for(int i=0;i<n;i++)t+=hi[i]-lo[i]<=3;if(t*20<n)skipRate=0;}}
if(sparseS&&tl6){adA0=0.0436522;adA1=0.00456341;adHi=2.77916;adHi1=25.6;}
const double T0c=T0/(n>=200?t0Big:1.0)*(1.0);
const double cutK=sparseS&&tl6?8.19491:14.0;const int pBlockEnd=100-pSw-pRv-pCy;int pBx=(n<200?10:0);if(pBx>pCy)pBx=pCy;
const double gSamp=sparseS&&tl6?253:200;const float gThr=sparseS&&tl6?(float)0.3505:(float)0.4,gDen=sparseS&&tl6?1.0f-gThr:.6f;int gS=n>=200&&haveStart,lastEma=-1;
double gE2=.1,fU=midF?.06:.13;GB=.3*base;thB=.2*base;bool gp60=true;
if(sparseS)GB=(tl6?0.359994:0.45)*base;if(sparseS&&tl6)fU=0.128558;
for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}

const bool lkIn=n>=200&&getenv("LKIN")&&atoi(getenv("LKIN"))>0;const int lkMask=getenv("LKM")?atoi(getenv("LKM")):1023;const double lkEl=getenv("LKEL")?atof(getenv("LKEL")):0.5;const int lkDA=getenv("LKDA")?atoi(getenv("LKDA")):5;
double elG=0;static int tb2[MAXN];int st2=0;ll lkCh=0,lkChA=0;ll lkDh[8]={0},lkPos[2]={0},lkNeg[2]={0};
auto vA=[&](int u,int v)->double{return (double)V[lab[u]*ST+lab[v]];};
auto evA=[&](int a,int len,int q,double&dF,ll&dC)->bool{
int e=a+len-1;if((q>=a-1&&q<=e)||q<0||q>n||q>e+64||q<a-65)return false;
int f=p[a],l=p[e],pv=p[a-1],nx=p[e+1],x=p[q],y=p[q+1];
ll Os=PO[e+1]-PO[a],Ps=PP[e+1]-PP[a];
if(q>e){ll Ob=PO[q+1]-PO[e+1],Pb=PP[q+1]-PP[e+1];dC=Ob*Ps-Os*Pb;
int sh=q-e;for(int t=a;t<=e;t++)if(t+sh>hi[p[t]])return false;
for(int t=e+1;t<=q;t++)if(t-len<lo[p[t]])return false;
for(int t=a;t<=e;t++)for(int s:succ[p[t]]){int ps=pos[s];if(ps>e&&ps<=q)return false;}}
else{ll Ob=PO[a]-PO[q+1],Pb=PP[a]-PP[q+1];dC=Os*Pb-Ob*Ps;
int sh=a-q-1;for(int t=a;t<=e;t++)if(t-sh<lo[p[t]])return false;
for(int t=q+1;t<a;t++)if(t+len>hi[p[t]])return false;
for(int t=a;t<=e;t++)for(int s:pred[p[t]]){int ps=pos[s];if(ps>q&&ps<a)return false;}}
if(curC<=Bw&&curC+dC>Bw)return false;
dF=vA(pv,nx)+vA(x,f)+vA(l,y)-vA(pv,f)-vA(l,nx)-vA(x,y)-(double)dC*invB;
return true;};
auto apA=[&](int a,int len,int q){
int e=a+len-1,i,k;int f=p[a],l=p[e],pv=p[a-1],nx=p[e+1],x=p[q],y=p[q+1];
SR o1=W[pv*ST+f],o2=W[l*ST+nx],o3=W[x*ST+y],n1=W[pv*ST+nx],n2=W[x*ST+f],n3=W[l*ST+y];
curG+=(double)n1.s+n2.s+n3.s-o1.s-o2.s-o3.s;curE+=(double)n1.r+n2.r+n3.r-o1.r-o2.r-o3.r;
ll Os=PO[e+1]-PO[a],Ps=PP[e+1]-PP[a];
if(q>e){ll Ob=PO[q+1]-PO[e+1],Pb=PP[q+1]-PP[e+1];curC+=Ob*Ps-Os*Pb;rotate(p+a,p+e+1,p+q+1);i=a;k=q;}
else{ll Ob=PO[a]-PO[q+1],Pb=PP[a]-PP[q+1];curC+=Os*Pb-Ob*Ps;rotate(p+q+1,p+a,p+e+1);i=q+1;k=e;}
for(int t=i;t<=k;t++){int u=p[t];pos[u]=t;PO[t+1]=PO[t]+Ov[u];PP[t+1]=PP[t]+PIv[u];}};
auto unA=[&](int a,int len,int q){int e=a+len-1;if(q>e)apA(q-len+1,len,a-1);else apA(q+1,len,e);};
auto lkMove=[&](){
lkCh++;
int a=1+(int)rnk(n);{int a2=1+(int)rnk(n);if(eV[a2-1]+eV[a2]<eV[a-1]+eV[a])a=a2;}
st2++;int sp2=0;int sA[8],sL[8],sQ[8];double g=0,gb=-1e300;int kb=0;int lo_=n+1,hi_=0;
int ed[3];
for(int d=0;d<lkDA;d++){
double bg=-1e300;int ba=0,bl=0,bq=-1;
auto seg=[&](int s0,int len){if(s0<1||s0+len-1>n)return;for(int u=s0;u<s0+len;u++)if(tb2[p[u]]==st2)return;
int f=p[s0],l=p[s0+len-1];
for(int k=0;k<2*KN;k++){int u=k<KN?nbP[f*KN+k]:nbS[l*KN+k-KN];if(u<0)continue;int q=k<KN?pos[u]:pos[u]-1;double dF;ll dC;
if(!evA(s0,len,q,dF,dC))continue;if(dF>bg){bg=dF;ba=s0;bl=len;bq=q;}}};
if(d==0){for(int len=1;len<=3;len++){seg(a,len);if(len>1)seg(a-len+1,len);}}
else for(int t=0;t<3;t++){int x=ed[t];for(int len=1;len<=3;len++){seg(x+1,len);seg(x-len+1,len);}}
if(bq<0)break;
int e=ba+bl-1;
if(bq>e){ed[0]=ba-1;ed[1]=bq-bl;ed[2]=bq;lo_=min(lo_,ba);hi_=max(hi_,bq);}else{ed[0]=bq;ed[1]=bq+bl;ed[2]=e;lo_=min(lo_,bq+1);hi_=max(hi_,e);}
apA(ba,bl,bq);sA[sp2]=ba;sL[sp2]=bl;sQ[sp2]=bq;sp2++;
int ns=bq>e?bq-bl+1:bq+1;for(int u=ns;u<ns+bl;u++)tb2[p[u]]=st2;
g+=bg;if(g>gb){gb=g;kb=sp2;}
}
for(int k=sp2-1;k>=kb;k--)unA(sA[k],sL[k],sQ[k]);
bool ok=kb>0&&(gb>0||gb>T*(double)logtab[rnd()&0xffff]);
if(!ok){for(int k=kb-1;k>=0;k--)unA(sA[k],sL[k],sQ[k]);return;}
lkChA++;acc++;lkDh[min(kb,7)]++;if(gb>0)lkPos[elG<0.75?0:1]++;else lkNeg[elG<0.75?0:1]++;
int i=max(1,lo_-1),k=min(n,hi_+1);
for(int x=i;x<=k;x++){int v=p[x];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;}
syncFast(i,k+1);
for(int x=i-1;x<=k;x++){SR w=W[p[x]*ST+p[x+1]];eS[x]=w.s;eR[x]=w.r;}
if(curC<=B){double f=scoreOf(curG,curE,curC);if(f>bestF){bestF=f;haveBest=true;memcpy(bestP,p,sizeof(int)*(n+2));}}
};
while(true){
if(phase0){
if(curC<minC){minC=curC;memcpy(minCP,p,sizeof(int)*(n+2));}
if(curC<=B){
phase0=false;gm=1.0;SA_START=now();SA_DUR=TL-(SA_START-T_START);if(SA_DUR<0.02)SA_DUR=0.02;
invQG=1.0/(Qsum+curG+1e-6);rebuildV();consider();T=T0;invTc=1.0/T;adIt=-1;
memcpy(startP,p,sizeof(int)*(n+2));haveStart=true;SA_DUR/=runsLeft;lastReb=0;if(xfix&&n>=200)gS=1;
}else if((iters&255)==0){
double t=now();if(t-T_START>TL)break;
double ph=fmod(t-P0_START,cyc)/cyc;T=Tc0*pow(1e-4,ph);invTc=1.0/T;
iters++;goto body;
}else{iters++;goto body;}
}
if((iters&255)==0){
double tnow=now();
double el=maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR;
elG=el;
if(el>=1.0){
runsLeft--;if(runsLeft<=0||maxIt>0)break;
if(!haveStart)break;
memcpy(p,startP,sizeof(int)*(n+2));rebuildAll();invQG=1.0/(Qsum+curG+1e-6);
fast=n>=fastN&&Qsum+curG>8000.0;{rebuildV();for(int x=0;x<=n+1;x++){POd[x]=(double)PO[x];PPd[x]=(double)PP[x];POf[x]=(float)PO[x];PPf[x]=(float)PP[x];}}
SA_START=tnow;SA_DUR=(TL-(SA_START-T_START))/runsLeft;if(SA_DUR<0.01)break;el=0;lastReb=0;adIt=-1;qDone=false;fqDone=false;pLq=pLq0;for(int t=0;t<2;t++)lsEP[t]=lsEA[t]=0;
}
if(gS&&(int)(el*gSamp)!=lastEma){lastEma=(int)(el*gSamp);
for(int x=1;x<n;x++){int u=p[x],v=p[x+1];if(cand[u]==v)ema[u]=ema[u]*.9f+.1f;else{ema[u]*=.9f;if(ema[u]<.15f){cand[u]=v;ema[u]=.1f;}}}
ema[p[n]]*=.9f;}
if(gS&&el>=gE2&&el<1.0-fU){
if(fast){
for(int u=0;u<n;u++){gn[u]=-1;if(cand[u]>=0&&ema[u]>=gThr){gn[u]=cand[u];gw[u]=(ema[u]-gThr)/gDen*.999f+.001f;}}
glueOn=true;rebuildV();gE2+=.05;
}else if(xfix)gE2+=.05;else gS=0;
}
if(glueOn&&el>1.0-fU){glueOn=false;rebuildV();}
if(looseF&&gp60){if(el>=.05&&el<.35&&(int)(el*200)!=thL){thL=(int)(el*200);thN++;for(int x=1;x<n;x++)thC[p[x]*MAXN+p[x+1]]++;}if(!thOn&&el>=.35&&el<.87&&thN){thOn=true;rebuildV();}if(thOn&&el>=.87){thOn=false;rebuildV();}}
if(!ada){
if(fqOn&&!fqDone&&el>1.0-qFrac){fqDone=true;if(curC>B&&haveBest){memcpy(p,bestP,sizeof(int)*(n+2));rebuildAll();invQG=1.0/(Qsum+curG+1e-6);rebuildV();for(int x=0;x<=n+1;x++){POd[x]=(double)PO[x];PPd[x]=(double)PP[x];POf[x]=(float)PO[x];PPf[x]=(float)PP[x];}}}
if(qFrac>0){double Te=T1*tEndM;T=el<1.0-qFrac?T0*pow(Te/T0,el/(1.0-qFrac)):Te*pow(T1/Te,(el-(1.0-qFrac))/qFrac);}
else T=T0*pow(T1/T0,el);
}else{
if(adIt<0||iters<adIt){adIt=iters;adAcc=acc;Tad=T0c;}
else if(iters-adIt>=adWin){
double rate=(double)(acc-adAcc)/(double)(iters-adIt);if(rate<1e-5)rate=1e-5;
double tgt=adA0*pow(adA1/adA0,el);
double st=adG*log(tgt/rate);if(st>0.1)st=0.1;if(st<-0.1)st=-0.1;
Tad*=exp(st);adIt=iters;adAcc=acc;
}
double thi=T0c*adHi*pow(T1*adHi1/(T0c*adHi),el),tlo=T0c*adLo*pow(T1*adLo1/(T0c*adLo),el);
if(Tad>thi)Tad=thi;if(Tad<tlo)Tad=tlo;
T=Tad;
if(qF>0&&el>1.0-qF){
if(!qDone){qDone=true;if(haveBest){memcpy(p,bestP,sizeof(int)*(n+2));rebuildAll();invQG=1.0/(Qsum+curG+1e-6);rebuildV();for(int x=0;x<=n+1;x++){POd[x]=(double)PO[x];PPd[x]=(double)PP[x];POf[x]=(float)PO[x];PPf[x]=(float)PP[x];}}}
T=Tad*qM;
}
}
if(muR>0&&hard){
if(fqDone&&fqMu)mu=1.0;else{double z=(double)(B-curC)*invB0*mu/T;
if(z<zLo){mu*=1.0+muR;if(mu>muMax)mu=muMax;}else if(z>zHi&&mu>1.0){mu/=1.0+muR;if(mu<1.0)mu=1.0;}}
invB=invB0*mu*(lamL>0&&mu<=1.0&&el<lamE?exp(el<lamP?lamL:lamL*(lamE-el)/(lamE-lamP)):1.0);
if(wallW>0){double ex=wallW*T/mu;if(ex>0.05)ex=0.05;ll w=B+(ll)(ex*(double)B);if((ada&&qDone)||fqDone)w=B;if(w<curC)w=curC;Bw=w;}}
if(lsAda&&lenMax>3&&(iters&16383)==0){
for(int t=0;t<2;t++){lsEP[t]=lsEP[t]*lsDecay+(double)(lsP[t]-lsPw[t]);lsEA[t]=lsEA[t]*lsDecay+(double)(lsA[t]-lsAw[t]);lsPw[t]=lsP[t];lsAw[t]=lsA[t];}
if(lsEP[0]>2000&&lsEP[1]>200){
double rho=((lsEA[1]+1.0)/lsEP[1])/((lsEA[0]+1.0)/lsEP[0]);
double f=pow(rho/rhoRef,rhoPow);if(f>1.0)f=1.0;if(f<pLmin)f=pLmin;
pLq=(int)(pLq0*f+0.5);if(pLq<1)pLq=1;
}
}
invQG=1.0/(Qsum+curG+1e-6);
{bool nf=n>=fastN&&Qsum+curG>(fast?6000.0:8000.0);
if(nf&&!fast){fast=true;rebuildV();for(int x=0;x<=n+1;x++){POd[x]=(double)PO[x];PPd[x]=(double)PP[x];POf[x]=(float)PO[x];PPf[x]=(float)PP[x];}}
else if(!nf){fast=false;if(glueOn){glueOn=false;rebuildV();}}}
if((fabs(invQG/invV-1.0)>rebTh||(int)(el*20)!=lastReb)){lastReb=(int)(el*20);rebuildV();nRebuild++;}
invTc=1.0/T;
}
iters++;
body:;
if(lkIn&&!phase0&&fast&&elG>=lkEl&&(iters&lkMask)==0){lkMove();continue;}
ull r=rnd();
int typ=(int)((r&0xffff)*100>>16);r>>=16;
const unsigned thrI=(unsigned)(r&0xffff);r>>=16;
int typ2=(int)rnk(100);
__builtin_prefetch(logtab+(typ2>=pHB+pHS?thrI:0));
int lenSel=1+(int)(r&3);if(lenSel==4)lenSel=1;
{ull s2=rs;s2^=s2<<7;s2^=s2>>9;const bool tk=lenMax>3&&(int)(r>>23&511)<pLq;const ull msk=-(ull)tk;rs=(s2&msk)|(rs&~msk);const int l2=1+(int)(((s2&0xffffffffULL)*(unsigned)lenMax)>>32);const int lm=-(int)tk;lenSel=(l2&lm)|(lenSel&~lm);}
if(phase0&&p0Len>3&&(r>>2&3)==0){int L=4<<rnk(p0Lev);if(L>p0Len)L=p0Len;lenSel=1+rnk(L);}
if(lenSel>n-1)lenSel=1;
if(typ2<pHB&&lenSel==1&&useSkip&&(int)(r>>8&127)<skipRate){
int a=startAt(1);
if(tourHop&&(int)(r>>16&127)<tourP){int a2=startAt(1);if(eV[a2-1]+eV[a2]<eV[a-1]+eV[a])a=a2;}
int x=p[a];
precBounds(a,1);int succMin=precOut[0],predMax=precOut[1];
double ox=(double)Ov[x]*invB,px=(double)PIv[x]*invB;
bool overNow=curC>Bw;double slackB=(double)(Bw-curC)*invB;
const float*rowT=VT+lab[x]*ST,*row=V+lab[x]*ST;
int nc=0;double cut=-cutK*T;
{
const int qmax=min(min(n,succMin-1),hi[x]);
int h=a,prevH=p[a-1],nsk=0;double Ls=0,Eq=(double)eV[a-1]+eV[a],jump=0,skO=0,skP=0,skE=0;
const double bo=POd[a+1],bp=PPd[a+1],kk=bo*px-bp*ox;
int q=a+1;
if(simd&&qmax-q>=skMin){
const double K=(double)V[lab[p[a-1]]*ST+lab[p[a+1]]]-eV[a-1]-eV[a];
const int qb=filtInsR(q,qmax,1,rowT,row,K+kk,px,ox,overNow?1e300:slackB+kk,cut,nc);
if(qb>q){memcpy(naR+q-1,p+q,sizeof(int)*(qb-q));h=qb-1;prevH=p[qb-1];Ls=K-(double)eV[qb-1];Eq=0;}
q=qb;
}
for(;q<=qmax;q++){
if(simd&&nsk==0&&qmax-q>=skMin&&prevH==p[q-1]&&sl[q]>=1){
const double K=Ls-Eq+(double)eV[q-1];
const int qb=filtInsR(q,qmax,1,rowT,row,K+kk-jump,px,ox,overNow?1e300:slackB+kk-jump,cut,nc);
memcpy(naR+q-1,p+q,sizeof(int)*(qb-q));h=qb-1;prevH=p[qb-1];Ls=K-(double)eV[qb-1];Eq=0;
q=qb;if(q>qmax)break;
}
Eq+=eV[q];int m=p[q];
bool can=lo[m]<=h;
if(can&&nsk){for(int s:pred[m])if(pos[s]>h){can=false;break;}}
if(!can){if(nsk)skE+=eV[q-1];nsk++;skO+=(double)Ov[m];skP+=(double)PIv[m];naR[q]=m;continue;}
if(!nsk){Ls+=(prevH==p[q-1])?(double)eV[q-1]:(double)V[lab[prevH]*ST+lab[m]];prevH=m;}
else{Ls+=(double)V[lab[prevH]*ST+lab[m]]+V[lab[m]*ST+lab[p[h+1]]]+skE;prevH=p[q-1];jump+=((double)Ov[m]*skP-skO*(double)PIv[m])*invB;nsk=0;skO=skP=skE=0;}
naR[h]=m;h=q;
double ct=(POd[h+1]-bo)*px-ox*(PPd[h+1]-bp)+jump;
if(ct>slackB&&!overNow)continue;
double dF=Ls+rowT[lab[prevH]]+row[pl[h+1]]-Eq-ct;
if(dF>cut){cq[nc]=h;cF[nc]=dF;nc++;}
}
}
{
const int qmin=max(max(1,predMax+1),lo[x]);
int h=a,nextH=p[a+1],nsk=0;double Rs=0,Eq=(double)eV[a-1]+eV[a],jump=0,skO=0,skP=0,skE=0;
const double bo=POd[a],bp=PPd[a],kk=bo*px-bp*ox;
int q=a-1;
if(simd&&q-qmin>=skMin){
const double K=(double)V[lab[p[a-1]]*ST+lab[p[a+1]]]-eV[a-1]-eV[a];
const int qb=filtInsL(q-1,qmin-1,1,rowT,row,K+kk,px,ox,overNow?1e300:slackB+kk,cut,nc,1)+1;
if(qb<q){memcpy(naL+qb+2,p+qb+1,sizeof(int)*(q-qb));h=qb+1;nextH=p[qb+1];Rs=K-(double)eV[qb];Eq=0;}
q=qb;
}
for(;q>=qmin;q--){
if(simd&&nsk==0&&q-qmin>=skMin&&nextH==p[q+1]&&sr[q]>=1){
const double K=Rs-Eq+(double)eV[q];
const int qb=filtInsL(q-1,qmin-1,1,rowT,row,K+kk-jump,px,ox,overNow?1e300:slackB+kk-jump,cut,nc,1)+1;
memcpy(naL+qb+2,p+qb+1,sizeof(int)*(q-qb));h=qb+1;nextH=p[qb+1];Rs=K-(double)eV[qb];Eq=0;
q=qb;if(q<qmin)break;
}
Eq+=eV[q-1];int m=p[q];
bool can=hi[m]>=h;
if(can&&nsk){for(int s:succ[m])if(pos[s]<h){can=false;break;}}
if(!can){if(nsk)skE+=eV[q];nsk++;skO+=(double)Ov[m];skP+=(double)PIv[m];naL[q]=m;continue;}
if(!nsk){Rs+=(nextH==p[q+1])?(double)eV[q]:(double)V[lab[m]*ST+lab[nextH]];nextH=m;}
else{Rs+=(double)V[lab[m]*ST+lab[nextH]]+V[lab[p[h-1]]*ST+lab[m]]+skE;nextH=p[q+1];jump+=(skO*(double)PIv[m]-(double)Ov[m]*skP)*invB;nsk=0;skO=skP=skE=0;}
naL[h]=m;h=q;
double ct=ox*(bp-PPd[h])-px*(bo-POd[h])+jump;
if(ct>slackB&&!overNow)continue;
double dF=Rs+row[lab[nextH]]+rowT[pl[h-1]]-Eq-ct;
if(dF>cut){cq[nc]=h;cF[nc]=dF;nc++;}
}
}
if(nc==0)continue;
int ch=sampleHB(nc,invTc,simd);
if(ch<0)continue;
int h=cq[ch];int i,k;
if(h>a){i=a;k=h+1;for(int t=a;t<h;t++)tmpP[t]=naR[t];tmpP[h]=x;}
else{i=h;k=a+1;for(int t=h+1;t<=a;t++)tmpP[t]=naL[t];tmpP[h]=x;}
ll oldCs=0,newCs=0,run=PO[i];
for(int t=i;t<k;t++){oldCs+=PIv[p[t]]*PO[t];newCs+=PIv[tmpP[t]]*run;run+=Ov[tmpP[t]];}
ll dC=newCs-oldCs;
if(hard&&!overNow&&curC+dC>Bw)continue;
acc++;
double oldG=0,oldE=0,newG=0,newE=0;
for(int t=i-1;t<k;t++){oldG+=eS[t];oldE+=eR[t];}
for(int t=i;t<k;t++){int v=tmpP[t];p[t]=v;pl[t]=lab[v];setPos(v,t);sl[t]=t-lo[v];sr[t]=hi[v]-t;PO[t+1]=PO[t]+Ov[v];PP[t+1]=PP[t]+PIv[v];POd[t+1]=(double)PO[t+1];PPd[t+1]=(double)PP[t+1];POf[t+1]=(float)PO[t+1];PPf[t+1]=(float)PP[t+1];}
for(int t=i-1;t<k;t++){int u1=p[t],u2=p[t+1];SR w=W[u1*ST+u2];eS[t]=w.s;eR[t]=w.r;eV[t]=V[lab[u1]*ST+lab[u2]];newG+=w.s;newE+=w.r;}
curG+=newG-oldG;curE+=newE-oldE;curC+=dC;
if(curC<=B){double f=scoreOf(curG,curE,curC);if(f>bestF){bestF=f;haveBest=true;memcpy(bestP,p,sizeof(int)*(n+2));}}
continue;
}
if(fast&&typ2<pHB){
int len=lenSel;
int a=startAt(len);
if((int)(r>>16&127)<tourP){int a2=startAt(len);{const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}
if(tourK>2){a2=startAt(len);const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}}
pickCut(a,len);lsP[len>3]++;
int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
precBounds(a,len);
int mSr=precOut[2],mSl=precOut[3],succMin=precOut[0],predMax=precOut[1],mSrR=precOut[4],mSlR=precOut[5];
double POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a];
double aP=PPS*invB,bO=POS*invB;
double baseV=(double)V[lab[prevN]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1];
bool overNow=curC>Bw;double penCur=penOf(curC);
double slackB=(double)(Bw-curC)*invB;
int nc=0,ncO0=0;double cut=-cutK*T;
for(int ori=0;ori<2;ori++){
int f2=fN,l2=lN;double iV=0,iCt=0;int rSr=mSr,rSl=mSl;
if(ori==1){
ncO0=nc;
if(len==1||len>revMax)break;
bool ok=true;
ok=precOut[6]!=0;
if(!ok)break;
f2=lN;l2=fN;rSr=mSrR;rSl=mSlR;
ll iC=0;
for(int x=a;x<a+len;x++){int u=p[x];iC+=Ov[u]*(PP[x]-PP[a])-PIv[u]*(PO[x]-PO[a]);}
iCt=(double)iC*invB;
for(int x=a;x<a+len-1;x++)iV+=(double)V[lab[p[x+1]]*ST+lab[p[x]]]-eV[x];
if(rSr>=0&&rSl>=0){
double dF=iV+V[lab[prevN]*ST+lab[f2]]+V[lab[l2]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1]-iCt;
if(iCt>slackB&&!overNow)dF=-1e300;
if(dF>cut){cq[nc]=a-1;cF[nc]=dF;nc++;}
}
}
const float*rowT=VT+lab[f2]*ST,*row=V+lab[l2]*ST;
double bV=baseV+iV-iCt;
{int qmax=min(min(n,succMin-1),a+len-1+rSr);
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
else if(simd&&hard&&qstart-qmin>=simdMin){double kk=bo*aP-bp*bO;filtInsL(qstart,qmin,len,rowT,row,bV+kk,aP,bO,overNow?1e300:slackB-iCt+kk,cut,nc,0);}
else for(int q=qstart;q>=qmin;q--){
if(sr[q+1]<len)break;
double ct=(bp-PPd[q+1])*bO-(bo-POd[q+1])*aP;
double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(ct+iCt>slackB&&!overNow)continue;
if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}
}}
}
if(nc==0)continue;
int ch=sampleHB(nc,invTc,simd);
if(ch<0)continue;
int q=cq[ch],ori=ch>=ncO0;
int i,k,s0;
if(q>=a+len){i=a;k=q+1;s0=q+1-len;}else if(q<=a-2){i=q+1;k=a+len;s0=q+1;}else{i=a;k=a+len;s0=a;}
double oldG=0,oldE=0;
for(int x=a;x<a+len-1;x++){oldG+=eS[x];oldE+=eR[x];}
oldG+=(double)eS[a-1]+eS[a+len-1];oldE+=(double)eR[a-1]+eR[a+len-1];
if(q!=a-1){oldG+=eS[q];oldE+=eR[q];}
ll dC=0;
if(ori)for(int x=a;x<a+len;x++){int v=p[x];dC+=Ov[v]*(PP[x]-PP[a])-PIv[v]*(PO[x]-PO[a]);}
{ll POSl=PO[a+len]-PO[a],PPSl=PP[a+len]-PP[a];
if(q>=a+len)dC+=(PO[q+1]-PO[a+len])*PPSl-POSl*(PP[q+1]-PP[a+len]);
else if(q<=a-2)dC+=POSl*(PP[a]-PP[q+1])-(PO[a]-PO[q+1])*PPSl;}
if(hard&&!overNow&&curC+dC>Bw)continue;
acc++;lsA[len>3]++;
if(q>=a+len){rotate(p+a,p+a+len,p+q+1);int cnt=q-a-len;
memmove(eS+a,eS+a+len,sizeof(float)*cnt);memmove(eR+a,eR+a+len,sizeof(float)*cnt);memmove(eV+a,eV+a+len,sizeof(float)*cnt);}
else if(q<=a-2){rotate(p+q+1,p+a,p+a+len);int cnt=a-q-2;
memmove(eS+q+1+len,eS+q+1,sizeof(float)*cnt);memmove(eR+q+1+len,eR+q+1,sizeof(float)*cnt);memmove(eV+q+1+len,eV+q+1,sizeof(float)*cnt);}
if(ori)reverse(p+s0,p+s0+len);
for(int x=i;x<k;x++){int v=p[x];pl[x]=lab[v];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];POd[x+1]=(double)PO[x+1];PPd[x+1]=(double)PP[x+1];POf[x+1]=(float)PO[x+1];PPf[x+1]=(float)PP[x+1];}
double newG=0,newE=0;
auto setE=[&](int x){int u1=p[x],u2=p[x+1];SR w=W[u1*ST+u2];eS[x]=w.s;eR[x]=w.r;eV[x]=V[lab[u1]*ST+lab[u2]];newG+=w.s;newE+=w.r;};
for(int x=s0-1;x<s0+len;x++)setE(x);
if(i-1!=s0-1)setE(i-1);
if(k-1!=s0+len-1)setE(k-1);
curG+=newG-oldG;curE+=newE-oldE;curC+=dC;
if(curC<=B){double f=scoreOf(curG,curE,curC);if(f>bestF){bestF=f;haveBest=true;memcpy(bestP,p,sizeof(int)*(n+2));}}
continue;
}
if(typ2<pHB){
int len=lenSel;
int a=startAt(len);
int D=n;
pickCut(a,len);lsP[len>3]++;
int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
int mSr=1<<30,mSl=1<<30,succMin=n+1,predMax=0,mSrR=1<<30,mSlR=1<<30;
for(int t=0;t<len;t++){int x=a+t;int u=p[x];
mSr=min(mSr,sr[x]);mSl=min(mSl,sl[x]);
int nx=a+len-1-t;mSrR=min(mSrR,hi[u]-nx);mSlR=min(mSlR,nx-lo[u]);
for(int s:succ[u]){int ps=pos[s];if(ps>=a+len&&ps<succMin)succMin=ps;}
for(int s:pred[u]){int ps=pos[s];if(ps<a&&ps>predMax)predMax=ps;}}
ll POS=PO[a+len]-PO[a],PPS=PP[a+len]-PP[a];
SR wb=W[prevN*ST+nextN];
double baseG=(double)wb.s-eS[a-1]-eS[a+len-1],baseE=(double)wb.r-eR[a-1]-eR[a+len-1];
bool overNow=curC>Bw;
double penCur=penOf(curC);
int nc=0;double cut=-cutK*T;
for(int ori=0;ori<2;ori++){
int f2=fN,l2=lN;double iG=0,iE=0;ll iC=0;int rSr=mSr,rSl=mSl;
if(ori==1){
if(len==1||len>revMax)break;
bool ok=true;
for(int t=0;t<len&&ok;t++)for(int t2=t+1;t2<len;t2++)if(reach[p[a+t]][p[a+t2]]){ok=false;break;}
if(!ok)break;
f2=lN;l2=fN;rSr=mSrR;rSl=mSlR;
for(int x=a;x<a+len;x++){int u=p[x];iC+=Ov[u]*(PP[x]-PP[a])-PIv[u]*(PO[x]-PO[a]);}
for(int x=a;x<a+len-1;x++){SR w=W[p[x+1]*ST+p[x]];iG+=w.s-eS[x];iE+=w.r-eR[x];}
if(rSr>=0&&rSl>=0){
SR w1=W[prevN*ST+f2],w2=W[l2*ST+nextN];
double dG=iG+w1.s+w2.s-eS[a-1]-eS[a+len-1],dE=iE+w1.r+w2.r-eR[a-1]-eR[a+len-1];
double dF=gm*(lg(dG*invQG)-0.002*dE)-(double)iC*invB;ll nC=curC+iC;
if(nC>Bw&&!overNow)dF=-1e300;
if(dF>cut){cq[nc]=a-1;cF[nc]=dF;cOri[nc]=1;cG[nc]=dG;cE[nc]=dE;cC[nc]=iC;nc++;}
}
}
const SR*rowT=WT+f2*ST,*row=W+l2*ST;
double bG=baseG+iG,bE=baseE+iE;
{int qmax=min(min(n,succMin-1),a+len-1+min(rSr,D));
ll bo=PO[a+len],bp=PP[a+len];
for(int q=a+len;q<=qmax;q++){
if(sl[q]<len)break;
if(q-(a+len-1)<-rSl)continue;
SR w1=rowT[p[q]],w2=row[p[q+1]];
double dG=bG+w1.s+w2.s-eS[q],dE=bE+w1.r+w2.r-eR[q];
ll dC=iC+(PO[q+1]-bo)*PPS-POS*(PP[q+1]-bp);
double dF=gm*(lg(dG*invQG)-0.002*dE)-(double)dC*invB;ll nC=curC+dC;
if(nC>Bw&&!overNow)continue;
if(dF>cut){cq[nc]=q;cF[nc]=dF;cOri[nc]=ori;cG[nc]=dG;cE[nc]=dE;cC[nc]=dC;nc++;}
}}
{int qmin=max(predMax,a-1-min(rSl,D));
ll bo=PO[a],bp=PP[a];
for(int q=a-2;q>=qmin;q--){
if(sr[q+1]<len)break;
if(a-1-q<-rSr)continue;
SR w1=rowT[p[q]],w2=row[p[q+1]];
double dG=bG+w1.s+w2.s-eS[q],dE=bE+w1.r+w2.r-eR[q];
ll dC=iC+POS*(bp-PP[q+1])-(bo-PO[q+1])*PPS;
double dF=gm*(lg(dG*invQG)-0.002*dE)-(double)dC*invB;ll nC=curC+dC;
if(nC>Bw&&!overNow)continue;
if(dF>cut){cq[nc]=q;cF[nc]=dF;cOri[nc]=ori;cG[nc]=dG;cE[nc]=dE;cC[nc]=dC;nc++;}
}}
}
if(nc==0)continue;
int ch=sampleHB(nc,invTc,simd);
if(ch<0)continue;
int q=cq[ch],ori=cOri[ch];
acc++;lsA[len>3]++;
int i,k,s0;
if(q>=a+len){rotate(p+a,p+a+len,p+q+1);i=a;k=q+1;s0=q+1-len;
memmove(eS+a,eS+a+len,sizeof(float)*(q-a-len));memmove(eR+a,eR+a+len,sizeof(float)*(q-a-len));}
else if(q<=a-2){rotate(p+q+1,p+a,p+a+len);i=q+1;k=a+len;s0=q+1;
memmove(eS+q+1+len,eS+q+1,sizeof(float)*(a-q-2));memmove(eR+q+1+len,eR+q+1,sizeof(float)*(a-q-2));}
else{i=a;k=a+len;s0=a;}
if(ori)reverse(p+s0,p+s0+len);
for(int x=i;x<k;x++){int v=p[x];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];}
for(int x=s0-1;x<s0+len;x++){SR w=W[p[x]*ST+p[x+1]];eS[x]=w.s;eR[x]=w.r;}
{SR w=W[p[i-1]*ST+p[i]];eS[i-1]=w.s;eR[i-1]=w.r;w=W[p[k-1]*ST+p[k]];eS[k-1]=w.s;eR[k-1]=w.r;}
syncFast(i,k);
curG+=cG[ch];curE+=cE[ch];curC+=cC[ch];
if(curC<=B){double f=scoreOf(curG,curE,curC);if(f>bestF){bestF=f;haveBest=true;memcpy(bestP,p,sizeof(int)*(n+2));}}
continue;
}
if(typ2<pHB+pHS){
int a=startAt(1);
if(fast&&(int)(r>>16&127)<tourP){int a2=startAt(1);{const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}
if(tourK>2){a2=startAt(1);const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}}
int x=p[a];
int D=n;
precBounds(a,1);int succMin=precOut[0],predMax=precOut[1];
int bhi=min(min(n,succMin-1),a+min(sr[a],D)),blo=max(max(1,predMax+1),a-min(sl[a],D));
bool overNow=curC>Bw;double penCur=penOf(curC);
int nc=0;double cut=-cutK*T;
const SR*rA=W+p[a-1]*ST,*rB=WT+p[a+1]*ST,*rC=WT+x*ST,*rD=W+x*ST;
ll ox=Ov[x],px=PIv[x];
double eA=(double)eS[a-1]+eS[a],eAr=(double)eR[a-1]+eR[a];
int ch;
if(simd&&fast&&hard&&swLin){
const float*vA=V+pl[a-1]*ST,*vB=VT+pl[a+1]*ST,*vC=VT+lab[x]*ST,*vD=V+lab[x]*ST;
double c0=-((double)eV[a-1]+eV[a]),lim=overNow?1e300:(double)(Bw-curC)*invB,oxb=(double)ox*invB,pxb=(double)px*invB;
int nR=scanSwR(a,a+2,bhi,vA,vB,vC,vD,c0,oxb,pxb,invB,lim,cut,0);
nc=scanSwL(a,a-2,blo,vA,vB,vC,vD,c0,oxb,pxb,invB,lim,cut,nR);
if(hasPrec&&nc){int w=0;
for(int c=0;c<nR;c++){int y=p[cq[c]];bool ok=true;for(int s:pred[y])if(pos[s]>=a){ok=false;break;}if(ok){cq[w]=cq[c];cF[w]=cF[c];w++;}}
for(int c=nR;c<nc;c++){int y=p[cq[c]];bool ok=true;for(int s:succ[y])if(pos[s]<=a){ok=false;break;}if(ok){cq[w]=cq[c];cF[w]=cF[c];w++;}}
nc=w;}
if(nc==0)continue;
ch=sampleHB(nc,invTc,simd);
if(ch<0)continue;
int b=cq[ch],y=p[b];
SR w1=rA[y],w2=W[y*ST+p[a+1]],w3=W[p[b-1]*ST+x],w4=rD[p[b+1]];
cG[ch]=(double)w1.s+w2.s+w3.s+w4.s-eA-eS[b-1]-eS[b];
cE[ch]=(double)w1.r+w2.r+w3.r+w4.r-eAr-eR[b-1]-eR[b];
ll dC;
if(b>a){ll mO=PO[b]-PO[a+1],mP=PP[b]-PP[a+1];dC=mO*px-ox*mP+Ov[y]*px-ox*PIv[y]+Ov[y]*mP-mO*PIv[y];}
else{ll mO=PO[a]-PO[b+1],mP=PP[a]-PP[b+1];dC=mO*PIv[y]-Ov[y]*mP+ox*PIv[y]-Ov[y]*px+ox*mP-mO*px;}
if(!overNow&&curC+dC>Bw)continue;
cC[ch]=dC;
}else{
for(int b=a+2;b<=bhi;b++){
int y=p[b];int d=b-a;if(sl[b]<d)continue;
SR w1=rA[y],w2=rB[y],w3=rC[p[b-1]],w4=rD[p[b+1]];
double dG=(double)w1.s+w2.s+w3.s+w4.s-eA-eS[b-1]-eS[b];
double dE=(double)w1.r+w2.r+w3.r+w4.r-eAr-eR[b-1]-eR[b];
ll mO=PO[b]-PO[a+1],mP=PP[b]-PP[a+1];
ll dC=mO*px-ox*mP+Ov[y]*px-ox*PIv[y]+Ov[y]*mP-mO*PIv[y];
double dF=gm*(lg(dG*invQG)-0.002*dE)-(double)dC*invB;ll nC=curC+dC;
if(nC>Bw&&!overNow)continue;
if(dF>cut){bool ok=true;for(int s:pred[y])if(pos[s]>=a){ok=false;break;}
if(ok){cq[nc]=b;cF[nc]=dF;cG[nc]=dG;cE[nc]=dE;cC[nc]=dC;nc++;}}
}
for(int b=a-2;b>=blo;b--){
int y=p[b];int d=a-b;if(sr[b]<d)continue;
SR w1=rA[y],w2=rB[y],w3=rC[p[b-1]],w4=rD[p[b+1]];
double dG=(double)w1.s+w2.s+w3.s+w4.s-eA-eS[b-1]-eS[b];
double dE=(double)w1.r+w2.r+w3.r+w4.r-eAr-eR[b-1]-eR[b];
ll mO=PO[a]-PO[b+1],mP=PP[a]-PP[b+1];
ll dC=mO*PIv[y]-Ov[y]*mP+ox*PIv[y]-Ov[y]*px+ox*mP-mO*px;
double dF=gm*(lg(dG*invQG)-0.002*dE)-(double)dC*invB;ll nC=curC+dC;
if(nC>Bw&&!overNow)continue;
if(dF>cut){bool ok=true;for(int s:succ[y])if(pos[s]<=a){ok=false;break;}
if(ok){cq[nc]=b;cF[nc]=dF;cG[nc]=dG;cE[nc]=dE;cC[nc]=dC;nc++;}}
}
if(nc==0)continue;
ch=sampleHB(nc,invTc,simd);
if(ch<0)continue;
}
acc++;
int b=cq[ch],y=p[b];
p[a]=y;p[b]=x;setPos(y,a);setPos(x,b);pl[a]=lab[y];pl[b]=lab[x];
sl[a]=a-lo[y];sr[a]=hi[y]-a;sl[b]=b-lo[x];sr[b]=hi[x]-b;
for(int t=0;t<2;t++){int c0=t?b:a;for(int e=c0-1;e<=c0;e++){SR w=W[p[e]*ST+p[e+1]];eS[e]=w.s;eR[e]=w.r;eV[e]=V[lab[p[e]]*ST+lab[p[e+1]]];}}
{int l1=min(a,b),l2=max(a,b);ll dO=Ov[p[l1]]-Ov[p[l2]],dP=PIv[p[l1]]-PIv[p[l2]];for(int t=l1+1;t<=l2;t++){PO[t]+=dO;PP[t]+=dP;}for(int t=l1+1;t<=l2;t++){POd[t]=(double)PO[t];PPd[t]=(double)PP[t];POf[t]=(float)PO[t];PPf[t]=(float)PP[t];}}
curG+=cG[ch];curE+=cE[ch];curC+=cC[ch];
if(curC<=B){double f=scoreOf(curG,curE,curC);if(f>bestF){bestF=f;haveBest=true;memcpy(bestP,p,sizeof(int)*(n+2));}}
continue;
}
int i,j,k;const double thr=T*logtab[thrI];
if(typ<pBlockEnd){
if(typ<pNb&&KN>0){
int x=rnk(n);int len=1+(int)(r&3);if(len==4)len=1;r>>=2;
int a=pos[x];
if(r&1){
int y=nbS[x*KN+rnk(KN)];if(y<0)continue;int b=pos[y];
if(b==a+1)continue;
if(b>a){if(r&2){i=max(1,a-len+1);j=a+1;k=b;}else{i=a+1;j=b;k=min(n+1,b+len);}}
else{if(r&2){i=b;j=min(a,b+len);k=a+1;}else{i=b;j=max(b+1,a-len+1);k=a+1;}}
}else{
int y=nbP[x*KN+rnk(KN)];if(y<0)continue;int b=pos[y];
if(b==a-1)continue;
if(b<a){if(r&2){i=b+1;j=a;k=min(n+1,a+len);}else{i=max(1,b-len+1);j=b+1;k=a;}}
else{if(r&2){i=a;j=max(a+1,b-len+1);k=b+1;}else{i=a;j=min(b,a+len);k=b+1;}}
}
if(!(i<j&&j<k))continue;
}else{
int la=1+(int)(r&3);if(la==4)la=1;r>>=2;
int lb;if(la>=n)continue;
if((int)rnk(100)<pLong)lb=1+rnk(n-la);else lb=1+rnk(Dshort);
if(la+lb>n)continue;
i=1+rnk(n-la-lb+1);
if(r&1){j=i+la;k=j+lb;}else{j=i+lb;k=j+la;}
}
int la=j-i,lb=k-j;
{bool ok=true;for(int x=i;x<j;x++)if(sr[x]<lb){ok=false;break;}if(!ok)continue;
for(int x=j;x<k;x++)if(sl[x]<la){ok=false;break;}if(!ok)continue;}
{bool ok=true;
if(la<=lb){for(int x=i;x<j&&ok;x++)for(int s:succ[p[x]]){int ps=pos[s];if(ps>=j&&ps<k){ok=false;break;}}}
else{for(int x=j;x<k&&ok;x++)for(int s:pred[p[x]]){int ps=pos[s];if(ps>=i&&ps<j){ok=false;break;}}}
if(!ok)continue;}
SR w1=W[p[i-1]*ST+p[j]],w2=W[p[k-1]*ST+p[i]],w3=W[p[j-1]*ST+p[k]];
double dG=(double)w1.s+w2.s+w3.s-eS[i-1]-eS[j-1]-eS[k-1];
double dE=(double)w1.r+w2.r+w3.r-eR[i-1]-eR[j-1]-eR[k-1];
ll dC=(PO[k]-PO[j])*(PP[j]-PP[i])-(PO[j]-PO[i])*(PP[k]-PP[j]);
double xg=dG*invQG;
double dF=gm*(lg(xg)-0.002*dE)-(double)dC*invB;
ll nC=curC+dC;
if(nC>Bw&&curC<=Bw)continue;
if(dF<thr)continue;
acc++;
memcpy(tmpS,eS+i,sizeof(float)*(la-1));memcpy(tmpR,eR+i,sizeof(float)*(la-1));
memmove(eS+i,eS+j,sizeof(float)*(lb-1));memmove(eR+i,eR+j,sizeof(float)*(lb-1));
memcpy(eS+i+lb,tmpS,sizeof(float)*(la-1));memcpy(eR+i+lb,tmpR,sizeof(float)*(la-1));
eS[i-1]=w1.s;eR[i-1]=w1.r;eS[i+lb-1]=w2.s;eR[i+lb-1]=w2.r;eS[k-1]=w3.s;eR[k-1]=w3.r;
rotate(p+i,p+j,p+k);
for(int x=i;x<k;x++){int a=p[x];setPos(a,x);sl[x]=x-lo[a];sr[x]=hi[a]-x;PO[x+1]=PO[x]+Ov[a];PP[x+1]=PP[x]+PIv[a];}
syncFast(i,k);
curG+=dG;curE+=dE;curC=nC;
if(dF>0||curC<=B){if(curC<=B){double f=scoreOf(curG,curE,curC);if(f>bestF){bestF=f;haveBest=true;memcpy(bestP,p,sizeof(int)*(n+2));}}}
}else if(typ<pBlockEnd+pBx){
int L=2+(int)rnk(2);
int D1=(int)rnk(100)<2*pLong?n:Dshort;
int a=1+rnk(n),b=a+L+rnk(D1);
if(b+L-1>n)continue;
bool ok=true;
for(int t=0;t<L&&ok;t++){int u=p[b+t],v=p[a+t];if(a+t<lo[u]||a+t>hi[u]||b+t<lo[v]||b+t>hi[v])ok=false;}
if(!ok)continue;
for(int t=0;t<L&&ok;t++){for(int s:succ[p[a+t]]){int ps=pos[s];if(ps>=a+L&&ps<b+L){ok=false;break;}}
if(!ok)break;for(int s:pred[p[b+t]]){int ps=pos[s];if(ps>=a&&ps<b){ok=false;break;}}}
if(!ok)continue;
ll OA=PO[a+L]-PO[a],PA=PP[a+L]-PP[a],OM=PO[b]-PO[a+L],PM=PP[b]-PP[a+L],OB=PO[b+L]-PO[b],PB=PP[b+L]-PP[b];
ll dC=OB*PM+OB*PA+OM*PA-OA*PM-OA*PB-OM*PB;
int A0=p[a],A1=p[a+L-1],B0=p[b],B1=p[b+L-1],pv=p[a-1],nx=p[b+L];
double dG,dE;
if(b==a+L){SR n1=W[pv*ST+B0],n2=W[B1*ST+A0],n3=W[A1*ST+nx];
dG=(double)n1.s+n2.s+n3.s-eS[a-1]-eS[a+L-1]-eS[b+L-1];dE=(double)n1.r+n2.r+n3.r-eR[a-1]-eR[a+L-1]-eR[b+L-1];}
else{int M0=p[a+L],M1=p[b-1];SR n1=W[pv*ST+B0],n2=W[B1*ST+M0],n3=W[M1*ST+A0],n4=W[A1*ST+nx];
dG=(double)n1.s+n2.s+n3.s+n4.s-eS[a-1]-eS[a+L-1]-eS[b-1]-eS[b+L-1];dE=(double)n1.r+n2.r+n3.r+n4.r-eR[a-1]-eR[a+L-1]-eR[b-1]-eR[b+L-1];}
double xg=dG*invQG;
double dF=gm*(lg(xg)-0.002*dE)-(double)dC*invB;
ll nC=curC+dC;
if(hard){if(nC>Bw&&curC<=Bw)continue;}else if(nC>B||curC>B)dF-=penOf(nC)-penOf(curC);
if(dF<thr)continue;
acc++;
for(int t=0;t<L;t++){int u=p[a+t];p[a+t]=p[b+t];p[b+t]=u;}
for(int t=0;t<L;t++){int x=a+t,v=p[x];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;x=b+t;v=p[x];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;}
for(int t=a+1;t<=b+L;t++){PO[t]=PO[t-1]+Ov[p[t-1]];PP[t]=PP[t-1]+PIv[p[t-1]];}
for(int x=a-1;x<a+L;x++){SR w=W[p[x]*ST+p[x+1]];eS[x]=w.s;eR[x]=w.r;}
for(int x=b-1;x<b+L;x++){SR w=W[p[x]*ST+p[x+1]];eS[x]=w.s;eR[x]=w.r;}
syncFast(a,b+L);
curG+=dG;curE+=dE;curC=nC;
if(curC<=B){double f=scoreOf(curG,curE,curC);if(f>bestF){bestF=f;haveBest=true;memcpy(bestP,p,sizeof(int)*(n+2));}}
}else if(typ<pBlockEnd+pCy){
int D1=(int)rnk(100)<2*pLong?n:Dshort;
int a=1+rnk(n),b=a+1+rnk(D1),c=b+1+rnk(D1);
if(c>n)continue;
int x=p[a],y=p[b],z=p[c];
int na,nb,nc2;if(r&1){na=y;nb=z;nc2=x;}else{na=z;nb=x;nc2=y;}
if(a<lo[na]||a>hi[na]||b<lo[nb]||b>hi[nb]||c<lo[nc2]||c>hi[nc2])continue;
int px=(na==x?a:nb==x?b:c),py=(na==y?a:nb==y?b:c),pz=(na==z?a:nb==z?b:c);
auto np=[&](int v){return v==x?px:v==y?py:v==z?pz:pos[v];};
{bool ok=true;int mv[3]={x,y,z},mp[3]={px,py,pz};
for(int t=0;t<3&&ok;t++){for(int s:succ[mv[t]])if(np(s)<=mp[t]){ok=false;break;}if(!ok)break;for(int s:pred[mv[t]])if(np(s)>=mp[t]){ok=false;break;}}
if(!ok)continue;}
ll dOa=Ov[na]-Ov[x],dOb=Ov[nb]-Ov[y];
ll Ta=L0+PO[a],Tb=L0+PO[b],Tc=L0+PO[c];
ll dC=PIv[na]*Ta+PIv[nb]*(Tb+dOa)+PIv[nc2]*(Tc+dOa+dOb)-PIv[x]*Ta-PIv[y]*Tb-PIv[z]*Tc
+dOa*(PP[b]-PP[a+1])+(dOa+dOb)*(PP[c]-PP[b+1]);
int slots[6]={a-1,a,b-1,b,c-1,c};int ns=0;
for(int t=0;t<6;t++)if(ns==0||slots[ns-1]!=slots[t])slots[ns++]=slots[t];
double dG=0,dE=0;for(int t=0;t<ns;t++){dG-=eS[slots[t]];dE-=eR[slots[t]];}
p[a]=na;p[b]=nb;p[c]=nc2;
SR nw[6];for(int t=0;t<ns;t++){nw[t]=W[p[slots[t]]*ST+p[slots[t]+1]];dG+=nw[t].s;dE+=nw[t].r;}
double xg=dG*invQG;
double dF=gm*(lg(xg)-0.002*dE)-(double)dC*invB;
ll nC=curC+dC;
bool rej=dF<thr;if(nC>Bw&&curC<=Bw)rej=true;
if(rej){p[a]=x;p[b]=y;p[c]=z;continue;}
acc++;
for(int t=0;t<ns;t++){eS[slots[t]]=nw[t].s;eR[slots[t]]=nw[t].r;}
int ps3[3]={a,b,c};for(int t=0;t<3;t++){int q=ps3[t],v=p[q];setPos(v,q);sl[q]=q-lo[v];sr[q]=hi[v]-q;}
for(int t=a+1;t<=c;t++){PO[t]=PO[t-1]+Ov[p[t-1]];PP[t]=PP[t-1]+PIv[p[t-1]];}
syncFast(a,c+1);
curG+=dG;curE+=dE;curC=nC;
if(curC<=B){double f=scoreOf(curG,curE,curC);if(f>bestF){bestF=f;haveBest=true;memcpy(bestP,p,sizeof(int)*(n+2));}}
}else if(typ<pBlockEnd+pCy+pSw){
int a=1+rnk(n),b;
if((int)rnk(100)<2*pLong)b=1+rnk(n);else{b=a+2+rnk(Dshort);}
if(a>b)swap(a,b);
if(b>n||b-a<2)continue;
int x=p[a],y=p[b];int d=b-a;
if(sr[a]<d||sl[b]<d)continue;
{bool ok=true;for(int s:succ[x])if(pos[s]<=b){ok=false;break;}if(!ok)continue;
for(int s:pred[y])if(pos[s]>=a){ok=false;break;}if(!ok)continue;}
SR w1=W[p[a-1]*ST+y],w2=W[y*ST+p[a+1]],w3=W[p[b-1]*ST+x],w4=W[x*ST+p[b+1]];
double dG=(double)w1.s+w2.s+w3.s+w4.s-eS[a-1]-eS[a]-eS[b-1]-eS[b];
double dE=(double)w1.r+w2.r+w3.r+w4.r-eR[a-1]-eR[a]-eR[b-1]-eR[b];
ll mO=PO[b]-PO[a+1],mP=PP[b]-PP[a+1];
ll dC=mO*PIv[x]-Ov[x]*mP+Ov[y]*PIv[x]-Ov[x]*PIv[y]+Ov[y]*mP-mO*PIv[y];
double xg=dG*invQG;
double dF=gm*(lg(xg)-0.002*dE)-(double)dC*invB;
ll nC=curC+dC;
if(nC>Bw&&curC<=Bw)continue;
if(dF<thr)continue;
acc++;
p[a]=y;p[b]=x;setPos(y,a);setPos(x,b);
sl[a]=a-lo[y];sr[a]=hi[y]-a;sl[b]=b-lo[x];sr[b]=hi[x]-b;
eS[a-1]=w1.s;eR[a-1]=w1.r;eS[a]=w2.s;eR[a]=w2.r;eS[b-1]=w3.s;eR[b-1]=w3.r;eS[b]=w4.s;eR[b]=w4.r;
ll dO=Ov[y]-Ov[x],dP=PIv[y]-PIv[x];
for(int t=a+1;t<=b;t++){PO[t]+=dO;PP[t]+=dP;}
syncFast(a,b+1);
curG+=dG;curE+=dE;curC=nC;
if(curC<=B){double f=scoreOf(curG,curE,curC);if(f>bestF){bestF=f;haveBest=true;memcpy(bestP,p,sizeof(int)*(n+2));}}
}else{
int L=3+rnk(4);if(L>n)continue;
int i=1+rnk(n-L+1),k=i+L;
bool ok=true;
for(int x=i;x<k;x++){int nx=i+k-1-x;int a=p[x];if(nx<lo[a]||nx>hi[a]){ok=false;break;}}
if(!ok)continue;
for(int x=i;x<k&&ok;x++)for(int s:succ[p[x]])if(pos[s]<k){ok=false;break;}
if(!ok)continue;
double dG=0,dE=0;ll dC=0;
for(int x=i;x<k;x++){int a=p[x];dC+=Ov[a]*(PP[x]-PP[i])-PIv[a]*(PO[x]-PO[i]);}
for(int x=i;x<k-1;x++){SR w=W[p[x+1]*ST+p[x]];dG+=w.s-eS[x];dE+=w.r-eR[x];}
SR w1=W[p[i-1]*ST+p[k-1]],w2=W[p[i]*ST+p[k]];
dG+=(double)w1.s+w2.s-eS[i-1]-eS[k-1];dE+=(double)w1.r+w2.r-eR[i-1]-eR[k-1];
double xg=dG*invQG;
double dF=gm*(lg(xg)-0.002*dE)-(double)dC*invB;
ll nC=curC+dC;
if(nC>Bw&&curC<=Bw)continue;
if(dF<thr)continue;
acc++;
reverse(p+i,p+k);
for(int x=i;x<k;x++){int a=p[x];setPos(a,x);sl[x]=x-lo[a];sr[x]=hi[a]-x;PO[x+1]=PO[x]+Ov[a];PP[x+1]=PP[x]+PIv[a];}
for(int x=i-1;x<k;x++){SR w=W[p[x]*ST+p[x+1]];eS[x]=w.s;eR[x]=w.r;}
syncFast(i,k);
curG+=dG;curE+=dE;curC=nC;
if(curC<=B){double f=scoreOf(curG,curE,curC);if(f>bestF){bestF=f;haveBest=true;memcpy(bestP,p,sizeof(int)*(n+2));}}
}
}

if(lkOn&&haveBest){
memcpy(p,bestP,sizeof(int)*(n+2));rebuildAll();
const double endT=T_START+TLtot;
const double iq=1.0/(Qsum+curG),iB=1.0/(double)B;
auto vE=[&](int u,int v)->double{SR w=W[u*ST+v];return (double)w.s*iq-0.002*(double)w.r;};
const int KL=8;
static int cPr[MAXN][KL],cSu[MAXN][KL];
{vector<pair<double,int>>t;
for(int i=0;i<n;i++){
t.clear();for(int j=0;j<n;j++)if(j!=i&&!reach[i][j])t.push_back({-vE(j,i),j});
int k0=min(KL,(int)t.size());partial_sort(t.begin(),t.begin()+k0,t.end());for(int k=0;k<KL;k++)cPr[i][k]=k<k0?t[k].second:t[0].second;
t.clear();for(int j=0;j<n;j++)if(j!=i&&!reach[j][i])t.push_back({-vE(i,j),j});
k0=min(KL,(int)t.size());partial_sort(t.begin(),t.begin()+k0,t.end());for(int k=0;k<KL;k++)cSu[i][k]=k<k0?t[k].second:t[0].second;}}
int DQ=getenv("LKDQ")?atoi(getenv("LKDQ")):64;
auto evM=[&](int a,int len,int q,double&dF,ll&dC)->bool{
int e=a+len-1;if((q>=a-1&&q<=e)||q<0||q>n||q>e+DQ||q<a-1-DQ)return false;
int f=p[a],l=p[e],pv=p[a-1],nx=p[e+1],x=p[q],y=p[q+1];
ll Os=PO[e+1]-PO[a],Ps=PP[e+1]-PP[a];
if(q>e){ll Ob=PO[q+1]-PO[e+1],Pb=PP[q+1]-PP[e+1];dC=Ob*Ps-Os*Pb;if(curC+dC>B)return false;
int sh=q-e;for(int t=a;t<=e;t++)if(t+sh>hi[p[t]])return false;
for(int t=e+1;t<=q;t++)if(t-len<lo[p[t]])return false;
for(int t=a;t<=e;t++)for(int s:succ[p[t]]){int ps=pos[s];if(ps>e&&ps<=q)return false;}}
else{ll Ob=PO[a]-PO[q+1],Pb=PP[a]-PP[q+1];dC=Os*Pb-Ob*Ps;if(curC+dC>B)return false;
int sh=a-q-1;for(int t=a;t<=e;t++)if(t-sh<lo[p[t]])return false;
for(int t=q+1;t<a;t++)if(t+len>hi[p[t]])return false;
for(int t=a;t<=e;t++)for(int s:pred[p[t]]){int ps=pos[s];if(ps>q&&ps<a)return false;}}
dF=vE(pv,nx)+vE(x,f)+vE(l,y)-vE(pv,f)-vE(l,nx)-vE(x,y)-(double)dC*iB;
return true;};
auto apM=[&](int a,int len,int q){
int e=a+len-1,i,k;int f=p[a],l=p[e],pv=p[a-1],nx=p[e+1],x=p[q],y=p[q+1];
SR o1=W[pv*ST+f],o2=W[l*ST+nx],o3=W[x*ST+y],n1=W[pv*ST+nx],n2=W[x*ST+f],n3=W[l*ST+y];
curG+=(double)n1.s+n2.s+n3.s-o1.s-o2.s-o3.s;curE+=(double)n1.r+n2.r+n3.r-o1.r-o2.r-o3.r;
ll Os=PO[e+1]-PO[a],Ps=PP[e+1]-PP[a];
if(q>e){ll Ob=PO[q+1]-PO[e+1],Pb=PP[q+1]-PP[e+1];curC+=Ob*Ps-Os*Pb;rotate(p+a,p+e+1,p+q+1);i=a;k=q;}
else{ll Ob=PO[a]-PO[q+1],Pb=PP[a]-PP[q+1];curC+=Os*Pb-Ob*Ps;rotate(p+q+1,p+a,p+e+1);i=q+1;k=e;}
for(int t=i;t<=k;t++){int u=p[t];pos[u]=t;PO[t+1]=PO[t]+Ov[u];PP[t+1]=PP[t]+PIv[u];}};
auto unM=[&](int a,int len,int q){int e=a+len-1;if(q>e)apM(q-len+1,len,a-1);else apM(q+1,len,e);};
static int tabu[MAXN];int stamp=0;
struct Mv{int a,len,q;};static Mv stk[16];int sp=0;
int bre[8]={4,2,1,1,1,1,1,1};int Dmax=5;if(getenv("LKB0"))bre[0]=atoi(getenv("LKB0"));if(getenv("LKB1"))bre[1]=atoi(getenv("LKB1"));if(getenv("LKD"))Dmax=atoi(getenv("LKD"));
double tau=(getenv("LKTAU")?atof(getenv("LKTAU")):2.0)*base;
struct Cd{double g;int a,len,q;};
auto addC=[&](Cd*cs,int&nc,int cap,Cd c){
for(int t=0;t<nc;t++)if(cs[t].a==c.a&&cs[t].len==c.len&&cs[t].q==c.q)return;
if(nc<cap){cs[nc++]=c;}else if(c.g>cs[nc-1].g)cs[nc-1]=c;else return;
for(int t=nc-1;t>0&&cs[t].g>cs[t-1].g;t--)swap(cs[t],cs[t-1]);};
auto segCands=[&](int a,int len,double g,Cd*cs,int&nc,int cap){
if(a<1||a+len-1>n)return;for(int u=a;u<a+len;u++)if(tabu[p[u]]==stamp)return;
int f=p[a],l=p[a+len-1];
for(int k=0;k<2*KL;k++){int q=k<KL?pos[cPr[f][k]]:pos[cSu[l][k-KL]]-1;double dF;ll dC;
if(!evM(a,len,q,dF,dC))continue;double tot=g+dF;if(tot<=-tau)continue;addC(cs,nc,cap,{tot,a,len,q});}};
ll lkEval=0,lkImp=0,lkKick=0,lkAcc=0;
auto tryList=[&](auto&self,Cd*cs,int nc,int depth)->bool{
for(int c=0;c<nc;c++){Cd m=cs[c];
stk[sp++]={m.a,m.len,m.q};apM(m.a,m.len,m.q);
int ns=m.q>m.a+m.len-1?m.q-m.len+1:m.q+1;for(int u=ns;u<ns+m.len;u++)tabu[p[u]]=stamp;
if(m.g>1e-12)return true;
if(depth+1<Dmax){
int e=m.a+m.len-1;int ed[3];if(m.q>e){ed[0]=m.a-1;ed[1]=m.q-m.len;ed[2]=m.q;}else{ed[0]=m.q;ed[1]=m.q+m.len;ed[2]=e;}
Cd c2[8];int n2=0;int cap=bre[depth+1];
for(int t=0;t<3;t++){int x=ed[t];for(int len=1;len<=3;len++){segCands(x+1,len,m.g,c2,n2,cap);segCands(x-len+1,len,m.g,c2,n2,cap);}}
if(n2&&self(self,c2,n2,depth+1))return true;}
for(int u=ns;u<ns+m.len;u++)tabu[p[u]]=0;
sp--;unM(m.a,m.len,m.q);}
return false;};
auto lkFrom=[&](int x)->bool{
stamp++;sp=0;int a0=pos[x];Cd cs[8];int nc=0;
for(int len=1;len<=3;len++){segCands(a0,len,0.0,cs,nc,bre[0]);if(len>1)segCands(a0-len+1,len,0.0,cs,nc,bre[0]);}
return nc&&tryList(tryList,cs,nc,0);};
static int qu[4096];static char inq[MAXN];int qh=0,qt=0;
auto push=[&](int u){if(u>=0&&u<n&&!inq[u]){inq[u]=1;qu[qt]=u;qt=(qt+1)&4095;}};
auto pushPos=[&](int x){for(int t=x-1;t<=x+1;t++)if(t>=1&&t<=n)push(p[t]);};
auto runLS=[&](){int cnt=0;while(qh!=qt){if((++cnt&31)==0&&now()>endT)break;int u=qu[qh];qh=(qh+1)&4095;inq[u]=0;
if(lkFrom(u)){lkImp++;for(int k=0;k<sp;k++){Mv m=stk[k];int e=m.a+m.len-1;if(m.q>e){pushPos(m.a-1);pushPos(m.a);pushPos(m.q-m.len);pushPos(m.q);pushPos(m.q+1);}else{pushPos(m.q);pushPos(m.q+1);pushPos(m.q+m.len);pushPos(e);pushPos(e+1);}}push(u);}}};
double F00=scoreOf(curG,curE,curC);double t00=now();
for(int u=0;u<n;u++)push(u);
runLS();double F01=scoreOf(curG,curE,curC),t01=now();
auto Fnow=[&](){return scoreOf(curG,curE,curC);};
double Fc=Fnow();if(curC<=B&&Fc>bestF){bestF=Fc;memcpy(bestP,p,sizeof(int)*(n+2));}
static int bk[MAXN+2];memcpy(bk,p,sizeof(int)*(n+2));double Gc=curG,Ec=curE;ll Cc=curC;
int Dk=getenv("LKDK")?atoi(getenv("LKDK")):30;
while(now()<endT){
lkKick++;
int nk=1+(int)rnk(2);
for(int t=0;t<nk;t++){int len=1+(int)rnk(3);int a=1+(int)rnk(n-len+1);int off=2+(int)rnk(Dk);int q=rnk(2)?a+len-1+off:a-1-off;double dF;ll dC;
if(!evM(a,len,q,dF,dC))continue;apM(a,len,q);int e=a+len-1;if(q>e){pushPos(a-1);pushPos(a);pushPos(q-len);pushPos(q);pushPos(q+1);}else{pushPos(q);pushPos(q+1);pushPos(q+len);pushPos(e);pushPos(e+1);}}
runLS();
double F=Fnow();
if(curC<=B&&F>Fc+1e-12){Fc=F;lkAcc++;memcpy(bk,p,sizeof(int)*(n+2));Gc=curG;Ec=curE;Cc=curC;if(F>bestF){bestF=F;memcpy(bestP,p,sizeof(int)*(n+2));}}
else{memcpy(p,bk,sizeof(int)*(n+2));for(int x=1;x<=n;x++){int u=p[x];pos[u]=x;PO[x+1]=PO[x]+Ov[u];PP[x+1]=PP[x]+PIv[u];}curG=Gc;curE=Ec;curC=Cc;}
while(qh!=qt){inq[qu[qh]]=0;qh=(qh+1)&4095;}
}
if(getenv("LKDBG"))fprintf(stderr,"lk: start %.6f afterLS %+.4f%% (%.3fs) final %+.4f%% (%.3fs) kicks %lld accepted %lld improvements %lld\n",F00,100*(F01-F00),t01-t00,100*(bestF-F00),now()-t00,lkKick,lkAcc,lkImp);
}
if(getenv("LKDBG")){fprintf(stderr,"chains %lld accepted %lld depth",lkCh,lkChA);for(int k=1;k<8;k++)fprintf(stderr," %lld",lkDh[k]);fprintf(stderr," | gain>0 el<.75 %lld el>=.75 %lld; gain<=0 %lld %lld\n",lkPos[0],lkPos[1],lkNeg[0],lkNeg[1]);}
int*outP=haveBest?bestP:minCP;
double verified;ll actual;
string out;for(int x=1;x<=n;x++){out+=to_string(outP[x]+1);out+=x==n?'\n':' ';}
fwrite(out.data(),1,out.size(),stdout);
return 0;
}
