# Patch 4 (rounding-level): SIMD for the standard stretches of the skip-insertion move; scalar skip logic only around
# immovable agents. In exact arithmetic identical; floating-point rounding of the stretch sums differs.
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
kern = r"""// skip-insertion stretch kernels: single agent x, positions whose agent shifts by one towards the hole.
// Right: candidate hole q, g=VT[x][pl[q]]+V[x][pl[q+1]]-eV[q], t=POd[q+1]aP-PPd[q+1]bO, stops at the first agent with sl<1.
// Returns the first immovable position (or qmax+1). Float prefilter + exact double test as in filtInsR.
AVX2FN static int skipScanR(int q,int qmax,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr){
const double Tm=POd[n+1]*aP+PPd[n+1]*bO,M=1e-6*(3.0*fabs(c0)+6.0*(double)vMaxAbs+8.0*Tm+fabs(cut))+1e-30;
const __m256i one=_mm256_set1_epi32(1);
const __m256 vaP=_mm256_set1_ps((float)aP),vbO=_mm256_set1_ps((float)bO),vc=_mm256_set1_ps((float)c0),vcut=_mm256_set1_ps((float)(cut-M)),
vlim=_mm256_set1_ps(lim>1e30?INFINITY:(float)(lim+1e-6*(Tm+fabs(lim))+1e-30));
int nc=ncr,qb=qmax+1;
for(;q<=qmax;q+=8){
__m256i i0=_mm256_loadu_si256((const __m256i*)(pl+q)),i1=_mm256_loadu_si256((const __m256i*)(pl+q+1));
__m256 g=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT,i0,4),_mm256_i32gather_ps(row,i1,4)),_mm256_loadu_ps(eV+q));
int brk=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(one,_mm256_loadu_si256((const __m256i*)(sl+q)))));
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
// Left: positions q down to qmin, candidate hole q uses gap q-1; stops at the first agent with sr<1; returns it (or qmin-1).
AVX2FN static int skipScanL(int q,int qmin,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr){
const double Tm=POd[n+1]*aP+PPd[n+1]*bO,M=1e-6*(3.0*fabs(c0)+6.0*(double)vMaxAbs+8.0*Tm+fabs(cut))+1e-30;
const __m256i one=_mm256_set1_epi32(1);
const __m256 vaP=_mm256_set1_ps((float)aP),vbO=_mm256_set1_ps((float)bO),vc=_mm256_set1_ps((float)c0),vcut=_mm256_set1_ps((float)(cut-M)),
vlim=_mm256_set1_ps(lim>1e30?INFINITY:(float)(lim+1e-6*(Tm+fabs(lim))+1e-30));
int nc=ncr,qb=qmin-1;
const int qgmin=qmin-1;
for(int qg=q-1;qg>=qgmin;qg-=8){
int b=qg-7;
__m256i i0=_mm256_loadu_si256((const __m256i*)(pl+b)),i1=_mm256_loadu_si256((const __m256i*)(pl+b+1));
__m256 g=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT,i0,4),_mm256_i32gather_ps(row,i1,4)),_mm256_loadu_ps(eV+b));
int brk=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(one,_mm256_loadu_si256((const __m256i*)(sr+b+1)))));
__m256 t=_mm256_sub_ps(_mm256_mul_ps(_mm256_loadu_ps(POf+b+1),vaP),_mm256_mul_ps(_mm256_loadu_ps(PPf+b+1),vbO));
__m256 d=_mm256_sub_ps(_mm256_add_ps(vc,g),t);
int mk=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(d,vcut,_CMP_GT_OQ),_mm256_cmp_ps(t,vlim,_CMP_LE_OQ)));
int cutl=qgmin-b;mk&=-(1<<(cutl>0?cutl:0));
mk&=aboveTop[brk];
if(mk){
float gs[8];_mm256_storeu_ps(gs,g);
do{int j=31-__builtin_clz(mk);mk^=1<<j;
double tt=POd[b+j+1]*aP-PPd[b+j+1]*bO,dd=(c0+(double)gs[j])-tt;
if(dd>cut&&tt<=lim){cq[nc]=b+j+1;cF[nc]=dd;nc++;}}while(mk);
}
if(brk){const int j1=31-__builtin_clz(brk);if(b+j1+1>=qmin)qb=b+j1+1;break;}
}
ncr=nc;return qb;
}
"""
rep("AVX2FN static int sampleAvx(", kern + "AVX2FN static int sampleAvx(")
rep("""{
int qmax=min(min(n,succMin-1),hi[x]);
int h=a,prevH=p[a-1],nsk=0;double Ls=0,Eq=(double)eV[a-1]+eV[a],jump=0,skO=0,skP=0,skE=0;
double bo=POd[a+1],bp=PPd[a+1];
for(int q=a+1;q<=qmax;q++){
Eq+=eV[q];int m=p[q];""", """{
const int qmax=min(min(n,succMin-1),hi[x]);
int h=a,prevH=p[a-1],nsk=0;double Ls=0,Eq=(double)eV[a-1]+eV[a],jump=0,skO=0,skP=0,skE=0;
const double bo=POd[a+1],bp=PPd[a+1],kk=bo*px-bp*ox;
int q=a+1;
if(simd&&qmax-q>=skMin){
const double K=(double)V[lab[p[a-1]]*ST+lab[p[a+1]]]-eV[a-1]-eV[a];
const int qb=skipScanR(q,qmax,rowT,row,K+kk,px,ox,overNow?1e300:slackB+kk,cut,nc);
if(qb>q){memcpy(naR+q-1,p+q,sizeof(int)*(qb-q));h=qb-1;prevH=p[qb-1];Ls=K-(double)eV[qb-1];Eq=0;}
q=qb;
}
for(;q<=qmax;q++){
if(simd&&nsk==0&&qmax-q>=skMin&&prevH==p[q-1]&&sl[q]>=1){
const double K=Ls-Eq+(double)eV[q-1];
const int qb=skipScanR(q,qmax,rowT,row,K+kk-jump,px,ox,overNow?1e300:slackB+kk-jump,cut,nc);
memcpy(naR+q-1,p+q,sizeof(int)*(qb-q));h=qb-1;prevH=p[qb-1];Ls=K-(double)eV[qb-1];Eq=0;
q=qb;if(q>qmax)break;
}
Eq+=eV[q];int m=p[q];""")
rep("""{
int qmin=max(max(1,predMax+1),lo[x]);
int h=a,nextH=p[a+1],nsk=0;double Rs=0,Eq=(double)eV[a-1]+eV[a],jump=0,skO=0,skP=0,skE=0;
double bo=POd[a],bp=PPd[a];
for(int q=a-1;q>=qmin;q--){
Eq+=eV[q-1];int m=p[q];""", """{
const int qmin=max(max(1,predMax+1),lo[x]);
int h=a,nextH=p[a+1],nsk=0;double Rs=0,Eq=(double)eV[a-1]+eV[a],jump=0,skO=0,skP=0,skE=0;
const double bo=POd[a],bp=PPd[a],kk=bo*px-bp*ox;
int q=a-1;
if(simd&&q-qmin>=skMin){
const double K=(double)V[lab[p[a-1]]*ST+lab[p[a+1]]]-eV[a-1]-eV[a];
const int qb=skipScanL(q,qmin,rowT,row,K+kk,px,ox,overNow?1e300:slackB+kk,cut,nc);
if(qb<q){memcpy(naL+qb+2,p+qb+1,sizeof(int)*(q-qb));h=qb+1;nextH=p[qb+1];Rs=K-(double)eV[qb];Eq=0;}
q=qb;
}
for(;q>=qmin;q--){
if(simd&&nsk==0&&q-qmin>=skMin&&nextH==p[q+1]&&sr[q]>=1){
const double K=Rs-Eq+(double)eV[q];
const int qb=skipScanL(q,qmin,rowT,row,K+kk-jump,px,ox,overNow?1e300:slackB+kk-jump,cut,nc);
memcpy(naL+qb+2,p+qb+1,sizeof(int)*(q-qb));h=qb+1;nextH=p[qb+1];Rs=K-(double)eV[qb];Eq=0;
q=qb;if(q<qmin)break;
}
Eq+=eV[q-1];int m=p[q];""")
rep("bool useSkip=true;", "int skMin=7;if(getenv(\"SKMIN\"))skMin=atoi(getenv(\"SKMIN\"));bool useSkip=true;")
open(sys.argv[2], 'w').write(src)
print('ok')
