#!/usr/bin/env python3
# mkspk.py SRC OUT [STEPS] : tier-1 scan-kernel patches (half K) against sol_final_r3_readable.cpp.
# STEPS is a comma list of step names (default: all, in order). Every step keeps the trajectory byte-identical.
import sys

def rep(s, old, new, cnt=1):
    c = s.count(old)
    if c != cnt:
        raise SystemExit("patch anchor count %d != %d: %r" % (c, cnt, old[:80]))
    return s.replace(old, new)

# ---------------------------------------------------------------------------------------------------------------
# step "ins": insertion scans filtInsR / filtInsL.
# The float pre-filter (with its safety margin M) is kept as the cheap gate. When a vector has float survivors,
# the old code re-tested each lane in scalar double (tt, dd) inside a ctz loop with data-dependent branches. The
# new code re-tests all 8 lanes at once in AVX double with the same IEEE operations in the same order
# (tt = PO*aP - PP*bO, dd = (c0 + g) - tt; no FMA is enabled, so no contraction) and appends the passing lanes with
# branch-free LUT left-packing (vpermps/vpermd) in the same lane order (ascending for R, descending for L). Lanes
# that fail the float gate also fail the double test (the gate is conservative), so the candidate list, its order
# and its values are unchanged. The range end (qmax / qmin) is folded into the break mask as synthetic break lanes,
# which replaces the per-vector tail-mask arithmetic; the first-break position returned to the caller is unchanged
# because synthetic lanes lie outside the range.
INS_OLD_R = r'''AVX2FN static int filtInsR(int q,int qmax,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr){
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
'''

INS_NEW = r'''alignas(32) static int lutPdA[16][8],lutPdD[16][8],lutQA[2][16][8],lutQD[2][16][8];static int lutPc[16];
static void initLut(){for(int m=0;m<16;m++){int a=0,d=0;for(int j=0;j<4;j++)if(m>>j&1){lutPdA[m][2*a]=2*j;lutPdA[m][2*a+1]=2*j+1;lutQA[0][m][a]=j;lutQA[1][m][a]=j+4;a++;}
for(int j=3;j>=0;j--)if(m>>j&1){lutPdD[m][2*d]=2*j;lutPdD[m][2*d+1]=2*j+1;lutQD[0][m][d]=j;lutQD[1][m][d]=j+4;d++;}lutPc[m]=a;}}
#define LUTV(t) _mm256_load_si256((const __m256i*)(t))
AVX2FN static int filtInsR(int q,int qmax,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr){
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
AVX2FN static int filtInsL(int q,int qmin,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr,int off){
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
'''

INIT_OLD = 'for(int i=0;i<256;i++){int h=-1;for(int j=0;j<8;j++)if(i>>j&1)h=j;aboveTop[i]=(unsigned char)(h<0?0xff:0xff&~((2<<h)-1));}'


def step_ins(s):
    s = rep(s, INS_OLD_R, INS_NEW)
    s = rep(s, INIT_OLD, INIT_OLD + 'initLut();')
    return s



# ---------------------------------------------------------------------------------------------------------------
# step "lay": the hot per-position arrays (p, sl, sr, pl, eV, POf, PPf, POd, PPd) become members of one 64-byte
# aligned static struct, so a single base register reaches all of them. In the 1,300-line main the register
# allocator otherwise spills one base pointer per array and reloads it inside the scan loops. Same sizes plus a
# little slack and the same padding; no value changes.
LAY = [
 ('static int p_[MAXN+2+2*PADV],pos[MAXN];\nstatic int*const p=p_+PADV;\nstatic int sl_[MAXN+2+2*PADV],sr_[MAXN+2+2*PADV];\nstatic int*const sl=sl_+PADV,*const sr=sr_+PADV;',
  'static const int PAL=MAXN+2+2*PADV+6,PAL3=MAXN+3+2*PADV+5;\nstatic struct alignas(64) HotArr{int p_[PAL],sl_[PAL],sr_[PAL],pl_[PAL];float eV_[PAL],POf_[PAL3],PPf_[PAL3];double POd_[PAL3],PPd_[PAL3];}HA;\nstatic int pos[MAXN];\nstatic int*const p=HA.p_+PADV;\nstatic int*const sl=HA.sl_+PADV,*const sr=HA.sr_+PADV;'),
 ('static float V[MAXN*ST],VT[MAXN*ST],eV_[MAXN+2+2*PADV];\nstatic float*const eV=eV_+PADV;','static float V[MAXN*ST],VT[MAXN*ST];\nstatic float*const eV=HA.eV_+PADV;'),
 ('static double POd_[MAXN+3+2*PADV],PPd_[MAXN+3+2*PADV];\nstatic double*const POd=POd_+PADV,*const PPd=PPd_+PADV;','static double*const POd=HA.POd_+PADV,*const PPd=HA.PPd_+PADV;'),
 ('static float POf_[MAXN+3+2*PADV],PPf_[MAXN+3+2*PADV];\nstatic float*const POf=POf_+PADV,*const PPf=PPf_+PADV;','static float*const POf=HA.POf_+PADV,*const PPf=HA.PPf_+PADV;'),
 ('static int lab[MAXN],labInv[MAXN],pl_[MAXN+2+2*PADV];\nstatic int*const pl=pl_+PADV;','static int lab[MAXN],labInv[MAXN];\nstatic int*const pl=HA.pl_+PADV;'),
 ('for(int i=0;i<MAXN+2+2*PADV;i++)pl_[i]=n;','for(int i=0;i<MAXN+2+2*PADV;i++)HA.pl_[i]=n;'),
 ('for(int i=0;i<MAXN+2+2*PADV;i++)if(i<PADV+1||i>PADV+n)p_[i]=n;','for(int i=0;i<MAXN+2+2*PADV;i++)if(i<PADV+1||i>PADV+n)HA.p_[i]=n;'),
]


def step_lay(s):
    for o, n in LAY:
        s = rep(s, o, n)
    return s



# ---------------------------------------------------------------------------------------------------------------
# step "swp": swap scans scanSwR / scanSwL. (1) The range end is folded into the per-lane skip mask (one extra
# vector compare against bhi-a, resp. a-blo, instead of the scalar tail-mask arithmetic per vector). (2) When the
# float gate has survivors, all 8 lanes are re-tested in AVX double with the scalar recheck's exact operations
# (crd, ctd, dd as before, same association) and passing lanes are appended with LUT left-packing in the original
# order (ascending for R, descending for L). Needs step "ins" (LUT tables).
SWP = [
(r"""__m256i dv=_mm256_add_epi32(_mm256_set1_epi32(b-a),iota);
int skip=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(dv,_mm256_loadu_si256((const __m256i*)(sl+b)))));""",
r"""__m256i dv=_mm256_add_epi32(_mm256_set1_epi32(b-a),iota);
int skip=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_or_si256(_mm256_cmpgt_epi32(dv,_mm256_loadu_si256((const __m256i*)(sl+b))),_mm256_cmpgt_epi32(dv,vtl))));"""),
(r"""const __m256i iota=_mm256_setr_epi32(0,1,2,3,4,5,6,7);
for(;b<=bhi;b+=8){""", r"""const __m256i iota=_mm256_setr_epi32(0,1,2,3,4,5,6,7),vtl=_mm256_set1_epi32(bhi-a);
for(;b<=bhi;b+=8){"""),
(r"""mk&=~skip;
int rem=bhi-b;mk&=(2<<(rem<7?rem:7))-1;
if(mk){
float gs[8];_mm256_storeu_ps(gs,g);
do{const int jl=__builtin_ctz(mk);mk&=mk-1;const int q=b+jl;
const double p0=POd[q],p1=POd[q+1],q0=PPd[q],q1=PPd[q+1];
const double crd=(p1-p0)*(q0-Qa)-(p0-Pa)*(q1-q0);
const double ctd=((p1-Pa)*pxb-oxb*(q1-Qa))+crd*invB;
const double dd=(c0+(double)gs[jl])-ctd;
if(dd>cut&&ctd<=lim){cq[nc]=q;cF[nc]=dd;nc++;}}while(mk);
}""", r"""mk&=~skip;
if(mk){
const __m256d dPa=_mm256_set1_pd(Pa),dQa=_mm256_set1_pd(Qa),dpx=_mm256_set1_pd(pxb),dox=_mm256_set1_pd(oxb),dib=_mm256_set1_pd(invB),dc=_mm256_set1_pd(c0),dcut=_mm256_set1_pd(cut),dlim=_mm256_set1_pd(lim);
__m256d p0=_mm256_loadu_pd(POd+b),p1=_mm256_loadu_pd(POd+b+1),q0=_mm256_loadu_pd(PPd+b),q1=_mm256_loadu_pd(PPd+b+1);
__m256d crd=_mm256_sub_pd(_mm256_mul_pd(_mm256_sub_pd(p1,p0),_mm256_sub_pd(q0,dQa)),_mm256_mul_pd(_mm256_sub_pd(p0,dPa),_mm256_sub_pd(q1,q0)));
__m256d ctd=_mm256_add_pd(_mm256_sub_pd(_mm256_mul_pd(_mm256_sub_pd(p1,dPa),dpx),_mm256_mul_pd(dox,_mm256_sub_pd(q1,dQa))),_mm256_mul_pd(crd,dib));
const __m256d dl=_mm256_sub_pd(_mm256_add_pd(dc,_mm256_cvtps_pd(_mm256_castps256_ps128(g))),ctd);
int ml=_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dl,dcut,_CMP_GT_OQ),_mm256_cmp_pd(ctd,dlim,_CMP_LE_OQ)));
p0=_mm256_loadu_pd(POd+b+4);p1=_mm256_loadu_pd(POd+b+5);q0=_mm256_loadu_pd(PPd+b+4);q1=_mm256_loadu_pd(PPd+b+5);
crd=_mm256_sub_pd(_mm256_mul_pd(_mm256_sub_pd(p1,p0),_mm256_sub_pd(q0,dQa)),_mm256_mul_pd(_mm256_sub_pd(p0,dPa),_mm256_sub_pd(q1,q0)));
ctd=_mm256_add_pd(_mm256_sub_pd(_mm256_mul_pd(_mm256_sub_pd(p1,dPa),dpx),_mm256_mul_pd(dox,_mm256_sub_pd(q1,dQa))),_mm256_mul_pd(crd,dib));
const __m256d dh=_mm256_sub_pd(_mm256_add_pd(dc,_mm256_cvtps_pd(_mm256_extractf128_ps(g,1))),ctd);
mk&=ml|_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dh,dcut,_CMP_GT_OQ),_mm256_cmp_pd(ctd,dlim,_CMP_LE_OQ)))<<4;
const __m256i vq=_mm256_add_epi32(_mm256_set1_epi32(b),iota);const int m0=mk&15,m1=mk>>4;
_mm256_storeu_pd(cF+nc,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dl),LUTV(lutPdA[m0]))));
_mm_storeu_si128((__m128i*)(cq+nc),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQA[0][m0]))));nc+=lutPc[m0];
_mm256_storeu_pd(cF+nc,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dh),LUTV(lutPdA[m1]))));
_mm_storeu_si128((__m128i*)(cq+nc),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQA[1][m1]))));nc+=lutPc[m1];
}"""),
(r"""__m256i dv=_mm256_sub_epi32(_mm256_set1_epi32(a-b),iota);
int skip=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(dv,_mm256_loadu_si256((const __m256i*)(sr+b)))));""",
r"""__m256i dv=_mm256_sub_epi32(_mm256_set1_epi32(a-b),iota);
int skip=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_or_si256(_mm256_cmpgt_epi32(dv,_mm256_loadu_si256((const __m256i*)(sr+b))),_mm256_cmpgt_epi32(dv,vtl))));"""),
(r"""const __m256i iota=_mm256_setr_epi32(0,1,2,3,4,5,6,7);
for(;bq>=blo;bq-=8){""", r"""const __m256i iota=_mm256_setr_epi32(0,1,2,3,4,5,6,7),vtl=_mm256_set1_epi32(a-blo);
for(;bq>=blo;bq-=8){"""),
(r"""mk&=~skip&0xff;
int cutl=blo-b;mk&=-(1<<(cutl>0?cutl:0));
if(mk){
float gs[8];_mm256_storeu_ps(gs,g);
do{const int jl=31-__builtin_clz(mk);mk^=1<<jl;const int q=b+jl;
const double p0=POd[q],p1=POd[q+1],q0=PPd[q],q1=PPd[q+1];
const double crd=(Pa-p1)*(q1-q0)-(p1-p0)*(Qa-q1);
const double ctd=(oxb*(Qa-q0)-pxb*(Pa-p0))+crd*invB;
const double dd=(c0+(double)gs[jl])-ctd;
if(dd>cut&&ctd<=lim){cq[nc]=q;cF[nc]=dd;nc++;}}while(mk);
}""", r"""mk&=~skip&0xff;
if(mk){
const __m256d dPa=_mm256_set1_pd(Pa),dQa=_mm256_set1_pd(Qa),dpx=_mm256_set1_pd(pxb),dox=_mm256_set1_pd(oxb),dib=_mm256_set1_pd(invB),dc=_mm256_set1_pd(c0),dcut=_mm256_set1_pd(cut),dlim=_mm256_set1_pd(lim);
__m256d p0=_mm256_loadu_pd(POd+b),p1=_mm256_loadu_pd(POd+b+1),q0=_mm256_loadu_pd(PPd+b),q1=_mm256_loadu_pd(PPd+b+1);
__m256d crd=_mm256_sub_pd(_mm256_mul_pd(_mm256_sub_pd(dPa,p1),_mm256_sub_pd(q1,q0)),_mm256_mul_pd(_mm256_sub_pd(p1,p0),_mm256_sub_pd(dQa,q1)));
__m256d ctd=_mm256_add_pd(_mm256_sub_pd(_mm256_mul_pd(dox,_mm256_sub_pd(dQa,q0)),_mm256_mul_pd(dpx,_mm256_sub_pd(dPa,p0))),_mm256_mul_pd(crd,dib));
const __m256d dl=_mm256_sub_pd(_mm256_add_pd(dc,_mm256_cvtps_pd(_mm256_castps256_ps128(g))),ctd);
int ml=_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dl,dcut,_CMP_GT_OQ),_mm256_cmp_pd(ctd,dlim,_CMP_LE_OQ)));
p0=_mm256_loadu_pd(POd+b+4);p1=_mm256_loadu_pd(POd+b+5);q0=_mm256_loadu_pd(PPd+b+4);q1=_mm256_loadu_pd(PPd+b+5);
crd=_mm256_sub_pd(_mm256_mul_pd(_mm256_sub_pd(dPa,p1),_mm256_sub_pd(q1,q0)),_mm256_mul_pd(_mm256_sub_pd(p1,p0),_mm256_sub_pd(dQa,q1)));
ctd=_mm256_add_pd(_mm256_sub_pd(_mm256_mul_pd(dox,_mm256_sub_pd(dQa,q0)),_mm256_mul_pd(dpx,_mm256_sub_pd(dPa,p0))),_mm256_mul_pd(crd,dib));
const __m256d dh=_mm256_sub_pd(_mm256_add_pd(dc,_mm256_cvtps_pd(_mm256_extractf128_ps(g,1))),ctd);
mk&=ml|_mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(dh,dcut,_CMP_GT_OQ),_mm256_cmp_pd(ctd,dlim,_CMP_LE_OQ)))<<4;
const __m256i vq=_mm256_add_epi32(_mm256_set1_epi32(b),iota);const int m0=mk&15,m1=mk>>4;
_mm256_storeu_pd(cF+nc,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dh),LUTV(lutPdD[m1]))));
_mm_storeu_si128((__m128i*)(cq+nc),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQD[1][m1]))));nc+=lutPc[m1];
_mm256_storeu_pd(cF+nc,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(dl),LUTV(lutPdD[m0]))));
_mm_storeu_si128((__m128i*)(cq+nc),_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(vq,LUTV(lutQD[0][m0]))));nc+=lutPc[m0];
}"""),
]


def step_swp(s):
    for o, n in SWP:
        s = rep(s, o, n)
    return s



# ---------------------------------------------------------------------------------------------------------------
# step "smp": heat-bath sampling for 1 <= nc <= 7 candidates (the scalar path of sampleHB; nc >= 8 already uses
# sampleAvx). Max, weights and their sum are computed in AVX instead of three scalar loops. Exactness: every
# weight is 0 or a table value exptab[i], i <= 2035 (z < 15.9), i.e. a float in [2^-23, 1), hence a multiple of
# 2^-46 and < 1; a sum of at most 63 such terms (here at most 8 incl. the current state's tot0) is exact in double,
# so tot = tot0 + S and S = tot - tot0 are bit-identical to the sequential sums. The max is order-free. The
# inverse-CDF walk (sequential u -= w), the RNG calls and the MG acceptance are unchanged. Lanes >= nc are
# blended to mx before the table index is formed (z = 0, index 0), so stale cF values never index exptab.
SMP = [
(r"""static inline int sampleHB(int nc,double invT,bool simd){
if(simd&&nc>=8)return sampleAvx(nc,invT,(double)(rnd()>>11)*0x1p-53);""",
r"""AVX2FN static int sampleSm(int nc,double invT){
const __m256d i4=_mm256_setr_pd(0,1,2,3),vn=_mm256_set1_pd((double)nc);
const __m256d k0=_mm256_cmp_pd(i4,vn,_CMP_LT_OQ),k1=_mm256_cmp_pd(_mm256_add_pd(i4,_mm256_set1_pd(4.0)),vn,_CMP_LT_OQ);
const __m256d a0=_mm256_loadu_pd(cF),a1=_mm256_loadu_pd(cF+4);
__m256d x=_mm256_max_pd(_mm256_and_pd(a0,k0),_mm256_and_pd(a1,k1));
x=_mm256_max_pd(x,_mm256_permute2f128_pd(x,x,1));x=_mm256_max_pd(x,_mm256_permute_pd(x,5));
const double mx=_mm256_cvtsd_f64(x);
const double tot0=mx*invT>=15.9?0.0:(double)exptab[(int)(mx*invT*128.0)];
const __m256d vmx=_mm256_set1_pd(mx),vs=_mm256_set1_pd(invT),vlim=_mm256_set1_pd(15.9),v128=_mm256_set1_pd(128.0),vcap=_mm256_set1_pd(2047.0);
const __m256d z0=_mm256_mul_pd(_mm256_sub_pd(vmx,_mm256_blendv_pd(vmx,a0,k0)),vs),z1=_mm256_mul_pd(_mm256_sub_pd(vmx,_mm256_blendv_pd(vmx,a1,k1)),vs);
const __m256i ix=_mm256_set_m128i(_mm256_cvttpd_epi32(_mm256_min_pd(_mm256_mul_pd(z1,v128),vcap)),_mm256_cvttpd_epi32(_mm256_min_pd(_mm256_mul_pd(z0,v128),vcap)));
const __m256 e=_mm256_i32gather_ps(exptab,ix,4);
const __m256d w0=_mm256_and_pd(_mm256_cvtps_pd(_mm256_castps256_ps128(e)),_mm256_and_pd(_mm256_cmp_pd(z0,vlim,_CMP_LT_OQ),k0));
const __m256d w1=_mm256_and_pd(_mm256_cvtps_pd(_mm256_extractf128_ps(e,1)),_mm256_and_pd(_mm256_cmp_pd(z1,vlim,_CMP_LT_OQ),k1));
_mm256_storeu_pd(cF,w0);_mm256_storeu_pd(cF+4,w1);
__m256d sv=_mm256_add_pd(w0,w1);sv=_mm256_add_pd(sv,_mm256_permute2f128_pd(sv,sv,1));sv=_mm256_add_pd(sv,_mm256_permute_pd(sv,5));
const double S=_mm256_cvtsd_f64(sv),tot=tot0+S;
if(MGk){if(S<=0)return-1;double u=(double)(rnd()>>11)*0x1p-53*S;int ch=-1;for(int c=0;c<nc;c++){u-=cF[c];if(u<0){ch=c;break;}}if(ch<0)return-1;
double a=S/(tot-cF[ch]);if(a<1.0&&rA()>=a)return-1;return ch;}
double u=(double)(rnd()>>11)*0x1p-53*tot;
for(int c=0;c<nc;c++){u-=cF[c];if(u<0)return c;}
return-1;
}
static inline int sampleHB(int nc,double invT,bool simd){
if(simd&&nc>=8)return sampleAvx(nc,invT,(double)(rnd()>>11)*0x1p-53);
if(simd)return sampleSm(nc,invT);"""),
]


def step_smp(s):
    for o, n in SMP:
        s = rep(s, o, n)
    return s



# ---------------------------------------------------------------------------------------------------------------
# step "dns": a second, fully branch-free pair of insertion kernels (no float gate: every lane is tested in AVX
# double, then LUT left-packing) for dense scans, where about half of the vectors hold a candidate and the hybrid's
# if(mk) branch mispredicts. Both kernel pairs produce the same candidate list (the float gate of the hybrid is
# conservative), so the choice only affects speed. Selector (static, per run): dense pair when fewer than 65 % of the
# agents have a full window [1, n] (windowed / Q25 / tight families: 0.8-1.7 candidates per vector; loose, sparse,
# symmetric and copula families have >= 78 % full windows and 0.15-0.3 candidates per vector). A per-call adaptive
# tally was measured first and lost 1-3 % on loose families (global counter updates per call). Needs "ins".
DNS_KERN = r'''AVX2FN static int filtInsRd(int q,int qmax,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr){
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
'''

DNS_WRAP = r"""static int kDense=0;
AVX2FN static int filtInsR(int q,int qmax,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr){return kDense?filtInsRd(q,qmax,len,rowT,row,c0,aP,bO,lim,cut,ncr):filtInsRh(q,qmax,len,rowT,row,c0,aP,bO,lim,cut,ncr);}
AVX2FN static int filtInsL(int q,int qmin,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr,int off){return kDense?filtInsLd(q,qmin,len,rowT,row,c0,aP,bO,lim,cut,ncr,off):filtInsLh(q,qmin,len,rowT,row,c0,aP,bO,lim,cut,ncr,off);}
"""


def step_dns(s):
    s = rep(s, 'AVX2FN static int filtInsR(int q,', 'AVX2FN static int filtInsRh(int q,')
    s = rep(s, 'AVX2FN static int filtInsL(int q,', 'AVX2FN static int filtInsLh(int q,')
    s = rep(s, 'static int MGk=0;', DNS_KERN + DNS_WRAP + 'static int MGk=0;')
    s = rep(s, 'int fullW=0;for(int i=0;i<n;i++)if(lo[i]<=1&&hi[i]>=n)fullW++;',
            'int fullW=0;for(int i=0;i<n;i++)if(lo[i]<=1&&hi[i]>=n)fullW++;kDense=fullW*20<13*n;')
    return s



# ---------------------------------------------------------------------------------------------------------------
# step "fus": in the segment move, when both the right and the left scan of an orientation take the SIMD path,
# one fused kernel scans both directions in a single loop (two independent gather streams, one set-up, one loop
# exit instead of two). A side that has finished keeps its last (valid) position and has its lane mask forced to 0.
# Right-side candidates are appended to cq/cF directly, left-side ones to a side buffer that is appended after the
# loop, so the candidate list and its order are exactly those of the two separate calls. All other cases (a side
# blocked, or too short for SIMD and handled by the scalar loop) run the original code. Hybrid and dense variants
# as in "ins"/"dns". The left-side set-up (qmin, bo, bp, qstart, blocked) is computed before the right scan; it
# reads nothing the right scan writes. Needs "ins" and "dns".
exec(open(__file__.replace("mkspk.py", "mkspk_fus.py")).read())


def step_fus(s):
    s = rep(s, 'static int MGk=0;', FUS_KERN + 'static int MGk=0;')
    s = rep(s, FUS_SITE_OLD, FUS_SITE_NEW)
    s = rep(s, FUS_SITE_OLD2, FUS_SITE_NEW2)
    return s


STEPS = [("ins", step_ins), ("lay", step_lay), ("dns", step_dns), ("fus", step_fus), ("swp", step_swp), ("smp", step_smp)]

if __name__ == "__main__":
    src, out = sys.argv[1], sys.argv[2]
    # default = the adopted steps; "swp" and "smp" are exact but measured neutral, "fus" is exact but measured
    # negative (+5.5 % CPU): kept for the record, apply them explicitly by name.
    want = sys.argv[3].split(",") if len(sys.argv) > 3 and sys.argv[3] else ["ins", "lay", "dns"]
    s = open(src).read()
    for k, f in STEPS:
        if k in want:
            s = f(s)
    open(out, "w").write(s)
