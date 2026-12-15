# Patch 1 (exact): lazy Metropolis threshold, maintained neighbour positions + AVX2 precedence bounds,
# float prefilter with exact double re-check in filtInsR/L.
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:80]!r}')
    src = src.replace(old, new)

# --- globals: float prefix sums, neighbour position slots
rep("static double*const POd=POd_+PADV,*const PPd=PPd_+PADV;",
    "static double*const POd=POd_+PADV,*const PPd=PPd_+PADV;\n"
    "static float POf_[MAXN+3+2*PADV],PPf_[MAXN+3+2*PADV];\n"
    "static float*const POf=POf_+PADV,*const PPf=PPf_+PADV;\n"
    "static float vMaxAbs=1.0f;\n"
    "// positions of the (Hasse) successors / predecessors of each agent, 16 int16 slots per agent; pads 16384 / -16384\n"
    "static const int KSL=16;\n"
    "alignas(32) static short PPs[2*MAXN*KSL];\n"
    "static short*const sPP=PPs,*const pPP=PPs+MAXN*KSL;\n"
    "static vector<int>refIdx;static int refOff[MAXN+2];static bool anyOvf=false;\n"
    "static inline void setPos(int v,int x){pos[v]=x;const int*r=refIdx.data();for(int k=refOff[v],e=refOff[v+1];k<e;k++)PPs[r[k]]=(short)x;}")
# pos array: keep size; setPos used for all writes
rep("pos[a]=x;sl[x]=x-lo[a];sr[x]=hi[a]-x;", "setPos(a,x);sl[x]=x-lo[a];sr[x]=hi[a]-x;", 3)

# --- precedence-bounds kernel (exact replacement of the succ/pred loops)
rep("static inline int sampleHB(int nc,double invT,bool simd){",
r"""static int precOut[4];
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
}
static inline int sampleHB(int nc,double invT,bool simd){""")

# build slot arrays right after the window tightening (lo/hi) using the Hasse lists
rep("for(int t=n-1;t>=0;t--){int u=topo[t];hi[u]=min(hi[u],n-(int)reach[u].count());for(int v:rs0[u])hi[u]=min(hi[u],hi[v]-1);}",
"""for(int t=n-1;t>=0;t--){int u=topo[t];hi[u]=min(hi[u],n-(int)reach[u].count());for(int v:rs0[u])hi[u]=min(hi[u],hi[v]-1);}
{for(int i=0;i<MAXN*KSL;i++){sPP[i]=16384;pPP[i]=-16384;}
vector<vector<int>>rf(n);
for(int u=0;u<n;u++){
if((int)succ[u].size()>KSL||(int)pred[u].size()>KSL)anyOvf=true;
for(int k=0;k<(int)succ[u].size()&&k<KSL;k++)rf[succ[u][k]].push_back(u*KSL+k);
for(int k=0;k<(int)pred[u].size()&&k<KSL;k++)rf[pred[u][k]].push_back(MAXN*KSL+u*KSL+k);}
refOff[0]=0;for(int v=0;v<n;v++){for(int x:rf[v])refIdx.push_back(x);refOff[v+1]=(int)refIdx.size();}
for(int v=n;v<MAXN+1;v++)refOff[v+1]=refOff[v];}""")

# --- lazy Metropolis threshold
rep("double thr=T*logtab[r&0xffff];r>>=16;", "const unsigned thrI=(unsigned)(r&0xffff);r>>=16;")
rep("int i,j,k;\nif(typ<pBlockEnd){", "int i,j,k;const double thr=T*logtab[thrI];\nif(typ<pBlockEnd){")

# --- skip path: precedence bounds
rep("""int succMin=n+1,predMax=0;
for(int s:succ[x]){int ps=pos[s];if(ps<succMin)succMin=ps;}
for(int s:pred[x]){int ps=pos[s];if(ps>predMax)predMax=ps;}
double ox=(double)Ov[x]*invB,px=(double)PIv[x]*invB;""",
"""precBounds(a,1);int succMin=precOut[0],predMax=precOut[1];
double ox=(double)Ov[x]*invB,px=(double)PIv[x]*invB;""")
rep("for(int t=i;t<k;t++){int v=tmpP[t];p[t]=v;pl[t]=lab[v];pos[v]=t;sl[t]=t-lo[v];sr[t]=hi[v]-t;PO[t+1]=PO[t]+Ov[v];PP[t+1]=PP[t]+PIv[v];POd[t+1]=(double)PO[t+1];PPd[t+1]=(double)PP[t+1];}",
    "for(int t=i;t<k;t++){int v=tmpP[t];p[t]=v;pl[t]=lab[v];setPos(v,t);sl[t]=t-lo[v];sr[t]=hi[v]-t;PO[t+1]=PO[t]+Ov[v];PP[t+1]=PP[t]+PIv[v];POd[t+1]=(double)PO[t+1];PPd[t+1]=(double)PP[t+1];POf[t+1]=(float)PO[t+1];PPf[t+1]=(float)PP[t+1];}")

# --- fast insertion setup
rep("""pickCut(a,len);lsP[len>3]++;
int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
int mSr=1<<30,mSl=1<<30,succMin=n+1,predMax=0,mSrR=1<<30,mSlR=1<<30;
for(int t=0;t<len;t++){int x=a+t;int u=p[x];
mSr=min(mSr,sr[x]);mSl=min(mSl,sl[x]);
int nx=a+len-1-t;mSrR=min(mSrR,hi[u]-nx);mSlR=min(mSlR,nx-lo[u]);
for(int s:succ[u]){int ps=pos[s];if(ps>=a+len&&ps<succMin)succMin=ps;}
for(int s:pred[u]){int ps=pos[s];if(ps<a&&ps>predMax)predMax=ps;}}
double POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a];""",
"""pickCut(a,len);lsP[len>3]++;
int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
precBounds(a,len);
int mSr=precOut[2],mSl=precOut[3],succMin=precOut[0],predMax=precOut[1],mSrR=1<<30,mSlR=1<<30;
double POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a];""")
rep("""for(int t=0;t<len&&ok;t++)for(int t2=t+1;t2<len;t2++)if(reach[p[a+t]][p[a+t2]]){ok=false;break;}
if(!ok)break;
f2=lN;l2=fN;rSr=mSrR;rSl=mSlR;
ll iC=0;""",
"""for(int t=0;t<len&&ok;t++)for(int t2=t+1;t2<len;t2++)if(reach[p[a+t]][p[a+t2]]){ok=false;break;}
if(!ok)break;
for(int t=0;t<len;t++){int u=p[a+t];int nx=a+len-1-t;mSrR=min(mSrR,hi[u]-nx);mSlR=min(mSlR,nx-lo[u]);}
f2=lN;l2=fN;rSr=mSrR;rSl=mSlR;
ll iC=0;""")
rep("for(int x=i;x<k;x++){int v=p[x];pl[x]=lab[v];pos[v]=x;sl[x]=x-lo[v];sr[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];POd[x+1]=(double)PO[x+1];PPd[x+1]=(double)PP[x+1];}",
    "for(int x=i;x<k;x++){int v=p[x];pl[x]=lab[v];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];POd[x+1]=(double)PO[x+1];PPd[x+1]=(double)PP[x+1];POf[x+1]=(float)PO[x+1];PPf[x+1]=(float)PP[x+1];}")
# exact insertion path (non-fast): positions
rep("for(int x=i;x<k;x++){int v=p[x];pos[v]=x;sl[x]=x-lo[v];sr[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];}",
    "for(int x=i;x<k;x++){int v=p[x];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];}")
# swap HB
rep("""int succMin=n+1,predMax=0;
for(int s:succ[x]){int ps=pos[s];if(ps<succMin)succMin=ps;}
for(int s:pred[x]){int ps=pos[s];if(ps>predMax)predMax=ps;}
int bhi=""", """precBounds(a,1);int succMin=precOut[0],predMax=precOut[1];
int bhi=""")
rep("p[a]=y;p[b]=x;pos[y]=a;pos[x]=b;pl[a]=lab[y];pl[b]=lab[x];", "p[a]=y;p[b]=x;setPos(y,a);setPos(x,b);pl[a]=lab[y];pl[b]=lab[x];")
rep("for(int t=l1+1;t<=l2;t++){POd[t]=(double)PO[t];PPd[t]=(double)PP[t];}", "for(int t=l1+1;t<=l2;t++){POd[t]=(double)PO[t];PPd[t]=(double)PP[t];POf[t]=(float)PO[t];PPf[t]=(float)PP[t];}")
# Metropolis applies
rep("int ps3[3]={a,b,c};for(int t=0;t<3;t++){int q=ps3[t],v=p[q];pos[v]=q;sl[q]=q-lo[v];sr[q]=hi[v]-q;}",
    "int ps3[3]={a,b,c};for(int t=0;t<3;t++){int q=ps3[t],v=p[q];setPos(v,q);sl[q]=q-lo[v];sr[q]=hi[v]-q;}")
rep("p[a]=y;p[b]=x;pos[y]=a;pos[x]=b;\n", "p[a]=y;p[b]=x;setPos(y,a);setPos(x,b);\n")
# POf/PPf mirrors of POd/PPd
rep("{POd[x]=(double)PO[x];PPd[x]=(double)PP[x];}", "{POd[x]=(double)PO[x];PPd[x]=(double)PP[x];POf[x]=(float)PO[x];PPf[x]=(float)PP[x];}", 4)
rep("for(int x=i;x<k;x++){POd[x+1]=(double)PO[x+1];PPd[x+1]=(double)PP[x+1];}};", "for(int x=i;x<k;x++){POd[x+1]=(double)PO[x+1];PPd[x+1]=(double)PP[x+1];POf[x+1]=(float)PO[x+1];PPf[x+1]=(float)PP[x+1];}};")
# vMaxAbs bound maintained in rebuildV
rep("for(int x=0;x<=n;x++)eV[x]=V[pl[x]*ST+pl[x+1]];\n};",
    "for(int x=0;x<=n;x++)eV[x]=V[pl[x]*ST+pl[x+1]];\nvMaxAbs=(float)(maxSabs*fabs((double)iv)+(double)rm*maxRabs+(glueOn?(double)GB:0.0))*1.001f+1e-30f;\n};")
rep("auto rebuildV=[&](){", "double maxSabs=0,maxRabs=0;for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){maxSabs=max(maxSabs,fabs((double)W[i*ST+j].s));maxRabs=max(maxRabs,fabs((double)W[i*ST+j].r));}\nauto rebuildV=[&](){")

# --- float prefilter kernels
old_R = src[src.index("AVX2FN static int filtInsR("):src.index("AVX2FN static int filtInsL(")]
old_L = src[src.index("AVX2FN static int filtInsL("):src.index("AVX2FN static int sampleAvx(")]
new_R = r"""AVX2FN static int filtInsR(int q,int qmax,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int nc){
// float prefilter (provably keeps every lane the double test keeps), exact double test on survivors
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
if(brk)break;
}
return nc;
}
"""
new_L = r"""AVX2FN static int filtInsL(int q,int qmin,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int nc){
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
if(dd>cut&&tt<=lim){cq[nc]=b+j;cF[nc]=dd;nc++;}}while(mk);
}
if(brk)break;
}
return nc;
}
"""
src = src.replace(old_R, new_R).replace(old_L, new_L)
open(sys.argv[2], 'w').write(src)
print('ok')
