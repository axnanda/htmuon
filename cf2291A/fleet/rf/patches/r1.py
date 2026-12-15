# rf lever (2) variant r1 (exact; measured 0.77x throughput): cache of the fast segment-insertion heat-bath candidate
# list per (first agent, len), checked against the position a. Valid while no position the scans read has changed
# (per-position stamps modIt), no global change since (rebuildV, mu, invV/glue/fast) and the current cut is not lower
# than the cut the list was collected with (here a loose -20T). Scans always run without the budget filter and record
# each candidate's test value, so the current cut and budget filter are re-applied exactly. No RNG draw depends on the
# scans, so a hit reproduces the fresh scan's candidates bit for bit. usage: python3 r1.py sol_spd2.cpp out.cpp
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
struct CEnt{int key,a,it,lo,hi;unsigned char n;double cutL,kR,kL,iC1;short q[CK];unsigned char gk[CK];double dF[CK],x[CK];};
static CEnt ctab[CN];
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
if(useC){const unsigned key=(unsigned)fN*67u+(unsigned)len;ce=&ctab[(key*2654435761u)>>20];cLook++;
if(ce->key==(int)key&&ce->a==a&&ce->it>lastGlob&&cut>=ce->cutL){int mx=0;for(int t=ce->lo;t<=ce->hi;t++)mx=max(mx,modIt[t]);hitC=mx<ce->it;}
if(!hitC){ce->key=-1;}}
// candidate filter: current cut and budget test, exactly as the scans apply them
auto keepC=[&](unsigned char gk,double dF,double x,double kR,double kL,double iC1)->bool{
if(!(dF>cut))return false;const int g=gk&15,kd=gk>>4;const double iCt=g>=2?iC1:0.0,kk=(g==0||g==3)?kR:kL;
if(kd==0)return (overNow?1e300:slackB-iCt+kk)>=x;
if(kd==1)return !(x+iCt>slackB&&!overNow);
return !(iCt>slackB&&!overNow);};
if(hitC){cHits++;
for(int c=0;c<ce->n;c++)if(keepC(ce->gk[c],ce->dF[c],ce->x[c],ce->kR,ce->kL,ce->iC1)){cq[nc]=ce->q[c];cF[nc]=ce->dF[c];if((ce->gk[c]&15)<2)ncO0=nc+1;nc++;}
}else{
const double cutS=useC?-20.0*T:cut;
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
if(!useC&&iCt>slackB&&!overNow)dF=-1e300;
if(dF>cutS){cq[nc]=a-1;cF[nc]=dF;cTT[nc]=0;cGK[nc]=2|2<<4;nc++;}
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
}}""", """else if(simd&&hard&&qmax-qstart>=simdMin){double kk=bo*aP-bp*bO;filtInsR(qstart,qmax,len,rowT,row,bV+kk,aP,bO,(useC||overNow)?1e300:slackB-iCt+kk,cutS,nc);tag(nc0,ori?3:0,0);}
else{for(int q=qstart;q<=qmax;q++){
if(sl[q]<len)break;
double ct=(POd[q+1]-bo)*aP-(PPd[q+1]-bp)*bO;
double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(!useC&&ct+iCt>slackB&&!overNow)continue;
if(dF>cutS){cq[nc]=q;cF[nc]=dF;cTT[nc]=ct;nc++;}
}tag(nc0,ori?3:0,1);}}""")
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
}""", """else if(simd&&hard&&qstart-qmin>=simdMin){double kk=bo*aP-bp*bO;filtInsL(qstart,qmin,len,rowT,row,bV+kk,aP,bO,(useC||overNow)?1e300:slackB-iCt+kk,cutS,nc,0);tag(nc0,ori?4:1,0);}
else{for(int q=qstart;q>=qmin;q--){
if(sr[q+1]<len)break;
double ct=(bp-PPd[q+1])*bO-(bo-POd[q+1])*aP;
double dF=bV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct;
if(!useC&&ct+iCt>slackB&&!overNow)continue;
if(dF>cutS){cq[nc]=q;cF[nc]=dF;cTT[nc]=ct;nc++;}
}tag(nc0,ori?4:1,1);}}
}
if(useC){// store (unfiltered list) and filter in place
const int lo2=max(0,rlo),hi2=min(n+1,rhi);
if(nc<=CK){const unsigned key=(unsigned)fN*67u+(unsigned)len;ce->key=(int)key;ce->a=a;ce->it=gIt;ce->lo=lo2;ce->hi=hi2;ce->n=(unsigned char)nc;ce->cutL=cutS;ce->kR=kRs;ce->kL=kLs;ce->iC1=iC1s;
for(int c=0;c<nc;c++){ce->q[c]=(short)cq[c];ce->gk[c]=cGK[c];ce->dF[c]=cF[c];ce->x[c]=cTT[c];}}
const int ncA=nc;nc=0;ncO0=0;
for(int c=0;c<ncA;c++)if(keepC(cGK[c],cF[c],cTT[c],kRs,kLs,iC1s)){cq[nc]=cq[c];cF[nc]=cF[c];if((cGK[c]&15)<2)ncO0=nc+1;nc++;}
}
}""")
if blk == old_blk: raise SystemExit('block unchanged')
src = src[:fast_i] + blk + src[blk_end:]
# the original loop sets ncO0=nc at the start of ori==1; in cache mode it is recomputed by the filter
src = src.replace('if(verbose)fprintf(stderr,"rebuilds=%lld\\n",nRebuild);', 'if(verbose)fprintf(stderr,"rebuilds=%lld cache hits %lld/%lld\\n",nRebuild,cHits,cLook);')
open(sys.argv[2], 'w').write(src)
print('ok')
