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


STEPS = [("ins", step_ins), ("lay", step_lay)]

if __name__ == "__main__":
    src, out = sys.argv[1], sys.argv[2]
    want = sys.argv[3].split(",") if len(sys.argv) > 3 and sys.argv[3] else [k for k, _ in STEPS]
    s = open(src).read()
    for k, f in STEPS:
        if k in want:
            s = f(s)
    open(out, "w").write(s)
