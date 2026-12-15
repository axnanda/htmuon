# spd2 lever 5 (exact): when the reversed orientation is scanned too and both orientations take the SIMD path in a
# direction, one fused pass scans both (shared index/eV/window/cost loads, 4 gathers per block, one loop exit).
# Candidates are emitted in exactly the original order: [R0][L0] | in-place reversed | [R1][L1].
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
kern = r"""struct OriP{const float*rowT;const float*row;double c0,lim;int qs,qe;};
static int fbQ1[MAXN+24];static double fbF1[MAXN+24];
static inline int rngMask(int q,int qs,int qe){const int lo=qs-q,hi=qe-q;if(hi<0||lo>7)return 0;
return (hi>=7?0xff:((2<<hi)-1))&(lo<=0?0xff:(0xff<<lo)&0xff);}
// fused right scan of both orientations over [q, qend]; orientation 0 -> cq/cF at nc, orientation 1 -> fbQ1/fbF1
AVX2FN static int filtInsR2(int q,int qend,int len,const OriP&o0,const OriP&o1,double aP,double bO,double cut,int&ncr){
const double Tm=POd[n+1]*aP+PPd[n+1]*bO,bm=6.0*(double)vMaxAbs+8.0*Tm+fabs(cut);
const __m256i vlen=_mm256_set1_epi32(len);
const __m256 vaP=_mm256_set1_ps((float)aP),vbO=_mm256_set1_ps((float)bO);
const __m256 vc0=_mm256_set1_ps((float)o0.c0),vcut0=_mm256_set1_ps((float)(cut-1e-6*(3.0*fabs(o0.c0)+bm)-1e-30)),
vlim0=_mm256_set1_ps(o0.lim>1e30?INFINITY:(float)(o0.lim+1e-6*(Tm+fabs(o0.lim))+1e-30));
const __m256 vc1=_mm256_set1_ps((float)o1.c0),vcut1=_mm256_set1_ps((float)(cut-1e-6*(3.0*fabs(o1.c0)+bm)-1e-30)),
vlim1=_mm256_set1_ps(o1.lim>1e30?INFINITY:(float)(o1.lim+1e-6*(Tm+fabs(o1.lim))+1e-30));
int nc=ncr,n1=0;
for(;q<=qend;q+=8){
const __m256i i0=_mm256_loadu_si256((const __m256i*)(pl+q)),i1=_mm256_loadu_si256((const __m256i*)(pl+q+1));
const __m256 e=_mm256_loadu_ps(eV+q);
const int brk=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(vlen,_mm256_loadu_si256((const __m256i*)(sl+q)))));
const __m256 t=_mm256_sub_ps(_mm256_mul_ps(_mm256_loadu_ps(POf+q+1),vaP),_mm256_mul_ps(_mm256_loadu_ps(PPf+q+1),vbO));
const __m256 g0=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(o0.rowT,i0,4),_mm256_i32gather_ps(o0.row,i1,4)),e);
const __m256 g1=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(o1.rowT,i0,4),_mm256_i32gather_ps(o1.row,i1,4)),e);
int m0=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(_mm256_add_ps(vc0,g0),t),vcut0,_CMP_GT_OQ),_mm256_cmp_ps(t,vlim0,_CMP_LE_OQ)));
int m1=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(_mm256_add_ps(vc1,g1),t),vcut1,_CMP_GT_OQ),_mm256_cmp_ps(t,vlim1,_CMP_LE_OQ)));
const int keep=(brk&-brk)-1;
m0&=keep&rngMask(q,o0.qs,o0.qe);m1&=keep&rngMask(q,o1.qs,o1.qe);
if(m0|m1){
float gs[8];
if(m0){_mm256_storeu_ps(gs,g0);do{const int j=__builtin_ctz(m0);m0&=m0-1;
const double tt=POd[q+j+1]*aP-PPd[q+j+1]*bO,dd=(o0.c0+(double)gs[j])-tt;
if(dd>cut&&tt<=o0.lim){cq[nc]=q+j;cF[nc]=dd;nc++;}}while(m0);}
if(m1){_mm256_storeu_ps(gs,g1);do{const int j=__builtin_ctz(m1);m1&=m1-1;
const double tt=POd[q+j+1]*aP-PPd[q+j+1]*bO,dd=(o1.c0+(double)gs[j])-tt;
if(dd>cut&&tt<=o1.lim){fbQ1[n1]=q+j;fbF1[n1]=dd;n1++;}}while(m1);}
}
if(brk)break;
}
ncr=nc;return n1;
}
static int fbQ2[MAXN+24];static double fbF2[MAXN+24];
// fused left scan of both orientations, gaps q down to qend; orientation 1 -> fbQ2/fbF2
AVX2FN static int filtInsL2(int q,int qend,int len,const OriP&o0,const OriP&o1,double aP,double bO,double cut,int&ncr){
const double Tm=POd[n+1]*aP+PPd[n+1]*bO,bm=6.0*(double)vMaxAbs+8.0*Tm+fabs(cut);
const __m256i vlen=_mm256_set1_epi32(len);
const __m256 vaP=_mm256_set1_ps((float)aP),vbO=_mm256_set1_ps((float)bO);
const __m256 vc0=_mm256_set1_ps((float)o0.c0),vcut0=_mm256_set1_ps((float)(cut-1e-6*(3.0*fabs(o0.c0)+bm)-1e-30)),
vlim0=_mm256_set1_ps(o0.lim>1e30?INFINITY:(float)(o0.lim+1e-6*(Tm+fabs(o0.lim))+1e-30));
const __m256 vc1=_mm256_set1_ps((float)o1.c0),vcut1=_mm256_set1_ps((float)(cut-1e-6*(3.0*fabs(o1.c0)+bm)-1e-30)),
vlim1=_mm256_set1_ps(o1.lim>1e30?INFINITY:(float)(o1.lim+1e-6*(Tm+fabs(o1.lim))+1e-30));
int nc=ncr,n1=0;
for(;q>=qend;q-=8){
const int b=q-7;
const __m256i i0=_mm256_loadu_si256((const __m256i*)(pl+b)),i1=_mm256_loadu_si256((const __m256i*)(pl+b+1));
const __m256 e=_mm256_loadu_ps(eV+b);
const int brk=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(vlen,_mm256_loadu_si256((const __m256i*)(sr+b+1)))));
const __m256 t=_mm256_sub_ps(_mm256_mul_ps(_mm256_loadu_ps(POf+b+1),vaP),_mm256_mul_ps(_mm256_loadu_ps(PPf+b+1),vbO));
const __m256 g0=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(o0.rowT,i0,4),_mm256_i32gather_ps(o0.row,i1,4)),e);
const __m256 g1=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(o1.rowT,i0,4),_mm256_i32gather_ps(o1.row,i1,4)),e);
int m0=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(_mm256_add_ps(vc0,g0),t),vcut0,_CMP_GT_OQ),_mm256_cmp_ps(t,vlim0,_CMP_LE_OQ)));
int m1=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(_mm256_add_ps(vc1,g1),t),vcut1,_CMP_GT_OQ),_mm256_cmp_ps(t,vlim1,_CMP_LE_OQ)));
const int keep=aboveTop[brk];
m0&=keep&rngMask(b,o0.qs,o0.qe);m1&=keep&rngMask(b,o1.qs,o1.qe);
if(m0|m1){
float gs[8];
if(m0){_mm256_storeu_ps(gs,g0);do{const int j=31-__builtin_clz(m0);m0^=1<<j;
const double tt=POd[b+j+1]*aP-PPd[b+j+1]*bO,dd=(o0.c0+(double)gs[j])-tt;
if(dd>cut&&tt<=o0.lim){cq[nc]=b+j;cF[nc]=dd;nc++;}}while(m0);}
if(m1){_mm256_storeu_ps(gs,g1);do{const int j=31-__builtin_clz(m1);m1^=1<<j;
const double tt=POd[b+j+1]*aP-PPd[b+j+1]*bO,dd=(o1.c0+(double)gs[j])-tt;
if(dd>cut&&tt<=o1.lim){fbQ2[n1]=b+j;fbF2[n1]=dd;n1++;}}while(m1);}
}
if(brk)break;
}
ncr=nc;return n1;
}
"""
rep("AVX2FN static int sampleAvx(", kern + "AVX2FN static int sampleAvx(")
old_start = "for(int ori=0;ori<2;ori++){\nint f2=fN,l2=lN;double iV=0,iCt=0;int rSr=mSr,rSl=mSl;"
i = src.index(old_start)
j = src.index("if(nc==0)continue;\nint ch=sampleHB(nc,invTc,simd);\nif(ch<0)continue;\nint q=cq[ch],ori=ch>=ncO0;", i)
new = r"""{
// orientation 1 (reversed segment) parameters, as in the original second pass
const bool o1=!(len==1||len>revMax)&&precOut[6]!=0;
double iV1=0,iCt1=0;double inF=-1e300;bool inOk=false;
if(o1){ll iC=0;
for(int x=a;x<a+len;x++){int u=p[x];iC+=Ov[u]*(PP[x]-PP[a])-PIv[u]*(PO[x]-PO[a]);}
iCt1=(double)iC*invB;
for(int x=a;x<a+len-1;x++)iV1+=(double)V[lab[p[x+1]]*ST+lab[p[x]]]-eV[x];
if(mSrR>=0&&mSlR>=0){inOk=true;inF=iV1+V[lab[prevN]*ST+lab[lN]]+V[lab[fN]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1]-iCt1;
if(iCt1>slackB&&!overNow)inF=-1e300;}}
const float*rowT0=VT+lab[fN]*ST,*row0=V+lab[lN]*ST,*rowT1=VT+lab[lN]*ST,*row1=V+lab[fN]*ST;
const double bV0=baseV,bV1=baseV+iV1-iCt1;
const double boR=POd[a+len],bpR=PPd[a+len],kkR=boR*aP-bpR*bO,boL=POd[a],bpL=PPd[a],kkL=boL*aP-bpL*bO;
// per orientation: right range [qsR,qmR], left range [qmL..qsL] (descending), blocked flags, SIMD eligibility
int qmR[2],qsR[2],qmL[2],qsL[2];bool bkR[2],bkL[2],sR[2],sL[2];
for(int o=0;o<2;o++){if(o==1&&!o1)break;const int rSr=o?mSrR:mSr,rSl=o?mSlR:mSl;
qmR[o]=min(min(n,succMin-1),a+len-1+rSr);qsR[o]=a+len;if(rSl<0)qsR[o]=max(qsR[o],a+len-1-rSl);
bkR[o]=false;for(int q=a+len;q<qsR[o]&&q<=qmR[o];q++)if(sl[q]<len){bkR[o]=true;break;}
sR[o]=!bkR[o]&&simd&&qmR[o]-qsR[o]>=simdMin;
qmL[o]=max(predMax,a-1-rSl);qsL[o]=a-2;if(rSr<0)qsL[o]=min(qsL[o],a-1+rSr);
bkL[o]=false;for(int q=a-2;q>qsL[o]&&q>=qmL[o];q--)if(sr[q+1]<len){bkL[o]=true;break;}
sL[o]=!bkL[o]&&simd&&qsL[o]-qmL[o]>=simdMin;}
auto scanR=[&](int o,double bV,const float*rowT,const float*row,double iCt){
if(bkR[o])return;
if(sR[o]){filtInsR(qsR[o],qmR[o],len,rowT,row,bV+kkR,aP,bO,overNow?1e300:slackB-iCt+kkR,cut,nc);return;}
for(int q=qsR[o];q<=qmR[o];q++){if(sl[q]<len)break;
double ct=(POd[q+1]-boR)*aP-(PPd[q+1]-bpR)*bO;double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(ct+iCt>slackB&&!overNow)continue;if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}}};
auto scanL=[&](int o,double bV,const float*rowT,const float*row,double iCt){
if(bkL[o])return;
if(sL[o]){filtInsL(qsL[o],qmL[o],len,rowT,row,bV+kkL,aP,bO,overNow?1e300:slackB-iCt+kkL,cut,nc,0);return;}
for(int q=qsL[o];q>=qmL[o];q--){if(sr[q+1]<len)break;
double ct=(bpL-PPd[q+1])*bO-(boL-POd[q+1])*aP;double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(ct+iCt>slackB&&!overNow)continue;if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}}};
const bool fR=o1&&sR[0]&&sR[1]&&fuseOn,fL=o1&&sL[0]&&sL[1]&&fuseOn;
int nR1=0,nL1=0;
if(fR){const OriP p0{rowT0,row0,bV0+kkR,overNow?1e300:slackB+kkR,qsR[0],qmR[0]},p1{rowT1,row1,bV1+kkR,overNow?1e300:slackB-iCt1+kkR,qsR[1],qmR[1]};
nR1=filtInsR2(min(qsR[0],qsR[1]),max(qmR[0],qmR[1]),len,p0,p1,aP,bO,cut,nc);}
else scanR(0,bV0,rowT0,row0,0.0);
if(fL){const OriP p0{rowT0,row0,bV0+kkL,overNow?1e300:slackB+kkL,qmL[0],qsL[0]},p1{rowT1,row1,bV1+kkL,overNow?1e300:slackB-iCt1+kkL,qmL[1],qsL[1]};
nL1=filtInsL2(max(qsL[0],qsL[1]),min(qmL[0],qmL[1]),len,p0,p1,aP,bO,cut,nc);}
else scanL(0,bV0,rowT0,row0,0.0);
ncO0=nc;
if(o1){
if(inOk&&inF>cut){cq[nc]=a-1;cF[nc]=inF;nc++;}
if(fR){for(int c=0;c<nR1;c++){cq[nc]=fbQ1[c];cF[nc]=fbF1[c];nc++;}}else scanR(1,bV1,rowT1,row1,iCt1);
if(fL){for(int c=0;c<nL1;c++){cq[nc]=fbQ2[c];cF[nc]=fbF2[c];nc++;}}else scanL(1,bV1,rowT1,row1,iCt1);
}
}
"""
src = src[:i] + new + src[j:]
rep("bool useSkip=true;", "bool fuseOn=true;if(getenv(\"FUSE\"))fuseOn=atoi(getenv(\"FUSE\"))!=0;bool useSkip=true;")
open(sys.argv[2], 'w').write(src)
print('ok')
