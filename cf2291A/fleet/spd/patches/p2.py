# Patch 2 (exact): logtab prefetch, cached 1/T, O(1) reverse-orientation check + mSrR/mSlR from precBounds,
# branchless pickCut argmax, swap uses W instead of WT for the chosen move.
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
# precBounds: more outputs
rep("""static int precOut[4];
AVX2FN static void precBounds(int a,int len){
const __m256i bS=_mm256_set1_epi16((short)(a+len)),bP=_mm256_set1_epi16((short)(a-1));
__m256i mS=_mm256_set1_epi16(-1),mP=mS;
int mSr=1<<30,mSl=1<<30;
for(int t=0;t<len;t++){int x=a+t,u=p[x];
mSr=min(mSr,sr[x]);mSl=min(mSl,sl[x]);
mS=_mm256_min_epu16(mS,_mm256_sub_epi16(_mm256_load_si256((const __m256i*)(sPP+u*KSL)),bS));
mP=_mm256_min_epu16(mP,_mm256_sub_epi16(bP,_mm256_load_si256((const __m256i*)(pPP+u*KSL))));}
__m128i s=_mm_min_epu16(_mm256_castsi256_si128(mS),_mm256_extracti128_si256(mS,1));
__m128i q=_mm_min_epu16(_mm256_castsi256_si128(mP),_mm256_extracti128_si256(mP,1));
unsigned dS=(unsigned)_mm_extract_epi16(_mm_minpos_epu16(s),0),dP=(unsigned)_mm_extract_epi16(_mm_minpos_epu16(q),0);
int succMin=dS<=(unsigned)(n+1-(a+len))?a+len+(int)dS:n+1;
int predMax=dP<(unsigned)(a-1)?a-1-(int)dP:0;
if(anyOvf)for(int t=0;t<len;t++){int u=p[a+t];
for(size_t k=KSL;k<succ[u].size();k++){int ps=pos[succ[u][k]];if(ps>=a+len&&ps<succMin)succMin=ps;}
for(size_t k=KSL;k<pred[u].size();k++){int ps=pos[pred[u][k]];if(ps<a&&ps>predMax)predMax=ps;}}
precOut[0]=succMin;precOut[1]=predMax;precOut[2]=mSr;precOut[3]=mSl;
}""",
"""static int precOut[8];
// segment [a,a+len): precOut = succMin, predMax, min sr, min sl, reversed min sr, reversed min sl,
// no precedence relation inside the segment (1/0)
AVX2FN static void precBounds(int a,int len){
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
}""")
rep("""for(int t=0;t<len&&ok;t++)for(int t2=t+1;t2<len;t2++)if(reach[p[a+t]][p[a+t2]]){ok=false;break;}
if(!ok)break;
for(int t=0;t<len;t++){int u=p[a+t];int nx=a+len-1-t;mSrR=min(mSrR,hi[u]-nx);mSlR=min(mSlR,nx-lo[u]);}
f2=lN;l2=fN;rSr=mSrR;rSl=mSlR;""",
"""ok=precOut[6]!=0;
if(!ok)break;
f2=lN;l2=fN;rSr=mSrR;rSl=mSlR;""")
rep("int mSr=precOut[2],mSl=precOut[3],succMin=precOut[0],predMax=precOut[1],mSrR=1<<30,mSlR=1<<30;",
    "int mSr=precOut[2],mSl=precOut[3],succMin=precOut[0],predMax=precOut[1],mSrR=precOut[4],mSlR=precOut[5];")
# cached 1/T
rep("double T=T0;double invQG", "double T=T0,invTc=1.0/T0;double invQG")
rep("rebuildV();consider();T=T0;adIt=-1;", "rebuildV();consider();T=T0;invTc=1.0/T;adIt=-1;")
rep("double ph=fmod(t-P0_START,cyc)/cyc;T=Tc0*pow(1e-4,ph);", "double ph=fmod(t-P0_START,cyc)/cyc;T=Tc0*pow(1e-4,ph);invTc=1.0/T;")
rep("if((fabs(invQG/invV-1.0)>rebTh||(int)(el*20)!=lastReb)){lastReb=(int)(el*20);rebuildV();nRebuild++;}\n}",
    "if((fabs(invQG/invV-1.0)>rebTh||(int)(el*20)!=lastReb)){lastReb=(int)(el*20);rebuildV();nRebuild++;}\ninvTc=1.0/T;\n}")
rep("sampleHB(nc,1.0/T,simd)", "sampleHB(nc,invTc,simd)", 5)
# logtab prefetch, branch-free (address select)
rep("int typ2=(int)rnk(100);\n", "int typ2=(int)rnk(100);\n__builtin_prefetch(logtab+(typ2>=pHB+pHS?thrI:0));\n")
# branchless argmax in pickCut
rep("double z=val(x,y);\nif(z>h){h=z;a=x;len=l;}", "double z=val(x,y);\nconst bool bt=z>h;h=bt?z:h;a=bt?x:a;len=bt?l:len;")
# swap: chosen-move exact delta from W (transposed access) instead of WT rows
rep("""int b=cq[ch],y=p[b];
SR w1=rA[y],w2=rB[y],w3=rC[p[b-1]],w4=rD[p[b+1]];
cG[ch]=""", """int b=cq[ch],y=p[b];
SR w1=rA[y],w2=W[y*ST+p[a+1]],w3=W[p[b-1]*ST+x],w4=rD[p[b+1]];
cG[ch]=""")
open(sys.argv[2], 'w').write(src)
print('ok')
src = open(sys.argv[2]).read()
rep("""auto pickCut=[&](int&a,int&len){
if(phase0||tries<=0||(int)rnk(100)>=tryFreq)return;
auto val=[&](int x,int y){return V[pl[x-1]*ST+pl[y]]-weight*(eV[x-1]+eV[y-1]);};
double h=val(a,a+len);
int limit=min(tryMax,n-1);
for(int t=0;t<tries;t++){
ull code=rnd();
int l=1+((unsigned(code)*ull(limit))>>32);
int x=1+(((code>>32&65535)*(n-l+1))>>16),y=x+l;
if(!openRoute&&!((y<=n&&sl[y]>=l&&sr[x]&&sr[y-1])||
(x>1&&sr[x-1]>=l&&sl[x]&&sl[y-1])))continue;
double z=val(x,y);
const bool bt=z>h;h=bt?z:h;a=bt?x:a;len=bt?l:len;
}
};""", """auto pickCut=[&](int&aR,int&lenR){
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
};""")
open(sys.argv[2], 'w').write(src)
print('ok2')
