#!/usr/bin/env python3
"""mksoftavx.py SRC DST: replace the scalar soft insertion scan (mksoft.py/mksoftp.py output) by AVX2 kernels.
Position-indexed raw windows RL/RH are kept in rebuildAll and in the fast-insertion apply loop. Shift penalties are
prefix (right) / suffix (left) sums inside the 8-lane blocks with a running carry; precedence events likewise; member
terms are vectorised over the k windowed members; survivors are re-scored exactly in double (as filtInsR/L)."""
import sys
s = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global s
    assert s.count(old) == cnt, (old[:100], s.count(old))
    s = s.replace(old, new)
# padded position-indexed raw windows (+ padded event array)
rep('static long long curViol=0', 'static int RL_[MAXN+2+2*PADV],RH_[MAXN+2+2*PADV];static int*const RL=RL_+PADV,*const RH=RH_+PADV;static long long curViol=0')
if 'static int evC[MAXN+4];' in s:
    rep('static int evC[MAXN+4];', 'static int evC_[MAXN+2+2*PADV];static int*const evC=evC_+PADV;')
else:
    rep('static long long curViol=0;', 'static long long curViol=0;static int evC_[MAXN+2+2*PADV];static int*const evC=evC_+PADV;')
# rebuildAll fills RL/RH
rep('int a=p[x];setPos(a,x);sl[x]=x-lo[a];sr[x]=hi[a]-x;\nPO[x+1]=PO[x]+Ov[a];', 'int a=p[x];setPos(a,x);sl[x]=x-lo[a];sr[x]=hi[a]-x;RL[x]=rlo[a];RH[x]=rhi[a];\nPO[x+1]=PO[x]+Ov[a];')
# fast insertion apply loop keeps RL/RH
old = 'if(ori)reverse(p+s0,p+s0+len);\nfor(int x=i;x<k;x++){int v=p[x];pl[x]=lab[v];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;'
rep(old, 'if(ori)reverse(p+s0,p+s0+len);\nfor(int x=i;x<k;x++){int v=p[x];pl[x]=lab[v];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;RL[x]=rlo[v];RH[x]=rhi[v];')
# kernels (placed before sampleHB's helper rA)
kern = r'''
AVX2FN static __m256i ps8(__m256i x){x=_mm256_add_epi32(x,_mm256_slli_si256(x,4));x=_mm256_add_epi32(x,_mm256_slli_si256(x,8));
__m256i t=_mm256_permutevar8x32_epi32(x,_mm256_set1_epi32(3));t=_mm256_blend_epi32(_mm256_setzero_si256(),t,0xF0);return _mm256_add_epi32(x,t);}
AVX2FN static __m256i rv8(__m256i x){return _mm256_permutevar8x32_epi32(x,_mm256_setr_epi32(7,6,5,4,3,2,1,0));}
AVX2FN static __m256i vio8(__m256i l,__m256i h,__m256i x){const __m256i z=_mm256_setzero_si256();return _mm256_add_epi32(_mm256_max_epi32(z,_mm256_sub_epi32(l,x)),_mm256_max_epi32(z,_mm256_sub_epi32(x,h)));}
AVX2FN static void softInsR(int q0,int qmax,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr,double wP,double wQ,int mo,int mk,const int*mOff,const int*mLo,const int*mHi,int mem0){
int nc=ncr;const __m256i lane=_mm256_setr_epi32(0,1,2,3,4,5,6,7),vlen=_mm256_set1_epi32(len);int cS=0,cE=0;
const double Tm=POd[n+1]*aP+PPd[n+1]*bO,M=1e-6*(3.0*fabs(c0)+6.0*(double)vMaxAbs+8.0*Tm+fabs(cut)+4.0*(fabs(wP)+fabs(wQ))*(double)(n+1)*(double)(mk+2))+1e-30;
const __m256 vaP=_mm256_set1_ps((float)aP),vbO=_mm256_set1_ps((float)bO),vc=_mm256_set1_ps((float)c0),vcut=_mm256_set1_ps((float)(cut-M)),
vlim=_mm256_set1_ps(lim>1e30?INFINITY:(float)(lim+1e-6*(Tm+fabs(lim))+1e-30)),vwP=_mm256_set1_ps((float)wP),vwQ=_mm256_set1_ps((float)wQ);
for(int q=q0;q<=qmax;q+=8){
__m256i qv=_mm256_add_epi32(_mm256_set1_epi32(q),lane);
__m256i rl=_mm256_loadu_si256((const __m256i*)(RL+q)),rh=_mm256_loadu_si256((const __m256i*)(RH+q));
__m256i dl=_mm256_add_epi32(ps8(_mm256_sub_epi32(vio8(rl,rh,_mm256_sub_epi32(qv,vlen)),vio8(rl,rh,qv))),_mm256_set1_epi32(cS));
__m256i ev=_mm256_add_epi32(ps8(_mm256_loadu_si256((const __m256i*)(evC+q))),_mm256_set1_epi32(cE));
int sh[8],eA[8];_mm256_storeu_si256((__m256i*)sh,dl);_mm256_storeu_si256((__m256i*)eA,ev);cS=sh[7];cE=eA[7];
__m256i pin=_mm256_sub_epi32(dl,_mm256_set1_epi32(mem0));
for(int k=0;k<mk;k++)pin=_mm256_add_epi32(pin,vio8(_mm256_set1_epi32(mLo[k]),_mm256_set1_epi32(mHi[k]),_mm256_add_epi32(qv,_mm256_set1_epi32(mOff[k]-mo))));
int pI[8];_mm256_storeu_si256((__m256i*)pI,pin);
__m256 pen=_mm256_add_ps(_mm256_mul_ps(_mm256_cvtepi32_ps(pin),vwP),_mm256_mul_ps(_mm256_cvtepi32_ps(ev),vwQ));
__m256i i0=_mm256_loadu_si256((const __m256i*)(pl+q)),i1=_mm256_loadu_si256((const __m256i*)(pl+q+1));
__m256 g=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT,i0,4),_mm256_i32gather_ps(row,i1,4)),_mm256_loadu_ps(eV+q));
__m256 t=_mm256_sub_ps(_mm256_mul_ps(_mm256_loadu_ps(POf+q+1),vaP),_mm256_mul_ps(_mm256_loadu_ps(PPf+q+1),vbO));
__m256 d=_mm256_sub_ps(_mm256_sub_ps(_mm256_add_ps(vc,g),t),pen);
int brk=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(vlen,_mm256_loadu_si256((const __m256i*)(sl+q)))));
int mm=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(d,vcut,_CMP_GT_OQ),_mm256_cmp_ps(t,vlim,_CMP_LE_OQ)));
int rem=qmax-q;mm&=(2<<(rem<7?rem:7))-1;mm&=(brk&-brk)-1;
if(mm){float gs[8];_mm256_storeu_ps(gs,g);
do{int j=__builtin_ctz(mm);mm&=mm-1;double tt=POd[q+j+1]*aP-PPd[q+j+1]*bO,dd=(c0+(double)gs[j])-tt-wP*(double)pI[j]-wQ*(double)eA[j];
if(dd>cut&&tt<=lim){cq[nc]=q+j;cF[nc]=dd;nc++;}}while(mm);}
if(brk)break;}
ncr=nc;}
AVX2FN static void softInsL(int qs,int qmin,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr,double wP,double wQ,int mo,int mk,const int*mOff,const int*mLo,const int*mHi,int mem0){
int nc=ncr;const __m256i lane=_mm256_setr_epi32(0,1,2,3,4,5,6,7),vlen=_mm256_set1_epi32(len);int cS=0,cE=0;
const double Tm=POd[n+1]*aP+PPd[n+1]*bO,M=1e-6*(3.0*fabs(c0)+6.0*(double)vMaxAbs+8.0*Tm+fabs(cut)+4.0*(fabs(wP)+fabs(wQ))*(double)(n+1)*(double)(mk+2))+1e-30;
const __m256 vaP=_mm256_set1_ps((float)aP),vbO=_mm256_set1_ps((float)bO),vc=_mm256_set1_ps((float)c0),vcut=_mm256_set1_ps((float)(cut-M)),
vlim=_mm256_set1_ps(lim>1e30?INFINITY:(float)(lim+1e-6*(Tm+fabs(lim))+1e-30)),vwP=_mm256_set1_ps((float)wP),vwQ=_mm256_set1_ps((float)wQ);
for(int b=qs-7;b+7>=qmin;b-=8){
__m256i qv=_mm256_add_epi32(_mm256_set1_epi32(b),lane),x=_mm256_add_epi32(qv,_mm256_set1_epi32(1));
__m256i ok=_mm256_cmpgt_epi32(_mm256_set1_epi32(qs+1),qv);
__m256i rl=_mm256_loadu_si256((const __m256i*)(RL+b+1)),rh=_mm256_loadu_si256((const __m256i*)(RH+b+1));
__m256i dr=_mm256_and_si256(ok,_mm256_sub_epi32(vio8(rl,rh,_mm256_add_epi32(x,vlen)),vio8(rl,rh,x)));
__m256i ev0=_mm256_and_si256(ok,_mm256_loadu_si256((const __m256i*)(evC+b+1)));
__m256i S=_mm256_add_epi32(rv8(ps8(rv8(dr))),_mm256_set1_epi32(cS)),E=_mm256_add_epi32(rv8(ps8(rv8(ev0))),_mm256_set1_epi32(cE));
int sh[8],eA[8];_mm256_storeu_si256((__m256i*)sh,S);_mm256_storeu_si256((__m256i*)eA,E);cS=sh[0];cE=eA[0];
__m256i pin=_mm256_sub_epi32(S,_mm256_set1_epi32(mem0));
for(int k=0;k<mk;k++)pin=_mm256_add_epi32(pin,vio8(_mm256_set1_epi32(mLo[k]),_mm256_set1_epi32(mHi[k]),_mm256_add_epi32(qv,_mm256_set1_epi32(mOff[k]+1-mo))));
int pI[8];_mm256_storeu_si256((__m256i*)pI,pin);
__m256 pen=_mm256_add_ps(_mm256_mul_ps(_mm256_cvtepi32_ps(pin),vwP),_mm256_mul_ps(_mm256_cvtepi32_ps(E),vwQ));
__m256i i0=_mm256_loadu_si256((const __m256i*)(pl+b)),i1=_mm256_loadu_si256((const __m256i*)(pl+b+1));
__m256 g=_mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT,i0,4),_mm256_i32gather_ps(row,i1,4)),_mm256_loadu_ps(eV+b));
__m256 t=_mm256_sub_ps(_mm256_mul_ps(_mm256_loadu_ps(POf+b+1),vaP),_mm256_mul_ps(_mm256_loadu_ps(PPf+b+1),vbO));
__m256 d=_mm256_sub_ps(_mm256_sub_ps(_mm256_add_ps(vc,g),t),pen);
int brk=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_and_si256(ok,_mm256_cmpgt_epi32(vlen,_mm256_loadu_si256((const __m256i*)(sr+b+1))))));
int mm=_mm256_movemask_ps(_mm256_and_ps(_mm256_cmp_ps(d,vcut,_CMP_GT_OQ),_mm256_cmp_ps(t,vlim,_CMP_LE_OQ)));
mm&=_mm256_movemask_ps(_mm256_castsi256_ps(ok));int cutl=qmin-b;mm&=-(1<<(cutl>0?cutl:0));mm&=aboveTop[brk];
if(mm){float gs[8];_mm256_storeu_ps(gs,g);
do{int j=31-__builtin_clz(mm);mm^=1<<j;double tt=POd[b+j+1]*aP-PPd[b+j+1]*bO,dd=(c0+(double)gs[j])-tt-wP*(double)pI[j]-wQ*(double)eA[j];
if(dd>cut&&tt<=lim){cq[nc]=b+j;cF[nc]=dd;nc++;}}while(mm);}
if(brk)break;}
ncr=nc;}
'''
rep('static int MGk=0;', kern + 'static int MGk=0;')
# use the kernels in the soft scan
old_r = s[s.index("{int qmax=") if False else 0:0]
i0 = s.index('{int qmax=SOFTP?n:') if '{int qmax=SOFTP?n:' in s else s.index('{int qmax=min(min(n,succMin-1),a+len-1+mSr);double bo=POd[a+len],bp=PPd[a+len];int sh=0;')
j0 = s.index('ncO0=nc;}else\n', i0)
seg = s[i0:j0]
# keep the event-clearing code (if any) that precedes ncO0
clr = ''
k = seg.find('if(SOFTP)for(int t=0;t<len;t++){int u=p[a+t];for(int s2:succ[u])evC[pos[s2]]=0;')
if k >= 0: clr = seg[k:]; seg = seg[:k]
softp = '{int qmax=SOFTP?n:' in seg
new = ('if(!SOFTAVX){' + seg + '}else{'
       '{int qmax=' + ('SOFTP?n:' if softp else '') + 'min(min(n,succMin-1),a+len-1+mSr);double bo=POd[a+len],bp=PPd[a+len],kk=bo*aP-bp*bO;'
       'if(qmax>=a+len)softInsR(a+len,qmax,len,rowT,row,baseV+kk,aP,bO,overNow?1e300:slackB+kk,cut,nc,wPen,' + ('wPP' if softp else '0.0') + ',a+len-1,mk_,sOff,sLo,sHi,mem0);}'
       '{int qmin=' + ('SOFTP?0:' if softp else '') + 'max(predMax,a-1-mSl);double bo=POd[a],bp=PPd[a],kk=bo*aP-bp*bO;'
       'if(a-2>=qmin)softInsL(a-2,qmin,len,rowT,row,baseV+kk,aP,bO,overNow?1e300:slackB+kk,cut,nc,wPen,' + ('wPP' if softp else '0.0') + ',a,mk_,sOff,sLo,sHi,mem0);}}\n')
s = s[:i0] + new + clr + s[j0:]
rep('const bool SOFTLOG=EV("SOFTLOG",0)>0;', 'const bool SOFTLOG=EV("SOFTLOG",0)>0;const bool SOFTAVX=EV("SOFTAVX",1)>0;')
open(sys.argv[2], 'w').write(s)
print('ok', len(s), 'softp' if softp else 'windows-only')
