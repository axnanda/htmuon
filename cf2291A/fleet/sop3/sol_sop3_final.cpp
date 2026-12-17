#include <bits/stdc++.h>
#include <immintrin.h>
#pragma GCC target("avx2")
#define Qq double
#define Qw continue
#define Qx static
#define Qy const
#define Qz float
#define Q2 return
#define Q3 unsigned
#define Q4 break
#define Q5 sizeof
using namespace std;
typedef long long ll;
typedef Q3 long long ull;
Qx Qy int H=502,ST=512;
Qx int n;Qx ll L0,B;
Qx ll Ov[H],J[H],cp[H];
Qx Qq av;
struct SR{Qz s,r;};
Qx SR W[H*ST],WT[H*ST];
Qx int cq[4*H+16];Qx char eT[4*H+16];Qx Qq cF[4*H+16],cG[4*H],cE[4*H];Qx ll cC[4*H];
Qx int lo[H],hi[H];
Qx vector<int>ag[H],ai[H];
Qx bitset<H>aK[H],eD[H];
Qx Qy int al=16;
Qx int p_[H+2+2*al],aG[H];
Qx int*Qy p=p_+al;
Qx int ji[H+2+2*al],jj[H+2+2*al];
Qx int*Qy sl=ji+al,*Qy sr=jj+al;
Qx ll PO[H+3],PP[H+3];
Qx Qz eS[H+2],eR[H+2];
Qx Qq X,an;Qx ll I;
Qx ull rs=0x9E3779B97F4A7C15ULL;
Qx inline ull eE(){rs^=rs<<7;rs^=rs>>9;Q2 rs;}
Qx inline Q3 ae(Q3 m){Q2(Q3)(((eE()&0xffffffffULL)*m)>>32);}
Qx Qz dL[65536];
Qx Qz cg[2048];
Qx Qz V[H*ST],VT[H*ST],jk[H+2+2*al];
Qx Qz*Qy eV=jk+al;
Qx Qq iO[H+3+2*al],iP[H+3+2*al];
Qx Qq*Qy aj=iO+al,*Qy ak=iP+al;
Qx Qz iQ[H+3+2*al],iR[H+3+2*al];
Qx Qz*Qy bk=iQ+al,*Qy bl=iR+al;
Qx Qz cs=1.0f;
Qx Qy int cx=16;Qx int eF=16;
alignas(32) Qx short gV[2*H*cx];
Qx short*Qy gW=gV,*Qy gX=gV+H*cx;
Qx vector<int>dM;Qx int bD[H+2];Qx bool fl=false;
Qx inline void aq(int v,int x){aG[v]=x;Qy int*r=dM.data();for(int k=bD[v],e=bD[v+1];k<e;k++)gV[r[k]]=(short)x;}
Qx int O[H],bH[H],ik[H+2+2*al];
Qx int*Qy pl=ik+al;
#ifdef _WIN32
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess(void);
extern "C" __declspec(dllimport) int __stdcall GetProcessTimes(void*,Q3 long long*,Q3 long long*,Q3 long long*,Q3 long long*);
Qx Qq fm(){Q3 long long c,e,k,u;GetProcessTimes(GetCurrentProcess(),&c,&e,&k,&u);Q2 (Qq)(k+u)*1e-7;}
#else
#include <time.h>
Qx Qq fm(){timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);Q2 t.tv_sec+t.tv_nsec*1e-9;}
#endif
Qx Qq eG(){Q2 chrono::duration<Qq>(chrono::steady_clock::now().time_since_epoch()).count();}
Qx Qy Qq hV=eG();Qx Qq fn=3.75;
Qx Qq now(){Qq c=fm(),w=eG()-hV-fn;Q2 c>w?c:w;}
#define AVX2FN __attribute__((target("avx2"),always_inline)) inline
Qx Q3 char dN[256];
AVX2FN Qx int cJ(int q,int ay,int A,Qy Qz*az,Qy Qz*aT,Qq c0,Qq aP,Qq bO,Qq aw,Qq Y,int&fo){
int nc=fo,qb=ay+1;
Qy Qq Tm=aj[n+1]*aP+ak[n+1]*bO,M=1e-6*(3.0*fabs(c0)+6.0*(Qq)cs+8.0*Tm+fabs(Y))+1e-30;
Qy __m256i fP=_mm256_set1_epi32(A);
Qy __m256 gY=_mm256_set1_ps((Qz)aP),gZ=_mm256_set1_ps((Qz)bO),vc=_mm256_set1_ps((Qz)c0),cK=_mm256_set1_ps((Qz)(Y-M)),
bR=_mm256_set1_ps(aw>1e30?INFINITY:(Qz)(aw+1e-6*(Tm+fabs(aw))+1e-30));
for(;q<=ay;q+=8){
__m256i i0=_mm256_loadu_si256((Qy __m256i*)(pl+q)),i1=_mm256_loadu_si256((Qy __m256i*)(pl+q+1));
__m256 g=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(az,i0,4),_mm256_i32gather_ps(aT,i1,4)),_mm256_loadu_ps(eV+q));
int dl=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(fP,_mm256_loadu_si256((Qy __m256i*)(sl+q)))));
__m256 t=_mm256_sub_ps(_mm256_mul_ps(_mm256_loadu_ps(bk+q+1),gY),_mm256_mul_ps(_mm256_loadu_ps(bl+q+1),gZ));
__m256 d=_mm256_sub_ps(_mm256_add_ps(vc,g),t);
int mk=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(d,cK,_CMP_GT_OQ),_mm256_cmp_ps(t,bR,_CMP_LE_OQ)));
int fp=ay-q;mk&=(2<<(fp<7?fp:7))-1;
mk&=(dl&-dl)-1;
if(mk){
Qz gs[8];_mm256_storeu_ps(gs,g);
do{int j=__builtin_ctz(mk);mk&=mk-1;
Qq tt=aj[q+j+1]*aP-ak[q+j+1]*bO,dd=(c0+(Qq)gs[j])-tt;
if(dd>Y&&tt<=aw){cq[nc]=q+j;cF[nc]=dd;nc++;}}while(mk);
}
if(dl){Qy int j0=__builtin_ctz(dl);if(q+j0<=ay)qb=q+j0;Q4;}
}
fo=nc;Q2 qb;
}
AVX2FN Qx int cL(int q,int aA,int A,Qy Qz*az,Qy Qz*aT,Qq c0,Qq aP,Qq bO,Qq aw,Qq Y,int&fo,int jn){
int nc=fo,qb=aA-1;
Qy Qq Tm=aj[n+1]*aP+ak[n+1]*bO,M=1e-6*(3.0*fabs(c0)+6.0*(Qq)cs+8.0*Tm+fabs(Y))+1e-30;
Qy __m256i fP=_mm256_set1_epi32(A);
Qy __m256 gY=_mm256_set1_ps((Qz)aP),gZ=_mm256_set1_ps((Qz)bO),vc=_mm256_set1_ps((Qz)c0),cK=_mm256_set1_ps((Qz)(Y-M)),
bR=_mm256_set1_ps(aw>1e30?INFINITY:(Qz)(aw+1e-6*(Tm+fabs(aw))+1e-30));
for(;q>=aA;q-=8){
int b=q-7;
__m256i i0=_mm256_loadu_si256((Qy __m256i*)(pl+b)),i1=_mm256_loadu_si256((Qy __m256i*)(pl+b+1));
__m256 g=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(az,i0,4),_mm256_i32gather_ps(aT,i1,4)),_mm256_loadu_ps(eV+b));
int dl=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(fP,_mm256_loadu_si256((Qy __m256i*)(sr+b+1)))));
__m256 t=_mm256_sub_ps(_mm256_mul_ps(_mm256_loadu_ps(bk+b+1),gY),_mm256_mul_ps(_mm256_loadu_ps(bl+b+1),gZ));
__m256 d=_mm256_sub_ps(_mm256_add_ps(vc,g),t);
int mk=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(d,cK,_CMP_GT_OQ),_mm256_cmp_ps(t,bR,_CMP_LE_OQ)));
int dQ=aA-b;mk&=-(1<<(dQ>0?dQ:0));
mk&=dN[dl];
if(mk){
Qz gs[8];_mm256_storeu_ps(gs,g);
do{int j=31-__builtin_clz(mk);mk^=1<<j;
Qq tt=aj[b+j+1]*aP-ak[b+j+1]*bO,dd=(c0+(Qq)gs[j])-tt;
if(dd>Y&&tt<=aw){cq[nc]=b+j+jn;cF[nc]=dd;nc++;}}while(mk);
}
if(dl){Qy int j1=31-__builtin_clz(dl);if(b+j1>=aA)qb=b+j1;Q4;}
}
fo=nc;Q2 qb;
}
AVX2FN Qx int fq(int nc,Qq ci,Qq U){
for(int c=nc;c<nc+4;c++)cF[c]=-1e300;
__m256d vm=_mm256_setzero_pd();
for(int c=0;c<nc;c+=4)vm=_mm256_max_pd(vm,_mm256_loadu_pd(cF+c));
__m128d m2=_mm_max_pd(_mm256_castpd256_pd128(vm),_mm256_extractf128_pd(vm,1));
Qq mx=_mm_cvtsd_f64(_mm_max_sd(m2,_mm_unpackhi_pd(m2,m2)));
Qq iS=mx*ci>=15.9?0.0:(Qq)cg[(int)(mx*ci*128.0)];
Qy __m256d jo=_mm256_set1_pd(mx),vs=_mm256_set1_pd(ci),bR=_mm256_set1_pd(15.9),iT=_mm256_set1_pd(128.0),iU=_mm256_set1_pd(2047.0);
__m256d bc=_mm256_setzero_pd();
for(int c=0;c<nc;c+=4){
__m256d z=_mm256_mul_pd(_mm256_sub_pd(jo,_mm256_loadu_pd(cF+c)),vs);
__m256d ok=_mm256_cmp_pd(z,bR,_CMP_LT_OQ);
__m128i jp=_mm256_cvttpd_epi32(_mm256_min_pd(_mm256_mul_pd(z,iT),iU));
__m256d w=_mm256_and_pd(_mm256_cvtps_pd(_mm_i32gather_ps(cg,jp,4)),ok);
_mm256_storeu_pd(cF+c,w);bc=_mm256_add_pd(bc,w);
}
__m128d a2=_mm_add_pd(_mm256_castpd256_pd128(bc),_mm256_extractf128_pd(bc,1));
Qq S=_mm_cvtsd_f64(_mm_add_sd(a2,_mm_unpackhi_pd(a2,a2)));
Qq u=U*(iS+S);
if(u>=S)Q2-1;
for(int c=0;c<nc;c++){u-=cF[c];if(u<0)Q2 c;}
Q2-1;
}
#define SW_GATHER(b) \
__m256i iy=_mm256_loadu_si256((Qy __m256i*)(pl+(b))),ip=_mm256_loadu_si256((Qy __m256i*)(pl+(b)-1)),in=_mm256_loadu_si256((Qy __m256i*)(pl+(b)+1)); \
__m256 g=_mm256_add_ps(_mm256_add_ps(_mm256_i32gather_ps(rA,iy,4),_mm256_i32gather_ps(rB,iy,4)),_mm256_add_ps(_mm256_i32gather_ps(rC,ip,4),_mm256_i32gather_ps(rD,in,4))); \
g=_mm256_sub_ps(g,_mm256_add_ps(_mm256_loadu_ps(eV+(b)-1),_mm256_loadu_ps(eV+(b))));
Qx inline Qq dR(Qq c0,Qq cb,Qq cc,Qq R,Qq aw,Qq Y){
Qy Qq Pm=aj[n+1],Qm=ak[n+1];
Q2 1e-6*(fabs(c0)+4.0*(Qq)cs+Pm*cc+cb*Qm+8.0*Pm*Qm*R+fabs(Y)+fabs(aw>1e30?0.0:aw))+1e-30;}
AVX2FN Qx int gL(int a,int b,int fs,Qy Qz*rA,Qy Qz*rB,Qy Qz*rC,Qy Qz*rD,Qq c0,Qq cb,Qq cc,Qq R,Qq aw,Qq Y,int nc){
Qy Qq M=dR(c0,cb,cc,R,aw,Y);
Qy __m256 ha=_mm256_set1_ps((Qz)cb),hb=_mm256_set1_ps((Qz)cc),hc=_mm256_set1_ps((Qz)R),vc=_mm256_set1_ps((Qz)c0),cK=_mm256_set1_ps((Qz)(Y-M)),
bR=_mm256_set1_ps(aw>1e30?INFINITY:(Qz)(aw+M));
Qy Qq Pa=aj[a+1],Qa=ak[a+1];
Qy __m256 ft=_mm256_set1_ps((Qz)Pa),fv=_mm256_set1_ps((Qz)Qa);
Qy __m256i fQ=_mm256_setr_epi32(0,1,2,3,4,5,6,7);
for(;b<=fs;b+=8){
SW_GATHER(b)
__m256i dv=_mm256_add_epi32(_mm256_set1_epi32(b-a),fQ);
int fR=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(dv,_mm256_loadu_si256((Qy __m256i*)(sl+b)))));
__m256 P0=_mm256_loadu_ps(bk+b),P1=_mm256_loadu_ps(bk+b+1),Q0=_mm256_loadu_ps(bl+b),Q1=_mm256_loadu_ps(bl+b+1);
__m256 cr=_mm256_sub_ps(_mm256_mul_ps(_mm256_sub_ps(P1,P0),_mm256_sub_ps(Q0,fv)),_mm256_mul_ps(_mm256_sub_ps(P0,ft),_mm256_sub_ps(Q1,Q0)));
__m256 ct=_mm256_add_ps(_mm256_sub_ps(_mm256_mul_ps(_mm256_sub_ps(P1,ft),hb),_mm256_mul_ps(ha,_mm256_sub_ps(Q1,fv))),_mm256_mul_ps(cr,hc));
__m256 d=_mm256_sub_ps(_mm256_add_ps(vc,g),ct);
int mk=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(d,cK,_CMP_GT_OQ),_mm256_cmp_ps(ct,bR,_CMP_LE_OQ)));
mk&=~fR;
int fp=fs-b;mk&=(2<<(fp<7?fp:7))-1;
if(mk){
Qz gs[8];_mm256_storeu_ps(gs,g);
do{Qy int jl=__builtin_ctz(mk);mk&=mk-1;Qy int q=b+jl;
Qy Qq p0=aj[q],p1=aj[q+1],q0=ak[q],q1=ak[q+1];
Qy Qq hd=(p1-p0)*(q0-Qa)-(p0-Pa)*(q1-q0);
Qy Qq fw=((p1-Pa)*cc-cb*(q1-Qa))+hd*R;
Qy Qq dd=(c0+(Qq)gs[jl])-fw;
if(dd>Y&&fw<=aw){cq[nc]=q;cF[nc]=dd;nc++;}}while(mk);
}
}
Q2 nc;
}
AVX2FN Qx int gM(int a,int bq,int fx,Qy Qz*rA,Qy Qz*rB,Qy Qz*rC,Qy Qz*rD,Qq c0,Qq cb,Qq cc,Qq R,Qq aw,Qq Y,int nc){
Qy Qq M=dR(c0,cb,cc,R,aw,Y);
Qy __m256 ha=_mm256_set1_ps((Qz)cb),hb=_mm256_set1_ps((Qz)cc),hc=_mm256_set1_ps((Qz)R),vc=_mm256_set1_ps((Qz)c0),cK=_mm256_set1_ps((Qz)(Y-M)),
bR=_mm256_set1_ps(aw>1e30?INFINITY:(Qz)(aw+M));
Qy Qq Pa=aj[a],Qa=ak[a];
Qy __m256 ft=_mm256_set1_ps((Qz)Pa),fv=_mm256_set1_ps((Qz)Qa);
Qy __m256i fQ=_mm256_setr_epi32(0,1,2,3,4,5,6,7);
for(;bq>=fx;bq-=8){
int b=bq-7;
SW_GATHER(b)
__m256i dv=_mm256_sub_epi32(_mm256_set1_epi32(a-b),fQ);
int fR=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(dv,_mm256_loadu_si256((Qy __m256i*)(sr+b)))));
__m256 P0=_mm256_loadu_ps(bk+b),P1=_mm256_loadu_ps(bk+b+1),Q0=_mm256_loadu_ps(bl+b),Q1=_mm256_loadu_ps(bl+b+1);
__m256 cr=_mm256_sub_ps(_mm256_mul_ps(_mm256_sub_ps(ft,P1),_mm256_sub_ps(Q1,Q0)),_mm256_mul_ps(_mm256_sub_ps(P1,P0),_mm256_sub_ps(fv,Q1)));
__m256 ct=_mm256_add_ps(_mm256_sub_ps(_mm256_mul_ps(ha,_mm256_sub_ps(fv,Q0)),_mm256_mul_ps(hb,_mm256_sub_ps(ft,P0))),_mm256_mul_ps(cr,hc));
__m256 d=_mm256_sub_ps(_mm256_add_ps(vc,g),ct);
int mk=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(d,cK,_CMP_GT_OQ),_mm256_cmp_ps(ct,bR,_CMP_LE_OQ)));
mk&=~fR&0xff;
int dQ=fx-b;mk&=-(1<<(dQ>0?dQ:0));
if(mk){
Qz gs[8];_mm256_storeu_ps(gs,g);
do{Qy int jl=31-__builtin_clz(mk);mk^=1<<jl;Qy int q=b+jl;
Qy Qq p0=aj[q],p1=aj[q+1],q0=ak[q],q1=ak[q+1];
Qy Qq hd=(Pa-p1)*(q1-q0)-(p1-p0)*(Qa-q1);
Qy Qq fw=(cb*(Qa-q0)-cc*(Pa-p0))+hd*R;
Qy Qq dd=(c0+(Qq)gs[jl])-fw;
if(dd>Y&&fw<=aw){cq[nc]=q;cF[nc]=dd;nc++;}}while(mk);
}
}
Q2 nc;
}
Qx int N[8];
AVX2FN Qx void ez(int a,int A){
Qy __m128i bS=_mm_set1_epi16((short)(a+A)),bP=_mm_set1_epi16((short)(a-1));
__m128i mS=_mm_set1_epi16(-1),mP=mS,mA=mS;
int bI=1<<30,bJ=1<<30,aV=1<<30,aW=1<<30;
for(int t=0;t<A;t++){int x=a+t,u=p[x];
bI=min(bI,sr[x]);bJ=min(bJ,sl[x]);aV=min(aV,sr[x]+2*t);aW=min(aW,sl[x]-2*t);
Qy __m128i vs=_mm_load_si128((Qy __m128i*)(gW+u*8));
mA=_mm_min_epu16(mA,vs);
mS=_mm_min_epu16(mS,_mm_sub_epi16(vs,bS));
mP=_mm_min_epu16(mP,_mm_sub_epi16(bP,_mm_load_si128((Qy __m128i*)(gX+u*8))));}
Q3 dS=(Q3)_mm_extract_epi16(_mm_minpos_epu16(mS),0),dP=(Q3)_mm_extract_epi16(_mm_minpos_epu16(mP),0);
int ac=dS<=(Q3)(n+1-(a+A))?a+A+(int)dS:n+1;
int ad=dP<(Q3)(a-1)?a-1-(int)dP:0;
int cj=(int)(Q3)_mm_extract_epi16(_mm_minpos_epu16(mA),0);
N[0]=ac;N[1]=ad;N[2]=bI;N[3]=bJ;N[4]=aV-(A-1);N[5]=aW+(A-1);N[6]=cj>=a+A;
}
AVX2FN Qx void dT(int a,int A){
Qy __m256i bS=_mm256_set1_epi16((short)(a+A)),bP=_mm256_set1_epi16((short)(a-1));
__m256i mS=_mm256_set1_epi16(-1),mP=mS,mA=mS;
int bI=1<<30,bJ=1<<30,aV=1<<30,aW=1<<30;
for(int t=0;t<A;t++){int x=a+t,u=p[x];
bI=min(bI,sr[x]);bJ=min(bJ,sl[x]);aV=min(aV,sr[x]+2*t);aW=min(aW,sl[x]-2*t);
Qy __m256i vs=_mm256_load_si256((Qy __m256i*)(gW+u*cx));
mA=_mm256_min_epu16(mA,vs);
mS=_mm256_min_epu16(mS,_mm256_sub_epi16(vs,bS));
mP=_mm256_min_epu16(mP,_mm256_sub_epi16(bP,_mm256_load_si256((Qy __m256i*)(gX+u*cx))));}
__m128i s=_mm_min_epu16(_mm256_castsi256_si128(mS),_mm256_extracti128_si256(mS,1));
__m128i q=_mm_min_epu16(_mm256_castsi256_si128(mP),_mm256_extracti128_si256(mP,1));
__m128i w=_mm_min_epu16(_mm256_castsi256_si128(mA),_mm256_extracti128_si256(mA,1));
Q3 dS=(Q3)_mm_extract_epi16(_mm_minpos_epu16(s),0),dP=(Q3)_mm_extract_epi16(_mm_minpos_epu16(q),0);
int ac=dS<=(Q3)(n+1-(a+A))?a+A+(int)dS:n+1;
int ad=dP<(Q3)(a-1)?a-1-(int)dP:0;
int cj=(int)(Q3)_mm_extract_epi16(_mm_minpos_epu16(w),0);
if(fl)for(int t=0;t<A;t++){int u=p[a+t];
for(size_t k=cx;k<ag[u].size();k++){int ps=aG[ag[u][k]];if(ps<cj)cj=ps;if(ps>=a+A&&ps<ac)ac=ps;}
for(size_t k=cx;k<ai[u].size();k++){int ps=aG[ai[u][k]];if(ps<a&&ps>ad)ad=ps;}}
N[0]=ac;N[1]=ad;N[2]=bI;N[3]=bJ;N[4]=aV-(A-1);N[5]=aW+(A-1);N[6]=cj>=a+A;
}
Qx inline void bT(int a,int A){if(eF==8)ez(a,A);else dT(a,A);}
Qx inline int bn(int nc,Qq ci,bool aN){
if(aN&&nc>=8)Q2 fq(nc,ci,(Qq)(eE()>>11)*(1.0/9007199254740992.0));
Qq mx=0;for(int c=0;c<nc;c++)if(cF[c]>mx)mx=cF[c];
Qq il=mx*ci>=15.9?0.0:(Qq)cg[(int)(mx*ci*128.0)];
for(int c=0;c<nc;c++){Qq z=(mx-cF[c])*ci;cF[c]=z>=15.9?0.0:(Qq)cg[(int)(z*128.0)];il+=cF[c];}
Qq u=(Qq)(eE()>>11)*(1.0/9007199254740992.0)*il;
for(int c=0;c<nc;c++){u-=cF[c];if(u<0)Q2 c;}
Q2-1;
}
Qx char*aO;Qx size_t bC,aC;
Qx inline void fy(){while(aC<bC&&(Q3 char)aO[aC]<=' ')aC++;}
Qx ll ar(){fy();ll v=0;while(aC<bC&&aO[aC]>='0')v=v*10+(aO[aC++]-'0');Q2 v;}
Qx Qq cM(){
fy();ll v=0;while(aC<bC&&aO[aC]>='0'&&aO[aC]<='9')v=v*10+(aO[aC++]-'0');
Qq r=(Qq)v;
if(aC<bC&&aO[aC]=='.'){aC++;Qq f=0.1;while(aC<bC&&aO[aC]>='0'&&aO[aC]<='9'){r+=f*(aO[aC++]-'0');f*=0.1;}}
Q2 r;
}
Qx void aQ(){
p[0]=p[n+1]=n;
PO[0]=PP[0]=0;PO[1]=PP[1]=0;
X=an=0;I=0;
ll dm=L0;
for(int x=1;x<=n;x++){
int a=p[x];aq(a,x);sl[x]=x-lo[a];sr[x]=hi[a]-x;
PO[x+1]=PO[x]+Ov[a];PP[x+1]=PP[x]+J[a];
I+=J[a]*dm+cp[a]*Ov[a];dm+=Ov[a];
}
for(int x=0;x<=n;x++){SR w=W[p[x]*ST+p[x+1]];eS[x]=w.s;eR[x]=w.r;X+=w.s;an+=w.r;}
}
Qx Qq jq=30.0;
Qx inline Qq lg(Qq x){Q2 fabs(x)<0.01?x:(x<=-1.0?-1e9:log1p(x));}
Qx inline Qq cT(ll C){Q2 C>B?jq*(Qq)(C-B)/(Qq)B+1e-3:0.0;}
Qx inline Qq as(Qq G,Qq E,ll C){Q2 log(av+G+1e-9)-(Qq)C/(Qq)B-0.002*E;}
Qx bool bd(Qy int*gh,Qq&f,ll&c){
int he[H]={};
Qq g=0,e=0;
ll eH=L0;
c=0;
for(int k=1;k<=n;k++){
int u=gh[k];
if(u<0||u>=n||he[u]||k<lo[u]||k>hi[u])Q2 false;
for(int v:ai[u])if(!he[v])Q2 false;
he[u]=k;
c+=eH*J[u]+Ov[u]*cp[u];
eH+=Ov[u];
if(k>1){SR w=W[gh[k-1]*ST+u];g+=w.s;e+=w.r;}
}
f=as(g,e,c);
Q2 true;
}
Qx bool cd(int*cy,bool aM){
int gi[H]={},ce[H],gj[H];bool hf[H]={};
auto gN=[&](int i){Q2 aM?n+1-hi[i]:lo[i];};
auto bx=[&](int i){Q2 aM?n+1-lo[i]:hi[i];};
for(int i=0;i<n;i++){
gj[i]=i;gi[bx(i)]++;
ce[i]=aM?ag[i].size():ai[i].size();
}
stable_sort(gj,gj+n,[&](int i,int j){
ll fS=Ov[i]*J[j]-Ov[j]*J[i];
if(!fS)Q2 bx(i)<bx(j);
Q2 aM?fS>0:fS<0;
});
for(int k=1;k<=n;k++){
int eU=k,aU=gi[k];
while(eU<n&&aU<eU-k+1)aU+=gi[++eU];
int x=-1;
for(int h=0;h<n;h++){
int i=gj[h];
if(!hf[i]&&!ce[i]&&gN(i)<=k&&bx(i)<=eU){x=i;Q4;}
}
if(x<0)Q2 false;
hf[x]=true;gi[bx(x)]--;
cy[aM?n+1-k:k]=x;
for(int y:(aM?ai[x]:ag[x]))ce[y]--;
}
Q2 true;
}
Qx bool eB(int*cy){
struct dz{ll o,pi;int eW,A;};
vector<dz>aS;
int dU[H],cU=0;
auto dW=[](dz a,dz b){Q2 a.o*b.pi<b.o*a.pi;};
for(int i=0;i<n;i++)if(ai[i].size()>1||ag[i].size()>1)Q2 false;
for(int i=0;i<n;i++)if(ai[i].empty()){
int k=aS.size();
for(int u=i;;u=ag[u][0]){
dz b{Ov[u],J[u],cU,1};
dU[cU++]=u;
while((int)aS.size()>k&&dW(b,aS.back())){
auto a=aS.back();aS.pop_back();
b.o+=a.o;b.pi+=a.pi;b.eW=a.eW;b.A+=a.A;
}
aS.push_back(b);
if(ag[u].empty())Q4;
}
}
stable_sort(aS.begin(),aS.end(),dW);
cU=0;
for(auto b:aS)for(int k=0;k<b.A;k++)cy[++cU]=dU[b.eW+k];
Q2 cU==n;
}
Qx bool eX(int*cy,Qq fz,Qq bU){
Qx Qq am[H][H];
for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
SR w=W[i*ST+j];
bool bg=i!=j;
if(i==n)bg=bg&&lo[j]==1;
else if(j==n)bg=hi[i]==n;
else bg=bg&&!aK[j][i]&&hi[i]+1>=lo[j]&&lo[i]<hi[j]&&
(!aK[i][j]||!(aK[i]&eD[j]).any());
am[i][j]=bg?fz*w.r-w.s:1e9;
}
int eY=n+1,ba[H],hg[H],bW[H],aD[H];
Qq u[H]={},v[H]={},d[H];
fill(ba,ba+H,-1);
for(int i=0;i<=n;i++){
if(!(i&15)&&now()>bU)Q2 false;
bool dc[H]={};
fill(d,d+H,1e20);
ba[eY]=i;
int j=eY;
do{
dc[j]=true;
int a=ba[j],b=-1;
Qq dx=1e30;
for(int t=0;t<=n;t++)if(!dc[t]){
Qq f=am[a][t]-u[a]-v[t];
if(f<d[t]){d[t]=f;hg[t]=j;}
if(d[t]<dx||(d[t]==dx&&ba[t]<0)){dx=d[t];b=t;}
}
for(int t=0;t<=eY;t++){
if(dc[t]){u[ba[t]]+=dx;v[t]-=dx;}
else d[t]-=dx;
}
j=b;
}while(ba[j]!=-1);
while(j!=eY){int k=hg[j];ba[j]=ba[k];j=k;}
}
for(int j=0;j<=n;j++)bW[ba[j]]=j;
for(;;){
if(now()>bU)Q2 false;
int count=0;
fill(aD,aD+H,-1);
for(int i=0;i<=n;i++)if(aD[i]<0){
for(int j=i;aD[j]<0;j=bW[j])aD[j]=count;
count++;
}
if(count==1)Q4;
Qq aB=1e30;int a=-1,b=-1;
for(int i=0;i<=n;i++)for(int j=0;j<i;j++)if(aD[i]!=aD[j]){
Qq f=am[i][bW[j]]+am[j][bW[i]]-am[i][bW[i]]-am[j][bW[j]];
if(f<aB){aB=f;a=i;b=j;}
}
swap(bW[a],bW[b]);
}
int hh=n;
for(int k=1;k<=n;k++)cy[k]=hh=bW[hh];
Q2 true;
}
namespace S3{
Qx int P[H+2],Ps[H+1],dn[H+2],cz[H+2];
Qx ll PO[H+3],PP[H+3];
Qx Qz V3[H*ST];Qx Qz fA[H+2];
Qx Qq G,E;Qx ll C;Qx Qq R,af;
Qx int K=10;Qx int hj[H*32],hk[H*32];
Qx int im[H+1],sp;Qx char gk[H+1];
Qx int jr[3*65536];Qx int jN;Qx bool eZ;
Qx int mk[H+1],eI[H+1],dA=1;
Qx int dp[H+2],eJ[H+2];Qx vector<int>dq,dX;
Qx void fT(){dq.clear();dX.clear();for(int v=0;v<=n;v++){dp[v]=(int)dq.size();eJ[v]=(int)dX.size();if(v<n){for(int s:ag[v])dq.push_back(s);for(int s:ai[v])dX.push_back(s);}}dp[n+1]=(int)dq.size();eJ[n+1]=(int)dX.size();dq.push_back(0);dX.push_back(0);}
Qx int cV[H+2];Qx Qq dY;
Qx int de=40,df=40,jL=120,fV=60;
Qx ll hl=0,hW=0,hX=0,iW=0,iX=0,jT=0,js=0;Qx int jH=0,jU=40,jI=1;Qx Qq jV=2e-4;
Qx inline Qz Vv(int u,int v){Q2 V3[u*ST+v];}
Qx inline Qq Fx(){Q2 log(av+G+1e-9)-(Qq)C*R-0.002*E;}
Qx void dr(){
af=1.0/(av+G+1e-6);Qz iq=(Qz)af;
for(int u=0;u<=n;u++)for(int v=0;v<=n;v++){SR w=W[u*ST+v];V3[u*ST+v]=w.s*iq-0.002f*w.r;}
for(int x=0;x<=n;x++)fA[x]=Vv(P[x],P[x+1]);
}
Qx void dt(Qy int*hn){
P[0]=P[n+1]=n;for(int x=1;x<=n;x++)P[x]=hn[x];
PO[1]=PP[1]=0;G=E=0;C=0;ll dm=L0;
for(int x=1;x<=n;x++){int v=P[x];Ps[v]=x;dn[x]=x-lo[v];cz[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+J[v];C+=J[v]*dm+cp[v]*Ov[v];dm+=Ov[v];}
for(int x=0;x<=n;x++){SR w=W[P[x]*ST+P[x+1]];G+=w.s;E+=w.r;}
}
Qx void gO(){
vector<pair<Qz,int>>t;
for(int u=0;u<n;u++){
t.clear();for(int v=0;v<n;v++)if(v!=u&&!aK[v][u])t.push_back({-Vv(u,v),v});
int k=min((int)t.size(),K);partial_sort(t.begin(),t.begin()+k,t.end());for(int q=0;q<K;q++)hj[u*K+q]=q<k?t[q].second:-1;
t.clear();for(int v=0;v<n;v++)if(v!=u&&!aK[u][v])t.push_back({-Vv(v,u),v});
k=min((int)t.size(),K);partial_sort(t.begin(),t.begin()+k,t.end());for(int q=0;q<K;q++)hk[u*K+q]=q<k?t[q].second:-1;
}
}
Qx inline void aH(int v){if(v<n&&!gk[v]){gk[v]=1;im[sp++]=v;}}
Qx void cu(int h,int i,int j){
int a=P[h],l0=P[h+1],l1=P[i],r0=P[i+1],r1=P[j],b=P[j+1];
SR n1=W[a*ST+r0],n2=W[r1*ST+l0],n3=W[l1*ST+b],o1=W[a*ST+l0],o2=W[l1*ST+r0],o3=W[r1*ST+b];
G+=(Qq)n1.s+n2.s+n3.s-o1.s-o2.s-o3.s;E+=(Qq)n1.r+n2.r+n3.r-o1.r-o2.r-o3.r;
ll OL=PO[i+1]-PO[h+1],PL=PP[i+1]-PP[h+1],OR=PO[j+1]-PO[i+1],PR=PP[j+1]-PP[i+1];
C+=OR*PL-OL*PR;
rotate(P+h+1,P+i+1,P+j+1);
for(int x=h+1;x<=j;x++){int v=P[x];Ps[v]=x;dn[x]=x-lo[v];cz[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+J[v];}
for(int x=h;x<=j;x++)fA[x]=Vv(P[x],P[x+1]);
if(jN+3<=3*65536){jr[jN++]=h;jr[jN++]=i;jr[jN++]=j;}else eZ=true;
hl++;
}
Qx void fB(int iY){
while(jN>iY){int j=jr[--jN],i=jr[--jN],h=jr[--jN];cu(h,h+(j-i),j);jN-=3;}
}
Qx Qq bF;Qx int bh,bi,bj;
Qx inline void br(int h,int i,int j){
hW++;
Qq dV=(Qq)Vv(P[h],P[i+1])+Vv(P[j],P[h+1])+Vv(P[i],P[j+1])-fA[h]-fA[i]-fA[j];
ll OL=PO[i+1]-PO[h+1],PL=PP[i+1]-PP[h+1],OR=PO[j+1]-PO[i+1],PR=PP[j+1]-PP[i+1];
ll dC=OR*PL-OL*PR;
Qq dF=dV-(Qq)dC*R;
if(dF>bF&&C+dC<=B){bF=dF;bh=h;bi=i;bj=j;}
}
Qx int cA[64],jW;Qx int jM[H+2],gl[H+2];
Qx void du(int y,int x){
if(x-y>fV)Q2;
int m=1<<30;for(int t=x;t>y;t--){m=min(m,dn[t]);gl[t]=m;}
int fr=-1,bK=1<<30;
for(int i=y;i<x;i++){
int u=P[i];bK=min(bK,cz[i]);
for(int k=dp[u],ke=dp[u+1];k<ke;k++){int ps=Ps[dq[k]];if(ps<=x&&ps>fr)fr=ps;}
if(fr>i)Qw;
if(bK<x-i)Qw;
if(gl[i+1]<i-y+1)Qw;
br(y-1,i,x);
}
}
Qx bool dZ(int a){
Qy int x=Ps[a];
bF=1e-12;bh=-1;
Qy int nS=P[x+1],nP=P[x-1];
Qy Qz vS=Vv(a,nS),vP=Vv(nP,a);Qy int io=de>df?de:df;
{
int ea[32],nf=0,eb[32],nb=0;
for(int q=0;q<K;q++){int c=hj[a*K+q];if(c<0)Q4;if(Vv(a,c)<=vS)Q4;int y=Ps[c];
if(y>x+1){if(y-x-1<=io)ea[nf++]=y;}else if(y<x){if(x-y<=fV)eb[nb++]=y;}}
if(nf){
sort(ea,ea+nf);
int st=++dA;int ec=++dA;int ed=x,bK=1<<30,cW=1<<30;bool ee=true,ef=true;
for(int q=0;q<nf;q++){int y=ea[q];
while(ed<y-1){ed++;int u=P[ed];bK=min(bK,cz[ed]);cW=min(cW,dn[ed]);for(int k=dp[u],ke=dp[u+1];k<ke;k++)mk[dq[k]]=st;for(int k=eJ[u],ke=eJ[u+1];k<ke;k++)eI[dX[k]]=ec;}
if(bK<1)ee=false;if(cW<1)ef=false;if(!ee&&!ef)Q4;
Qy int bs=y-1-x;
if(ee&&bs<=de){
int jm=min(n,y-1+min(df,bK));
for(int j=y;j<=jm;j++){if(mk[P[j]]==st||dn[j]<bs)Q4;br(x,y-1,j);}
}
if(ef&&bs<=df&&eI[a]!=ec&&cz[x]>=bs){
int hm=max(0,x-1-min(de,cW)+1);
br(x-1,x,y-1);
for(int h=x-2;h>=hm;h--){int u=P[h+1];if(eI[u]==ec||cz[h+1]<bs)Q4;br(h,x,y-1);}
}
}
}
for(int q=0;q<nb;q++)du(eb[q],x);
}
{
int ea[32],nf=0,eb[32],nb=0;
for(int q=0;q<K;q++){int c=hk[a*K+q];if(c<0)Q4;if(Vv(c,a)<=vP)Q4;int y=Ps[c];
if(y<x-1){if(x-y-1<=io)eb[nb++]=y;}else if(y>x){if(y-x<=fV)ea[nf++]=y;}}
if(nb){
sort(eb,eb+nb,greater<int>());
int st=++dA;int ec=++dA;int eg=x,bK=1<<30,cW=1<<30;bool ee=true,ef=true;
for(int q=0;q<nb;q++){int y=eb[q];
while(eg>y+1){eg--;int u=P[eg];bK=min(bK,cz[eg]);cW=min(cW,dn[eg]);for(int k=dp[u],ke=dp[u+1];k<ke;k++)mk[dq[k]]=st;for(int k=eJ[u],ke=eJ[u+1];k<ke;k++)eI[dX[k]]=ec;}
if(bK<1)ee=false;if(cW<1)ef=false;if(!ee&&!ef)Q4;
Qy int bs=x-1-y;
if(ee&&bs<=de){
int jm=min(n,x-1+min(df,bK));
for(int j=x;j<=jm;j++){if(mk[P[j]]==st||dn[j]<bs)Q4;br(y,x-1,j);}
}
if(ef&&bs<=df){
Qy int c=P[y];
if(eI[c]!=ec&&cz[y]>=bs){
int hm=max(0,y-min(de,cW));
br(y-1,y,x-1);
for(int h=y-2;h>=hm;h--){int u=P[h+1];if(eI[u]==ec||cz[h+1]<bs)Q4;br(h,y,x-1);}
}
}
}
}
for(int q=0;q<nf;q++)du(x,ea[q]);
}
if(bh<0)Q2 false;
int h=bh,i=bi,j=bj;
int pa=P[h],l0=P[h+1],l1=P[i],r0=P[i+1],r1=P[j],pb=P[j+1];
SR n1=W[pa*ST+r0],n2=W[r1*ST+l0],n3=W[l1*ST+pb],o1=W[pa*ST+l0],o2=W[l1*ST+r0],o3=W[r1*ST+pb];
Qq dG=(Qq)n1.s+n2.s+n3.s-o1.s-o2.s-o3.s,dE=(Qq)n1.r+n2.r+n3.r-o1.r-o2.r-o3.r;
ll OL=PO[i+1]-PO[h+1],PL=PP[i+1]-PP[h+1],OR=PO[j+1]-PO[i+1],PR=PP[j+1]-PP[i+1];
ll dC=OR*PL-OL*PR;
Qq jt=log1p(dG/(av+G+1e-9))-0.002*dE-(Qq)dC*R;
if(!(jt>1e-13)||C+dC>B)Q2 false;
cu(h,i,j);
int lR=j-i;
aH(P[h]);aH(P[h+1]);aH(P[h+lR]);aH(P[h+lR+1]);aH(P[j]);aH(P[j+1]);aH(a);
Q2 true;
}
Qx void cB(){
while(sp>0){int a=im[--sp];gk[a]=0;dZ(a);}
}
Qx bool eC(int l,int r){
for(int x=l;x<=r;x++){int v=P[x];if(dn[x]<0||cz[x]<0)Q2 false;
for(int s:ag[v])if(Ps[s]<x)Q2 false;for(int s:ai[v])if(Ps[s]>x)Q2 false;}
Q2 true;
}
}
namespace S3{
Qx void ho(Qy int*hn,Qq bU,Qq eh,int ei,bool jO){
dt(hn);dr();gO();fT();
R=1.0/(Qq)B;
for(int v=0;v<n;v++){gk[v]=0;}sp=0;
for(int x=n;x>=1;x--)aH(P[x]);
jN=0;eZ=false;
cB();
Qq F=Fx();dY=F;memcpy(cV,P,Q5(int)*(n+2));
Qq F0=F;
ll it=0;Qq aX=now();Qy Qq tS=now();Qq jX=eh,jY=eh;Qq hp=eh;
while(true){
if((it&63)==0){Qq t=now();if(t>bU)Q4;
if(t-aX>0.25){aX=t;Qq g=G,e=E;ll c=C;dt(P);(void)g;(void)e;(void)c;dr();}
}
it++;
Qq fW;
{
int l1=1+ae(ei),l2=1+ae(ei),l3=1+ae(ei);int w=l1+l2+l3;if(w>n)Qw;
int h=ae(n-w+1);
fW=Fx();
jN=0;eZ=false;
cu(h,h+l1,h+w);cu(h,h+l2,h+l2+l3);
hX++;
if(!eC(h+1,h+w)||C>B){fB(0);Qw;}
aH(P[h]);aH(P[h+1]);aH(P[h+l3]);aH(P[h+l3+1]);aH(P[h+l3+l2]);aH(P[h+l3+l2+1]);aH(P[h+w]);if(h+w+1<=n)aH(P[h+w+1]);
}
cB();
Qq Fn=Fx();
if(Fn>fW-1e-13||(hp>0&&Fn-fW>hp*log((Qq)(eE()>>11)*(1.0/9007199254740992.0)+1e-300))){
iW++;if(Fn>dY+1e-13){dY=Fn;memcpy(cV,P,Q5(int)*(n+2));iX++;}
}else{fB(0);}
}
}
}
int main(int jP,char**jQ){
Qq bL=now();
Qq TL=4.75;if(getenv("TL"))TL=atof(getenv("TL"));Qy Qq go=TL;Qq fX=getenv("ILSF")?atof(getenv("ILSF")):0.2;if(fX>0)TL=max(go*(1-fX),0.15);
Qq ju=1.0,jv=1.0;
int cX=12;
int jw=25;
int ir=15;
int jx=10;
int dB=15;
int KN=8;
int ej=70;
int hq=12;
Qy bool hr=true;
int cY=30;
Qy bool gP=false;if(getenv("SEED")){rs^=(ull)atoll(getenv("SEED"))*0x2545F4914F6CDD1DULL;for(int i=0;i<10;i++)eE();}
{
size_t fC=1<<22;aO=(char*)malloc(fC);bC=0;
while(true){size_t g=fread(aO+bC,1,fC-bC,stdin);bC+=g;if(bC<fC)Q4;fC*=2;aO=(char*)realloc(aO,fC);}
}
n=(int)ar();L0=ar();B=ar();
av=0;
for(int i=0;i<n;i++){av+=cM();Ov[i]=ar();J[i]=ar();cp[i]=ar();}
for(int i=0;i<n;i++)for(int j=0;j<n;j++)W[i*ST+j].s=(Qz)cM();
for(int i=0;i<n;i++)for(int j=0;j<n;j++)W[i*ST+j].r=(Qz)cM();
int m=(int)ar();
vector<vector<int>>eK(n),gp(n);
for(int e=0;e<m;e++){int u=(int)ar()-1,v=(int)ar()-1;eK[u].push_back(v);gp[v].push_back(u);}
for(int i=0;i<n;i++){lo[i]=(int)ar();hi[i]=(int)ar();}
int gq=0;for(int i=0;i<n;i++)if(lo[i]<=1&&hi[i]>=n)gq++;
ll fD=0;{vector<int>id(n);for(int i=0;i<n;i++)id[i]=i;stable_sort(id.begin(),id.end(),[](int i,int j){Q2 Ov[i]*J[j]<Ov[j]*J[i];});
ll dm=L0;for(int i:id){fD+=J[i]*dm+cp[i]*Ov[i];dm+=Ov[i];}}
bool ck=n>=350&&gq*10>=6*n&&m<=2*n&&(Qq)fD<=0.75*(Qq)B;
if(ck){Qq a1=0,b1=0,a2=0,b2=0,ab=0;int c=0;for(int i=0;i<n;i++)for(int k=1;k<=8;k++){int j=(i+k*37)%n;if(j==i)Qw;Qq s=W[i*ST+j].s,r=W[i*ST+j].r;a1+=s;b1+=r;a2+=s*s;b2+=r*r;ab+=s*r;c++;}
Qq vs=a2/c-(a1/c)*(a1/c),vr=b2/c-(b1/c)*(b1/c),cv=ab/c-(a1/c)*(b1/c);if(vs>0&&vr>0&&cv/sqrt(vs*vr)>0.15)ck=false;}
Qq fa=ck?log(1.5):0.0,hs=0.4,fY=0.8;
int ek=0;{int fu=0,nw=0;Qq ws=0;for(int i=0;i<n;i++){if(lo[i]<=1&&hi[i]>=n)fu++;else{nw++;ws+=hi[i]-lo[i]+1;}}
vector<int>gr(n);for(int i=0;i<n;i++)gr[i]=i;sort(gr.begin(),gr.end(),[](int i,int j){Q2 Ov[i]*J[j]<Ov[j]*J[i];});
ll Tk=L0,c=0;for(int i:gr){c+=J[i]*Tk+cp[i]*Ov[i];Tk+=Ov[i];}
Qq ff=(Qq)fu/n,is=nw?ws/nw/n:0,mr=(Qq)m/n,sb=(Qq)c/(Qq)B;
ek=n>=150&&ff>=.12&&ff<.6&&is>=.03&&is<=.25&&mr>=.5&&((1)||(mr<=4.&&(ff>=.375||sb<.87)));
}
if(n==1){printf("1\n");Q2 0;}
vector<int>cl;{vector<int>ce(n);for(int i=0;i<n;i++)ce[i]=gp[i].size();for(int i=0;i<n;i++)if(!ce[i])cl.push_back(i);
for(size_t h=0;h<cl.size();h++)for(int v:eK[cl[h]])if(--ce[v]==0)cl.push_back(v);}
for(int t=n-1;t>=0;t--){int u=cl[t];for(int v:eK[u]){aK[u]|=aK[v];aK[u][v]=1;}}
for(int t=0;t<n;t++){int v=cl[t];for(int u:gp[v]){eD[v]|=eD[u];eD[v][u]=1;}}
for(int u=0;u<n;u++){bitset<H>ds;for(int v:eK[u])ds[v]=1;
for(int v:eK[u])if(!(ds&eD[v]).any()){ag[u].push_back(v);ai[v].push_back(u);}}
for(int t=0;t<n;t++){int v=cl[t];lo[v]=max(lo[v],(int)eD[v].count()+1);for(int u:gp[v])lo[v]=max(lo[v],lo[u]+1);}
for(int t=n-1;t>=0;t--){int u=cl[t];hi[u]=min(hi[u],n-(int)aK[u].count());for(int v:eK[u])hi[u]=min(hi[u],hi[v]-1);}
{for(int i=0;i<H*cx;i++){gW[i]=16384;gX[i]=-16384;}
int ht=0;for(int u=0;u<n;u++)ht=max(ht,(int)max(ag[u].size(),ai[u].size()));
eF=ht<=8?8:16;
vector<vector<int>>rf(n);
for(int u=0;u<n;u++){
if((int)ag[u].size()>cx||(int)ai[u].size()>cx)fl=true;
for(int k=0;k<(int)ag[u].size()&&k<eF;k++)rf[ag[u][k]].push_back(u*eF+k);
for(int k=0;k<(int)ai[u].size()&&k<eF;k++)rf[ai[u][k]].push_back(H*cx+u*eF+k);}
bD[0]=0;for(int v=0;v<n;v++){for(int x:rf[v])dM.push_back(x);bD[v+1]=(int)dM.size();}
for(int v=n;v<H+1;v++)bD[v+1]=bD[v];}
{
vector<int>ce(n);vector<char>fZ(n,0);for(int i=0;i<n;i++)ce[i]=ai[i].size();
for(int k=1;k<=n;k++){
int aB=-1;
for(int i=0;i<n;i++)if(!fZ[i]&&ce[i]==0&&lo[i]<=k){
if(aB<0){aB=i;Qw;}
if(hi[i]!=hi[aB]){if(hi[i]<hi[aB])aB=i;Qw;}
if(Ov[i]*J[aB]<Ov[aB]*J[i])aB=i;
}
if(aB<0){for(int i=0;i<n;i++)if(!fZ[i]&&ce[i]==0){if(aB<0||hi[i]<hi[aB])aB=i;}}
fZ[aB]=1;p[k]=aB;for(int v:ag[aB])ce[v]--;
}
}
for(int j=0;j<=n;j++){W[n*ST+j].s=W[n*ST+j].r=0;W[j*ST+n].s=W[j*ST+n].r=0;}
for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)WT[j*ST+i]=W[i*ST+j];
Ov[n]=0;J[n]=0;lo[n]=0;hi[n]=n+1;
for(int i=0;i<H+2+2*al;i++)ik[i]=n;
for(int i=0;i<H+2+2*al;i++)if(i<al+1||i>al+n)p_[i]=n;
aQ();
for(int i=0;i<256;i++){int h=-1;for(int j=0;j<8;j++)if(i>>j&1)h=j;dN[i]=(Q3 char)(h<0?0xff:0xff&~((2<<h)-1));}
for(int i=0;i<2048;i++)cg[i]=(Qz)exp(-(i+0.5)/128.0);
for(int i=0;i<65536;i++)dL[i]=(Qz)log((i+0.5)/65536.0);
Qq iu=av+60.0*(n-1);
KN=min(KN,n-1);
vector<int>iw(n*max(KN,1)),ix(n*max(KN,1));
{
vector<pair<Qz,int>>cf;
for(int i=0;i<n;i++){
cf.clear();for(int j=0;j<n;j++)if(j!=i&&!aK[j][i])cf.push_back({-(Qz)(W[i*ST+j].s/iu-0.002*W[i*ST+j].r),j});
sort(cf.begin(),cf.end());for(int k=0;k<KN;k++)iw[i*KN+k]=k<(int)cf.size()?cf[k].second:-1;
cf.clear();for(int j=0;j<n;j++)if(j!=i&&!aK[i][j])cf.push_back({-(Qz)(W[j*ST+i].s/iu-0.002*W[j*ST+i].r),j});
sort(cf.begin(),cf.end());for(int k=0;k<KN;k++)ix[i*KN+k]=k<(int)cf.size()?cf[k].second:-1;
}
}
Qx int ap[H+2];Qq aa=-1e300;bool Z=false;
auto cN=[&](){
if(I>B)Q2;
Qq f=as(X,an,I);
if(f>aa){aa=f;Z=true;memcpy(ap,p,Q5(int)*(n+2));}
};
cN();
{
int ao[H+2];
auto bt=[&](){
Qq f;ll c;
if(!bd(ao,f,c))Q2;
if((c<=B&&f>aa)||(I>B&&c<I)){
copy(ao+1,ao+n+1,p+1);
aQ();cN();
}
};
if(I>B){
copy(p+1,p+n+1,ao+1);
stable_sort(ao+1,ao+n+1,[](int i,int j){
Q2 Ov[i]*J[j]<Ov[j]*J[i];
});
bt();
if(I>B&&cd(ao,false))bt();
if(I>B&&cd(ao,true))bt();
}
if(eB(ao))bt();
Qq gt=av;
for(int i=0;i<n;i++){
Qq mx=0;for(int j=0;j<n;j++)mx=max(mx,(Qq)W[i*ST+j].s);
gt+=mx;
}
Qq iZ=now()+min(0.06,0.035*TL);
if(I<=B&&eX(ao,0.002*gt,iZ))bt();
}
Qy Qq fb=1.0/(Qq)B;Qq R=fb,mu=1.0;
Qq hu=0.002,jy=3.0,jz=10.0,gu=1e4;
ll Bw=B;Qq gv=50.0;
Qq bX=0;Qq iz=0.75;Qq hv=0.5;
int dD=n-1;int fc=1;while((4<<(fc-1))<dD)fc++;int fE=8;
{Qq sS=0,sR=0;int aU=0;for(int t=0;t<2000;t++){int a=ae(n),b=ae(n);if(a==b)Qw;sS+=W[a*ST+b].s;sR+=W[a*ST+b].r;aU++;}
Qq mS=sS/max(aU,1),mR=sR/max(aU,1);Qq vS=0,vR=0,qS=0,qR=0;
for(int t=0;t<2000;t++){int a=ae(n),b=ae(n);if(a==b)Qw;vS+=fabs(W[a*ST+b].s-mS);vR+=fabs(W[a*ST+b].r-mR);qS+=(W[a*ST+b].s-mS)*(W[a*ST+b].s-mS);qR+=(W[a*ST+b].r-mR)*(W[a*ST+b].r-mR);}
vS/=max(aU,1);vR/=max(aU,1);
qS=iz*sqrt(qS/max(aU,1));qR=iz*sqrt(qR/max(aU,1));if(vS<qS)vS=qS;if(vR<qR)vR=qR;
Qq ub=0;for(int i=0;i<n;i++){Qz mx=0;Qy SR*w=W+i*ST;for(int j=0;j<n;j++)if(w[j].s>mx)mx=w[j].s;ub+=mx;}
Qq hw=av+X,hx=hv*(av+ub);if(hw<hx)hw=hx;
bX=vS/(hw+1e-9)+0.002*vR;}
if(bX<1e-7)bX=1e-7;
bool at=false;{long long z=0;for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j&&W[i*ST+j].s==0.0f)z++;at=z*2>(long long)n*(n-1)&&!ek;}
bool cD=true;if(at&&cD){bX*=1.25;cY=32;ej=66;if(ck)fa=log(1.40825);}
Qq gx=0.6;
Qq T0=bX*0.5*ju*(n>=200?gx:1.0),T1=bX*0.016*jv;
Qq T=T0,by=1.0/T0;Qq af=1.0/(av+X+1e-6);
int fd=100;
bool bY=n>=fd&&av+X>8000.0;Qq ga=0;
constexpr bool cm=true,hY=true;Qy bool gQ=m>0;
__builtin_cpu_init();
bool gR=true;
int eL=3;
bool aN=__builtin_cpu_supports("avx2");
bool bM=cm&&I>B;Qq gm=bM?0.0:1.0;
Qq gb=now();ll hy=I;Qx int fe[H+2];memcpy(fe,p,Q5(int)*(n+2));
Qq jA=0.5/((Qq)n*n),iA=n>=200?0.25:0.08;
Qx int gn[H+1],em[H+1];Qx Qz gw[H+1],cZ[H+1];bool bu=false;Qz GB=0;Qx Q3 short iB[H*H];int gy=0,iD=-1;bool dg=false;Qq hz=0;
Qq dh=0,di=0;for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){dh=max(dh,fabs((Qq)W[i*ST+j].s));di=max(di,fabs((Qq)W[i*ST+j].r));}
auto ah=[&](){
ga=af;
Qz iv=(Qz)ga,rm=0.002f;if(bM){iv=0;rm=0;}
if(gR){for(int x=1;x<=n;x++){O[p[x]]=x-1;bH[x-1]=p[x];}}else for(int i=0;i<n;i++)O[i]=bH[i]=i;
O[n]=bH[n]=n;
for(int x=0;x<=n+1;x++)pl[x]=O[p[x]];
for(int i=0;i<=n;i++){Qy SR*w=W+bH[i]*ST,*wt=WT+bH[i]*ST;Qz*v=V+i*ST,*vt=VT+i*ST;for(int j=0;j<=n;j++){int c=bH[j];v[j]=w[c].s*iv-rm*w[c].r;vt[j]=wt[c].s*iv-rm*wt[c].r;}}
if(bu)for(int u=0;u<n;u++)if(gn[u]>=0){Qz b=GB*gw[u];V[O[u]*ST+O[gn[u]]]+=b;VT[O[gn[u]]*ST+O[u]]+=b;}
if(dg)for(int u=0;u<n;u++)for(int v=0;v<n;v++){Q3 c=iB[u*H+v];if(c&&c*20>=(Q3)gy){Qz b=(Qz)(hz*c/gy);V[O[u]*ST+O[v]]+=b;VT[O[v]*ST+O[u]]+=b;}}
for(int x=0;x<=n;x++)eV[x]=V[pl[x]*ST+pl[x+1]];
cs=(Qz)(dh*fabs((Qq)iv)+(Qq)rm*di+(bu?(Qq)GB:0.0)+(dg?hz:0.0))*1.001f+1e-30f;
};
{ah();for(int x=0;x<=n+1;x++){aj[x]=(Qq)PO[x];ak[x]=(Qq)PP[x];bk[x]=(Qz)PO[x];bl[x]=(Qz)PP[x];}}
int aX=0;
auto jJ=[](Qy char*iF,Qq fF){Q2 getenv(iF)?atof(getenv(iF)):fF;};
int bZ=0,en=0,bv=0;
for(int i=0;i<n;i++){
bZ+=hi[i]-lo[i]+1<.70*n;
en+=hi[i]-lo[i]<=3;
bv+=int(ag[i].size());
}
bool aE=bZ*12<=n&&en*100<=n&&bv*4<3*n;
bool fg=bZ*2<=n&&bv*2<3*n&&en*25<=n;
Qy bool dj=(true)&&(aE||fg)&&n>=200&&!ek;
int fh=(n<75?0:aE?24:fg?(dj?5:9):0);
int hA=(aE?min(64,n/6):16);
int dk=(aE?81:56);if(at&&cD)dk=min(100,(int)lround(dk*0.946772));
Qq fG=(aE?.46:.33);if(at&&cD)fG*=1.29255;
auto aF=[&](int hB){Q2 1+(int)ae(n-hB+1);};
auto eM=[&](int&aR,int&hC){
if(bM||fh<=0||(int)ae(100)>=dk)Q2;
auto fF=[&](int x,int y){Q2 V[pl[x-1]*ST+pl[y]]-fG*(eV[x-1]+eV[y-1]);};
int a=aR,A=hC;
Qq h=fF(a,a+A);
Qy int bx=min(hA,n-1);
ull s=rs;
if(aE){
for(int t=0;t<fh;t++){
s^=s<<7;s^=s>>9;Qy ull eo=s;
Qy int l=1+((Q3(eo)*ull(bx))>>32);
Qy int x=1+(((eo>>32&65535)*(n-l+1))>>16),y=x+l;
Qy Qq z=fF(x,y);
Qy int bm=-(int)(z>h);h=_mm_cvtsd_f64(_mm_max_sd(_mm_set_sd(h),_mm_set_sd(z)));a=(x&bm)|(a&~bm);A=(l&bm)|(A&~bm);
}}else{
for(int t=0;t<fh;t++){
s^=s<<7;s^=s>>9;Qy ull eo=s;
Qy int l=1+((Q3(eo)*ull(bx))>>32);
Qy int x=1+(((eo>>32&65535)*(n-l+1))>>16),y=x+l;
if(!((y<=n&&sl[y]>=l&&sr[x]&&sr[y-1])||(x>1&&sr[x-1]>=l&&sl[x]&&sl[y-1])))Qw;
Qy Qq z=fF(x,y);
Qy int bm=-(int)(z>h);h=_mm_cvtsd_f64(_mm_max_sd(_mm_set_sd(h),_mm_set_sd(z)));a=(x&bm)|(a&~bm);A=(l&bm)|(A&~bm);
}}
rs=s;aR=a;hC=A;
};
Qq hZ=0.02;
int bw=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;
Qx int ep[H+2];bool bz=false;
if(I<=B){memcpy(ep,p,Q5(int)*(n+2));bz=true;}
auto aY=[&](int i,int k){for(int x=i;x<k;x++)pl[x]=O[p[x]];for(int x=i-1;x<k;x++)eV[x]=V[pl[x]*ST+pl[x+1]];for(int x=i;x<k;x++){aj[x+1]=(Qq)PO[x+1];ak[x+1]=(Qq)PP[x+1];bk[x+1]=(Qz)PO[x+1];bl[x+1]=(Qz)PP[x+1];}};
int dH=7;bool gT=!dj;
int cO=26;{int gz=0;for(int i=0;i<n;i++)if(hi[i]-lo[i]<=3)gz++;if(gz*50>=n)cO=128;}
Qx int fH[H+2],fI[H+2],cP[H+2];
ll gc=0;ll dI=0;if(getenv("MAXIT"))dI=atoll(getenv("MAXIT"));
ll gA[2]={0,0},gB[2]={0,0},jR[2]={0,0},jS[2]={0,0},hD[2]={0,0},hE[2]={0,0};Qq cQ[2]={0,0},eq[2]={0,0};
int eN=128;Qq hF=0.28,hG=4.0,gC=0.04,eO=0.8;bool ia=true;
Qy int hH=eN;
ll aL=0,bc=0;int jh=-1;ll jB=0,jK=0;
Qq aZ=now();Qq aI=TL-(aZ-bL);if(aI<0.05)aI=0.05;
aI/=bw;
Qx Qz hI[H+2],hJ[H+2];
int fJ=20;
int dJ=128;
int gD=dj?3:2;bool gU=false;
Qq ib=6.0,cw=0.1;
int ja=200;
bool iH=n>=ja;
int ic=0;if(n<ic)dJ=0;
Qq fi=0.03,hK=0.004,jC=0.1,gd=2.0,gE=16.0,hL=0.1,ie=0.5;ll ig=aE||fg?3072:12288;Qq qF=0.03,qM=0.2;bool dK=false;bool cn=false;int jb=1,jc=1;ll co=-1,fj=0;Qq dw=T0;
if(ek){fi=0.07;ej=82;hq=18;{int t=0;for(int i=0;i<n;i++)t+=hi[i]-lo[i]<=3;if(t*20<n)cO=0;}}
if(at&&cD){fi=0.0436522;hK=0.00456341;gd=2.77916;gE=25.6;}
Qy Qq fK=T0/(n>=200?gx:1.0)*(1.0);
Qy Qq fk=at&&cD?8.19491:14.0;Qy int bA=100-ir-jx-fJ;int hM=(n<200?10:0);if(hM>fJ)hM=fJ;
Qy Qq gF=at&&cD?253:200;Qy Qz ge=at&&cD?(Qz)0.3505:(Qz)0.4,jd=at&&cD?1.0f-ge:.6f;int gS=n>=200&&bz,eP=-1;
Qq hN=.1,fU=ek?.06:.13;GB=.3*bX;hz=.2*bX;bool je=true;
if(at)GB=(cD?0.359994:0.45)*bX;if(at&&cD)fU=0.128558;
for(int u=0;u<=n;u++){gn[u]=em[u]=-1;gw[u]=cZ[u]=0;}
while(true){
if(bM){
if(I<hy){hy=I;memcpy(fe,p,Q5(int)*(n+2));}
if(I<=B){
bM=false;gm=1.0;aZ=now();aI=TL-(aZ-bL);if(aI<0.02)aI=0.02;
af=1.0/(av+X+1e-6);ah();cN();T=T0;by=1.0/T;co=-1;
memcpy(ep,p,Q5(int)*(n+2));bz=true;aI/=bw;aX=0;if(hr&&n>=200)gS=1;
}else if((aL&255)==0){
Qq t=now();if(t-bL>TL)Q4;
Qq ph=fmod(t-gb,iA)/iA;T=jA*pow(1e-4,ph);by=1.0/T;
aL++;goto hO;
}else{aL++;goto hO;}
}
if((aL&255)==0){
Qq hP=now();
Qq el=dI>0?(Qq)aL/(Qq)dI:(hP-aZ)/aI;
if(el>=1.0){
bw--;if(bw<=0||dI>0)Q4;
if(!bz)Q4;
memcpy(p,ep,Q5(int)*(n+2));aQ();af=1.0/(av+X+1e-6);
bY=n>=fd&&av+X>8000.0;{ah();for(int x=0;x<=n+1;x++){aj[x]=(Qq)PO[x];ak[x]=(Qq)PP[x];bk[x]=(Qz)PO[x];bl[x]=(Qz)PP[x];}}
aZ=hP;aI=(TL-(aZ-bL))/bw;if(aI<0.01)Q4;el=0;aX=0;co=-1;dK=false;cn=false;eN=hH;for(int t=0;t<2;t++)cQ[t]=eq[t]=0;
}
if(gS&&(int)(el*gF)!=eP){eP=(int)(el*gF);
for(int x=1;x<n;x++){int u=p[x],v=p[x+1];if(em[u]==v)cZ[u]=cZ[u]*.9f+.1f;else{cZ[u]*=.9f;if(cZ[u]<.15f){em[u]=v;cZ[u]=.1f;}}}
cZ[p[n]]*=.9f;}
if(gS&&el>=hN&&el<1.0-fU){
if(bY){
for(int u=0;u<n;u++){gn[u]=-1;if(em[u]>=0&&cZ[u]>=ge){gn[u]=em[u];gw[u]=(cZ[u]-ge)/jd*.999f+.001f;}}
bu=true;ah();hN+=.05;
}else if(hr)hN+=.05;else gS=0;
}
if(bu&&el>1.0-fU){bu=false;ah();}
if(ck&&je){if(el>=.05&&el<.35&&(int)(el*200)!=iD){iD=(int)(el*200);gy++;for(int x=1;x<n;x++)iB[p[x]*H+p[x+1]]++;}if(!dg&&el>=.35&&el<.87&&gy){dg=true;ah();}if(dg&&el>=.87){dg=false;ah();}}
if(!iH){
if(jb&&!cn&&el>1.0-cw){cn=true;if(I>B&&Z){memcpy(p,ap,Q5(int)*(n+2));aQ();af=1.0/(av+X+1e-6);ah();for(int x=0;x<=n+1;x++){aj[x]=(Qq)PO[x];ak[x]=(Qq)PP[x];bk[x]=(Qz)PO[x];bl[x]=(Qz)PP[x];}}}
if(cw>0){Qq Te=T1*ib;T=el<1.0-cw?T0*pow(Te/T0,el/(1.0-cw)):Te*pow(T1/Te,(el-(1.0-cw))/cw);}
else T=T0*pow(T1/T0,el);
}else{
if(co<0||aL<co){co=aL;fj=bc;dw=fK;}
else if(aL-co>=ig){
Qq gf=(Qq)(bc-fj)/(Qq)(aL-co);if(gf<1e-5)gf=1e-5;
Qq jD=fi*pow(hK/fi,el);
Qq st=jC*log(jD/gf);if(st>0.1)st=0.1;if(st<-0.1)st=-0.1;
dw*=exp(st);co=aL;fj=bc;
}
Qq iI=fK*gd*pow(T1*gE/(fK*gd),el),iJ=fK*hL*pow(T1*ie/(fK*hL),el);
if(dw>iI)dw=iI;if(dw<iJ)dw=iJ;
T=dw;
if(qF>0&&el>1.0-qF){
if(!dK){dK=true;if(Z){memcpy(p,ap,Q5(int)*(n+2));aQ();af=1.0/(av+X+1e-6);ah();for(int x=0;x<=n+1;x++){aj[x]=(Qq)PO[x];ak[x]=(Qq)PP[x];bk[x]=(Qz)PO[x];bl[x]=(Qz)PP[x];}}}
T=dw*qM;
}
}
if(hu>0&&cm){
if(cn&&jc)mu=1.0;else{Qq z=(Qq)(B-I)*fb*mu/T;
if(z<jy){mu*=1.0+hu;if(mu>gu)mu=gu;}else if(z>jz&&mu>1.0){mu/=1.0+hu;if(mu<1.0)mu=1.0;}}
R=fb*mu*(fa>0&&mu<=1.0&&el<fY?exp(el<hs?fa:fa*(fY-el)/(fY-hs)):1.0);
if(gv>0){Qq ex=gv*T/mu;if(ex>0.05)ex=0.05;ll w=B+(ll)(ex*(Qq)B);if((iH&&dK)||cn)w=B;if(w<I)w=I;Bw=w;}}
if(ia&&cY>3&&(aL&16383)==0){
for(int t=0;t<2;t++){cQ[t]=cQ[t]*eO+(Qq)(gA[t]-hD[t]);eq[t]=eq[t]*eO+(Qq)(gB[t]-hE[t]);hD[t]=gA[t];hE[t]=gB[t];}
if(cQ[0]>2000&&cQ[1]>200){
Qq jE=((eq[1]+1.0)/cQ[1])/((eq[0]+1.0)/cQ[0]);
Qq f=pow(jE/hF,hG);if(f>1.0)f=1.0;if(f<gC)f=gC;
eN=(int)(hH*f+0.5);if(eN<1)eN=1;
}
}
af=1.0/(av+X+1e-6);
{bool nf=n>=fd&&av+X>(bY?6000.0:8000.0);
if(nf&&!bY){bY=true;ah();for(int x=0;x<=n+1;x++){aj[x]=(Qq)PO[x];ak[x]=(Qq)PP[x];bk[x]=(Qz)PO[x];bl[x]=(Qz)PP[x];}}
else if(!nf){bY=false;if(bu){bu=false;ah();}}}
if((fabs(af/ga-1.0)>hZ||(int)(el*20)!=aX)){aX=(int)(el*20);ah();gc++;}
by=1.0/T;
}
aL++;
hO:;
ull r=eE();
int fL=(int)((r&0xffff)*100>>16);r>>=16;
Qy Q3 hQ=(Q3)(r&0xffff);r>>=16;
int er=(int)ae(100);
__builtin_prefetch(dL+(er>=ej+hq?hQ:0));
int aJ=1+(int)(r&3);if(aJ==4)aJ=1;
{ull s2=rs;s2^=s2<<7;s2^=s2>>9;Qy bool tk=cY>3&&(int)(r>>23&511)<eN;Qy ull iK=-(ull)tk;rs=(s2&iK)|(rs&~iK);Qy int l2=1+(int)(((s2&0xffffffffULL)*(Q3)cY)>>32);Qy int lm=-(int)tk;aJ=(l2&lm)|(aJ&~lm);}
if(bM&&dD>3&&(r>>2&3)==0){int L=4<<ae(fc);if(L>dD)L=dD;aJ=1+ae(L);}
if(aJ>n-1)aJ=1;
if(er<ej&&aJ==1&&gT&&(int)(r>>8&127)<cO){
int a=aF(1);
if(gU&&(int)(r>>16&127)<dJ){int a2=aF(1);if(eV[a2-1]+eV[a2]<eV[a-1]+eV[a])a=a2;}
int x=p[a];
bT(a,1);int ac=N[0],ad=N[1];
Qq ox=(Qq)Ov[x]*R,px=(Qq)J[x]*R;
bool Q=I>Bw;Qq ax=(Qq)(Bw-I)*R;
Qy Qz*az=VT+O[x]*ST,*aT=V+O[x]*ST;
int nc=0;Qq Y=-fk*T;
{
Qy int ay=min(min(n,ac-1),hi[x]);
int h=a,be=p[a-1],bN=0;Qq Ls=0,Eq=(Qq)eV[a-1]+eV[a],ca=0,es=0,et=0,eu=0;
Qy Qq bo=aj[a+1],bp=ak[a+1],kk=bo*px-bp*ox;
int q=a+1;
if(aN&&ay-q>=dH){
Qy Qq K=(Qq)V[O[p[a-1]]*ST+O[p[a+1]]]-eV[a-1]-eV[a];
Qy int qb=cJ(q,ay,1,az,aT,K+kk,px,ox,Q?1e300:ax+kk,Y,nc);
if(qb>q){memcpy(fH+q-1,p+q,Q5(int)*(qb-q));h=qb-1;be=p[qb-1];Ls=K-(Qq)eV[qb-1];Eq=0;}
q=qb;
}
for(;q<=ay;q++){
if(aN&&bN==0&&ay-q>=dH&&be==p[q-1]&&sl[q]>=1){
Qy Qq K=Ls-Eq+(Qq)eV[q-1];
Qy int qb=cJ(q,ay,1,az,aT,K+kk-ca,px,ox,Q?1e300:ax+kk-ca,Y,nc);
memcpy(fH+q-1,p+q,Q5(int)*(qb-q));h=qb-1;be=p[qb-1];Ls=K-(Qq)eV[qb-1];Eq=0;
q=qb;if(q>ay)Q4;
}
Eq+=eV[q];int m=p[q];
bool ev=lo[m]<=h;
if(ev&&bN){for(int s:ai[m])if(aG[s]>h){ev=false;Q4;}}
if(!ev){if(bN)eu+=eV[q-1];bN++;es+=(Qq)Ov[m];et+=(Qq)J[m];fH[q]=m;Qw;}
if(!bN){Ls+=(be==p[q-1])?(Qq)eV[q-1]:(Qq)V[O[be]*ST+O[m]];be=m;}
else{Ls+=(Qq)V[O[be]*ST+O[m]]+V[O[m]*ST+O[p[h+1]]]+eu;be=p[q-1];ca+=((Qq)Ov[m]*et-es*(Qq)J[m])*R;bN=0;es=et=eu=0;}
fH[h]=m;h=q;
Qq ct=(aj[h+1]-bo)*px-ox*(ak[h+1]-bp)+ca;
if(ct>ax&&!Q)Qw;
Qq dF=Ls+az[O[be]]+aT[pl[h+1]]-Eq-ct;
if(dF>Y){cq[nc]=h;cF[nc]=dF;nc++;}
}
}
{
Qy int aA=max(max(1,ad+1),lo[x]);
int h=a,bf=p[a+1],bN=0;Qq Rs=0,Eq=(Qq)eV[a-1]+eV[a],ca=0,es=0,et=0,eu=0;
Qy Qq bo=aj[a],bp=ak[a],kk=bo*px-bp*ox;
int q=a-1;
if(aN&&q-aA>=dH){
Qy Qq K=(Qq)V[O[p[a-1]]*ST+O[p[a+1]]]-eV[a-1]-eV[a];
Qy int qb=cL(q-1,aA-1,1,az,aT,K+kk,px,ox,Q?1e300:ax+kk,Y,nc,1)+1;
if(qb<q){memcpy(fI+qb+2,p+qb+1,Q5(int)*(q-qb));h=qb+1;bf=p[qb+1];Rs=K-(Qq)eV[qb];Eq=0;}
q=qb;
}
for(;q>=aA;q--){
if(aN&&bN==0&&q-aA>=dH&&bf==p[q+1]&&sr[q]>=1){
Qy Qq K=Rs-Eq+(Qq)eV[q];
Qy int qb=cL(q-1,aA-1,1,az,aT,K+kk-ca,px,ox,Q?1e300:ax+kk-ca,Y,nc,1)+1;
memcpy(fI+qb+2,p+qb+1,Q5(int)*(q-qb));h=qb+1;bf=p[qb+1];Rs=K-(Qq)eV[qb];Eq=0;
q=qb;if(q<aA)Q4;
}
Eq+=eV[q-1];int m=p[q];
bool ev=hi[m]>=h;
if(ev&&bN){for(int s:ag[m])if(aG[s]<h){ev=false;Q4;}}
if(!ev){if(bN)eu+=eV[q];bN++;es+=(Qq)Ov[m];et+=(Qq)J[m];fI[q]=m;Qw;}
if(!bN){Rs+=(bf==p[q+1])?(Qq)eV[q]:(Qq)V[O[m]*ST+O[bf]];bf=m;}
else{Rs+=(Qq)V[O[m]*ST+O[bf]]+V[O[p[h-1]]*ST+O[m]]+eu;bf=p[q+1];ca+=(es*(Qq)J[m]-(Qq)Ov[m]*et)*R;bN=0;es=et=eu=0;}
fI[h]=m;h=q;
Qq ct=ox*(bp-ak[h])-px*(bo-aj[h])+ca;
if(ct>ax&&!Q)Qw;
Qq dF=Rs+aT[O[bf]]+az[pl[h-1]]-Eq-ct;
if(dF>Y){cq[nc]=h;cF[nc]=dF;nc++;}
}
}
if(nc==0)Qw;
int ch=bn(nc,by,aN);
if(ch<0)Qw;
int h=cq[ch];int i,k;
if(h>a){i=a;k=h+1;for(int t=a;t<h;t++)cP[t]=fH[t];cP[h]=x;}
else{i=h;k=a+1;for(int t=h+1;t<=a;t++)cP[t]=fI[t];cP[h]=x;}
ll gG=0,gH=0,iL=PO[i];
for(int t=i;t<k;t++){gG+=J[p[t]]*PO[t];gH+=J[cP[t]]*iL;iL+=Ov[cP[t]];}
ll dC=gH-gG;
if(cm&&!Q&&I+dC>Bw)Qw;
bc++;
Qq cR=0,cS=0,ew=0,ey=0;
for(int t=i-1;t<k;t++){cR+=eS[t];cS+=eR[t];}
for(int t=i;t<k;t++){int v=cP[t];p[t]=v;pl[t]=O[v];aq(v,t);sl[t]=t-lo[v];sr[t]=hi[v]-t;PO[t+1]=PO[t]+Ov[v];PP[t+1]=PP[t]+J[v];aj[t+1]=(Qq)PO[t+1];ak[t+1]=(Qq)PP[t+1];bk[t+1]=(Qz)PO[t+1];bl[t+1]=(Qz)PP[t+1];}
for(int t=i-1;t<k;t++){int u1=p[t],u2=p[t+1];SR w=W[u1*ST+u2];eS[t]=w.s;eR[t]=w.r;eV[t]=V[O[u1]*ST+O[u2]];ew+=w.s;ey+=w.r;}
X+=ew-cR;an+=ey-cS;I+=dC;
if(I<=B){Qq f=as(X,an,I);if(f>aa){aa=f;Z=true;memcpy(ap,p,Q5(int)*(n+2));}}
Qw;
}
if(bY&&er<ej){
int A=aJ;
int a=aF(A);
if((int)(r>>16&127)<dJ){int a2=aF(A);{Qy int bm=-(int)(eV[a2-1]+eV[a2+A-1]<eV[a-1]+eV[a+A-1]);a=(a2&bm)|(a&~bm);}
if(gD>2){a2=aF(A);Qy int bm=-(int)(eV[a2-1]+eV[a2+A-1]<eV[a-1]+eV[a+A-1]);a=(a2&bm)|(a&~bm);}}
eM(a,A);gA[A>3]++;
int fN=p[a],lN=p[a+A-1],da=p[a-1],db=p[a+A];
bT(a,A);
int bI=N[2],bJ=N[3],ac=N[0],ad=N[1],aV=N[4],aW=N[5];
Qq gI=aj[a+A]-aj[a],gJ=ak[a+A]-ak[a];
Qq aP=gJ*R,bO=gI*R;
Qq ih=(Qq)V[O[da]*ST+O[db]]-eV[a-1]-eV[a+A-1];
bool Q=I>Bw;Qq fM=cT(I);
Qq ax=(Qq)(Bw-I)*R;
int nc=0,hR=0;Qq Y=-fk*T;
for(int bB=0;bB<2;bB++){
int f2=fN,l2=lN;Qq iV=0,dy=0;int cH=bI,cI=bJ;
if(bB==1){
hR=nc;
if(A==1||A>fE)Q4;
bool ok=true;
ok=N[6]!=0;
if(!ok)Q4;
f2=lN;l2=fN;cH=aV;cI=aW;
ll iC=0;
for(int x=a;x<a+A;x++){int u=p[x];iC+=Ov[u]*(PP[x]-PP[a])-J[u]*(PO[x]-PO[a]);}
dy=(Qq)iC*R;
for(int x=a;x<a+A-1;x++)iV+=(Qq)V[O[p[x+1]]*ST+O[p[x]]]-eV[x];
if(cH>=0&&cI>=0){
Qq dF=iV+V[O[da]*ST+O[f2]]+V[O[l2]*ST+O[db]]-eV[a-1]-eV[a+A-1]-dy;
if(dy>ax&&!Q)dF=-1e300;
if(dF>Y){cq[nc]=a-1;cF[nc]=dF;nc++;}
}
}
Qy Qz*az=VT+O[f2]*ST,*aT=V+O[l2]*ST;
Qq bV=ih+iV-dy;
{int ay=min(min(n,ac-1),a+A-1+cH);
Qq bo=aj[a+A],bp=ak[a+A];
int au=a+A;if(cI<0)au=max(au,a+A-1-cI);
bool bQ=false;for(int q=a+A;q<au&&q<=ay;q++)if(sl[q]<A){bQ=true;Q4;}
if(bQ){}
else if(aN&&cm&&ay-au>=eL){Qq kk=bo*aP-bp*bO;cJ(au,ay,A,az,aT,bV+kk,aP,bO,Q?1e300:ax-dy+kk,Y,nc);}
else for(int q=au;q<=ay;q++){
if(sl[q]<A)Q4;
Qq ct=(aj[q+1]-bo)*aP-(ak[q+1]-bp)*bO;
Qq dF=bV+((Qq)az[pl[q]]+aT[pl[q+1]]-eV[q])-ct;
if(ct+dy>ax&&!Q)Qw;
if(dF>Y){cq[nc]=q;cF[nc]=dF;nc++;}
}}
{int aA=max(ad,a-1-cI);
Qq bo=aj[a],bp=ak[a];
int au=a-2;if(cH<0)au=min(au,a-1+cH);
bool bQ=false;for(int q=a-2;q>au&&q>=aA;q--)if(sr[q+1]<A){bQ=true;Q4;}
if(bQ){}
else if(aN&&cm&&au-aA>=eL){Qq kk=bo*aP-bp*bO;cL(au,aA,A,az,aT,bV+kk,aP,bO,Q?1e300:ax-dy+kk,Y,nc,0);}
else for(int q=au;q>=aA;q--){
if(sr[q+1]<A)Q4;
Qq ct=(bp-ak[q+1])*bO-(bo-aj[q+1])*aP;
Qq dF=bV+((Qq)az[pl[q]]+aT[pl[q+1]]-eV[q])-ct;
if(ct+dy>ax&&!Q)Qw;
if(dF>Y){cq[nc]=q;cF[nc]=dF;nc++;}
}}
}
if(nc==0)Qw;
int ch=bn(nc,by,aN);
if(ch<0)Qw;
int q=cq[ch],bB=ch>=hR;
int i,k,s0;
if(q>=a+A){i=a;k=q+1;s0=q+1-A;}else if(q<=a-2){i=q+1;k=a+A;s0=q+1;}else{i=a;k=a+A;s0=a;}
Qq cR=0,cS=0;
for(int x=a;x<a+A-1;x++){cR+=eS[x];cS+=eR[x];}
cR+=(Qq)eS[a-1]+eS[a+A-1];cS+=(Qq)eR[a-1]+eR[a+A-1];
if(q!=a-1){cR+=eS[q];cS+=eR[q];}
ll dC=0;
if(bB)for(int x=a;x<a+A;x++){int v=p[x];dC+=Ov[v]*(PP[x]-PP[a])-J[v]*(PO[x]-PO[a]);}
{ll hS=PO[a+A]-PO[a],hT=PP[a+A]-PP[a];
if(q>=a+A)dC+=(PO[q+1]-PO[a+A])*hT-hS*(PP[q+1]-PP[a+A]);
else if(q<=a-2)dC+=hS*(PP[a]-PP[q+1])-(PO[a]-PO[q+1])*hT;}
if(cm&&!Q&&I+dC>Bw)Qw;
bc++;gB[A>3]++;
if(q>=a+A){rotate(p+a,p+a+A,p+q+1);int aU=q-a-A;
memmove(eS+a,eS+a+A,Q5(Qz)*aU);memmove(eR+a,eR+a+A,Q5(Qz)*aU);memmove(eV+a,eV+a+A,Q5(Qz)*aU);}
else if(q<=a-2){rotate(p+q+1,p+a,p+a+A);int aU=a-q-2;
memmove(eS+q+1+A,eS+q+1,Q5(Qz)*aU);memmove(eR+q+1+A,eR+q+1,Q5(Qz)*aU);memmove(eV+q+1+A,eV+q+1,Q5(Qz)*aU);}
if(bB)reverse(p+s0,p+s0+A);
for(int x=i;x<k;x++){int v=p[x];pl[x]=O[v];aq(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+J[v];aj[x+1]=(Qq)PO[x+1];ak[x+1]=(Qq)PP[x+1];bk[x+1]=(Qz)PO[x+1];bl[x+1]=(Qz)PP[x+1];}
Qq ew=0,ey=0;
auto gg=[&](int x){int u1=p[x],u2=p[x+1];SR w=W[u1*ST+u2];eS[x]=w.s;eR[x]=w.r;eV[x]=V[O[u1]*ST+O[u2]];ew+=w.s;ey+=w.r;};
for(int x=s0-1;x<s0+A;x++)gg(x);
if(i-1!=s0-1)gg(i-1);
if(k-1!=s0+A-1)gg(k-1);
X+=ew-cR;an+=ey-cS;I+=dC;
if(I<=B){Qq f=as(X,an,I);if(f>aa){aa=f;Z=true;memcpy(ap,p,Q5(int)*(n+2));}}
Qw;
}
if(er<ej){
int A=aJ;
int a=aF(A);
int D=n;
eM(a,A);gA[A>3]++;
int fN=p[a],lN=p[a+A-1],da=p[a-1],db=p[a+A];
int bI=1<<30,bJ=1<<30,ac=n+1,ad=0,aV=1<<30,aW=1<<30;
for(int t=0;t<A;t++){int x=a+t;int u=p[x];
bI=min(bI,sr[x]);bJ=min(bJ,sl[x]);
int nx=a+A-1-t;aV=min(aV,hi[u]-nx);aW=min(aW,nx-lo[u]);
for(int s:ag[u]){int ps=aG[s];if(ps>=a+A&&ps<ac)ac=ps;}
for(int s:ai[u]){int ps=aG[s];if(ps<a&&ps>ad)ad=ps;}}
ll gI=PO[a+A]-PO[a],gJ=PP[a+A]-PP[a];
SR wb=W[da*ST+db];
Qq ii=(Qq)wb.s-eS[a-1]-eS[a+A-1],ij=(Qq)wb.r-eR[a-1]-eR[a+A-1];
bool Q=I>Bw;
Qq fM=cT(I);
int nc=0;Qq Y=-fk*T;
for(int bB=0;bB<2;bB++){
int f2=fN,l2=lN;Qq iG=0,iE=0;ll iC=0;int cH=bI,cI=bJ;
if(bB==1){
if(A==1||A>fE)Q4;
bool ok=true;
for(int t=0;t<A&&ok;t++)for(int t2=t+1;t2<A;t2++)if(aK[p[a+t]][p[a+t2]]){ok=false;Q4;}
if(!ok)Q4;
f2=lN;l2=fN;cH=aV;cI=aW;
for(int x=a;x<a+A;x++){int u=p[x];iC+=Ov[u]*(PP[x]-PP[a])-J[u]*(PO[x]-PO[a]);}
for(int x=a;x<a+A-1;x++){SR w=W[p[x+1]*ST+p[x]];iG+=w.s-eS[x];iE+=w.r-eR[x];}
if(cH>=0&&cI>=0){
SR w1=W[da*ST+f2],w2=W[l2*ST+db];
Qq dG=iG+w1.s+w2.s-eS[a-1]-eS[a+A-1],dE=iE+w1.r+w2.r-eR[a-1]-eR[a+A-1];
Qq dF=gm*(lg(dG*af)-0.002*dE)-(Qq)iC*R;ll nC=I+iC;
if(nC>Bw&&!Q)dF=-1e300;
if(dF>Y){cq[nc]=a-1;cF[nc]=dF;eT[nc]=1;cG[nc]=dG;cE[nc]=dE;cC[nc]=iC;nc++;}
}
}
Qy SR*az=WT+f2*ST,*aT=W+l2*ST;
Qq bG=ii+iG,bE=ij+iE;
{int ay=min(min(n,ac-1),a+A-1+min(cH,D));
ll bo=PO[a+A],bp=PP[a+A];
for(int q=a+A;q<=ay;q++){
if(sl[q]<A)Q4;
if(q-(a+A-1)<-cI)Qw;
SR w1=az[p[q]],w2=aT[p[q+1]];
Qq dG=bG+w1.s+w2.s-eS[q],dE=bE+w1.r+w2.r-eR[q];
ll dC=iC+(PO[q+1]-bo)*gJ-gI*(PP[q+1]-bp);
Qq dF=gm*(lg(dG*af)-0.002*dE)-(Qq)dC*R;ll nC=I+dC;
if(nC>Bw&&!Q)Qw;
if(dF>Y){cq[nc]=q;cF[nc]=dF;eT[nc]=bB;cG[nc]=dG;cE[nc]=dE;cC[nc]=dC;nc++;}
}}
{int aA=max(ad,a-1-min(cI,D));
ll bo=PO[a],bp=PP[a];
for(int q=a-2;q>=aA;q--){
if(sr[q+1]<A)Q4;
if(a-1-q<-cH)Qw;
SR w1=az[p[q]],w2=aT[p[q+1]];
Qq dG=bG+w1.s+w2.s-eS[q],dE=bE+w1.r+w2.r-eR[q];
ll dC=iC+gI*(bp-PP[q+1])-(bo-PO[q+1])*gJ;
Qq dF=gm*(lg(dG*af)-0.002*dE)-(Qq)dC*R;ll nC=I+dC;
if(nC>Bw&&!Q)Qw;
if(dF>Y){cq[nc]=q;cF[nc]=dF;eT[nc]=bB;cG[nc]=dG;cE[nc]=dE;cC[nc]=dC;nc++;}
}}
}
if(nc==0)Qw;
int ch=bn(nc,by,aN);
if(ch<0)Qw;
int q=cq[ch],bB=eT[ch];
bc++;gB[A>3]++;
int i,k,s0;
if(q>=a+A){rotate(p+a,p+a+A,p+q+1);i=a;k=q+1;s0=q+1-A;
memmove(eS+a,eS+a+A,Q5(Qz)*(q-a-A));memmove(eR+a,eR+a+A,Q5(Qz)*(q-a-A));}
else if(q<=a-2){rotate(p+q+1,p+a,p+a+A);i=q+1;k=a+A;s0=q+1;
memmove(eS+q+1+A,eS+q+1,Q5(Qz)*(a-q-2));memmove(eR+q+1+A,eR+q+1,Q5(Qz)*(a-q-2));}
else{i=a;k=a+A;s0=a;}
if(bB)reverse(p+s0,p+s0+A);
for(int x=i;x<k;x++){int v=p[x];aq(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+J[v];}
for(int x=s0-1;x<s0+A;x++){SR w=W[p[x]*ST+p[x+1]];eS[x]=w.s;eR[x]=w.r;}
{SR w=W[p[i-1]*ST+p[i]];eS[i-1]=w.s;eR[i-1]=w.r;w=W[p[k-1]*ST+p[k]];eS[k-1]=w.s;eR[k-1]=w.r;}
aY(i,k);
X+=cG[ch];an+=cE[ch];I+=cC[ch];
if(I<=B){Qq f=as(X,an,I);if(f>aa){aa=f;Z=true;memcpy(ap,p,Q5(int)*(n+2));}}
Qw;
}
if(er<ej+hq){
int a=aF(1);
if(bY&&(int)(r>>16&127)<dJ){int a2=aF(1);{Qy int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}
if(gD>2){a2=aF(1);Qy int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}}
int x=p[a];
int D=n;
bT(a,1);int ac=N[0],ad=N[1];
int fs=min(min(n,ac-1),a+min(sr[a],D)),fx=max(max(1,ad+1),a-min(sl[a],D));
bool Q=I>Bw;Qq fM=cT(I);
int nc=0;Qq Y=-fk*T;
Qy SR*rA=W+p[a-1]*ST,*rB=WT+p[a+1]*ST,*rC=WT+x*ST,*rD=W+x*ST;
ll ox=Ov[x],px=J[x];
Qq eA=(Qq)eS[a-1]+eS[a],hU=(Qq)eR[a-1]+eR[a];
int ch;
if(aN&&bY&&cm&&hY){
Qy Qz*vA=V+pl[a-1]*ST,*vB=VT+pl[a+1]*ST,*vC=VT+O[x]*ST,*vD=V+O[x]*ST;
Qq c0=-((Qq)eV[a-1]+eV[a]),aw=Q?1e300:(Qq)(Bw-I)*R,cb=(Qq)ox*R,cc=(Qq)px*R;
int nR=gL(a,a+2,fs,vA,vB,vC,vD,c0,cb,cc,R,aw,Y,0);
nc=gM(a,a-2,fx,vA,vB,vC,vD,c0,cb,cc,R,aw,Y,nR);
if(gQ&&nc){int w=0;
for(int c=0;c<nR;c++){int y=p[cq[c]];bool ok=true;for(int s:ai[y])if(aG[s]>=a){ok=false;Q4;}if(ok){cq[w]=cq[c];cF[w]=cF[c];w++;}}
for(int c=nR;c<nc;c++){int y=p[cq[c]];bool ok=true;for(int s:ag[y])if(aG[s]<=a){ok=false;Q4;}if(ok){cq[w]=cq[c];cF[w]=cF[c];w++;}}
nc=w;}
if(nc==0)Qw;
ch=bn(nc,by,aN);
if(ch<0)Qw;
int b=cq[ch],y=p[b];
SR w1=rA[y],w2=W[y*ST+p[a+1]],w3=W[p[b-1]*ST+x],w4=rD[p[b+1]];
cG[ch]=(Qq)w1.s+w2.s+w3.s+w4.s-eA-eS[b-1]-eS[b];
cE[ch]=(Qq)w1.r+w2.r+w3.r+w4.r-hU-eR[b-1]-eR[b];
ll dC;
if(b>a){ll mO=PO[b]-PO[a+1],mP=PP[b]-PP[a+1];dC=mO*px-ox*mP+Ov[y]*px-ox*J[y]+Ov[y]*mP-mO*J[y];}
else{ll mO=PO[a]-PO[b+1],mP=PP[a]-PP[b+1];dC=mO*J[y]-Ov[y]*mP+ox*J[y]-Ov[y]*px+ox*mP-mO*px;}
if(!Q&&I+dC>Bw)Qw;
cC[ch]=dC;
}else{
for(int b=a+2;b<=fs;b++){
int y=p[b];int d=b-a;if(sl[b]<d)Qw;
SR w1=rA[y],w2=rB[y],w3=rC[p[b-1]],w4=rD[p[b+1]];
Qq dG=(Qq)w1.s+w2.s+w3.s+w4.s-eA-eS[b-1]-eS[b];
Qq dE=(Qq)w1.r+w2.r+w3.r+w4.r-hU-eR[b-1]-eR[b];
ll mO=PO[b]-PO[a+1],mP=PP[b]-PP[a+1];
ll dC=mO*px-ox*mP+Ov[y]*px-ox*J[y]+Ov[y]*mP-mO*J[y];
Qq dF=gm*(lg(dG*af)-0.002*dE)-(Qq)dC*R;ll nC=I+dC;
if(nC>Bw&&!Q)Qw;
if(dF>Y){bool ok=true;for(int s:ai[y])if(aG[s]>=a){ok=false;Q4;}
if(ok){cq[nc]=b;cF[nc]=dF;cG[nc]=dG;cE[nc]=dE;cC[nc]=dC;nc++;}}
}
for(int b=a-2;b>=fx;b--){
int y=p[b];int d=a-b;if(sr[b]<d)Qw;
SR w1=rA[y],w2=rB[y],w3=rC[p[b-1]],w4=rD[p[b+1]];
Qq dG=(Qq)w1.s+w2.s+w3.s+w4.s-eA-eS[b-1]-eS[b];
Qq dE=(Qq)w1.r+w2.r+w3.r+w4.r-hU-eR[b-1]-eR[b];
ll mO=PO[a]-PO[b+1],mP=PP[a]-PP[b+1];
ll dC=mO*J[y]-Ov[y]*mP+ox*J[y]-Ov[y]*px+ox*mP-mO*px;
Qq dF=gm*(lg(dG*af)-0.002*dE)-(Qq)dC*R;ll nC=I+dC;
if(nC>Bw&&!Q)Qw;
if(dF>Y){bool ok=true;for(int s:ag[y])if(aG[s]<=a){ok=false;Q4;}
if(ok){cq[nc]=b;cF[nc]=dF;cG[nc]=dG;cE[nc]=dE;cC[nc]=dC;nc++;}}
}
if(nc==0)Qw;
ch=bn(nc,by,aN);
if(ch<0)Qw;
}
bc++;
int b=cq[ch],y=p[b];
p[a]=y;p[b]=x;aq(y,a);aq(x,b);pl[a]=O[y];pl[b]=O[x];
sl[a]=a-lo[y];sr[a]=hi[y]-a;sl[b]=b-lo[x];sr[b]=hi[x]-b;
for(int t=0;t<2;t++){int c0=t?b:a;for(int e=c0-1;e<=c0;e++){SR w=W[p[e]*ST+p[e+1]];eS[e]=w.s;eR[e]=w.r;eV[e]=V[O[p[e]]*ST+O[p[e+1]]];}}
{int l1=min(a,b),l2=max(a,b);ll dO=Ov[p[l1]]-Ov[p[l2]],dP=J[p[l1]]-J[p[l2]];for(int t=l1+1;t<=l2;t++){PO[t]+=dO;PP[t]+=dP;}for(int t=l1+1;t<=l2;t++){aj[t]=(Qq)PO[t];ak[t]=(Qq)PP[t];bk[t]=(Qz)PO[t];bl[t]=(Qz)PP[t];}}
X+=cG[ch];an+=cE[ch];I+=cC[ch];
if(I<=B){Qq f=as(X,an,I);if(f>aa){aa=f;Z=true;memcpy(ap,p,Q5(int)*(n+2));}}
Qw;
}
int i,j,k;Qy Qq fO=T*dL[hQ];
if(fL<bA){
if(fL<jw&&KN>0){
int x=ae(n);int A=1+(int)(r&3);if(A==4)A=1;r>>=2;
int a=aG[x];
if(r&1){
int y=iw[x*KN+ae(KN)];if(y<0)Qw;int b=aG[y];
if(b==a+1)Qw;
if(b>a){if(r&2){i=max(1,a-A+1);j=a+1;k=b;}else{i=a+1;j=b;k=min(n+1,b+A);}}
else{if(r&2){i=b;j=min(a,b+A);k=a+1;}else{i=b;j=max(b+1,a-A+1);k=a+1;}}
}else{
int y=ix[x*KN+ae(KN)];if(y<0)Qw;int b=aG[y];
if(b==a-1)Qw;
if(b<a){if(r&2){i=b+1;j=a;k=min(n+1,a+A);}else{i=max(1,b-A+1);j=b+1;k=a;}}
else{if(r&2){i=a;j=max(a+1,b-A+1);k=b+1;}else{i=a;j=min(b,a+A);k=b+1;}}
}
if(!(i<j&&j<k))Qw;
}else{
int la=1+(int)(r&3);if(la==4)la=1;r>>=2;
int lb;if(la>=n)Qw;
if((int)ae(100)<dB)lb=1+ae(n-la);else lb=1+ae(cX);
if(la+lb>n)Qw;
i=1+ae(n-la-lb+1);
if(r&1){j=i+la;k=j+lb;}else{j=i+lb;k=j+la;}
}
int la=j-i,lb=k-j;
{bool ok=true;for(int x=i;x<j;x++)if(sr[x]<lb){ok=false;Q4;}if(!ok)Qw;
for(int x=j;x<k;x++)if(sl[x]<la){ok=false;Q4;}if(!ok)Qw;}
{bool ok=true;
if(la<=lb){for(int x=i;x<j&&ok;x++)for(int s:ag[p[x]]){int ps=aG[s];if(ps>=j&&ps<k){ok=false;Q4;}}}
else{for(int x=j;x<k&&ok;x++)for(int s:ai[p[x]]){int ps=aG[s];if(ps>=i&&ps<j){ok=false;Q4;}}}
if(!ok)Qw;}
SR w1=W[p[i-1]*ST+p[j]],w2=W[p[k-1]*ST+p[i]],w3=W[p[j-1]*ST+p[k]];
Qq dG=(Qq)w1.s+w2.s+w3.s-eS[i-1]-eS[j-1]-eS[k-1];
Qq dE=(Qq)w1.r+w2.r+w3.r-eR[i-1]-eR[j-1]-eR[k-1];
ll dC=(PO[k]-PO[j])*(PP[j]-PP[i])-(PO[j]-PO[i])*(PP[k]-PP[j]);
Qq xg=dG*af;
Qq dF=gm*(lg(xg)-0.002*dE)-(Qq)dC*R;
ll nC=I+dC;
if(nC>Bw&&I<=Bw)Qw;
if(dF<fO)Qw;
bc++;
memcpy(hI,eS+i,Q5(Qz)*(la-1));memcpy(hJ,eR+i,Q5(Qz)*(la-1));
memmove(eS+i,eS+j,Q5(Qz)*(lb-1));memmove(eR+i,eR+j,Q5(Qz)*(lb-1));
memcpy(eS+i+lb,hI,Q5(Qz)*(la-1));memcpy(eR+i+lb,hJ,Q5(Qz)*(la-1));
eS[i-1]=w1.s;eR[i-1]=w1.r;eS[i+lb-1]=w2.s;eR[i+lb-1]=w2.r;eS[k-1]=w3.s;eR[k-1]=w3.r;
rotate(p+i,p+j,p+k);
for(int x=i;x<k;x++){int a=p[x];aq(a,x);sl[x]=x-lo[a];sr[x]=hi[a]-x;PO[x+1]=PO[x]+Ov[a];PP[x+1]=PP[x]+J[a];}
aY(i,k);
X+=dG;an+=dE;I=nC;
if(dF>0||I<=B){if(I<=B){Qq f=as(X,an,I);if(f>aa){aa=f;Z=true;memcpy(ap,p,Q5(int)*(n+2));}}}
}else if(fL<bA+hM){
int L=2+(int)ae(2);
int D1=(int)ae(100)<2*dB?n:cX;
int a=1+ae(n),b=a+L+ae(D1);
if(b+L-1>n)Qw;
bool ok=true;
for(int t=0;t<L&&ok;t++){int u=p[b+t],v=p[a+t];if(a+t<lo[u]||a+t>hi[u]||b+t<lo[v]||b+t>hi[v])ok=false;}
if(!ok)Qw;
for(int t=0;t<L&&ok;t++){for(int s:ag[p[a+t]]){int ps=aG[s];if(ps>=a+L&&ps<b+L){ok=false;Q4;}}
if(!ok)Q4;for(int s:ai[p[b+t]]){int ps=aG[s];if(ps>=a&&ps<b){ok=false;Q4;}}}
if(!ok)Qw;
ll OA=PO[a+L]-PO[a],PA=PP[a+L]-PP[a],OM=PO[b]-PO[a+L],PM=PP[b]-PP[a+L],OB=PO[b+L]-PO[b],PB=PP[b+L]-PP[b];
ll dC=OB*PM+OB*PA+OM*PA-OA*PM-OA*PB-OM*PB;
int A0=p[a],A1=p[a+L-1],B0=p[b],B1=p[b+L-1],pv=p[a-1],nx=p[b+L];
Qq dG,dE;
if(b==a+L){SR n1=W[pv*ST+B0],n2=W[B1*ST+A0],n3=W[A1*ST+nx];
dG=(Qq)n1.s+n2.s+n3.s-eS[a-1]-eS[a+L-1]-eS[b+L-1];dE=(Qq)n1.r+n2.r+n3.r-eR[a-1]-eR[a+L-1]-eR[b+L-1];}
else{int M0=p[a+L],M1=p[b-1];SR n1=W[pv*ST+B0],n2=W[B1*ST+M0],n3=W[M1*ST+A0],n4=W[A1*ST+nx];
dG=(Qq)n1.s+n2.s+n3.s+n4.s-eS[a-1]-eS[a+L-1]-eS[b-1]-eS[b+L-1];dE=(Qq)n1.r+n2.r+n3.r+n4.r-eR[a-1]-eR[a+L-1]-eR[b-1]-eR[b+L-1];}
Qq xg=dG*af;
Qq dF=gm*(lg(xg)-0.002*dE)-(Qq)dC*R;
ll nC=I+dC;
if(cm){if(nC>Bw&&I<=Bw)Qw;}else if(nC>B||I>B)dF-=cT(nC)-cT(I);
if(dF<fO)Qw;
bc++;
for(int t=0;t<L;t++){int u=p[a+t];p[a+t]=p[b+t];p[b+t]=u;}
for(int t=0;t<L;t++){int x=a+t,v=p[x];aq(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;x=b+t;v=p[x];aq(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;}
for(int t=a+1;t<=b+L;t++){PO[t]=PO[t-1]+Ov[p[t-1]];PP[t]=PP[t-1]+J[p[t-1]];}
for(int x=a-1;x<a+L;x++){SR w=W[p[x]*ST+p[x+1]];eS[x]=w.s;eR[x]=w.r;}
for(int x=b-1;x<b+L;x++){SR w=W[p[x]*ST+p[x+1]];eS[x]=w.s;eR[x]=w.r;}
aY(a,b+L);
X+=dG;an+=dE;I=nC;
if(I<=B){Qq f=as(X,an,I);if(f>aa){aa=f;Z=true;memcpy(ap,p,Q5(int)*(n+2));}}
}else if(fL<bA+fJ){
int D1=(int)ae(100)<2*dB?n:cX;
int a=1+ae(n),b=a+1+ae(D1),c=b+1+ae(D1);
if(c>n)Qw;
int x=p[a],y=p[b],z=p[c];
int na,nb,eQ;if(r&1){na=y;nb=z;eQ=x;}else{na=z;nb=x;eQ=y;}
if(a<lo[na]||a>hi[na]||b<lo[nb]||b>hi[nb]||c<lo[eQ]||c>hi[eQ])Qw;
int px=(na==x?a:nb==x?b:c),py=(na==y?a:nb==y?b:c),pz=(na==z?a:nb==z?b:c);
auto np=[&](int v){Q2 v==x?px:v==y?py:v==z?pz:aG[v];};
{bool ok=true;int mv[3]={x,y,z},mp[3]={px,py,pz};
for(int t=0;t<3&&ok;t++){for(int s:ag[mv[t]])if(np(s)<=mp[t]){ok=false;Q4;}if(!ok)Q4;for(int s:ai[mv[t]])if(np(s)>=mp[t]){ok=false;Q4;}}
if(!ok)Qw;}
ll gK=Ov[na]-Ov[x],iM=Ov[nb]-Ov[y];
ll Ta=L0+PO[a],Tb=L0+PO[b],Tc=L0+PO[c];
ll dC=J[na]*Ta+J[nb]*(Tb+gK)+J[eQ]*(Tc+gK+iM)-J[x]*Ta-J[y]*Tb-J[z]*Tc
+gK*(PP[b]-PP[a+1])+(gK+iM)*(PP[c]-PP[b+1]);
int bb[6]={a-1,a,b-1,b,c-1,c};int ns=0;
for(int t=0;t<6;t++)if(ns==0||bb[ns-1]!=bb[t])bb[ns++]=bb[t];
Qq dG=0,dE=0;for(int t=0;t<ns;t++){dG-=eS[bb[t]];dE-=eR[bb[t]];}
p[a]=na;p[b]=nb;p[c]=eQ;
SR nw[6];for(int t=0;t<ns;t++){nw[t]=W[p[bb[t]]*ST+p[bb[t]+1]];dG+=nw[t].s;dE+=nw[t].r;}
Qq xg=dG*af;
Qq dF=gm*(lg(xg)-0.002*dE)-(Qq)dC*R;
ll nC=I+dC;
bool iN=dF<fO;if(nC>Bw&&I<=Bw)iN=true;
if(iN){p[a]=x;p[b]=y;p[c]=z;Qw;}
bc++;
for(int t=0;t<ns;t++){eS[bb[t]]=nw[t].s;eR[bb[t]]=nw[t].r;}
int jF[3]={a,b,c};for(int t=0;t<3;t++){int q=jF[t],v=p[q];aq(v,q);sl[q]=q-lo[v];sr[q]=hi[v]-q;}
for(int t=a+1;t<=c;t++){PO[t]=PO[t-1]+Ov[p[t-1]];PP[t]=PP[t-1]+J[p[t-1]];}
aY(a,c+1);
X+=dG;an+=dE;I=nC;
if(I<=B){Qq f=as(X,an,I);if(f>aa){aa=f;Z=true;memcpy(ap,p,Q5(int)*(n+2));}}
}else if(fL<bA+fJ+ir){
int a=1+ae(n),b;
if((int)ae(100)<2*dB)b=1+ae(n);else{b=a+2+ae(cX);}
if(a>b)swap(a,b);
if(b>n||b-a<2)Qw;
int x=p[a],y=p[b];int d=b-a;
if(sr[a]<d||sl[b]<d)Qw;
{bool ok=true;for(int s:ag[x])if(aG[s]<=b){ok=false;Q4;}if(!ok)Qw;
for(int s:ai[y])if(aG[s]>=a){ok=false;Q4;}if(!ok)Qw;}
SR w1=W[p[a-1]*ST+y],w2=W[y*ST+p[a+1]],w3=W[p[b-1]*ST+x],w4=W[x*ST+p[b+1]];
Qq dG=(Qq)w1.s+w2.s+w3.s+w4.s-eS[a-1]-eS[a]-eS[b-1]-eS[b];
Qq dE=(Qq)w1.r+w2.r+w3.r+w4.r-eR[a-1]-eR[a]-eR[b-1]-eR[b];
ll mO=PO[b]-PO[a+1],mP=PP[b]-PP[a+1];
ll dC=mO*J[x]-Ov[x]*mP+Ov[y]*J[x]-Ov[x]*J[y]+Ov[y]*mP-mO*J[y];
Qq xg=dG*af;
Qq dF=gm*(lg(xg)-0.002*dE)-(Qq)dC*R;
ll nC=I+dC;
if(nC>Bw&&I<=Bw)Qw;
if(dF<fO)Qw;
bc++;
p[a]=y;p[b]=x;aq(y,a);aq(x,b);
sl[a]=a-lo[y];sr[a]=hi[y]-a;sl[b]=b-lo[x];sr[b]=hi[x]-b;
eS[a-1]=w1.s;eR[a-1]=w1.r;eS[a]=w2.s;eR[a]=w2.r;eS[b-1]=w3.s;eR[b-1]=w3.r;eS[b]=w4.s;eR[b]=w4.r;
ll dO=Ov[y]-Ov[x],dP=J[y]-J[x];
for(int t=a+1;t<=b;t++){PO[t]+=dO;PP[t]+=dP;}
aY(a,b+1);
X+=dG;an+=dE;I=nC;
if(I<=B){Qq f=as(X,an,I);if(f>aa){aa=f;Z=true;memcpy(ap,p,Q5(int)*(n+2));}}
}else{
int L=3+ae(4);if(L>n)Qw;
int i=1+ae(n-L+1),k=i+L;
bool ok=true;
for(int x=i;x<k;x++){int nx=i+k-1-x;int a=p[x];if(nx<lo[a]||nx>hi[a]){ok=false;Q4;}}
if(!ok)Qw;
for(int x=i;x<k&&ok;x++)for(int s:ag[p[x]])if(aG[s]<k){ok=false;Q4;}
if(!ok)Qw;
Qq dG=0,dE=0;ll dC=0;
for(int x=i;x<k;x++){int a=p[x];dC+=Ov[a]*(PP[x]-PP[i])-J[a]*(PO[x]-PO[i]);}
for(int x=i;x<k-1;x++){SR w=W[p[x+1]*ST+p[x]];dG+=w.s-eS[x];dE+=w.r-eR[x];}
SR w1=W[p[i-1]*ST+p[k-1]],w2=W[p[i]*ST+p[k]];
dG+=(Qq)w1.s+w2.s-eS[i-1]-eS[k-1];dE+=(Qq)w1.r+w2.r-eR[i-1]-eR[k-1];
Qq xg=dG*af;
Qq dF=gm*(lg(xg)-0.002*dE)-(Qq)dC*R;
ll nC=I+dC;
if(nC>Bw&&I<=Bw)Qw;
if(dF<fO)Qw;
bc++;
reverse(p+i,p+k);
for(int x=i;x<k;x++){int a=p[x];aq(a,x);sl[x]=x-lo[a];sr[x]=hi[a]-x;PO[x+1]=PO[x]+Ov[a];PP[x+1]=PP[x]+J[a];}
for(int x=i-1;x<k;x++){SR w=W[p[x]*ST+p[x+1]];eS[x]=w.s;eR[x]=w.r;}
aY(i,k);
X+=dG;an+=dE;I=nC;
if(I<=B){Qq f=as(X,an,I);if(f>aa){aa=f;Z=true;memcpy(ap,p,Q5(int)*(n+2));}}
}
}
if(fX>0&&Z){
Qq eh=getenv("ILST")?atof(getenv("ILST")):1e-4;int ei=3;
Qq f0,f1;ll c0,c1;bool v0=bd(ap,f0,c0)&&c0<=B;
S3::ho(ap,bL+go,eh,ei,gP);
bool v1=bd(S3::cV,f1,c1)&&c1<=B;
if(v1&&(!v0||f1>f0)){memcpy(ap,S3::cV,Q5(int)*(n+2));aa=f1;}
}
int*jf=Z?ap:fe;
Qq jg;ll jG;
string cy;for(int x=1;x<=n;x++){cy+=to_string(jf[x]+1);cy+=x==n?'\n':' ';}
fwrite(cy.data(),1,cy.size(),stdout);
Q2 0;
}
