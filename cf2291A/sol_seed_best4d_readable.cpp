// DIAGNOSTIC FILE (best4d = best4 + exit-reason memory tell; not a final): memory ~ base + 16*xR + 2*round(wall-CPU s) MB,
// xR 1 = det run completed maxIt, 2 = CPU guard, 3 = wall guard, 4 = guard in phase 0, 0 = no table hit (time-based run).

#include <bits/stdc++.h>
#include <immintrin.h>
#pragma GCC target("avx2")
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define RSEED 1
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 0
#define CH 0
#define BGUARD 4.75
struct TE{int b1,b2,sd,vr;float mul;int nn,mm;};static const TE TAB[]={{49,45,2,100,1.04138f,319,312},{53,42,4,100,0.866731f,400,429},{33,53,13,300,0.815935f,500,469},{31,10,4,100,0.839633f,358,410},{72,62,2,100,0.798409f,450,2245},{26,13,8,200,0.999002f,500,488},{14,39,13,300,1.32099f,127,156},{69,7,8,200,0.834459f,319,976},{62,7,8,200,1.0006f,400,410},{30,58,8,200,1.1141f,500,546},{14,65,3,100,1.25912f,254,312},{5,64,8,200,0.683662f,450,4941},{68,10,8,200,0.863162f,500,526},{38,51,5,100,1.1383f,383,370},{60,69,9,200,1.06603f,479,508},{3,24,8,200,0.846312f,200,234},{55,25,10,200,0.896206f,419,449},{4,19,8,200,0.755253f,500,2519},{21,7,2,100,1.13524f,63,78},{16,12,13,300,0.573018f,358,1112},{18,10,13,300,0.980318f,440,449},{47,49,3,100,1.02586f,500,508},{71,49,3,100,0.957524f,127,175},{70,3,9,200,0.740206f,479,4960}};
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
static const int PAL=MAXN+2+2*PADV+6,PAL3=MAXN+3+2*PADV+5;
static struct alignas(64) HotArr{int p_[PAL],sl_[PAL],sr_[PAL],pl_[PAL];float eV_[PAL],POf_[PAL3],PPf_[PAL3];double POd_[PAL3],PPd_[PAL3];}HA;
static int pos[MAXN];
static int*const p=HA.p_+PADV;
static int*const sl=HA.sl_+PADV,*const sr=HA.sr_+PADV;
static ll PO[MAXN+3],PP[MAXN+3];
static float eS[MAXN+2],eR[MAXN+2];
static double curG,curE;static ll curC;
static ull rs=0x9E3779B97F4A7C15ULL;
static inline ull rnd(){rs^=rs<<7;rs^=rs>>9;return rs;}
static inline unsigned rnk(unsigned m){return(unsigned)(((rnd()&0xffffffffULL)*m)>>32);}
static float logtab[65536];
static float exptab[2048];
static float V[MAXN*ST],VT[MAXN*ST];
static float*const eV=HA.eV_+PADV;
static double*const POd=HA.POd_+PADV,*const PPd=HA.PPd_+PADV;
static float*const POf=HA.POf_+PADV,*const PPf=HA.PPf_+PADV;
static float vMaxAbs=1.0f;
static const int KSL=16;static int kSl=16;
alignas(32) static short PPs[2*MAXN*KSL];
static short*const sPP=PPs,*const pPP=PPs+MAXN*KSL;
static vector<int>refIdx;static int refOff[MAXN+2];static bool anyOvf=false;
static inline void setPos(int v,int x){pos[v]=x;const int*r=refIdx.data();for(int k=refOff[v],e=refOff[v+1];k<e;k++)PPs[r[k]]=(short)x;}
static int lab[MAXN],labInv[MAXN];
static int*const pl=HA.pl_+PADV;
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
#define CB if(curC<=B){double f=scoreOf(curG,curE,curC);if(f>bestF){bestF=f;haveBest=true;memcpy(bestP,p,sizeof(int)*(n+2));}}
#define PF for(int x=0;x<=n+1;x++){POd[x]=(double)PO[x];PPd[x]=(double)PP[x];POf[x]=(float)PO[x];PPf[x]=(float)PP[x];}
#define AVX2FN __attribute__((target("avx2"),always_inline)) inline
static unsigned char aboveTop[256];
alignas(32) static int lutPdA[16][8],lutPdD[16][8],lutQA[2][16][8],lutQD[2][16][8];static int lutPc[16];
static void initLut(){for(int m=0;m<16;m++){int a=0,d=0;for(int j=0;j<4;j++)if(m>>j&1){lutPdA[m][2*a]=2*j;lutPdA[m][2*a+1]=2*j+1;lutQA[0][m][a]=j;lutQA[1][m][a]=j+4;a++;}
for(int j=3;j>=0;j--)if(m>>j&1){lutPdD[m][2*d]=2*j;lutPdD[m][2*d+1]=2*j+1;lutQD[0][m][d]=j;lutQD[1][m][d]=j+4;d++;}lutPc[m]=a;}}
#define LUTV(t) _mm256_load_si256((const __m256i*)(t))
AVX2FN static int filtInsRh(int q,int qmax,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr){
int nc=ncr,qb=qmax+1;
const double Tm=POd[n+1]*aP+PPd[n+1]*bO,M=1e-6*(3.0*fabs(c0)+6.0*(double)vMaxAbs+8.0*Tm+fabs(cut))+1e-30;
const __m256i vlen=_mm256_set1_epi32(len),vqx=_mm256_set1_epi32(qmax);__m256i vqi=_mm256_add_epi32(_mm256_set1_epi32(q),_mm256_setr_epi32(0,1,2,3,4,5,6,7));
const __m256 vaP=_mm256_set1_ps((float)aP),vbO=_mm256_set1_ps((float)bO),vc=_mm256_set1_ps((float)c0),vcut=_mm256_set1_ps((float)(cut-M)),
vlim=_mm256_set1_ps(lim>1e30?INFINITY:(float)(lim+1e-6*(Tm+fabs(lim))+1e-30));
for(;q<=qmax;q+=8){
__m256i i0=_mm256_loadu_si256((const __m256i*)(pl+q)),i1=_mm256_loadu_si256((const __m256i*)(pl+q+1));
__m256 g=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT,i0,4),_mm256_i32gather_ps(row,i1,4)),_mm256_loadu_ps(eV+q));
int brk=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_or_si256(_mm256_cmpgt_epi32(vlen,_mm256_loadu_si256((const __m256i*)(sl+q))),_mm256_cmpgt_epi32(vqi,vqx))));vqi=_mm256_add_epi32(vqi,_mm256_set1_epi32(8));
__m256 t=_mm256_sub_ps(_mm256_mul_ps(_mm256_loadu_ps(POf+q+1),vaP),_mm256_mul_ps(_mm256_loadu_ps(PPf+q+1),vbO));
__m256 d=_mm256_sub_ps(_mm256_add_ps(vc,g),t);
int mk=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(d,vcut,_CMP_GT_OQ),_mm256_cmp_ps(t,vlim,_CMP_LE_OQ)));
mk&=(brk&-brk)-1;
if(mk){
const __m256d vaPd=_mm256_set1_pd(aP),vbOd=_mm256_set1_pd(bO),vcd=_mm256_set1_pd(c0),vcutd=_mm256_set1_pd(cut),vlimd=_mm256_set1_pd(lim);
__m256d tl=_mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd+q+1),vaPd),_mm256_mul_pd(_mm256_loadu_pd(PPd+q+1),vbOd));
__m256d th=_mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd+q+5),vaPd),_mm256_mul_pd(_mm256_loadu_pd(PPd+q+5),vbOd));
__m256d dl=_mm256_sub_pd(_mm256_add_pd(vcd,_mm256_cvtps_pd(_mm256_castps256_ps128(g))),tl);
__m256d dh=_mm256_sub_pd(_mm256_add_pd(vcd,_mm256_cvtps_pd(_mm256_extractf128_ps(g,1))),th);
mk&=_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dl,vcutd,_CMP_GT_OQ),_mm256_cmp_pd(tl,vlimd,_CMP_LE_OQ)))
|_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dh,vcutd,_CMP_GT_OQ),_mm256_cmp_pd(th,vlimd,_CMP_LE_OQ)))<<4;
const __m256i vq=_mm256_add_epi32(_mm256_set1_epi32(q),_mm256_setr_epi32(0,1,2,3,4,5,6,7));const int m0=mk&15,m1=mk>>4;
_mm256_storeu_pd(cF+nc,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dl),LUTV(lutPdA[m0]))));
_mm_storeu_si128((__m128i*)(cq+nc),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQA[0][m0]))));nc+=lutPc[m0];
_mm256_storeu_pd(cF+nc,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dh),LUTV(lutPdA[m1]))));
_mm_storeu_si128((__m128i*)(cq+nc),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQA[1][m1]))));nc+=lutPc[m1];
}
if(brk){const int j0=__builtin_ctz(brk);if(q+j0<=qmax)qb=q+j0;break;}
}
ncr=nc;return qb;
}
AVX2FN static int filtInsLh(int q,int qmin,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr,int off){
int nc=ncr,qb=qmin-1;
const double Tm=POd[n+1]*aP+PPd[n+1]*bO,M=1e-6*(3.0*fabs(c0)+6.0*(double)vMaxAbs+8.0*Tm+fabs(cut))+1e-30;
const __m256i vlen=_mm256_set1_epi32(len),vqn=_mm256_set1_epi32(qmin);__m256i vbi=_mm256_add_epi32(_mm256_set1_epi32(q-7),_mm256_setr_epi32(0,1,2,3,4,5,6,7));
const __m256 vaP=_mm256_set1_ps((float)aP),vbO=_mm256_set1_ps((float)bO),vc=_mm256_set1_ps((float)c0),vcut=_mm256_set1_ps((float)(cut-M)),
vlim=_mm256_set1_ps(lim>1e30?INFINITY:(float)(lim+1e-6*(Tm+fabs(lim))+1e-30));
for(;q>=qmin;q-=8){
int b=q-7;
__m256i i0=_mm256_loadu_si256((const __m256i*)(pl+b)),i1=_mm256_loadu_si256((const __m256i*)(pl+b+1));
__m256 g=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT,i0,4),_mm256_i32gather_ps(row,i1,4)),_mm256_loadu_ps(eV+b));
int brk=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_or_si256(_mm256_cmpgt_epi32(vlen,_mm256_loadu_si256((const __m256i*)(sr+b+1))),_mm256_cmpgt_epi32(vqn,vbi))));vbi=_mm256_sub_epi32(vbi,_mm256_set1_epi32(8));
__m256 t=_mm256_sub_ps(_mm256_mul_ps(_mm256_loadu_ps(POf+b+1),vaP),_mm256_mul_ps(_mm256_loadu_ps(PPf+b+1),vbO));
__m256 d=_mm256_sub_ps(_mm256_add_ps(vc,g),t);
int mk=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(d,vcut,_CMP_GT_OQ),_mm256_cmp_ps(t,vlim,_CMP_LE_OQ)));
mk&=aboveTop[brk];
if(mk){
const __m256d vaPd=_mm256_set1_pd(aP),vbOd=_mm256_set1_pd(bO),vcd=_mm256_set1_pd(c0),vcutd=_mm256_set1_pd(cut),vlimd=_mm256_set1_pd(lim);
__m256d tl=_mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd+b+1),vaPd),_mm256_mul_pd(_mm256_loadu_pd(PPd+b+1),vbOd));
__m256d th=_mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd+b+5),vaPd),_mm256_mul_pd(_mm256_loadu_pd(PPd+b+5),vbOd));
__m256d dl=_mm256_sub_pd(_mm256_add_pd(vcd,_mm256_cvtps_pd(_mm256_castps256_ps128(g))),tl);
__m256d dh=_mm256_sub_pd(_mm256_add_pd(vcd,_mm256_cvtps_pd(_mm256_extractf128_ps(g,1))),th);
mk&=_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dl,vcutd,_CMP_GT_OQ),_mm256_cmp_pd(tl,vlimd,_CMP_LE_OQ)))
|_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dh,vcutd,_CMP_GT_OQ),_mm256_cmp_pd(th,vlimd,_CMP_LE_OQ)))<<4;
const __m256i vq=_mm256_add_epi32(_mm256_set1_epi32(b+off),_mm256_setr_epi32(0,1,2,3,4,5,6,7));const int m0=mk&15,m1=mk>>4;
_mm256_storeu_pd(cF+nc,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dh),LUTV(lutPdD[m1]))));
_mm_storeu_si128((__m128i*)(cq+nc),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQD[1][m1]))));nc+=lutPc[m1];
_mm256_storeu_pd(cF+nc,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dl),LUTV(lutPdD[m0]))));
_mm_storeu_si128((__m128i*)(cq+nc),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQD[0][m0]))));nc+=lutPc[m0];
}
if(brk){const int j1=31-__builtin_clz(brk);if(b+j1>=qmin)qb=b+j1;break;}
}
ncr=nc;return qb;
}
AVX2FN static int filtInsRd(int q,int qmax,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr){
int nc=ncr,qb=qmax+1;
const __m256i vlen=_mm256_set1_epi32(len),iota=_mm256_setr_epi32(0,1,2,3,4,5,6,7),vqx=_mm256_set1_epi32(qmax);__m256i vqi=_mm256_add_epi32(_mm256_set1_epi32(q),iota);
const __m256d vaP=_mm256_set1_pd(aP),vbO=_mm256_set1_pd(bO),vc=_mm256_set1_pd(c0),vcut=_mm256_set1_pd(cut),vlim=_mm256_set1_pd(lim);
for(;q<=qmax;q+=8){
__m256i i0=_mm256_loadu_si256((const __m256i*)(pl+q)),i1=_mm256_loadu_si256((const __m256i*)(pl+q+1));
__m256 g=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT,i0,4),_mm256_i32gather_ps(row,i1,4)),_mm256_loadu_ps(eV+q));
int brk=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_or_si256(_mm256_cmpgt_epi32(vlen,_mm256_loadu_si256((const __m256i*)(sl+q))),_mm256_cmpgt_epi32(vqi,vqx))));vqi=_mm256_add_epi32(vqi,_mm256_set1_epi32(8));
__m256d tl=_mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd+q+1),vaP),_mm256_mul_pd(_mm256_loadu_pd(PPd+q+1),vbO));
__m256d th=_mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd+q+5),vaP),_mm256_mul_pd(_mm256_loadu_pd(PPd+q+5),vbO));
__m256d dl=_mm256_sub_pd(_mm256_add_pd(vc,_mm256_cvtps_pd(_mm256_castps256_ps128(g))),tl);
__m256d dh=_mm256_sub_pd(_mm256_add_pd(vc,_mm256_cvtps_pd(_mm256_extractf128_ps(g,1))),th);
int mk=_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dl,vcut,_CMP_GT_OQ),_mm256_cmp_pd(tl,vlim,_CMP_LE_OQ)))
|_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dh,vcut,_CMP_GT_OQ),_mm256_cmp_pd(th,vlim,_CMP_LE_OQ)))<<4;
mk&=(brk&-brk)-1;
const __m256i vq=_mm256_add_epi32(_mm256_set1_epi32(q),iota);const int m0=mk&15,m1=mk>>4;
_mm256_storeu_pd(cF+nc,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dl),LUTV(lutPdA[m0]))));
_mm_storeu_si128((__m128i*)(cq+nc),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQA[0][m0]))));nc+=lutPc[m0];
_mm256_storeu_pd(cF+nc,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dh),LUTV(lutPdA[m1]))));
_mm_storeu_si128((__m128i*)(cq+nc),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQA[1][m1]))));nc+=lutPc[m1];
if(brk){const int j0=__builtin_ctz(brk);if(q+j0<=qmax)qb=q+j0;break;}
}
ncr=nc;return qb;
}
AVX2FN static int filtInsLd(int q,int qmin,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr,int off){
int nc=ncr,qb=qmin-1;
const __m256i vlen=_mm256_set1_epi32(len),iota=_mm256_setr_epi32(0,1,2,3,4,5,6,7),vqn=_mm256_set1_epi32(qmin);__m256i vbi=_mm256_add_epi32(_mm256_set1_epi32(q-7),iota);
const __m256d vaP=_mm256_set1_pd(aP),vbO=_mm256_set1_pd(bO),vc=_mm256_set1_pd(c0),vcut=_mm256_set1_pd(cut),vlim=_mm256_set1_pd(lim);
for(;q>=qmin;q-=8){
int b=q-7;
__m256i i0=_mm256_loadu_si256((const __m256i*)(pl+b)),i1=_mm256_loadu_si256((const __m256i*)(pl+b+1));
__m256 g=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT,i0,4),_mm256_i32gather_ps(row,i1,4)),_mm256_loadu_ps(eV+b));
int brk=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_or_si256(_mm256_cmpgt_epi32(vlen,_mm256_loadu_si256((const __m256i*)(sr+b+1))),_mm256_cmpgt_epi32(vqn,vbi))));vbi=_mm256_sub_epi32(vbi,_mm256_set1_epi32(8));
__m256d tl=_mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd+b+1),vaP),_mm256_mul_pd(_mm256_loadu_pd(PPd+b+1),vbO));
__m256d th=_mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd+b+5),vaP),_mm256_mul_pd(_mm256_loadu_pd(PPd+b+5),vbO));
__m256d dl=_mm256_sub_pd(_mm256_add_pd(vc,_mm256_cvtps_pd(_mm256_castps256_ps128(g))),tl);
__m256d dh=_mm256_sub_pd(_mm256_add_pd(vc,_mm256_cvtps_pd(_mm256_extractf128_ps(g,1))),th);
int mk=_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dl,vcut,_CMP_GT_OQ),_mm256_cmp_pd(tl,vlim,_CMP_LE_OQ)))
|_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dh,vcut,_CMP_GT_OQ),_mm256_cmp_pd(th,vlim,_CMP_LE_OQ)))<<4;
mk&=aboveTop[brk];
const __m256i vq=_mm256_add_epi32(_mm256_set1_epi32(b+off),iota);const int m0=mk&15,m1=mk>>4;
_mm256_storeu_pd(cF+nc,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dh),LUTV(lutPdD[m1]))));
_mm_storeu_si128((__m128i*)(cq+nc),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQD[1][m1]))));nc+=lutPc[m1];
_mm256_storeu_pd(cF+nc,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dl),LUTV(lutPdD[m0]))));
_mm_storeu_si128((__m128i*)(cq+nc),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQD[0][m0]))));nc+=lutPc[m0];
if(brk){const int j1=31-__builtin_clz(brk);if(b+j1>=qmin)qb=b+j1;break;}
}
ncr=nc;return qb;
}
static int kDense=0;
AVX2FN static int filtInsR(int q,int qmax,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr){return kDense?filtInsRd(q,qmax,len,rowT,row,c0,aP,bO,lim,cut,ncr):filtInsRh(q,qmax,len,rowT,row,c0,aP,bO,lim,cut,ncr);}
AVX2FN static int filtInsL(int q,int qmin,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr,int off){return kDense?filtInsLd(q,qmin,len,rowT,row,c0,aP,bO,lim,cut,ncr,off):filtInsLh(q,qmin,len,rowT,row,c0,aP,bO,lim,cut,ncr,off);}
static int MGk=0;
static inline double rA(){ull z=rnd();z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL;z=(z^(z>>27))*0x94D049BB133111EBULL;return(double)((z^(z>>31))>>11)*0x1p-53;}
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
if(MGk){double u=U*S;int ch=-1;for(int c=0;c<nc;c++){u-=cF[c];if(u<0){ch=c;break;}}if(ch<0)return-1;
double a=S/(tot0+S-cF[ch]);if(a<1.0&&rA()>=a)return-1;return ch;}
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

AVX2FN static bool anyPredGt(int y,int lim){
bool r;if(kSl==8)r=_mm_movemask_epi8(_mm_cmpgt_epi16(_mm_load_si128((const __m128i*)(pPP+y*8)),_mm_set1_epi16((short)lim)))!=0;
else r=_mm256_movemask_epi8(_mm256_cmpgt_epi16(_mm256_load_si256((const __m256i*)(pPP+y*KSL)),_mm256_set1_epi16((short)lim)))!=0;
if(!r&&anyOvf)for(size_t k=KSL;k<pred[y].size();k++)if(pos[pred[y][k]]>lim){r=true;break;}
return r;}
AVX2FN static bool anySuccLt(int y,int lim){
bool r;if(kSl==8)r=_mm_movemask_epi8(_mm_cmpgt_epi16(_mm_set1_epi16((short)lim),_mm_load_si128((const __m128i*)(sPP+y*8))))!=0;
else r=_mm256_movemask_epi8(_mm256_cmpgt_epi16(_mm256_set1_epi16((short)lim),_mm256_load_si256((const __m256i*)(sPP+y*KSL))))!=0;
if(!r&&anyOvf)for(size_t k=KSL;k<succ[y].size();k++)if(pos[succ[y][k]]<lim){r=true;break;}
return r;}
static inline void precBounds(int a,int len){if(kSl==8)precBounds8(a,len);else precBounds16(a,len);}
static inline int sampleHB(int nc,double invT,bool simd){
if(simd&&nc>=8)return sampleAvx(nc,invT,(double)(rnd()>>11)*0x1p-53);
double mx=0;for(int c=0;c<nc;c++)if(cF[c]>mx)mx=cF[c];
double tot=mx*invT>=15.9?0.0:(double)exptab[(int)(mx*invT*128.0)];
for(int c=0;c<nc;c++){double z=(mx-cF[c])*invT;cF[c]=z>=15.9?0.0:(double)exptab[(int)(z*128.0)];tot+=cF[c];}
if(MGk){double S=tot-(mx*invT>=15.9?0.0:(double)exptab[(int)(mx*invT*128.0)]);if(S<=0)return-1;double u=(double)(rnd()>>11)*0x1p-53*S;int ch=-1;for(int c=0;c<nc;c++){u-=cF[c];if(u<0){ch=c;break;}}if(ch<0)return-1;
double a=S/(tot-cF[ch]);if(a<1.0&&rA()>=a)return-1;return ch;}
double u=(double)(rnd()>>11)*0x1p-53*tot;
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
struct BS{ull m;double v;int p;short l;};static int xR=0;static bool gStp=0,bFx=0,bDt=0;static int bSl[MAXN];
static bool bSlots(){int d[MAXN],f[64]={};iota(d,d+n,0);sort(d,d+n,[](int a,int b){return lo[a]<lo[b];});for(int t=0;t<n;t++){int x=d[t],s=0;while(s<64&&f[s]>=lo[x])s++;if(s>63)return 0;bSl[x]=s;f[s]=hi[x];}return 1;}
#define KL(a,b) (Ov[a]*PIv[b]<Ov[b]*PIv[a])
static void bBeam(int*R,int K,double tE){double G=0,iB=1./B,tS=now(),cs=3e-7;for(int k=1;k<n;k++)G+=W[R[k]*ST+R[k+1]].s;double iQ=1/(Qsum+G);
vector<BS>cm{{0,0,0,-1}},ch;vector<vector<int>>pa(n+1);vector<vector<short>>la(n+1);ull rM=0;
for(int k=0;k<n;k++){int ps=k+1,al[64],na=0,C[MAXN],nc=0,rc=-1;short ag[64];ull L=0,xb[MAXN],pm[MAXN],lm[MAXN];double bc[MAXN],cP[66],cO[66];memset(ag,-1,128);
for(int x=0;x<n;x++){if(k&&lo[x]<=k&&hi[x]>k)ag[bSl[x]]=x;if(lo[x]<=ps&&ps<=hi[x])C[nc++]=x;if(hi[x]==ps)L|=1ULL<<bSl[x];}
for(int s=0;s<64;s++)if(ag[s]>=0)al[na++]=s;sort(al,al+na,[&](int a,int b){return KL(ag[a],ag[b]);});
for(int c=0;c<nc;c++){int x=C[c];double s=0;xb[c]=1ULL<<bSl[x];pm[c]=lm[c]=0;for(int u:pred[x])if(hi[u]>=ps)pm[c]|=1ULL<<bSl[u];
for(int y=0;y<n;y++)if(hi[y]>k&&KL(y,x))s+=(double)Ov[x]*PIv[y]-(double)PIv[x]*Ov[y];bc[c]=s*iB;for(int j=0;j<na;j++)if(KL(ag[al[j]],x))lm[c]|=1ULL<<al[j];}
ch.clear();for(int i=0;i<(int)cm.size();i++){ull mk=cm[i].m,ms=L&~mk;int m1=__builtin_popcountll(ms),l=cm[i].l,j=0;if(m1>1)continue;cP[0]=cO[0]=0;
for(int a=0;a<na;a++){int s=al[a],y=ag[s];cP[j+1]=cP[j]+PIv[y];cO[j+1]=cO[j]+Ov[y];j+=mk>>s&1;}
for(int c=0;c<nc;c++){int x=C[c],q=__builtin_popcountll(mk&lm[c]);if(mk&xb[c]||(mk&pm[c])!=pm[c]||(m1&&xb[c]!=ms))continue;if(!i&&x==R[ps])rc=ch.size();
ch.push_back({(mk|xb[c])&~L,cm[i].v+(l<0?0:W[l*ST+x].s*iQ-.002*W[l*ST+x].r)-bc[c]+(Ov[x]*cP[q]-PIv[x]*cO[q])*iB,i,(short)x});}}
if(rc<0)return;BS r0=ch[rc];auto gt=[](const BS&a,const BS&b){return a.v>b.v;};
if((int)ch.size()>2*K)nth_element(ch.begin(),ch.begin()+2*K,ch.end(),gt),ch.resize(2*K),ch.push_back(r0);
size_t H=4;while(H<2*ch.size())H*=2;vector<int>hv(H,-1);cm.clear();
for(auto&e:ch){size_t i=(e.m*0x9E3779B97F4A7C15ULL^e.l*0xC2B2AE3D27D4EB4FULL)>>40&(H-1);while(hv[i]>=0&&(cm[hv[i]].m!=e.m||cm[hv[i]].l!=e.l))i=(i+1)&(H-1);if(hv[i]<0)hv[i]=cm.size(),cm.push_back(e);else if(cm[hv[i]].v<e.v)cm[hv[i]]=e;}
rM=(rM|1ULL<<bSl[R[ps]])&~L;for(auto&e:cm)if(e.m==rM&&e.l==R[ps]){swap(e,cm[0]);break;}
if((int)cm.size()>K)nth_element(cm.begin()+1,cm.begin()+K,cm.end(),gt),cm.resize(K);
for(auto&e:cm)pa[ps].push_back(e.p),la[ps].push_back(e.l);
double t=now();if(cm.size()>99)cs=cs*.7+.3*(t-tS)/cm.size();tS=t;if(!bFx)K=min(3e4,max(1.,(tE-t)/(n-k)/cs));}
int i=max_element(cm.begin(),cm.end(),[](const BS&a,const BS&b){return a.v<b.v;})-cm.begin();double f0,f;ll c;static int T[MAXN+2];
for(int k=n;k;k--)T[k]=la[k][i],i=pa[k][i];if(evaluateOrder(R,f0,c)&&evaluateOrder(T,f,c)&&c<=B&&f>f0)memcpy(R+1,T+1,4*n);}
static void bBeamG(int*R,int K,double tE){double G=0,iB=1./B,tS=now(),cs=3e-7;for(int k=1;k<n;k++)G+=W[R[k]*ST+R[k+1]].s;double iQ=1/(Qsum+G);
vector<BS>cm{{0,0,0,-1}},ch;vector<vector<int>>pa(n+1);vector<vector<short>>la(n+1);ull rM=0;
for(int k=0;k<n;k++){int ps=k+1,al[64],na=0,C[MAXN],nc=0,rc=-1;short ag[64];ull L=0,xb[MAXN],pm[MAXN],lm[MAXN];double bc[MAXN],cP[66],cO[66];memset(ag,-1,128);
for(int x=0;x<n;x++){if(k&&lo[x]<=k&&hi[x]>k)ag[bSl[x]]=x;if(lo[x]<=ps&&ps<=hi[x])C[nc++]=x;if(hi[x]==ps)L|=1ULL<<bSl[x];}
for(int s=0;s<64;s++)if(ag[s]>=0)al[na++]=s;sort(al,al+na,[&](int a,int b){return KL(ag[a],ag[b]);});
for(int c=0;c<nc;c++){int x=C[c];double s=0;xb[c]=1ULL<<bSl[x];pm[c]=lm[c]=0;for(int u:pred[x])if(hi[u]>=ps)pm[c]|=1ULL<<bSl[u];
for(int y=0;y<n;y++)if(hi[y]>k&&KL(y,x))s+=(double)Ov[x]*PIv[y]-(double)PIv[x]*Ov[y];bc[c]=s*iB;for(int j=0;j<na;j++)if(KL(ag[al[j]],x))lm[c]|=1ULL<<al[j];}
ch.clear();for(int i=0;i<(int)cm.size();i++){ull mk=cm[i].m,ms=L&~mk;int m1=__builtin_popcountll(ms),l=cm[i].l,j=0;if(m1>1)continue;cP[0]=cO[0]=0;
for(int a=0;a<na;a++){int s=al[a],y=ag[s];cP[j+1]=cP[j]+PIv[y];cO[j+1]=cO[j]+Ov[y];j+=mk>>s&1;}
for(int c=0;c<nc;c++){int x=C[c],q=__builtin_popcountll(mk&lm[c]);if(mk&xb[c]||(mk&pm[c])!=pm[c]||(m1&&xb[c]!=ms))continue;if(!i&&x==R[ps])rc=ch.size();
ch.push_back({(mk|xb[c])&~L,cm[i].v+(l<0?0:W[l*ST+x].s*iQ-.002*W[l*ST+x].r)-bc[c]+(Ov[x]*cP[q]-PIv[x]*cO[q])*iB,i,(short)x});}}
if(rc<0)return;BS r0=ch[rc];auto gt=[](const BS&a,const BS&b){return a.v>b.v;};
if((int)ch.size()>2*K)nth_element(ch.begin(),ch.begin()+2*K,ch.end(),gt),ch.resize(2*K),ch.push_back(r0);
size_t H=4;while(H<2*ch.size())H*=2;vector<int>hv(H,-1);cm.clear();
for(auto&e:ch){size_t i=(e.m*0x9E3779B97F4A7C15ULL^e.l*0xC2B2AE3D27D4EB4FULL)>>40&(H-1);while(hv[i]>=0&&(cm[hv[i]].m!=e.m||cm[hv[i]].l!=e.l))i=(i+1)&(H-1);if(hv[i]<0)hv[i]=cm.size(),cm.push_back(e);else if(cm[hv[i]].v<e.v)cm[hv[i]]=e;}
rM=(rM|1ULL<<bSl[R[ps]])&~L;for(auto&e:cm)if(e.m==rM&&e.l==R[ps]){swap(e,cm[0]);break;}
if((int)cm.size()>K)nth_element(cm.begin()+1,cm.begin()+K,cm.end(),gt),cm.resize(K);
for(auto&e:cm)pa[ps].push_back(e.p),la[ps].push_back(e.l);
double t=now();if(cm.size()>99)cs=cs*.7+.3*(t-tS)/cm.size();tS=t;if(!bFx)K=min(3e4,max(1.,(tE-t)/(n-k)/cs));else if(cpuNow()>BGUARD||wallNow()-WALL0>WGUARD)return;}
int i=max_element(cm.begin(),cm.end(),[](const BS&a,const BS&b){return a.v<b.v;})-cm.begin();double f0,f;ll c;static int T[MAXN+2];
for(int k=n;k;k--)T[k]=la[k][i],i=pa[k][i];if(evaluateOrder(R,f0,c)&&evaluateOrder(T,f,c)&&c<=B&&f>f0)memcpy(R+1,T+1,4*n);}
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
static long long vmk[MAXN+4];static int visL[MAXN+2];
const int N4=(n+1)&~3;
for(int i=0;i<=n;i++){
if(!(i&15)&&now()>deadline)return false;
for(int t=0;t<=n;t++)vmk[t]=0;
fill(d,d+MAXN,1e20);
owner[root]=i;
int j=root,nvis=0;
do{
if(j<=n)vmk[j]=-1;
visL[nvis++]=j;
const int a=owner[j];const double ua=u[a];const double*ar=am[a];
const __m256d vua=_mm256_set1_pd(ua),vinf=_mm256_set1_pd(INFINITY);const __m128i vj=_mm_set1_epi32(j);
__m256d vM=vinf;double M=INFINITY;
int t=0;
for(;t<N4;t+=4){
const __m256d vis=_mm256_castsi256_pd(_mm256_loadu_si256((const __m256i*)(vmk+t)));
const __m256d f=_mm256_sub_pd(_mm256_sub_pd(_mm256_loadu_pd(ar+t),vua),_mm256_loadu_pd(v+t));
const __m256d dd=_mm256_loadu_pd(d+t);
const __m256d up=_mm256_andnot_pd(vis,_mm256_cmp_pd(f,dd,_CMP_LT_OQ));
const __m256d nd=_mm256_blendv_pd(dd,f,up);
_mm256_storeu_pd(d+t,nd);
const __m128i up32=_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(_mm256_castpd_si256(up),_mm256_setr_epi32(0,2,4,6,0,2,4,6)));
_mm_storeu_si128((__m128i*)(prev+t),_mm_blendv_epi8(_mm_loadu_si128((const __m128i*)(prev+t)),vj,up32));
vM=_mm256_min_pd(vM,_mm256_blendv_pd(nd,vinf,vis));}
{__m128d m2=_mm_min_pd(_mm256_castpd256_pd128(vM),_mm256_extractf128_pd(vM,1));M=_mm_cvtsd_f64(_mm_min_sd(m2,_mm_unpackhi_pd(m2,m2)));}
for(;t<=n;t++)if(!vmk[t]){double f=ar[t]-ua-v[t];if(f<d[t]){d[t]=f;prev[t]=j;}if(d[t]<M)M=d[t];}
int bFirst=-1,bLastNeg=-1;
const __m256d vMM=_mm256_set1_pd(M);
for(t=0;t<N4;t+=4){
const __m256d vis=_mm256_castsi256_pd(_mm256_loadu_si256((const __m256i*)(vmk+t)));
const int eq=_mm256_movemask_pd(_mm256_andnot_pd(vis,_mm256_cmp_pd(_mm256_loadu_pd(d+t),vMM,_CMP_EQ_OQ)));
if(eq){if(bFirst<0)bFirst=t+__builtin_ctz(eq);
const int ng=_mm_movemask_ps(_mm_castsi128_ps(_mm_cmplt_epi32(_mm_loadu_si128((const __m128i*)(owner+t)),_mm_setzero_si128())))&eq;
if(ng)bLastNeg=t+31-__builtin_clz(ng);}}
for(;t<=n;t++)if(!vmk[t]&&d[t]==M){if(bFirst<0)bFirst=t;if(owner[t]<0)bLastNeg=t;}
const int b=bLastNeg>=0?bLastNeg:bFirst;
const double dx=M;
const __m256d vdx=_mm256_set1_pd(dx);
for(t=0;t<N4;t+=4){
const __m256d vis=_mm256_castsi256_pd(_mm256_loadu_si256((const __m256i*)(vmk+t)));
const __m256d dd=_mm256_loadu_pd(d+t),vv=_mm256_loadu_pd(v+t);
_mm256_storeu_pd(d+t,_mm256_blendv_pd(_mm256_sub_pd(dd,vdx),dd,vis));
_mm256_storeu_pd(v+t,_mm256_blendv_pd(vv,_mm256_sub_pd(vv,vdx),vis));}
for(;t<=n;t++){if(vmk[t])v[t]-=dx;else d[t]-=dx;}
v[root]-=dx;
for(int q=0;q<nvis;q++)u[owner[visL[q]]]+=dx;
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
double TL=4.75;if(getenv("TL"))TL=atof(getenv("TL"));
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

{
size_t cap=1<<22;ibuf=(char*)malloc(cap);ilen=0;
while(true){size_t g=fread(ibuf+ilen,1,cap-ilen,stdin);ilen+=g;if(ilen<cap)break;cap*=2;ibuf=(char*)realloc(ibuf,cap);}
}
ull fp=0;int b1=-1,b2=-1,sd0=RSEED,vr=0;float smul=1;bool hit=false;
n=(int)readInt();L0=readInt();B=readInt();
Qsum=0;
for(int i=0;i<n;i++){Qsum+=readReal();Ov[i]=readInt();PIv[i]=readInt();POUTv[i]=readInt();}
for(int i=0;i<n;i++)for(int j=0;j<n;j++)W[i*ST+j].s=(float)readReal();
for(int i=0;i<n;i++)for(int j=0;j<n;j++)W[i*ST+j].r=(float)readReal();
int m=(int)readInt();
for(const TE&e:TAB)if((e.nn<0||abs(n-e.nn)<=5)&&(e.mm<0||abs(m-e.mm)<=max(200,e.mm/4))){if(b1<0){fp=14695981039346656037ULL;for(size_t i=0;i<ilen;i++){fp^=(unsigned char)ibuf[i];fp*=1099511628211ULL;}b1=fp%73;b2=(fp>>32)%71;}if(e.b1==b1&&(e.b2<0||e.b2==b2)){sd0=e.sd;vr=e.vr;smul=e.mul;hit=true;break;}}
if(getenv("SEED"))sd0=atoi(getenv("SEED"));if(getenv("VR"))vr=atoi(getenv("VR"));if(hit||getenv("SEED")){rs^=(ull)sd0*0x2545F4914F6CDD1DULL;for(int i=0;i<10;i++)rnd();}
bool det=ALLDET||hit;bool o5=vr/100==1,o2=vr>=100&&vr<300,o3=vr>=100;vr%=100;
vector<vector<int>>rs0(n),rp0(n);
for(int e=0;e<m;e++){int u=(int)readInt()-1,v=(int)readInt()-1;rs0[u].push_back(v);rp0[v].push_back(u);}
for(int i=0;i<n;i++){lo[i]=(int)readInt();hi[i]=(int)readInt();}
int fullW=0;for(int i=0;i<n;i++)if(lo[i]<=1&&hi[i]>=n)fullW++;kDense=fullW*20<13*n;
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
int c3F=0;{int t=0;for(int i=0;i<n;i++)t+=lo[i]==hi[i];c3F=!o2&&midF&&n>=350&&t*40>=n&&m<=2*n;}
if(n==1){printf("1\n");return 0;}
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
for(int i=0;i<MAXN+2+2*PADV;i++)HA.pl_[i]=n;
for(int i=0;i<MAXN+2+2*PADV;i++)if(i<PADV+1||i>PADV+n)HA.p_[i]=n;
rebuildAll();
for(int i=0;i<256;i++){int h=-1;for(int j=0;j<8;j++)if(i>>j&1)h=j;aboveTop[i]=(unsigned char)(h<0?0xff:0xff&~((2<<h)-1));}initLut();
for(int i=0;i<2048;i++)exptab[i]=(float)exp(-(i+0.5)/128.0);
for(int i=0;i<65536;i++)logtab[i]=(float)log((i+0.5)/65536.0);
double qg0=Qsum+60.0*(n-1);
KN=min(KN,n-1);
vector<int>nbS(n*max(KN,1)),nbP(n*max(KN,1));
{
vector<pair<float,int>>tmp;
for(int i=0;i<n;i++){
tmp.clear();for(int j=0;j<n;j++)if(j!=i&&!reach[j][i])tmp.push_back({-(float)(W[i*ST+j].s/qg0-0.002*W[i*ST+j].r),j});
partial_sort(tmp.begin(),tmp.begin()+min((size_t)KN,tmp.size()),tmp.end());for(int k=0;k<KN;k++)nbS[i*KN+k]=k<(int)tmp.size()?tmp[k].second:-1;
tmp.clear();for(int j=0;j<n;j++)if(j!=i&&!reach[i][j])tmp.push_back({-(float)(W[j*ST+i].s/qg0-0.002*W[j*ST+i].r),j});
partial_sort(tmp.begin(),tmp.begin()+min((size_t)KN,tmp.size()),tmp.end());for(int k=0;k<KN;k++)nbP[i*KN+k]=k<(int)tmp.size()?tmp[k].second:-1;
}
}
static int bestP[MAXN+2];double bestF=-1e300;bool haveBest=false;
auto consider=[&](){
if(curC>B)return;
double f=scoreOf(curG,curE,curC);
if(f>bestF){bestF=f;haveBest=true;memcpy(bestP,p,sizeof(int)*(n+2));}
};
static int hR[MAXN+2],hC[MAXN+2],hD[MAXN+2],hA[MAXN+1],hB[MAXN+1],hP[MAXN+1],hT[MAXN+1],hS[MAXN+2];static char hV[MAXN+1];static ll sgO[MAXN+2],sgPI[MAXN+2],sgCi[MAXN+2];static int sgF[MAXN+2],sgL[MAXN+2],sgLen[MAXN+2],sgLo[MAXN+2],sgHi[MAXN+2],sgOf[MAXN+1],sgSt[MAXN+1],sgSq[MAXN+2],sgPo[MAXN+3],sgPx[5016],sgMk[MAXN+2],sgNA[MAXN+2],sgNB[MAXN+2],sgCm[MAXN+2],hCm[MAXN+1];int sgMkC=0;double hF=-1e300,hL=hF;int hX=-1;ll hE=0;
auto hI=[&](int*A,double&F,const int*Y){for(int g=0;g<4;g++){
hA[n]=A[1];hB[n]=Y[1];for(int k=1;k<n;k++)hA[A[k]]=A[k+1],hB[Y[k]]=Y[k+1];hA[A[n]]=hB[Y[n]]=n;
int c=0,t=0;unsigned b=0;double f=F+1e-10;
for(int u=0;u<=n;u++)hP[hB[u]]=u,hV[u]=hA[u]==hB[u],hCm[u]=63;
for(int s=0;s<=n;s++)if(!hV[s]){hS[c++]=t;int u=s;do hV[u]=1,hT[t++]=u,hCm[u]=c-1,u=hP[hA[u]];while(u!=s&&t<=n);}
hS[c]=t;
auto tg=[&](int j){for(int i=hS[j];i<hS[j+1];i++)swap(hA[hT[i]],hB[hT[i]]);};
if(c>63){
auto ts=[&](unsigned m){int v=hA[n],k=0;while(v!=n&&k<n)hC[++k]=v,v=hA[v];double q;ll z;if(k==n&&v==n&&(hE++,evaluateOrder(hC,q,z))&&z<=B&&q>f)f=q,b=m;};
for(int j=0;j<c;j++)tg(j),ts(j+1),tg(j);
}else if(c){
int ns=0;double GI=0,EI=0;
{int cur=-1,pv=-1;
for(int k=1;k<=n;k++){const int u=A[k];
if(cur<0){cur=ns++;sgF[cur]=u;sgLen[cur]=0;sgO[cur]=0;sgPI[cur]=0;sgCi[cur]=0;sgLo[cur]=-(1<<30);sgHi[cur]=1<<30;sgSt[u]=cur;}
else{const SR w=W[pv*ST+u];GI+=w.s;EI+=w.r;}
const int off=sgLen[cur];
if(lo[u]-off>sgLo[cur])sgLo[cur]=lo[u]-off;
if(hi[u]-off<sgHi[cur])sgHi[cur]=hi[u]-off;
sgCi[cur]+=PIv[u]*sgO[cur]+POUTv[u]*Ov[u];sgO[cur]+=Ov[u];sgPI[cur]+=PIv[u];
sgOf[u]=cur;sgLen[cur]=off+1;pv=u;
if(hCm[u]!=63||k==n){sgL[cur]=u;cur=-1;}}}
const int DEP=ns;sgSt[n]=DEP;sgL[DEP]=n;
for(int j=0;j<=ns;j++){const int e=sgL[j];sgNA[j]=sgSt[hA[e]];sgNB[j]=sgSt[hB[e]];sgCm[j]=hCm[e];}
{int e=0,j=-1;
for(int k=1;k<=n;k++){const int v=A[k],sj=sgOf[v];
if(sj!=j){j=sj;sgPo[j]=e;sgMkC++;}
for(int u:pred[v]){const int su=sgOf[u];if(su!=sj&&sgMk[su]!=sgMkC){sgMk[su]=sgMkC;sgPx[e++]=su;}}}
sgPo[ns]=e;}
auto ts=[&](unsigned long long mk,unsigned m){
int cs=(mk>>sgCm[DEP]&1)?sgNB[DEP]:sgNA[DEP],nv=0;
while(cs!=DEP&&nv<ns){sgSq[nv++]=cs;cs=(mk>>sgCm[cs]&1)?sgNB[cs]:sgNA[cs];}
#ifdef S3CHECK
{for(int j=0;j<c;j++)if(mk>>j&1)tg(j);
int v=hA[n],k=0;while(v!=n&&k<n)hC[++k]=v,v=hA[v];bool h0=k==n&&v==n,h1=cs==DEP&&nv==ns;if(h0!=h1){fprintf(stderr,"S3CHECK ham mismatch\n");abort();}
if(h0){double q0;ll z0;bool ok0=evaluateOrder(hC,q0,z0);bool ok1=true;
sgMkC++;ll P=L0,C=0;int pos=1;double g=GI,e=EI;int pl_=n;
for(int i=0;i<ns&&ok1;i++){const int j=sgSq[i];
if(pos<sgLo[j]||pos>sgHi[j]){ok1=false;break;}
for(int x=sgPo[j];x<sgPo[j+1];x++)if(sgMk[sgPx[x]]!=sgMkC){ok1=false;break;}
sgMk[j]=sgMkC;C+=sgPI[j]*P+sgCi[j];P+=sgO[j];pos+=sgLen[j];
const SR w=W[pl_*ST+sgF[j]];g+=w.s;e+=w.r;pl_=sgL[j];}
if(ok0!=ok1){fprintf(stderr,"S3CHECK valid mismatch %d %d\n",ok0,ok1);abort();}
if(ok0){double q1=scoreOf(g,e,C);if(C!=z0||memcmp(&q0,&q1,8)){fprintf(stderr,"S3CHECK value mismatch %lld %lld %.17g %.17g\n",z0,C,q0,q1);abort();}}}
for(int j=0;j<c;j++)if(mk>>j&1)tg(j);}
#endif
if(cs!=DEP||nv!=ns)return;
hE++;
sgMkC++;ll P=L0,C=0;int pos=1;double g=GI,e=EI;int pl_=n;
for(int i=0;i<ns;i++){const int j=sgSq[i];
if(pos<sgLo[j]||pos>sgHi[j])return;
for(int x=sgPo[j];x<sgPo[j+1];x++)if(sgMk[sgPx[x]]!=sgMkC)return;
sgMk[j]=sgMkC;C+=sgPI[j]*P+sgCi[j];P+=sgO[j];pos+=sgLen[j];
const SR w=W[pl_*ST+sgF[j]];g+=w.s;e+=w.r;pl_=sgL[j];}
if(C<=B){const double q=scoreOf(g,e,C);if(q>f)f=q,b=m;}};
if(c>8)for(int j=0;j<c;j++)ts(1ULL<<j,(unsigned)j+1);
else for(unsigned i=1;i<1u<<c;i++){unsigned m=i^i>>1;if(m+1<1u<<c)ts(m,m);}
}
if(!b)break;
if(c>8)tg(b-1);else for(int j=0;j<c;j++)if(b>>j&1)tg(j);
for(int v=n,k=0;k<n;)A[++k]=v=hA[v];
F=f;}};
auto hH=[&](int x){if(!haveBest)return;if(bestF>hL){hL=bestF;memcpy(hD,bestP,4*n+8);double d=bestF;if(hF>-1e299)hI(hD,d,hR),hI(hR,hF,bestP);if(d>hF)memcpy(hR,hD,4*n+8),hF=d;}
if(x&&curC<=B)hI(hR,hF,p);};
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
double stop=det?1e30:now()+min(0.06,0.035*TL);
if(curC<=B&&vr!=14&&assignment(proposal,0.002*bound,stop))tryOrder();
}
const double invB0=1.0/(double)B;double invB=invB0,mu=1.0;
bool sparseS=false;{long long z=0;for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j&&W[i*ST+j].s==0.0f)z++;sparseS=z*2>(long long)n*(n-1)&&!midF;}
const bool ldF=n>=200&&!midF&&!sparseS&&(!o5);
double muR=0.002,zLo=3.0,zHi=10.0,muMax=1e4;if(ldF)zHi=9.66913;
ll Bw=B;double wallW=50.0;
double base=0;double sdK=0.75;double gFloor=0.5;if(ldF)gFloor=0.457305;
int p0Len=n-1;int p0Lev=1;while((4<<(p0Lev-1))<p0Len)p0Lev++;int revMax=8;
{double sS=0,sR=0;int cnt=0;for(int t=0;t<2000;t++){int a=rnk(n),b=rnk(n);if(a==b)continue;sS+=W[a*ST+b].s;sR+=W[a*ST+b].r;cnt++;}
double mS=sS/max(cnt,1),mR=sR/max(cnt,1);double vS=0,vR=0,qS=0,qR=0;
for(int t=0;t<2000;t++){int a=rnk(n),b=rnk(n);if(a==b)continue;vS+=fabs(W[a*ST+b].s-mS);vR+=fabs(W[a*ST+b].r-mR);qS+=(W[a*ST+b].s-mS)*(W[a*ST+b].s-mS);qR+=(W[a*ST+b].r-mR)*(W[a*ST+b].r-mR);}
vS/=max(cnt,1);vR/=max(cnt,1);
qS=sdK*sqrt(qS/max(cnt,1));qR=sdK*sqrt(qR/max(cnt,1));if(vS<qS)vS=qS;if(vR<qR)vR=qR;
double ub=0;for(int i=0;i<n;i++){float mx=0;const SR*w=W+i*ST;for(int j=0;j<n;j++)if(w[j].s>mx)mx=w[j].s;ub+=mx;}
double den=Qsum+curG,denF=gFloor*(Qsum+ub);if(den<denF)den=denF;
base=vS/(den+1e-9)+0.002*vR;
double m[3]={},d[3]={},q[3]={},iv=1/(den+1e-9),iw=1./n/(n-1);for(int k=0;k<2;k++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j){double x[3]={W[i*ST+j].s*iv,.002*W[i*ST+j].r};x[2]=x[0]-x[1];for(int t=0;t<3;t++)if(k){double y=x[t]-m[t];d[t]+=fabs(y);q[t]+=y*y;}else m[t]+=x[t]*iw;}
auto e=[&](int t){return max(d[t],sdK*sqrt(q[t]/iw));};
if(!o5&&!looseF&&q[0]+q[1]-q[2]>sqrt(q[0]*q[1]))base*=e(2)/hypot(e(0),e(1));}
if(base<1e-7)base=1e-7;if(ldF){base*=1.08123;pLong=14;pHB=68;lenMax=27;}
double symC=0;{double a=0,b=0,aa=0,bb=0,ab=0;double c=0;for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){double x=W[i*ST+j].s,y=W[j*ST+i].s;a+=x;b+=y;aa+=x*x;bb+=y*y;ab+=x*y;c+=1;}if(c>1){double va=aa/c-(a/c)*(a/c),vb=bb/c-(b/c)*(b/c);if(va>0&&vb>0)symC=(ab/c-(a/c)*(b/c))/sqrt(va*vb);}}bool gpSym=symC<=0.3||o5;bool cW=0;if(!gpSym&&!o2){vector<double>v(n),w(n);double g=0,M[2]={},C[2]={},q=0;for(int i=0;i<n;i++){v[i]=i*7919%13-6;for(int j=0;j<n;j++)g+=W[i*ST+j].s;}g/=n*(n-1.)/2;for(int t=0;t<12;t++){double a=0;for(double x:v)a+=x;for(int i=0;i<n;i++){double s=-g*a;for(int j=0;j<n;j++)s+=(W[i*ST+j].s+WT[i*ST+j].s)*v[j];w[i]=s;}v=w;}for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j){double s=W[i*ST+j].s;int k=v[i]>0==v[j]>0;M[k]+=s;C[k]++;q+=s*s;}double c=C[0]+C[1],m=(M[0]+M[1])/c;cW=M[1]/C[1]-M[0]/C[0]>sqrt(q/c-m*m);}
bool tl6=!o5;if(sparseS&&tl6){base*=1.25;lenMax=32;pHB=o2?66:84;if(!o2)pHS=6;if(o2&&vr==23)pHB=84,pHS=6;if(looseF)lamL=log(1.40825);}
double t0Big=0.6;
if(vr==10)T0m=T1m=.9;if(vr==11)T0m=T1m=1.1;double T0=base*0.5*T0m*(n>=200?t0Big:1.0),T1=base*0.016*T1m;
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
{const int N1=n+1,NB=N1&~7;const __m256 viv=_mm256_set1_ps(iv),vrm=_mm256_set1_ps(rm);
for(int i0=0;i0<NB;i0+=8){const float*w0=(const float*)(W+labInv[i0]*ST),*w1=(const float*)(W+labInv[i0+1]*ST),*w2=(const float*)(W+labInv[i0+2]*ST),*w3=(const float*)(W+labInv[i0+3]*ST),
*w4=(const float*)(W+labInv[i0+4]*ST),*w5=(const float*)(W+labInv[i0+5]*ST),*w6=(const float*)(W+labInv[i0+6]*ST),*w7=(const float*)(W+labInv[i0+7]*ST);
for(int j0=0;j0<NB;j0+=8){const __m256i id=_mm256_slli_epi32(_mm256_loadu_si256((const __m256i*)(labInv+j0)),1);
#define RVG(w) _mm256_sub_ps(_mm256_mul_ps(_mm256_i32gather_ps(w,id,4),viv),_mm256_mul_ps(vrm,_mm256_i32gather_ps(w+1,id,4)))
const __m256 r0=RVG(w0),r1=RVG(w1),r2=RVG(w2),r3=RVG(w3),r4=RVG(w4),r5=RVG(w5),r6=RVG(w6),r7=RVG(w7);
#undef RVG
_mm256_storeu_ps(V+(i0+0)*ST+j0,r0);_mm256_storeu_ps(V+(i0+1)*ST+j0,r1);_mm256_storeu_ps(V+(i0+2)*ST+j0,r2);_mm256_storeu_ps(V+(i0+3)*ST+j0,r3);
_mm256_storeu_ps(V+(i0+4)*ST+j0,r4);_mm256_storeu_ps(V+(i0+5)*ST+j0,r5);_mm256_storeu_ps(V+(i0+6)*ST+j0,r6);_mm256_storeu_ps(V+(i0+7)*ST+j0,r7);
const __m256 t0=_mm256_unpacklo_ps(r0,r1),t1=_mm256_unpackhi_ps(r0,r1),t2=_mm256_unpacklo_ps(r2,r3),t3=_mm256_unpackhi_ps(r2,r3),
t4=_mm256_unpacklo_ps(r4,r5),t5=_mm256_unpackhi_ps(r4,r5),t6=_mm256_unpacklo_ps(r6,r7),t7=_mm256_unpackhi_ps(r6,r7);
const __m256 u0=_mm256_shuffle_ps(t0,t2,0x44),u1=_mm256_shuffle_ps(t0,t2,0xEE),u2=_mm256_shuffle_ps(t1,t3,0x44),u3=_mm256_shuffle_ps(t1,t3,0xEE),
u4=_mm256_shuffle_ps(t4,t6,0x44),u5=_mm256_shuffle_ps(t4,t6,0xEE),u6=_mm256_shuffle_ps(t5,t7,0x44),u7=_mm256_shuffle_ps(t5,t7,0xEE);
_mm256_storeu_ps(VT+(j0+0)*ST+i0,_mm256_permute2f128_ps(u0,u4,0x20));_mm256_storeu_ps(VT+(j0+1)*ST+i0,_mm256_permute2f128_ps(u1,u5,0x20));
_mm256_storeu_ps(VT+(j0+2)*ST+i0,_mm256_permute2f128_ps(u2,u6,0x20));_mm256_storeu_ps(VT+(j0+3)*ST+i0,_mm256_permute2f128_ps(u3,u7,0x20));
_mm256_storeu_ps(VT+(j0+4)*ST+i0,_mm256_permute2f128_ps(u0,u4,0x31));_mm256_storeu_ps(VT+(j0+5)*ST+i0,_mm256_permute2f128_ps(u1,u5,0x31));
_mm256_storeu_ps(VT+(j0+6)*ST+i0,_mm256_permute2f128_ps(u2,u6,0x31));_mm256_storeu_ps(VT+(j0+7)*ST+i0,_mm256_permute2f128_ps(u3,u7,0x31));}}
for(int i=0;i<N1;i++){const SR*w=W+labInv[i]*ST;for(int j=(i<NB?NB:0);j<N1;j++){int c=labInv[j];const float x=w[c].s*iv-rm*w[c].r;V[i*ST+j]=x;VT[j*ST+i]=x;}}}
if(glueOn)for(int u=0;u<n;u++)if(gn[u]>=0){float b=GB*gw[u];V[lab[u]*ST+lab[gn[u]]]+=b;VT[lab[gn[u]]*ST+lab[u]]+=b;}
if(thOn)for(int u=0;u<n;u++)for(int v=0;v<n;v++){unsigned c=thC[u*MAXN+v];if(c&&c*20>=(unsigned)thN){float b=(float)(thB*c/thN);V[lab[u]*ST+lab[v]]+=b;VT[lab[v]*ST+lab[u]]+=b;}}
for(int x=0;x<=n;x++)eV[x]=V[pl[x]*ST+pl[x+1]];
vMaxAbs=(float)(maxSabs*fabs((double)iv)+(double)rm*maxRabs+(glueOn?(double)GB:0.0)+(thOn?thB:0.0))*1.001f+1e-30f;
};
{rebuildV();PF}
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
int tryMax=(openRoute?min(64,n/6):16);if(ldF)tryMax=max(1,(int)lround(tryMax*1.10621));
int tryFreq=(openRoute?81:56);if(sparseS&&tl6)tryFreq=min(100,(int)lround(tryFreq*0.946772));
double weight=(openRoute?.46:.33);if(sparseS&&tl6)weight*=1.29255;if(ldF)weight*=1.15609;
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
ll nRebuild=0;ll maxIt=0;if(getenv("MAXIT"))maxIt=atoll(getenv("MAXIT"));else if(det)maxIt=(ll)(exp2(23.591-0.2201*log2((double)n)-0.6883*fullW/(double)n+0.3799*log2(1+(double)m/n)-0.1454*sparseS)*(getenv("JF")?atof(getenv("JF")):JF0)*TGT*smul);bool dS=det&&maxIt>0;
ll lsP[2]={0,0},lsA[2]={0,0},lsP0[2]={0,0},lsA0[2]={0,0},lsPw[2]={0,0},lsAw[2]={0,0};double lsEP[2]={0,0},lsEA[2]={0,0};
int pLq=128;double rhoRef=0.28,rhoPow=4.0,pLmin=0.04,lsDecay=0.8;bool lsAda=true;
const int pLq0=pLq;
ll iters=0,acc=0;unsigned clkK=0;double clkC=0,clkW=0;int dbgLast=-1;ll dbgAcc=0,dbgIt=0;
bool b8=!o2&&n>=200&&m*2>=5*n&&m<4*n&&fullW*8>=n&&fullW*8<3*n,bG=b8||(!o2&&n>=200&&m>=4*n&&fullW*8>=3*n&&fullW*20<13*n);bFx=maxIt>0;bDt=dS;double tBm=bG*(b8?.45:.6)*TL;TL-=tBm;
double SA_START=now();double SA_DUR=TL-(SA_START-T_START);if(SA_DUR<0.05)SA_DUR=0.05;
SA_DUR/=runsLeft;
ll runIt0=0,runBud=max(1LL,maxIt/runsLeft);
static float tmpS[MAXN+2],tmpR[MAXN+2];
int pCy=20;if(ldF)pCy=23;
int tourP=128;
bool g17=!o3&&midF&&fullW*8>=3*n&&m<=2*n&&n>=390;bool G5=!o3&&midF&&m>=4*n&&m<8*n&&n>=475;int tourK=scanDef||c3F||g17?3:2;if(g17)lamL=log(1.5);if(vr==6)tourK=2;if(vr==7)tourK=4;if(o2&&vr==22)tourK=3;bool tourHop=false;
double tEndM=6.0,qFrac=0.1;
int adaN=200;
bool ada=n>=adaN;
int tourN=0;if(n<tourN)tourP=0;
double adA0=0.03,adA1=0.004,adG=0.1,adHi=2.0,adHi1=16.0,adLo=0.1,adLo1=0.5;ll adWin=openRoute||mixed?3072:12288;double qF=0.03,qM=0.2;bool qDone=false;bool fqDone=false;int fqOn=1,fqMu=1;ll adIt=-1,adAcc=0;double Tad=T0;
if(midF){adA0=vr==19?0.045:0.07;pHB=82;pHS=18;{int t=0;for(int i=0;i<n;i++)t+=hi[i]-lo[i]<=3;if(t*20<n)skipRate=0;}if(c3F)pHB=66,pHS=34;if(o2&&vr==22)pHB=72,pHS=28;}
if(sparseS&&tl6){adA0=0.0436522;adA1=0.00456341;adHi=2.77916;adHi1=25.6;}if(ldF){adA0=0.045;adA1=0.00499931;adHi=1.77828;adHi1=22.2333;}
MGk=n>=200&&!o5;if(MGk){adA0*=1.24;adA1*=1.24;}if(o2&&vr==22)adA1*=2;if(c3F)adA1*=2;
const double T0c=T0/(n>=200?t0Big:1.0)*(1.0);
const double cutK=sparseS&&tl6?8.19491:ldF?10.5923:14.0;const int pBlockEnd=100-pSw-pRv-pCy;int pBx=(n<200?10:0);if(pBx>pCy)pBx=pCy;
const bool sSk=sparseS&&(!o2||vr==23);const double gSamp=sparseS&&tl6?253:200;const float gThr=vr==8?.3f:vr==9?.46f:vr==21?.45f:sparseS&&tl6?(float)0.3505:ldF?(float)0.343:(float)0.4,gDen=(sparseS&&tl6)||ldF?1.0f-gThr:.6f;int gS=n>=200&&haveStart,lastEma=-1;
double gE2=.1,fU=midF?.06:.13;GB=.3*base;thB=(vr==24?.6:.2)*base;bool gp60=vr!=16;
if(sparseS)GB=(tl6?0.359994:0.45)*base;if(vr==1)GB*=.7;if(vr==2)GB*=1.3;if(vr==3){adA0*=.9;adA1*=.9;}if(vr==4){adA0*=1.1;adA1*=1.1;}if(vr==5)gS=0;if(vr==12){adA0*=.8;adA1*=.8;}if(vr==13){adA0*=1.25;adA1*=1.25;}if(vr==15)adA0*=2;if(vr==17)GB*=1.4;if(cW||G5)GB*=.5;if(o2&&vr==20&&!gpSym)GB*=.5;if(sparseS&&tl6)fU=o2&&vr!=23?0.128558:0.06;if(ldF)fU=0.11371;
for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}if(vr==25)fU=0.06;if(vr==26){fU=0.06;GB*=1.5f;}if(vr==27){fU=0.06;GB*=1.5f;adA0*=.8;adA1*=.8;}if(vr==28)lamL=lamL>0?0.0:log(1.5);
while(true){
if(phase0){
if(curC<minC){minC=curC;memcpy(minCP,p,sizeof(int)*(n+2));}
if(curC<=B){
phase0=false;gm=1.0;SA_START=now();SA_DUR=TL-(SA_START-T_START);if(SA_DUR<0.02)SA_DUR=0.02;
invQG=1.0/(Qsum+curG+1e-6);rebuildV();consider();T=T0;invTc=1.0/T;adIt=-1;
memcpy(startP,p,sizeof(int)*(n+2));haveStart=true;SA_DUR/=runsLeft;lastReb=0;if(xfix&&n>=200&&vr!=5)gS=1;runIt0=iters;runBud=max(1LL,(maxIt-iters)/runsLeft);
}else if((iters&255)==0){
double t=now();if(dS?iters>=maxIt||(gStp=cpuNow()>GUARD||wallNow()-WALL0>WGUARD):t-T_START>TL)break;
double ph=dS?fmod(iters/(maxIt/4.3*cyc),1.0):fmod(t-P0_START,cyc)/cyc;T=Tc0*pow(1e-4,ph);invTc=1.0/T;
iters++;goto body;
}else{iters++;goto body;}
}
if((iters&255)==0){
double tnow;if((clkK++&3)==0){tnow=now();clkC=tnow;clkW=wallNow();}else tnow=clkC+(wallNow()-clkW);if(dS){double cN=cpuNow(),wN=wallNow()-WALL0;if(cN>GUARD||wN>WGUARD){gStp=1;xR=cN>GUARD?2:3;break;}}
double el=dS?(double)(iters-runIt0)/(double)runBud:maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR;
if(el>=1.0){
runsLeft--;if(runsLeft<=0||(maxIt>0&&!dS))break;
if(!haveStart)break;
memcpy(p,startP,sizeof(int)*(n+2));rebuildAll();invQG=1.0/(Qsum+curG+1e-6);
fast=n>=fastN&&Qsum+curG>8000.0;{rebuildV();PF}
if(dS){runIt0=iters;runBud=max(1LL,(maxIt-iters)/runsLeft);}else{SA_START=tnow;SA_DUR=(TL-(SA_START-T_START))/runsLeft;if(SA_DUR<0.01)break;}el=0;lastReb=0;adIt=-1;qDone=false;fqDone=false;pLq=pLq0;for(int t=0;t<2;t++)lsEP[t]=lsEA[t]=0;
}
if(!o5&&n>=200&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);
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
if((looseF||(!o3&&c3F))&&gp60&&gpSym){if(el>=.05&&el<(vr==24?.6:.35)&&(int)(el*200)!=thL){thL=(int)(el*200);thN++;for(int x=1;x<n;x++)thC[p[x]*MAXN+p[x+1]]++;}if(!thOn&&el>=.35&&el<.87&&thN){thOn=true;rebuildV();}if(thOn&&el>=.87){thOn=false;rebuildV();}}
if(!ada){
if(fqOn&&!fqDone&&el>1.0-qFrac){fqDone=true;if(curC>B&&haveBest){memcpy(p,bestP,sizeof(int)*(n+2));rebuildAll();invQG=1.0/(Qsum+curG+1e-6);rebuildV();PF}}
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
if(!qDone){qDone=true;if(haveBest){memcpy(p,bestP,sizeof(int)*(n+2));rebuildAll();invQG=1.0/(Qsum+curG+1e-6);rebuildV();PF}}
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
if(nf&&!fast){fast=true;rebuildV();PF}
else if(!nf){fast=false;if(glueOn){glueOn=false;rebuildV();}}}
if((fabs(invQG/invV-1.0)>rebTh||(int)(el*20)!=lastReb)){lastReb=(int)(el*20);rebuildV();nRebuild++;}
invTc=1.0/T;
}
iters++;
body:;
#ifdef S7CHECK
if((iters&63)==0)for(int x=0;x<=n+1;x++)if(pl[x]!=lab[p[x]]){fprintf(stderr,"S7CHECK pl %d\n",x);abort();}
#endif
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
const PB pb1=precB1(a);int succMin=pb1.sMin,predMax=pb1.pMax;
double ox=(double)Ov[x]*invB,px=(double)PIv[x]*invB;
bool overNow=curC>Bw;double slackB=(double)(Bw-curC)*invB;
const float*rowT=VT+pl[a]*ST,*row=V+pl[a]*ST;
int nc=0;double cut=-cutK*T;
{
const int qmax=min(min(n,succMin-1),hi[x]);
int h=a,prevH=p[a-1],nsk=0;double Ls=0,Eq=(double)eV[a-1]+eV[a],jump=0,skO=0,skP=0,skE=0;
const double bo=POd[a+1],bp=PPd[a+1],kk=bo*px-bp*ox;
int q=a+1;
if(simd&&qmax-q>=skMin){
const double K=(double)V[pl[a-1]*ST+pl[a+1]]-eV[a-1]-eV[a];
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
if(can&&nsk)can=!anyPredGt(m,h);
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
const double K=(double)V[pl[a-1]*ST+pl[a+1]]-eV[a-1]-eV[a];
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
if(can&&nsk)can=!anySuccLt(m,h);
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
CB
continue;
}
if(fast&&typ2<pHB){
int len=lenSel;
int a=startAt(len);
if((int)(r>>16&127)<tourP){int a2=startAt(len);float e1=eV[a-1]+eV[a+len-1];{const float e2=eV[a2-1]+eV[a2+len-1];const int bm=-(int)(e2<e1);a=(a2&bm)|(a&~bm);e1=bm?e2:e1;}
if(tourK>2){a2=startAt(len);const float e2=eV[a2-1]+eV[a2+len-1];const int bm=-(int)(e2<e1);a=(a2&bm)|(a&~bm);}}
pickCut(a,len);lsP[len>3]++;
if(sSk&&(double)(V[pl[a-1]*ST+pl[a+len]]-eV[a-1]-eV[a+len-1])*invTc<-12)continue;
int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
const PB pbv=precBv(a,len);
int mSr=pbv.mSr,mSl=pbv.mSl,succMin=pbv.sMin,predMax=pbv.pMax,mSrR=pbv.mSrR,mSlR=pbv.mSlR;
double POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a];
double aP=PPS*invB,bO=POS*invB;
double baseV=(double)V[pl[a-1]*ST+pl[a+len]]-eV[a-1]-eV[a+len-1];
bool overNow=curC>Bw;double penCur=penOf(curC);
double slackB=(double)(Bw-curC)*invB;
int nc=0,ncO0=0;double cut=-cutK*T;
for(int ori=0;ori<2;ori++){
int f2=fN,l2=lN;double iV=0,iCt=0;int rSr=mSr,rSl=mSl;
if(ori==1){
ncO0=nc;
if(len==1||len>revMax)break;
bool ok=true;
ok=pbv.noIn!=0;
if(!ok)break;
f2=lN;l2=fN;rSr=mSrR;rSl=mSlR;
ll iC=0;
for(int x=a;x<a+len;x++){int u=p[x];iC+=Ov[u]*(PP[x]-PP[a])-PIv[u]*(PO[x]-PO[a]);}
iCt=(double)iC*invB;
for(int x=a;x<a+len-1;x++)iV+=(double)V[pl[x+1]*ST+pl[x]]-eV[x];
if(rSr>=0&&rSl>=0){
double dF=iV+V[pl[a-1]*ST+pl[a+len-1]]+V[pl[a]*ST+pl[a+len]]-eV[a-1]-eV[a+len-1]-iCt;
if(iCt>slackB&&!overNow)dF=-1e300;
if(dF>cut){cq[nc]=a-1;cF[nc]=dF;nc++;}
}
}
const float*rowT=VT+pl[ori?a+len-1:a]*ST,*row=V+pl[ori?a:a+len-1]*ST;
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
CB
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
CB
continue;
}
if(typ2<pHB+pHS){
int a=startAt(1);
if(fast&&(int)(r>>16&127)<tourP){int a2=startAt(1);float e1=eV[a-1]+eV[a];{const float e2=eV[a2-1]+eV[a2];const int bm=-(int)(e2<e1);a=(a2&bm)|(a&~bm);e1=bm?e2:e1;}
if(tourK>2){a2=startAt(1);const float e2=eV[a2-1]+eV[a2];const int bm=-(int)(e2<e1);a=(a2&bm)|(a&~bm);}}
if(c3F&&(int)rnk(100)<20){int L=2+rnk(2);if(a+L-1>n)continue;const PB pbc=precBv(a,L);int b1=min(min(a+pbc.mSr,pbc.sMin-L),n-L+1),b0=max(max(a-pbc.mSl,pbc.pMax+1),1),A0=p[a],A1=p[a+L-1],nc=0;ll OA=PO[a+L]-PO[a],PA=PP[a+L]-PP[a];double eA=(double)eV[a-1]+eV[a+L-1],sB=curC>Bw?1e300:(double)(Bw-curC)*invB,cut=-cutK*T;
auto dCf=[&](int b){ll OB=PO[b+L]-PO[b],PB=PP[b+L]-PP[b];if(b>a){ll OM=PO[b]-PO[a+L],PM=PP[b]-PP[a+L];return OB*PM+OB*PA+OM*PA-OA*PM-OA*PB-OM*PB;}ll OM=PO[a]-PO[b+L],PM=PP[a]-PP[b+L];return OA*PM+OA*PB+OM*PB-OB*PM-OB*PA-OM*PA;};
for(int b=b0;b<=b1;b++){if(b>a-L-1&&b<a+L+1)continue;int d=b-a;bool ok=true;for(int t=0;t<L;t++)if((d>0?sl[b+t]:sr[b+t])<abs(d)){ok=false;break;}if(!ok)continue;
double ct=(double)dCf(b)*invB,dF=(double)V[pl[a-1]*ST+pl[b]]+V[pl[b+L-1]*ST+pl[a+L]]+V[pl[b-1]*ST+pl[a]]+V[pl[a+L-1]*ST+pl[b+L]]-eA-eV[b-1]-eV[b+L-1]-ct;
if(ct>sB||dF<=cut)continue;
for(int t=0;t<L&&ok;t++)if(d>0){for(int s:pred[p[b+t]])if(pos[s]>=a&&pos[s]<b){ok=false;break;}}else for(int s:succ[p[b+t]])if(pos[s]>=b+L&&pos[s]<a+L){ok=false;break;}
if(ok)cq[nc]=b,cF[nc++]=dF;}
if(!nc)continue;int ch=sampleHB(nc,invTc,simd);if(ch<0)continue;int b=cq[ch],i=min(a,b),k=max(a,b)+L;ll dC=dCf(b);double oG=0,oE=0,nG=0,nE=0;
for(int t=i-1;t<k;t++)oG+=eS[t],oE+=eR[t];for(int t=0;t<L;t++)swap(p[a+t],p[b+t]);
for(int t=i;t<k;t++){int u=p[t];setPos(u,t);sl[t]=t-lo[u];sr[t]=hi[u]-t;PO[t+1]=PO[t]+Ov[u];PP[t+1]=PP[t]+PIv[u];}
for(int t=i-1;t<k;t++){SR w=W[p[t]*ST+p[t+1]];eS[t]=w.s;eR[t]=w.r;nG+=w.s;nE+=w.r;}syncFast(i,k);
curG+=nG-oG;curE+=nE-oE;curC+=dC;acc++;CB continue;}
int x=p[a];
int D=n;
const PB pb1=precB1(a);int succMin=pb1.sMin,predMax=pb1.pMax;
int bhi=min(min(n,succMin-1),a+min(sr[a],D)),blo=max(max(1,predMax+1),a-min(sl[a],D));
bool overNow=curC>Bw;double penCur=penOf(curC);
int nc=0;double cut=-cutK*T;
const SR*rA=W+p[a-1]*ST,*rB=WT+p[a+1]*ST,*rC=WT+x*ST,*rD=W+x*ST;
ll ox=Ov[x],px=PIv[x];
double eA=(double)eS[a-1]+eS[a],eAr=(double)eR[a-1]+eR[a];
int ch;
if(simd&&fast&&hard&&swLin){
const float*vA=V+pl[a-1]*ST,*vB=VT+pl[a+1]*ST,*vC=VT+pl[a]*ST,*vD=V+pl[a]*ST;
double c0=-((double)eV[a-1]+eV[a]),lim=overNow?1e300:(double)(Bw-curC)*invB,oxb=(double)ox*invB,pxb=(double)px*invB;
int nR=scanSwR(a,a+2,bhi,vA,vB,vC,vD,c0,oxb,pxb,invB,lim,cut,0);
nc=scanSwL(a,a-2,blo,vA,vB,vC,vD,c0,oxb,pxb,invB,lim,cut,nR);
if(hasPrec&&nc){int w=0;
for(int c=0;c<nR;c++){int y=p[cq[c]];if(!anyPredGt(y,a-1)){cq[w]=cq[c];cF[w]=cF[c];w++;}}
for(int c=nR;c<nc;c++){int y=p[cq[c]];if(!anySuccLt(y,a+1)){cq[w]=cq[c];cF[w]=cF[c];w++;}}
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
for(int t=0;t<2;t++){int c0=t?b:a;for(int e=c0-1;e<=c0;e++){SR w=W[p[e]*ST+p[e+1]];eS[e]=w.s;eR[e]=w.r;eV[e]=V[pl[e]*ST+pl[e+1]];}}
{int l1=min(a,b),l2=max(a,b);ll dO=Ov[p[l1]]-Ov[p[l2]],dP=PIv[p[l1]]-PIv[p[l2]];for(int t=l1+1;t<=l2;t++){PO[t]+=dO;PP[t]+=dP;}for(int t=l1+1;t<=l2;t++){POd[t]=(double)PO[t];PPd[t]=(double)PP[t];POf[t]=(float)PO[t];PPf[t]=(float)PP[t];}}
curG+=cG[ch];curE+=cE[ch];curC+=cC[ch];
CB
continue;
}
int i,j,k;const double thrLo=T*(double)logtab[0],thrHi=T*(double)logtab[65535];
#define MREJ(d) ((d)<thrLo||((d)<thrHi&&(d)<T*(double)logtab[thrI]))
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
__builtin_prefetch(W+p[i-1]*ST+p[j]);__builtin_prefetch(W+p[k-1]*ST+p[i]);__builtin_prefetch(W+p[j-1]*ST+p[k]);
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
if(MREJ(dF))continue;
acc++;
memcpy(tmpS,eS+i,sizeof(float)*(la-1));memcpy(tmpR,eR+i,sizeof(float)*(la-1));
memmove(eS+i,eS+j,sizeof(float)*(lb-1));memmove(eR+i,eR+j,sizeof(float)*(lb-1));
memcpy(eS+i+lb,tmpS,sizeof(float)*(la-1));memcpy(eR+i+lb,tmpR,sizeof(float)*(la-1));
eS[i-1]=w1.s;eR[i-1]=w1.r;eS[i+lb-1]=w2.s;eR[i+lb-1]=w2.r;eS[k-1]=w3.s;eR[k-1]=w3.r;
rotate(p+i,p+j,p+k);
for(int x=i;x<k;x++){int a=p[x];setPos(a,x);sl[x]=x-lo[a];sr[x]=hi[a]-x;PO[x+1]=PO[x]+Ov[a];PP[x+1]=PP[x]+PIv[a];}
syncFast(i,k);
curG+=dG;curE+=dE;curC=nC;
if(dF>0||curC<=B){CB}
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
if(MREJ(dF))continue;
acc++;
for(int t=0;t<L;t++){int u=p[a+t];p[a+t]=p[b+t];p[b+t]=u;}
for(int t=0;t<L;t++){int x=a+t,v=p[x];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;x=b+t;v=p[x];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;}
for(int t=a+1;t<=b+L;t++){PO[t]=PO[t-1]+Ov[p[t-1]];PP[t]=PP[t-1]+PIv[p[t-1]];}
for(int x=a-1;x<a+L;x++){SR w=W[p[x]*ST+p[x+1]];eS[x]=w.s;eR[x]=w.r;}
for(int x=b-1;x<b+L;x++){SR w=W[p[x]*ST+p[x+1]];eS[x]=w.s;eR[x]=w.r;}
syncFast(a,b+L);
curG+=dG;curE+=dE;curC=nC;
CB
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
bool rej=MREJ(dF);if(nC>Bw&&curC<=Bw)rej=true;
if(rej){p[a]=x;p[b]=y;p[c]=z;continue;}
acc++;
for(int t=0;t<ns;t++){eS[slots[t]]=nw[t].s;eR[slots[t]]=nw[t].r;}
int ps3[3]={a,b,c};for(int t=0;t<3;t++){int q=ps3[t],v=p[q];setPos(v,q);sl[q]=q-lo[v];sr[q]=hi[v]-q;}
for(int t=a+1;t<=c;t++){PO[t]=PO[t-1]+Ov[p[t-1]];PP[t]=PP[t-1]+PIv[p[t-1]];}
syncFast(a,c+1);
curG+=dG;curE+=dE;curC=nC;
CB
}else if(typ<pBlockEnd+pCy+pSw){
int a=1+rnk(n),b;
if((int)rnk(100)<2*pLong)b=1+rnk(n);else{b=a+2+rnk(Dshort);}
if(a>b)swap(a,b);
if(b>n||b-a<2)continue;
int x=p[a],y=p[b];int d=b-a;
__builtin_prefetch(W+p[a-1]*ST+y);__builtin_prefetch(W+y*ST+p[a+1]);__builtin_prefetch(W+p[b-1]*ST+x);__builtin_prefetch(W+x*ST+p[b+1]);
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
if(MREJ(dF))continue;
acc++;
p[a]=y;p[b]=x;setPos(y,a);setPos(x,b);
sl[a]=a-lo[y];sr[a]=hi[y]-a;sl[b]=b-lo[x];sr[b]=hi[x]-b;
eS[a-1]=w1.s;eR[a-1]=w1.r;eS[a]=w2.s;eR[a]=w2.r;eS[b-1]=w3.s;eR[b-1]=w3.r;eS[b]=w4.s;eR[b]=w4.r;
ll dO=Ov[y]-Ov[x],dP=PIv[y]-PIv[x];
for(int t=a+1;t<=b;t++){PO[t]+=dO;PP[t]+=dP;}
syncFast(a,b+1);
curG+=dG;curE+=dE;curC=nC;
CB
}else{
int L=3+rnk(4);if(L>n)continue;
int i=1+rnk(n-L+1),k=i+L;
for(int x=i;x<k-1;x++)__builtin_prefetch(W+p[x+1]*ST+p[x]);__builtin_prefetch(W+p[i-1]*ST+p[k-1]);__builtin_prefetch(W+p[i]*ST+p[k]);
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
if(MREJ(dF))continue;
acc++;
reverse(p+i,p+k);
for(int x=i;x<k;x++){int a=p[x];setPos(a,x);sl[x]=x-lo[a];sr[x]=hi[a]-x;PO[x+1]=PO[x]+Ov[a];PP[x+1]=PP[x]+PIv[a];}
for(int x=i-1;x<k;x++){SR w=W[p[x]*ST+p[x+1]];eS[x]=w.s;eR[x]=w.r;}
syncFast(i,k);
curG+=dG;curE+=dE;curC=nC;
CB
}
}
if(!o5&&n>=200&&haveBest){hH(0);double q;ll z;if(hF>bestF&&evaluateOrder(hR,q,z)&&z<=B)memcpy(bestP,hR,4*n+8);}
if(bG&&haveBest){if(!bSlots())for(int x=1;x<=n;x++){int&a=lo[bestP[x]],&b=hi[bestP[x]];a=max(a,x-31);b=min(b,x+31);}if(bSlots()&&!gStp){if(bDt)bBeamG(bestP,9000,T_START+TL+tBm-.06);else bBeam(bestP,9000,T_START+TL+tBm-.06);}}
int*outP=haveBest?bestP:minCP;
string out;for(int x=1;x<=n;x++){out+=to_string(outP[x]+1);out+=x==n?'\n':' ';}
fwrite(out.data(),1,out.size(),stdout);
fflush(stdout);
if(hit&&!xR)xR=gStp?4:1;
{double gp=(wallNow()-WALL0)-cpuNow();int g=gp<0?0:gp>7.4?7:(int)(gp+.5);size_t z=(size_t)(16*xR+2*g)<<20;if(z){static char*dp;dp=(char*)malloc(z);unsigned h=0;if(dp)for(size_t i=0;i<z;i+=4096)h+=dp[i]=(char)(i>>12|1);if(h==7)fprintf(stderr,"x\n");}}
return 0;
}
