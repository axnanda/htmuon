// ===== SOP-3-exchange iterated local search (Gambardella-Dorigo style segment swap, neighbour lists by edge value) =====
// Move SW(h,i,j), 0<=h<i<j<=n: ... P[h] [P[h+1..i]=L] [P[i+1..j]=R] P[j+1] ...  ->  ... P[h] R L P[j+1] ...
// dC = O_R*P_L - O_L*P_R (prefix sums), 3 edges out / 3 in, windows: minSR(L)>=|R|, minSL(R)>=|L|, precedence: no Hasse edge L->R.
namespace S3{
static int P[MAXN+2],Ps[MAXN+1],SLk[MAXN+2],SRk[MAXN+2];
static ll PO[MAXN+3],PP[MAXN+3];
static float V3[MAXN*ST];static float eV3[MAXN+2];
static double G,E;static ll C;static double invB,invQG;
static int K=10;static int nbS3[MAXN*32],nbP3[MAXN*32];
static int stk[MAXN+1],sp;static char inS[MAXN+1];
static int jr[3*65536];static int jN;static bool jover;
static int mk[MAXN+1],mk2[MAXN+1],stamp=1;
static int sOf[MAXN+2],pOf[MAXN+2];static vector<int>sAj,pAj;
static void buildAdj(){sAj.clear();pAj.clear();for(int v=0;v<=n;v++){sOf[v]=(int)sAj.size();pOf[v]=(int)pAj.size();if(v<n){for(int s:succ[v])sAj.push_back(s);for(int s:pred[v])pAj.push_back(s);}}sOf[n+1]=(int)sAj.size();pOf[n+1]=(int)pAj.size();sAj.push_back(0);pAj.push_back(0);}
static int bestP3[MAXN+2];static double bestF3;
static int Lmax=40,Rmax=40,Dmax=120,Cmax=60;
static ll nMoves=0,nEval=0,nKick=0,nAcc=0,nImp=0,nCK=0,nCKimp=0;static int pCost=0,LLk=40,kTour=1;static double cTh=2e-4;
static inline float Vv(int u,int v){return V3[u*ST+v];}
static inline double Fx(){return log(Qsum+G+1e-9)-(double)C*invB-0.002*E;}
static void rebuildV3(){
invQG=1.0/(Qsum+G+1e-6);float iq=(float)invQG;
for(int u=0;u<=n;u++)for(int v=0;v<=n;v++){SR w=W[u*ST+v];V3[u*ST+v]=w.s*iq-0.002f*w.r;}
for(int x=0;x<=n;x++)eV3[x]=Vv(P[x],P[x+1]);
}
static void fullState(const int*src){
P[0]=P[n+1]=n;for(int x=1;x<=n;x++)P[x]=src[x];
PO[1]=PP[1]=0;G=E=0;C=0;ll ctx=L0;
for(int x=1;x<=n;x++){int v=P[x];Ps[v]=x;SLk[x]=x-lo[v];SRk[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];C+=PIv[v]*ctx+POUTv[v]*Ov[v];ctx+=Ov[v];}
for(int x=0;x<=n;x++){SR w=W[P[x]*ST+P[x+1]];G+=w.s;E+=w.r;}
}
static void buildNb(){
vector<pair<float,int>>t;
for(int u=0;u<n;u++){
t.clear();for(int v=0;v<n;v++)if(v!=u&&!reach[v][u])t.push_back({-Vv(u,v),v});
int k=min((int)t.size(),K);partial_sort(t.begin(),t.begin()+k,t.end());for(int q=0;q<K;q++)nbS3[u*K+q]=q<k?t[q].second:-1;
t.clear();for(int v=0;v<n;v++)if(v!=u&&!reach[u][v])t.push_back({-Vv(v,u),v});
k=min((int)t.size(),K);partial_sort(t.begin(),t.begin()+k,t.end());for(int q=0;q<K;q++)nbP3[u*K+q]=q<k?t[q].second:-1;
}
}
static inline void push(int v){if(v<n&&!inS[v]){inS[v]=1;stk[sp++]=v;}}
// raw apply (no checks), keeps G,E,C exact, journals the move
static void applySW(int h,int i,int j){
int a=P[h],l0=P[h+1],l1=P[i],r0=P[i+1],r1=P[j],b=P[j+1];
SR n1=W[a*ST+r0],n2=W[r1*ST+l0],n3=W[l1*ST+b],o1=W[a*ST+l0],o2=W[l1*ST+r0],o3=W[r1*ST+b];
G+=(double)n1.s+n2.s+n3.s-o1.s-o2.s-o3.s;E+=(double)n1.r+n2.r+n3.r-o1.r-o2.r-o3.r;
ll OL=PO[i+1]-PO[h+1],PL=PP[i+1]-PP[h+1],OR=PO[j+1]-PO[i+1],PR=PP[j+1]-PP[i+1];
C+=OR*PL-OL*PR;
rotate(P+h+1,P+i+1,P+j+1);
for(int x=h+1;x<=j;x++){int v=P[x];Ps[v]=x;SLk[x]=x-lo[v];SRk[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];}
for(int x=h;x<=j;x++)eV3[x]=Vv(P[x],P[x+1]);
if(jN+3<=3*65536){jr[jN++]=h;jr[jN++]=i;jr[jN++]=j;}else jover=true;
nMoves++;
}
static void undoTo(int mark){
while(jN>mark){int j=jr[--jN],i=jr[--jN],h=jr[--jN];applySW(h,h+(j-i),j);jN-=3;}
}
// best candidate of the current anchor
static double bF;static int bh,bi,bj;
static inline void evalSW(int h,int i,int j){
nEval++;
double dV=(double)Vv(P[h],P[i+1])+Vv(P[j],P[h+1])+Vv(P[i],P[j+1])-eV3[h]-eV3[i]-eV3[j];
ll OL=PO[i+1]-PO[h+1],PL=PP[i+1]-PP[h+1],OR=PO[j+1]-PO[i+1],PR=PP[j+1]-PP[i+1];
ll dC=OR*PL-OL*PR;
double dF=dV-(double)dC*invB;
if(dF>bF&&C+dC<=B){bF=dF;bh=h;bi=i;bj=j;}
}
static int cA[64],cAn;static int far3[MAXN+2],sufSL[MAXN+2];
// window [y..x] split scan (families C, C'): L=[y..i], R=[i+1..x]
static void splitScan(int y,int x){
if(x-y>Cmax)return;
// suffix min SL over [i+1..x]
int m=1<<30;for(int t=x;t>y;t--){m=min(m,SLk[t]);sufSL[t]=m;}
int fr=-1,mSR=1<<30;
for(int i=y;i<x;i++){
int u=P[i];mSR=min(mSR,SRk[i]);
for(int k=sOf[u],ke=sOf[u+1];k<ke;k++){int ps=Ps[sAj[k]];if(ps<=x&&ps>fr)fr=ps;}
if(fr>i)continue;
if(mSR<x-i)continue;
if(sufSL[i+1]<i-y+1)continue;
evalSW(y-1,i,x);
}
}
static int Lo=0,Do=50;
static void scanRight(int h,int i,int dmax){ // L=[h+1..i] fixed, R=[i+1..j] grows
int st=++stamp;int mSR=1<<30;const int lL=i-h;
for(int x=h+1;x<=i;x++){if(SRk[x]<mSR)mSR=SRk[x];int u=P[x];for(int k=sOf[u],ke=sOf[u+1];k<ke;k++)mk[sAj[k]]=st;}
int jm=min(n,i+min(dmax,mSR));
for(int j=i+1;j<=jm;j++){if(mk[P[j]]==st||SLk[j]<lL)break;evalSW(h,i,j);}
}
static void scanLeft(int i,int j,int dmax){ // R=[i+1..j] fixed, L=[h+1..i] grows leftward
int st=++stamp;int mSL=1<<30;const int lR=j-i;
for(int x=i+1;x<=j;x++){if(SLk[x]<mSL)mSL=SLk[x];int u=P[x];for(int k=pOf[u],ke=pOf[u+1];k<ke;k++)mk2[pAj[k]]=st;}
int hm=max(0,i-min(dmax,mSL));
for(int h=i-1;h>=hm;h--){int u=P[h+1];if(mk2[u]==st||SRk[h+1]<lR)break;evalSW(h,i,j);}
}
static bool searchAnchor(int a){
const int x=Ps[a];
bF=1e-12;bh=-1;
const int nS=P[x+1],nP=P[x-1];
const float vS=Vv(a,nS),vP=Vv(nP,a);const int MLx=Lmax>Rmax?Lmax:Rmax;
// successor candidates: new edge (a,c)
{
int fwd[32],nf=0,bwd[32],nb=0;
for(int q=0;q<K;q++){int c=nbS3[a*K+q];if(c<0)break;if(Vv(a,c)<=vS)break;int y=Ps[c];
if(y>x+1){if(y-x-1<=MLx)fwd[nf++]=y;}else if(y<x){if(x-y<=Cmax)bwd[nb++]=y;}}
if(nf){
sort(fwd,fwd+nf);
// family A: L=[x+1..y-1] grows; family B: R=[x+1..y-1] grows
int st=++stamp;int st2=++stamp;int lEnd=x,mSR=1<<30,mSL=1<<30;bool okA=true,okB=true;
for(int q=0;q<nf;q++){int y=fwd[q];
while(lEnd<y-1){lEnd++;int u=P[lEnd];mSR=min(mSR,SRk[lEnd]);mSL=min(mSL,SLk[lEnd]);for(int k=sOf[u],ke=sOf[u+1];k<ke;k++)mk[sAj[k]]=st;for(int k=pOf[u],ke=pOf[u+1];k<ke;k++)mk2[pAj[k]]=st2;}
if(mSR<1)okA=false;if(mSL<1)okB=false;if(!okA&&!okB)break;
const int lenM=y-1-x;
if(okA&&lenM<=Lmax){ // R=[y..j]
int jm=min(n,y-1+min(Rmax,mSR));
for(int j=y;j<=jm;j++){if(mk[P[j]]==st||SLk[j]<lenM)break;evalSW(x,y-1,j);}
}
if(okB&&lenM<=Rmax&&mk2[a]!=st2&&SRk[x]>=lenM){ // L=[h+1..x]
int hm=max(0,x-1-min(Lmax,mSL)+1);
evalSW(x-1,x,y-1);
for(int h=x-2;h>=hm;h--){int u=P[h+1];if(mk2[u]==st2||SRk[h+1]<lenM)break;evalSW(h,x,y-1);}
}
}
}
for(int q=0;q<nb;q++)splitScan(bwd[q],x); // family C: L starts at c, R ends at a
}
// predecessor candidates: new edge (c,a)
{
int fwd[32],nf=0,bwd[32],nb=0;
for(int q=0;q<K;q++){int c=nbP3[a*K+q];if(c<0)break;if(Vv(c,a)<=vP)break;int y=Ps[c];
if(y<x-1){if(x-y-1<=MLx)bwd[nb++]=y;}else if(y>x){if(y-x<=Cmax)fwd[nf++]=y;}}
if(nb){
sort(bwd,bwd+nb,greater<int>());
// family A': L=[y+1..x-1] grows leftward, R=[x..j]; family B': R=[y+1..x-1], L=[h+1..y]
int st=++stamp;int st2=++stamp;int lBeg=x,mSR=1<<30,mSL=1<<30;bool okA=true,okB=true;
for(int q=0;q<nb;q++){int y=bwd[q];
while(lBeg>y+1){lBeg--;int u=P[lBeg];mSR=min(mSR,SRk[lBeg]);mSL=min(mSL,SLk[lBeg]);for(int k=sOf[u],ke=sOf[u+1];k<ke;k++)mk[sAj[k]]=st;for(int k=pOf[u],ke=pOf[u+1];k<ke;k++)mk2[pAj[k]]=st2;}
if(mSR<1)okA=false;if(mSL<1)okB=false;if(!okA&&!okB)break;
const int lenM=x-1-y;
if(okA&&lenM<=Lmax){
int jm=min(n,x-1+min(Rmax,mSR));
for(int j=x;j<=jm;j++){if(mk[P[j]]==st||SLk[j]<lenM)break;evalSW(y,x-1,j);}
}
if(okB&&lenM<=Rmax){
const int c=P[y];
if(mk2[c]!=st2&&SRk[y]>=lenM){
int hm=max(0,y-min(Lmax,mSL));
evalSW(y-1,y,x-1);
for(int h=y-2;h>=hm;h--){int u=P[h+1];if(mk2[u]==st2||SRk[h+1]<lenM)break;evalSW(h,y,x-1);}
}
}
}
}
for(int q=0;q<nf;q++)splitScan(x,fwd[q]); // family C': L starts at a, R ends at c
}
if(Lo>0){ // family O: complete or-opt scan of short segments with the anchor at one end
for(int l=1;l<=Lo;l++){
int e2=x+l-1;if(e2<=n){scanRight(x-1,e2,Do);scanLeft(x-1,e2,Do);}
if(l>=2){int s2=x-l+1;if(s2>=1){scanRight(s2-1,x,Do);scanLeft(s2-1,x,Do);}}
}
}
if(bh<0)return false;
// exact check
int h=bh,i=bi,j=bj;
int pa=P[h],l0=P[h+1],l1=P[i],r0=P[i+1],r1=P[j],pb=P[j+1];
SR n1=W[pa*ST+r0],n2=W[r1*ST+l0],n3=W[l1*ST+pb],o1=W[pa*ST+l0],o2=W[l1*ST+r0],o3=W[r1*ST+pb];
double dG=(double)n1.s+n2.s+n3.s-o1.s-o2.s-o3.s,dE=(double)n1.r+n2.r+n3.r-o1.r-o2.r-o3.r;
ll OL=PO[i+1]-PO[h+1],PL=PP[i+1]-PP[h+1],OR=PO[j+1]-PO[i+1],PR=PP[j+1]-PP[i+1];
ll dC=OR*PL-OL*PR;
double dFx=log1p(dG/(Qsum+G+1e-9))-0.002*dE-(double)dC*invB;
if(!(dFx>1e-13)||C+dC>B)return false;
applySW(h,i,j);
int lR=j-i;
push(P[h]);push(P[h+1]);push(P[h+lR]);push(P[h+lR+1]);push(P[j]);push(P[j+1]);push(a);
return true;
}
static void localSearch(){
while(sp>0){int a=stk[--sp];inS[a]=0;searchAnchor(a);}
}
// feasibility of window [l..r] after a kick (positions, precedence of nodes inside)
static bool winFeasible(int l,int r){
for(int x=l;x<=r;x++){int v=P[x];if(SLk[x]<0||SRk[x]<0)return false;
for(int s:succ[v])if(Ps[s]<x)return false;for(int s:pred[v])if(Ps[s]>x)return false;}
return true;
}
}
namespace S3{
// run ILS from route src[1..n] (feasible) until deadline; result in S3::bestP3
static ll hist[8];static ll nInf=0;
static void runILS(const int*src,double deadline,double Tils,int kMax,bool verb){
fullState(src);rebuildV3();buildNb();buildAdj();
invB=1.0/(double)B;
for(int v=0;v<n;v++){inS[v]=0;}sp=0;
for(int x=n;x>=1;x--)push(P[x]);
jN=0;jover=false;
localSearch();
double F=Fx();bestF3=F;memcpy(bestP3,P,sizeof(int)*(n+2));
double F0=F;
if(verb)fprintf(stderr,"ILS start LS: F %.6f moves %lld eval %lld t=%.3f\n",F,nMoves,nEval,now());
ll it=0;double lastReb=now();const double tS=now();double T0s=Tils,T1s=getenv("ILST1")?atof(getenv("ILST1")):Tils;double Tcur=Tils;
while(true){
if((it&63)==0){double t=now();if(t>deadline)break;
if(T1s!=T0s){double fr=(t-tS)/max(1e-9,deadline-tS);Tcur=T0s*pow(T1s/T0s,fr);}
if(t-lastReb>0.25){lastReb=t;double g=G,e=E;ll c=C;fullState(P);(void)g;(void)e;(void)c;rebuildV3();}
}
it++;
double Fold;
if(pCost>0&&(int)rnk(100)<pCost){
// cost kick: swap two adjacent long segments when that lowers the token cost by >= cTh (in F units); junctions re-optimised
int lL=1+rnk(LLk),lR=1+rnk(LLk);int w=lL+lR;if(w>n)continue;
int h=rnk(n-w+1),i=h+lL,j=h+w;
ll OL=PO[i+1]-PO[h+1],PL=PP[i+1]-PP[h+1],OR=PO[j+1]-PO[i+1],PR=PP[j+1]-PP[i+1];
ll dC=OR*PL-OL*PR;
if((double)dC*invB>-cTh)continue;
int st=++stamp;bool ok=true;
for(int x=h+1;x<=i&&ok;x++){if(SRk[x]<lR){ok=false;break;}int u=P[x];for(int k=sOf[u],ke=sOf[u+1];k<ke;k++)mk[sAj[k]]=st;}
for(int x=i+1;x<=j&&ok;x++)if(SLk[x]<lL||mk[P[x]]==st)ok=false;
if(!ok)continue;
Fold=Fx();jN=0;jover=false;
applySW(h,i,j);nKick++;nCK++;
push(P[h]);push(P[h+1]);push(P[h+lR]);push(P[h+lR+1]);push(P[j]);if(j+1<=n)push(P[j+1]);
}else{
// kick: segment-local double bridge  B C D -> D C B  in a window
int l1=1+rnk(kMax),l2=1+rnk(kMax),l3=1+rnk(kMax);int w=l1+l2+l3;if(w>n)continue;
int h=rnk(n-w+1);
if(kTour>1){float bv=eV3[h]+eV3[h+l1]+eV3[h+l1+l2]+eV3[h+w];for(int t=1;t<kTour;t++){int h2=rnk(n-w+1);float v2=eV3[h2]+eV3[h2+l1]+eV3[h2+l1+l2]+eV3[h2+w];if(v2<bv){bv=v2;h=h2;}}}
Fold=Fx();
jN=0;jover=false;
applySW(h,h+l1,h+w);applySW(h,h+l2,h+l2+l3); // B C D -> C D B -> D C B
nKick++;
if(!winFeasible(h+1,h+w)||C>B){undoTo(0);nInf++;continue;}
push(P[h]);push(P[h+1]);push(P[h+l3]);push(P[h+l3+1]);push(P[h+l3+l2]);push(P[h+l3+l2+1]);push(P[h+w]);if(h+w+1<=n)push(P[h+w+1]);
}
localSearch();
double Fn=Fx();
if(verb){double d=Fn-Fold;int b=d>1e-12?0:d>-1e-12?1:d>-1e-4?2:d>-3e-4?3:d>-1e-3?4:5;hist[b]++;}
if(Fn>Fold-1e-13||(Tcur>0&&Fn-Fold>Tcur*log((double)(rnd()>>11)*(1.0/9007199254740992.0)+1e-300))){
nAcc++;if(Fn>bestF3+1e-13){bestF3=Fn;memcpy(bestP3,P,sizeof(int)*(n+2));nImp++;if(jN>=3&&false){}}
}else{undoTo(0);}
}
if(verb)fprintf(stderr,"kick outcome: better %lld equal %lld (-1e-4,0) %lld (-3e-4,-1e-4] %lld (-1e-3,-3e-4] %lld worse %lld infeasible %lld\n",hist[0],hist[1],hist[2],hist[3],hist[4],hist[5],nInf);
if(verb)fprintf(stderr,"ILS end: F0 %.6f best %.6f kicks %lld (cost %lld) acc %lld imp %lld moves %lld eval %lld\n",F0,bestF3,nKick,nCK,nAcc,nImp,nMoves,nEval);
}
}
// full lexicographic SOP-3 pass (no length caps), best improvement, repeated; returns number of applied moves
namespace S3{
static int polishFull(const int*src,double deadline,bool verb){
fullState(src);rebuildV3();buildAdj();invB=1.0/(double)B;
int applied=0;double F0=Fx();ll ev=0;
while(now()<deadline){
double best=1e-12;int bh2=-1,bi2=0,bj2=0;
for(int h=0;h<n-1;h++){
int st=++stamp;int mSR=1<<30;
for(int i=h+1;i<n;i++){
int u=P[i];mSR=min(mSR,SRk[i]);if(mSR<1)break;
for(int k=sOf[u],ke=sOf[u+1];k<ke;k++)mk[sAj[k]]=st;
const int lL=i-h;const int jm=min(n,i+mSR);
const float a0=eV3[h]+eV3[i];const int ph=P[h],ph1=P[h+1],pi=P[i];
const ll OL=PO[i+1]-PO[h+1],PL=PP[i+1]-PP[h+1];
for(int j=i+1;j<=jm;j++){
int v=P[j];if(mk[v]==st||SLk[j]<lL)break;
ev++;
double dV=(double)Vv(ph,P[i+1])+Vv(v,ph1)+Vv(pi,P[j+1])-a0-eV3[j];
ll OR=PO[j+1]-PO[i+1],PR=PP[j+1]-PP[i+1];ll dC=OR*PL-OL*PR;
double dF=dV-(double)dC*invB;
if(dF>best&&C+dC<=B){best=dF;bh2=h;bi2=i;bj2=j;}
}
}
}
if(bh2<0)break;
int h=bh2,i=bi2,j=bj2;
int pa=P[h],l0=P[h+1],l1=P[i],r0=P[i+1],r1=P[j],pb=P[j+1];
SR n1=W[pa*ST+r0],n2=W[r1*ST+l0],n3=W[l1*ST+pb],o1=W[pa*ST+l0],o2=W[l1*ST+r0],o3=W[r1*ST+pb];
double dG=(double)n1.s+n2.s+n3.s-o1.s-o2.s-o3.s,dE=(double)n1.r+n2.r+n3.r-o1.r-o2.r-o3.r;
ll OL=PO[i+1]-PO[h+1],PL=PP[i+1]-PP[h+1],OR=PO[j+1]-PO[i+1],PR=PP[j+1]-PP[i+1];ll dC=OR*PL-OL*PR;
double dFx=log1p(dG/(Qsum+G+1e-9))-0.002*dE-(double)dC*invB;
if(!(dFx>1e-13))break;
if(verb)fprintf(stderr,"  polish move |L|=%d |R|=%d dF=%.3e (lin %.3e) dC/B=%.3e\n",i-h,j-i,dFx,best,(double)dC*invB);
applySW(h,i,j);applied++;
}
if(verb)fprintf(stderr,"polishFull: %d moves, F %.6f -> %.6f, evals %lld\n",applied,F0,Fx(),ev);
memcpy(bestP3,P,sizeof(int)*(n+2));bestF3=Fx();
return applied;
}
}
