// ===== THIN shadow (measurement only; behaviour unchanged) =====
// Entry (L, first agent f): cached bound on the move probability of the heat-bath insertion of the segment of length L that
// starts with f. z = dF + g (g = removal value, recomputed exactly at every check). Bound at temperature T <= Tref:
//   S <= exp((M + dl + shift - g)/T) * A,  A = sum_g exp((z_g - M)/Tref),  P = S/(1+S) <= thF*S/(1+S).
// set 0 = optimistic (third-party walls and own-window shifts ignored), set 1 = rigorous (invalidated on those events).
struct ThE{double M,A,Tref,dl,ibr,cpos,cneg,iC,iV;int ep,c1,c2,wR,wL,why;bool ok,rev,lim;};
static int thWhy=0;static double thDead[2][4][10];
static ThE thE_[2][4][MAXN];
static int thEp=0;static double thEl=0;
static double thSk[2][4][4],thPm[4][4],thVi[2][4][4],thNs[4][4],thVa[2][4][4];
static long long thEval=0,thNewG=0,thNotN=0,thInvW=0,thInvJ=0,thRef=0,thRefOk=0;
static double thF=1.02,thTK=1.25;
static inline int thBin(){return thEl>=0.15&&thEl<0.25?0:thEl>=0.45&&thEl<0.55?1:thEl>=0.75&&thEl<0.85?2:-1;}
static inline bool thLive(const ThE&e,int L,int k){return e.ok&&e.ep==thEp&&(L<2||(e.c1==p[k+1]&&(L<3||e.c2==p[k+2])));}
static double thU(const ThE&e,int L,int a,double g,double T,double invB){
int s=(&e>=&thE_[1][0][0]);
if(!thLive(e,L,a)||T>e.Tref){int w=!e.ok?(e.why>0?e.why:0):e.ep!=thEp?7:(L>=2&&(e.c1!=p[a+1]||(L==3&&e.c2!=p[a+2])))?8:9;thDead[s][L][w]++;return 1;}
double dib=e.ibr-invB,sh=dib>0?e.cpos*dib:-e.cneg*dib;
double ex=(e.M+e.dl+sh-g)/T;if(ex>30)return 1;
double S=exp(ex)*e.A,U=thF*S/(1+S);return U<1?U:1;}
static inline void thAddZ(ThE&e,double z){if(z<=e.M)e.A+=exp((z-e.M)/e.Tref);else{e.A=e.A*exp((e.M-z)/e.Tref)+1;e.M=z;}}
// z (frame invB = e.ibr, removal part excluded) of entry (L at position k) for the gap after position q
static int thZ(ThE&e,int L,int k,int q,double&z0,double&z1){
if(!(q>=k+L||q<=k-2))return 0;
int f=p[k],l=p[k+L-1],u=p[q],v=p[q+1];
double OS=(double)(PO[k+L]-PO[k]),PS=(double)(PP[k+L]-PP[k]);
double ctr=q>=k+L?(double)(PO[q+1]-PO[k+L])*PS-(double)(PP[q+1]-PP[k+L])*OS:(double)(PP[k]-PP[q+1])*OS-(double)(PO[k]-PO[q+1])*PS;
if(ctr>e.cpos)e.cpos=ctr;if(-ctr>e.cneg)e.cneg=-ctr;
double ct=ctr*e.ibr;
z0=(double)(V[lab[u]*ST+lab[f]]+V[lab[l]*ST+lab[v]]-eV[q])-ct;
if(e.rev){z1=(double)(V[lab[u]*ST+lab[l]]+V[lab[f]*ST+lab[v]]-eV[q])+e.iV-e.iC*e.ibr-ct;return 2;}
return 1;}
static void thNewGap(int q){
thNewG++;
for(int L=1;L<=3;L++)for(int k=1;k+L-1<=n;k++){
double z0,z1;
for(int s=0;s<2;s++){ThE&e=thE_[s][L][p[k]];if(!thLive(e,L,k))continue;
int r=thZ(e,L,k,q,z0,z1);if(!r)break;thEval++;thAddZ(e,z0);if(r==2)thAddZ(e,z1);}}}
static void thInvAt(int k0,int L){if(k0>=1&&k0+L-1<=n)for(int s=0;s<2;s++)if(thE_[s][L][p[k0]].ok){thE_[s][L][p[k0]].ok=false;thE_[s][L][p[k0]].why=thWhy;}}
static void thInvAgent(int y){int k=pos[y];for(int L=1;L<=3;L++){for(int t=0;t<L;t++)thInvAt(k-t,L);for(int s=0;s<2;s++)if(thE_[s][L][y].ok){thE_[s][L][y].ok=false;thE_[s][L][y].why=thWhy;}}}
static void thInvPartners(int y){int o=thWhy;thWhy=2;for(int w:succ[y])thInvAgent(w);for(int w:pred[y])thInvAgent(w);thWhy=o;}
static void thInvPair(int q){int o=thWhy;thWhy=3;thInvAt(q,2);thInvAt(q,3);thInvAt(q-1,3);thWhy=o;}
// rigorous set: entries limited by a third-party wall whose agent lies in [i,k) lose the guarantee
static void thWallCheck(int i,int k){for(int L=1;L<=3;L++)for(int kk=1;kk+L-1<=n;kk++){ThE&e=thE_[1][L][p[kk]];if(!thLive(e,L,kk))continue;
if((e.wR>=0&&pos[e.wR]>=i&&pos[e.wR]<k)||(e.wL>=0&&pos[e.wL]>=i&&pos[e.wL]<k)){e.ok=false;e.why=4;thInvW++;}}}
// drift: entries entirely outside [i,k) get max(0, dir*c), entries entirely inside the jumped block J get max(0,-dir*c),
// c = (O(s)*PIN(seg) - O(seg)*PIN(s))*invB; straddling entries are invalidated. Rigorous: J entries with a window/wall limit die.
static void thDriftSeg(int i,int k,int s0,int len,int dir,double invB){
double Os=(double)(PO[s0+len]-PO[s0]),Ps=(double)(PP[s0+len]-PP[s0]);
for(int L=1;L<=3;L++)for(int kk=1;kk+L-1<=n;kk++){
bool out=kk+L-1<i||kk>=k,inJ=!out&&kk>=i&&kk+L-1<k&&(kk+L-1<s0||kk>=s0+len);
double Og=(double)(PO[kk+L]-PO[kk]),Pg=(double)(PP[kk+L]-PP[kk]);double c=(Os*Pg-Og*Ps)*invB;
for(int s=0;s<2;s++){ThE&e=thE_[s][L][p[kk]];if(!thLive(e,L,kk))continue;
if(!out&&!inJ){e.ok=false;e.why=6;continue;}
if(inJ&&s==1&&e.lim){e.ok=false;e.why=5;thInvJ++;continue;}
double d=(out?1:-1)*dir*c;if(d>0)e.dl+=d;}}}
static void thDriftSwap(int a,int b,double invB){ // agents x (now at b) and y (now at a) exchanged; positions in between unchanged
int x=p[b],y=p[a];double Ox=(double)Ov[x],Px=(double)PIv[x],Oy=(double)Ov[y],Py=(double)PIv[y];
for(int L=1;L<=3;L++)for(int kk=1;kk+L-1<=n;kk++){
bool out=kk+L-1<a||kk>b,in=kk>a&&kk+L-1<b;
double Og=(double)(PO[kk+L]-PO[kk]),Pg=(double)(PP[kk+L]-PP[kk]);double cx=(Ox*Pg-Og*Px)*invB,cy=(Oy*Pg-Og*Py)*invB;
for(int s=0;s<2;s++){ThE&e=thE_[s][L][p[kk]];if(!thLive(e,L,kk))continue;
if(!out&&!in){e.ok=false;e.why=6;continue;}
double d=out?cx-cy:cy-cx;if(d>0)e.dl+=d;}}}
static void thNotifySeg(int i,int k,int s0,int len,int dir,double invB){
thNotN++;
int ng[40],nn=0;
if(dir>0)ng[nn++]=i-1;else ng[nn++]=k-1;
ng[nn++]=s0-1;ng[nn++]=s0+len-1;for(int t=s0;t<s0+len-1&&nn<40;t++)ng[nn++]=t;
thWhy=1;for(int t=s0;t<s0+len;t++){thInvAgent(p[t]);thInvPartners(p[t]);}
for(int t=0;t<nn;t++)thInvPair(ng[t]);
thWallCheck(i,k);
thDriftSeg(i,k,s0,len,dir,invB);
for(int t=0;t<nn;t++)thNewGap(ng[t]);}
static void thNotifySwap(int a,int b,double invB){
thNotN++;
int x=p[b],y=p[a];
thWhy=1;thInvAgent(x);thInvAgent(y);thInvPartners(x);thInvPartners(y);
int ng[4]={a-1,a,b-1,b};for(int t=0;t<4;t++)thInvPair(ng[t]);
thWallCheck(a,b+1);
thDriftSwap(a,b,invB);
for(int t=0;t<4;t++)if(t==0||ng[t]!=ng[t-1])thNewGap(ng[t]);}
static void thNotifySpan(int i,int k){ // generic: everything inside [i,k) invalidated, every gap touching it re-added
thNotN++;
thWhy=1;for(int t=i;t<k;t++){thInvAgent(p[t]);thInvPartners(p[t]);}
thInvAt(i-1,2);thInvAt(i-1,3);thInvAt(i-2,3);
thWallCheck(i,k);
for(int q=i-1;q<=k-1;q++)thNewGap(q);}
// number of legal gaps of one orientation (mirrors the fast-path scan limits); wall agents and limit flag for the rigorous set
static int thRange(int a,int len,int ori,int&wR,int&wL,bool&lim,int&qR,int&qL){
int succMin=precOut[0],predMax=precOut[1],rSr=ori?precOut[4]:precOut[2],rSl=ori?precOut[5]:precOut[3];
int K=0;if(ori==1&&rSr>=0&&rSl>=0)K++;
{int qmax=min(min(n,succMin-1),a+len-1+rSr);int qstart=a+len;if(rSl<0)qstart=max(qstart,a+len-1-rSl);
int q=a+len;bool blocked=false;for(;q<qstart&&q<=qmax;q++)if(sl[q]<len){blocked=true;break;}
if(blocked){wR=p[q];lim=true;}
else{q=qstart;for(;q<=qmax;q++)if(sl[q]<len)break;if(q>qstart)K+=q-qstart;if(q<=qmax){wR=p[q];lim=true;}else if(a+len-1+rSr<min(n,succMin-1))lim=true;}
if(qmax>qR)qR=qmax;}
{int qmin=max(predMax,a-1-rSl);int qstart=a-2;if(rSr<0)qstart=min(qstart,a-1+rSr);
int q=a-2;bool blocked=false;for(;q>qstart&&q>=qmin;q--)if(sr[q+1]<len){blocked=true;break;}
if(blocked){wL=p[q+1];lim=true;}
else{q=qstart;for(;q>=qmin;q--)if(sr[q+1]<len)break;if(q<qstart)K+=qstart-q;if(q>=qmin){wL=p[q+1];lim=true;}else if(a-1-rSl>predMax&&a-1-rSl>0)lim=true;}
if(qmin<qL)qL=qmin;}
return K;}
// called after a full fast-path scan of (a,len<=3): statistics against the cached bounds, then refresh
static void thAfterScan(int a,int len,double g,int nc,double T,double cut,double invB,bool cacheable,bool revOk,double U0,double U1){
double mx=0;for(int c=0;c<nc;c++)if(cF[c]>mx)mx=cF[c];
double S=0;for(int c=0;c<nc;c++)S+=exp((cF[c]-mx)/T);double P=nc?S/(S+exp(-mx/T)):0;
int b=thBin();double Us[2]={U0,U1};
for(int bb=0;bb<2;bb++){int B2=bb?3:b;if(B2<0)continue;thPm[len][B2]+=P;thNs[len][B2]+=1;
for(int s=0;s<2;s++){thSk[s][len][B2]+=1-Us[s];thVi[s][len][B2]+=P>Us[s]?P-Us[s]:0;thVa[s][len][B2]+=Us[s]<1;}}
thRef++;
int wR=-1,wL=-1;bool lim=false;int qR=0,qL=n+1;
int K=thRange(a,len,0,wR,wL,lim,qR,qL);
if(revOk)K+=thRange(a,len,1,wR,wL,lim,qR,qL);
double iC=0,iV=0;
if(revOk){for(int x=a;x<a+len;x++){int u=p[x];iC+=(double)Ov[u]*(double)(PP[x]-PP[a])-(double)PIv[u]*(double)(PO[x]-PO[a]);}
for(int x=a;x<a+len-1;x++)iV+=(double)V[lab[p[x+1]]*ST+lab[p[x]]]-eV[x];}
for(int s=0;s<2;s++){ThE&e=thE_[s][len][p[a]];
e.ok=cacheable;if(!cacheable)continue;
e.ep=thEp;e.Tref=thTK*T;e.dl=0;e.ibr=invB;
double M=g+cut;for(int c=0;c<nc;c++){double z=cF[c]+g;if(z>M)M=z;}
double A=0;for(int c=0;c<nc;c++)A+=exp((cF[c]+g-M)/e.Tref);if(K>nc)A+=(K-nc)*exp((g+cut-M)/e.Tref);
e.M=M;e.A=A;e.c1=len>=2?p[a+1]:-1;e.c2=len==3?p[a+2]:-1;
double OS=(double)(PO[a+len]-PO[a]),PS=(double)(PP[a+len]-PP[a]),rp=0,rn=0;
if(qR>=a+len){rp=max(rp,PS*(double)(PO[qR+1]-PO[a+len]));rn=max(rn,OS*(double)(PP[qR+1]-PP[a+len]));}
if(qL<=a-2&&qL>=0){rp=max(rp,OS*(double)(PP[a]-PP[qL+1]));rn=max(rn,PS*(double)(PO[a]-PO[qL+1]));}
e.cpos=rp+fabs(iC);e.cneg=rn+fabs(iC);e.rev=revOk;e.iC=iC;e.iV=iV;
e.wR=s?wR:-1;e.wL=s?wL:-1;e.lim=s?lim:false;}
if(cacheable)thRefOk++;
for(int s=0;s<2;s++)thE_[s][len][p[a]].why=0;}
static void thReport(){
const char*wn[10]={"never","moved","partner","pairContent","wall","Jlimited","straddle","epoch","contentMism","T>Tref"};
for(int s=0;s<2;s++)for(int L=1;L<=3;L++){double t=0;for(int w=0;w<10;w++)t+=thDead[s][L][w];fprintf(stderr,"TH dead %s len%d (share of all checks):",s?"rig":"opt",L);for(int w=0;w<10;w++)if(thDead[s][L][w]>0)fprintf(stderr," %s %.3f",wn[w],thDead[s][L][w]/thNs[L][3]);fprintf(stderr,"\n");}
const char*bn[4]={"el0.2","el0.5","el0.8","all  "};
for(int L=1;L<=3;L++)for(int b=0;b<4;b++){if(thNs[L][b]<1)continue;double N=thNs[L][b];
fprintf(stderr,"TH len%d %s scans %8.0f meanP %.4f | opt: skip %.3f viol %.4f live %.3f | rig: skip %.3f viol %.4f live %.3f\n",L,bn[b],N,thPm[L][b]/N,
thSk[0][L][b]/N,thVi[0][L][b]/max(1e-12,thPm[L][b]),thVa[0][L][b]/N,thSk[1][L][b]/N,thVi[1][L][b]/max(1e-12,thPm[L][b]),thVa[1][L][b]/N);}
fprintf(stderr,"TH notify %lld newgaps %lld (%.2f/notify) evals %lld (%.0f/notify, %.0f/newgap) refresh %lld cacheable %.3f invWall %lld invJ %lld\n",
thNotN,thNewG,(double)thNewG/max(1LL,thNotN),thEval,(double)thEval/max(1LL,thNotN),(double)thEval/max(1LL,thNewG),thRef,(double)thRefOk/max(1LL,thRef),thInvW,thInvJ);}
// ===== end THIN shadow =====
