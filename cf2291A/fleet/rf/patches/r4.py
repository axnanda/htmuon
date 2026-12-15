# rf lever (2) variant r4 (exact: 18/18 + 50/50 byte-identical at MAXIT 1M; 0.87-0.90x throughput): r3 with the fix
# that a verbatim budget-free entry only hits on a budget-free draw. Cache of the fast segment-insertion candidate list
# per (first agent, len) + position a; valid while no position the scans read has changed (per-position stamps),
# no global change since (rebuildV, mu, invV/glue/fast) and cut >= stored cut. Lists collected while the budget can bind
# are stored unfiltered with each candidate's test value, and the current cut + budget filter are re-applied exactly.
# No RNG draw depends on the scans, so a hit reproduces the fresh scan bit for bit. CACHE=0 disables it at run time.
# usage: python3 r4.py sol_spd2.cpp out.cpp
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
# globals: stamps, candidate test values, cache table
rep("static int cq[4*MAXN+16];", """static int modIt[MAXN+8],gIt=1,lastGlob=0;
static double cTT[4*MAXN+16];static unsigned char cGK[4*MAXN+16];
static const int CK=16,CN=4096;
struct CEnt{int key,a,it;short lo,hi;unsigned char n,n0,lf,pad;float pad2;double cutL;};
struct CPay{double kR,kL,iC1;short q[CK];unsigned char gk[CK];double dF[CK],x[CK];};
static CEnt ctab[CN];static CPay cpay[CN];
__attribute__((target("avx2"),always_inline)) inline int maxStamp(int lo,int hi){
__m256i m=_mm256_setzero_si256();int t=lo;
for(;t+7<=hi;t+=8)m=_mm256_max_epi32(m,_mm256_loadu_si256((const __m256i*)(modIt+t)));
__m128i h=_mm_max_epi32(_mm256_castsi256_si128(m),_mm256_extracti128_si256(m,1));h=_mm_max_epi32(h,_mm_shuffle_epi32(h,0x4E));h=_mm_max_epi32(h,_mm_shuffle_epi32(h,0xB1));
int mx=_mm_cvtsi128_si32(h);for(;t<=hi;t++)mx=max(mx,modIt[t]);return mx;}
static int cq[4*MAXN+16];""")
rep("static inline void setPos(int v,int x){pos[v]=x;", "static inline void setPos(int v,int x){pos[v]=x;modIt[x]=gIt;")
# kernels record the exact test value of every emitted candidate
rep("if(dd>cut&&tt<=lim){cq[nc]=q+j;cF[nc]=dd;nc++;}}while(mk);", "if(dd>cut&&tt<=lim){cq[nc]=q+j;cF[nc]=dd;cTT[nc]=tt;nc++;}}while(mk);")
rep("if(dd>cut&&tt<=lim){cq[nc]=b+j+off;cF[nc]=dd;nc++;}}while(mk);", "if(dd>cut&&tt<=lim){cq[nc]=b+j+off;cF[nc]=dd;cTT[nc]=tt;nc++;}}while(mk);")
# iteration stamp and global invalidations
rep("body:;\n", "body:;\ngIt=(int)iters+1;\n")
rep("lastReb=(int)(el*20);rebuildV();nRebuild++;}", "lastReb=(int)(el*20);rebuildV();nRebuild++;}\nif(invV!=lastInvV||glueOn!=lastGlue||fast!=lastFast){lastGlob=gIt;lastInvV=invV;lastGlue=glueOn;lastFast=fast;}")
rep("if(z<zLo){mu*=1.0+muR;if(mu>muMax)mu=muMax;}else if(z>zHi&&mu>1.0){mu/=1.0+muR;if(mu<1.0)mu=1.0;}",
    "{const double mu0=mu;if(z<zLo){mu*=1.0+muR;if(mu>muMax)mu=muMax;}else if(z>zHi&&mu>1.0){mu/=1.0+muR;if(mu<1.0)mu=1.0;}if(mu!=mu0)lastGlob=gIt;}")
rep("auto rebuildV=[&](){", "auto rebuildV=[&](){lastGlob=gIt;")
rep("bool useSkip=true;", "bool cacheOn=true;if(getenv(\"CACHE\"))cacheOn=atoi(getenv(\"CACHE\"))!=0;double lastInvV=-1;bool lastGlue=false,lastFast=false;long long cHits=0,cLook=0;bool useSkip=true;")
# fast insertion: lookup / collect / store / filter
rep("""int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
precBounds(a,len);
int mSr=precOut[2],mSl=precOut[3],succMin=precOut[0],predMax=precOut[1],mSrR=precOut[4],mSlR=precOut[5];
double POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a];
double aP=PPS*invB,bO=POS*invB;
double baseV=(double)V[lab[prevN]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1];
bool overNow=curC>Bw;double penCur=penOf(curC);
double slackB=(double)(Bw-curC)*invB;
int nc=0,ncO0=0;double cut=-14.0*T;
for(int ori=0;ori<2;ori++){""", """int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
bool overNow=curC>Bw;
double slackB=(double)(Bw-curC)*invB;
int nc=0,ncO0=0;double cut=-14.0*T;
const bool useC=cacheOn&&simd&&!phase0;
CEnt*ce=nullptr;bool hitC=false;
int cIdx=0;
bool limFree=overNow;
if(useC&&!limFree){const double POSx=POd[a+len]-POd[a],PPSx=PPd[a+len]-PPd[a];
limFree=slackB>(POSx*PPd[n+1]+PPSx*POd[n+1]+POSx*PPSx)*invB*(1.0+1e-9)+1e-300;}
if(useC){const unsigned key=(unsigned)fN*67u+(unsigned)len;cIdx=(int)((key*2654435761u)>>20);ce=&ctab[cIdx];cLook++;
if(ce->key==(int)key&&ce->a==a&&ce->it>lastGlob&&cut>=ce->cutL&&(limFree||!ce->lf))hitC=maxStamp(ce->lo,ce->hi)<ce->it;}
// candidate filter: current cut and budget test, exactly as the scans apply them
auto keepC=[&](unsigned char gk,double dF,double x,double kR,double kL,double iC1)->bool{
if(!(dF>cut))return false;const int g=gk&15,kd=gk>>4;const double iCt=g>=2?iC1:0.0,kk=(g==0||g==3)?kR:kL;
if(kd==0)return (overNow?1e300:slackB-iCt+kk)>=x;
if(kd==1)return !(x+iCt>slackB&&!overNow);
return !(iCt>slackB&&!overNow);};
if(hitC){cHits++;const CPay&cp=cpay[cIdx];const int ne=ce->n;
if(ce->lf&&limFree){
if(cut==ce->cutL){for(int c=0;c<ne;c++){cq[c]=cp.q[c];cF[c]=cp.dF[c];}nc=ne;ncO0=ce->n0;}
else{for(int c=0;c<ne;c++){if(c==ce->n0)ncO0=nc;if(cp.dF[c]>cut){cq[nc]=cp.q[c];cF[nc]=cp.dF[c];nc++;}}if(ce->n0>=ne)ncO0=nc;}}
else for(int c=0;c<ne;c++)if(keepC(cp.gk[c],cp.dF[c],cp.x[c],cp.kR,cp.kL,cp.iC1)){cq[nc]=cp.q[c];cF[nc]=cp.dF[c];if((cp.gk[c]&15)<2)ncO0=nc+1;nc++;}
}else{
const double cutS=cut;const bool collect=useC&&!limFree;
int rlo=a-1,rhi=a+len;double kRs=0,kLs=0,iC1s=0;
precBounds(a,len);
int mSr=precOut[2],mSl=precOut[3],succMin=precOut[0],predMax=precOut[1],mSrR=precOut[4],mSlR=precOut[5];
double POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a];
double aP=PPS*invB,bO=POS*invB;
double baseV=(double)V[lab[prevN]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1];
auto tag=[&](int from,int g,int kd){for(int c=from;c<nc;c++)cGK[c]=(unsigned char)(g|kd<<4);};
for(int ori=0;ori<2;ori++){""")
# inside the ori loop: in-place candidate
rep("""if(rSr>=0&&rSl>=0){
double dF=iV+V[lab[prevN]*ST+lab[f2]]+V[lab[l2]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1]-iCt;
if(iCt>slackB&&!overNow)dF=-1e300;
if(dF>cut){cq[nc]=a-1;cF[nc]=dF;nc++;}
}""", """iC1s=iCt;
if(rSr>=0&&rSl>=0){
double dF=iV+V[lab[prevN]*ST+lab[f2]]+V[lab[l2]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1]-iCt;
if(!collect&&iCt>slackB&&!overNow)dF=-1e300;
if(dF>cutS){cq[nc]=a-1;cF[nc]=dF;cTT[nc]=0;if(collect)cGK[nc]=2|2<<4;nc++;}
}""")
# right scan of the fast insertion (first occurrence of this exact block is in the fast path)
fast_i = src.index("const float*rowT=VT+lab[f2]*ST,*row=V+lab[l2]*ST;\ndouble bV=baseV+iV-iCt;")
blk_end = src.index("if(nc==0)continue;", fast_i)
blk = src[fast_i:blk_end]
old_blk = blk
blk = blk.replace("""{int qmax=min(min(n,succMin-1),a+len-1+rSr);
double bo=POd[a+len],bp=PPd[a+len];""", """{int qmax=min(min(n,succMin-1),a+len-1+rSr);rhi=max(rhi,qmax+1);const int nc0=nc;
double bo=POd[a+len],bp=PPd[a+len];kRs=bo*aP-bp*bO;""")
blk = blk.replace("""else if(simd&&hard&&qmax-qstart>=simdMin){double kk=bo*aP-bp*bO;filtInsR(qstart,qmax,len,rowT,row,bV+kk,aP,bO,overNow?1e300:slackB-iCt+kk,cut,nc);}
else for(int q=qstart;q<=qmax;q++){
if(sl[q]<len)break;
double ct=(POd[q+1]-bo)*aP-(PPd[q+1]-bp)*bO;
double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(ct+iCt>slackB&&!overNow)continue;
if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}
}}""", """else if(simd&&hard&&qmax-qstart>=simdMin){double kk=bo*aP-bp*bO;filtInsR(qstart,qmax,len,rowT,row,bV+kk,aP,bO,(collect||overNow)?1e300:slackB-iCt+kk,cutS,nc);if(collect)tag(nc0,ori?3:0,0);}
else{for(int q=qstart;q<=qmax;q++){
if(sl[q]<len)break;
double ct=(POd[q+1]-bo)*aP-(PPd[q+1]-bp)*bO;
double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(!collect&&ct+iCt>slackB&&!overNow)continue;
if(dF>cutS){cq[nc]=q;cF[nc]=dF;cTT[nc]=ct;nc++;}
}if(collect)tag(nc0,ori?3:0,1);}}""")
blk = blk.replace("""{int qmin=max(predMax,a-1-rSl);
double bo=POd[a],bp=PPd[a];""", """{int qmin=max(predMax,a-1-rSl);rlo=min(rlo,max(0,qmin));const int nc0=nc;
double bo=POd[a],bp=PPd[a];kLs=bo*aP-bp*bO;""")
blk = blk.replace("""else if(simd&&hard&&qstart-qmin>=simdMin){double kk=bo*aP-bp*bO;filtInsL(qstart,qmin,len,rowT,row,bV+kk,aP,bO,overNow?1e300:slackB-iCt+kk,cut,nc,0);}
else for(int q=qstart;q>=qmin;q--){
if(sr[q+1]<len)break;
double ct=(bp-PPd[q+1])*bO-(bo-POd[q+1])*aP;
double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(ct+iCt>slackB&&!overNow)continue;
if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}
}}
}""", """else if(simd&&hard&&qstart-qmin>=simdMin){double kk=bo*aP-bp*bO;filtInsL(qstart,qmin,len,rowT,row,bV+kk,aP,bO,(collect||overNow)?1e300:slackB-iCt+kk,cutS,nc,0);if(collect)tag(nc0,ori?4:1,0);}
else{for(int q=qstart;q>=qmin;q--){
if(sr[q+1]<len)break;
double ct=(bp-PPd[q+1])*bO-(bo-POd[q+1])*aP;
double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(!collect&&ct+iCt>slackB&&!overNow)continue;
if(dF>cutS){cq[nc]=q;cF[nc]=dF;cTT[nc]=ct;nc++;}
}if(collect)tag(nc0,ori?4:1,1);}}
}
if(useC){// store and (when collecting) filter in place
const int lo2=max(0,rlo),hi2=min(n+1,rhi);
if(nc<=CK){const unsigned key=(unsigned)fN*67u+(unsigned)len;ce->key=(int)key;ce->a=a;ce->it=gIt;ce->lo=(short)lo2;ce->hi=(short)hi2;ce->n=(unsigned char)nc;ce->cutL=cutS;ce->lf=!collect;
CPay&cp=cpay[cIdx];
if(collect){cp.kR=kRs;cp.kL=kLs;cp.iC1=iC1s;for(int c=0;c<nc;c++){cp.q[c]=(short)cq[c];cp.gk[c]=cGK[c];cp.dF[c]=cF[c];cp.x[c]=cTT[c];}}
else{ce->n0=(unsigned char)(len==1||len>revMax||precOut[6]==0?nc:ncO0);for(int c=0;c<nc;c++){cp.q[c]=(short)cq[c];cp.dF[c]=cF[c];}}}
else ce->key=-1;
if(collect){const int ncA=nc;nc=0;ncO0=0;
for(int c=0;c<ncA;c++)if(keepC(cGK[c],cF[c],cTT[c],kRs,kLs,iC1s)){cq[nc]=cq[c];cF[nc]=cF[c];if((cGK[c]&15)<2)ncO0=nc+1;nc++;}}
}
}""")
if blk == old_blk: raise SystemExit('block unchanged')
src = src[:fast_i] + blk + src[blk_end:]
# the original loop sets ncO0=nc at the start of ori==1; in cache mode it is recomputed by the filter
src = src.replace('if(verbose)fprintf(stderr,"rebuilds=%lld\\n",nRebuild);', 'if(verbose)fprintf(stderr,"rebuilds=%lld cache hits %lld/%lld\\n",nRebuild,cHits,cLook);')
open(sys.argv[2], 'w').write(src)
print('ok')
