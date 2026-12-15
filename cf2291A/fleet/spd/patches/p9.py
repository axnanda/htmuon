# Patch 9 (exact): 8 precedence slots per agent (one xmm) when every Hasse degree is <= 8, else 16 (one ymm).
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
rep("static const int KSL=16;", "static const int KSL=16;static int kSl=16;")
rep("""AVX2FN static void precBounds(int a,int len){
const __m256i bS""", """AVX2FN static void precBounds8(int a,int len){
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
const __m256i bS""")
rep("""precOut[0]=succMin;precOut[1]=predMax;precOut[2]=mSr;precOut[3]=mSl;precOut[4]=mSrR-(len-1);precOut[5]=mSlR+(len-1);precOut[6]=minAll>=a+len;
}
static inline int sampleHB(""", """precOut[0]=succMin;precOut[1]=predMax;precOut[2]=mSr;precOut[3]=mSl;precOut[4]=mSrR-(len-1);precOut[5]=mSlR+(len-1);precOut[6]=minAll>=a+len;
}
static inline void precBounds(int a,int len){if(kSl==8)precBounds8(a,len);else precBounds16(a,len);}
static inline int sampleHB(""")
rep("""{for(int i=0;i<MAXN*KSL;i++){sPP[i]=16384;pPP[i]=-16384;}
vector<vector<int>>rf(n);
for(int u=0;u<n;u++){
if((int)succ[u].size()>KSL||(int)pred[u].size()>KSL)anyOvf=true;
for(int k=0;k<(int)succ[u].size()&&k<KSL;k++)rf[succ[u][k]].push_back(u*KSL+k);
for(int k=0;k<(int)pred[u].size()&&k<KSL;k++)rf[pred[u][k]].push_back(MAXN*KSL+u*KSL+k);}""",
"""{for(int i=0;i<MAXN*KSL;i++){sPP[i]=16384;pPP[i]=-16384;}
int mxd=0;for(int u=0;u<n;u++)mxd=max(mxd,(int)max(succ[u].size(),pred[u].size()));
kSl=mxd<=8?8:16;if(getenv("KSL"))kSl=atoi(getenv("KSL"))==8&&mxd<=8?8:16;
vector<vector<int>>rf(n);
for(int u=0;u<n;u++){
if((int)succ[u].size()>KSL||(int)pred[u].size()>KSL)anyOvf=true;
for(int k=0;k<(int)succ[u].size()&&k<kSl;k++)rf[succ[u][k]].push_back(u*kSl+k);
for(int k=0;k<(int)pred[u].size()&&k<kSl;k++)rf[pred[u][k]].push_back(MAXN*KSL+u*kSl+k);}""")
open(sys.argv[2], 'w').write(src)
print('ok')
