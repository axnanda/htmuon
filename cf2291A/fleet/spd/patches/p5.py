# Patch 5 (exact): float prefilter + exact double re-check in the swap kernels scanSwR/scanSwL.
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
i = src.index("#define SW_GATHER(b)")
j = src.index("static int precOut[8];")
new = r"""#define SW_GATHER(b) \
    __m256i iy = _mm256_loadu_si256((const __m256i *)(pl + (b))), ip = _mm256_loadu_si256((const __m256i *)(pl + (b) - 1)), in = _mm256_loadu_si256((const __m256i *)(pl + (b) + 1)); \
    __m256 g = _mm256_add_ps(_mm256_add_ps(_mm256_i32gather_ps(rA, iy, 4), _mm256_i32gather_ps(rB, iy, 4)), _mm256_add_ps(_mm256_i32gather_ps(rC, ip, 4), _mm256_i32gather_ps(rD, in, 4))); \
    g = _mm256_sub_ps(g, _mm256_add_ps(_mm256_loadu_ps(eV + (b) - 1), _mm256_loadu_ps(eV + (b))));
// swap heat-bath scans with a float prefilter that provably keeps every lane the double test keeps; survivors are
// re-evaluated with exactly the double operations of the original kernel.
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
"""
src = src[:i] + new + src[j:]
open(sys.argv[2], 'w').write(src)
print('ok')
