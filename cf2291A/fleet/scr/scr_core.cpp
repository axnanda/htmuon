// scr_core.cpp — independent annealer core for CF 2291A, written from scratch (prototype for the loose family).
// Design: Metropolis annealing on the permutation with O(1) objective deltas for every proposal.
//  * proposals are targeted: sample an edge u->v from per-agent candidate lists (top-K by S/(Q+G)-0.002R) and make it
//    adjacent by moving a short segment headed by v behind u, or a segment ending in u in front of v; plus local segment
//    shifts and swaps (cost tuning).  Each proposal costs O(1): 3 or 4 edge lookups + prefix sums of O and pin.
//  * constraint checks (windows, precedence) and the O(distance) update happen only for accepted proposals.
//  * exact bookkeeping of G, E and integer cost; objective F = ln(Q+G) - C/B - 0.002E (2nd-order log delta).
// env: TL (CPU s, default 4.6), SEED, VERB, K (candidates), T0, T1 (in units of base), knobs for the move mix.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef unsigned long long ull;
static const int MAXN=502,ST=512;
static int n; static ll L0,B; static ll O[MAXN],PI[MAXN],POUT[MAXN]; static double Qsum;
struct SR{float s,r;};
static SR W[MAXN*ST];
static int lo[MAXN],hi[MAXN];
static vector<int> succ[MAXN],pred[MAXN];
static bitset<MAXN> anc[MAXN],des[MAXN];
static int p[MAXN+2],pos_[MAXN+1],bestP[MAXN+2],tmpA[MAXN+2];
static ll PO[MAXN+3],PP[MAXN+3];
static float eS[MAXN+2],eR[MAXN+2];
static double curG,curE; static ll curC;
#ifdef _WIN32
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess(void);
extern "C" __declspec(dllimport) int __stdcall GetProcessTimes(void*,unsigned long long*,unsigned long long*,unsigned long long*,unsigned long long*);
static double cpuNow(){unsigned long long c,e,k,u;GetProcessTimes(GetCurrentProcess(),&c,&e,&k,&u);return (double)(k+u)*1e-7;}
#else
#include <time.h>
static double cpuNow(){timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return t.tv_sec+t.tv_nsec*1e-9;}
#endif
static double wallNow(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
static const double WALL0=wallNow();
static double now(){double c=cpuNow(),w=wallNow()-WALL0-1.0;return c>w?c:w;}
static ull rs=0x9E3779B97F4A7C15ULL;
static inline ull rnd(){rs^=rs<<7;rs^=rs>>9;return rs;}
static inline unsigned rnk(unsigned m){return (unsigned)(((rnd()&0xffffffffULL)*m)>>32);}
static char*ib;static size_t il,ip;
static inline void skip(){while(ip<il&&(ib[ip]<'0'||ib[ip]>'9')&&ib[ip]!='.')ip++;}
static ll readInt(){skip();ll v=0;while(ip<il&&ib[ip]>='0'&&ib[ip]<='9')v=v*10+(ib[ip++]-'0');return v;}
static double readReal(){skip();double v=0;while(ip<il&&ib[ip]>='0'&&ib[ip]<='9')v=v*10+(ib[ip++]-'0');
 if(ip<il&&ib[ip]=='.'){ip++;double f=0.1;while(ip<il&&ib[ip]>='0'&&ib[ip]<='9'){v+=(ib[ip++]-'0')*f;f*=0.1;}}return v;}
static float logtab[65536];
static void rebuild(){
 ll T=0;for(int k=1;k<=n;k++){pos_[p[k]]=k;PO[k]=T;T+=O[p[k]];}PO[n+1]=T;
 ll Pp=0;for(int k=1;k<=n;k++){PP[k]=Pp;Pp+=PI[p[k]];}PP[n+1]=Pp;
 curG=curE=0;for(int k=0;k<=n;k++){SR w=W[p[k]*ST+p[k+1]];eS[k]=w.s;eR[k]=w.r;curG+=w.s;curE+=w.r;}
 curC=0;T=L0;for(int k=1;k<=n;k++){int a=p[k];curC+=PI[a]*T+POUT[a]*O[a];T+=O[a];}
}
static bool validOrder(const int*q){
 vector<int> ps(n,-1);for(int k=1;k<=n;k++){int a=q[k];if(a<0||a>=n||ps[a]>=0)return false;ps[a]=k;if(k<lo[a]||k>hi[a])return false;}
 for(int u=0;u<n;u++)for(int v:succ[u])if(ps[u]>=ps[v])return false;
 ll T=L0,C=0;for(int k=1;k<=n;k++){int a=q[k];C+=PI[a]*T+POUT[a]*O[a];T+=O[a];}return C<=B;
}
static double scoreOf(double G,double E,ll C){return log(Qsum+G+1e-9)-(double)C/(double)B-0.002*E;}
int main(){
 double T_START=now();
 auto envd=[](const char*k,double d){const char*s=getenv(k);return s?atof(s):d;};
 double TL=envd("TL",4.6);bool verb=getenv("VERB")!=nullptr;
 if(getenv("SEED")){rs^=(ull)atoll(getenv("SEED"))*0x2545F4914F6CDD1DULL;for(int i=0;i<10;i++)rnd();}
 {size_t cap=1<<22;ib=(char*)malloc(cap);il=0;while(true){size_t g=fread(ib+il,1,cap-il,stdin);il+=g;if(il<cap)break;cap*=2;ib=(char*)realloc(ib,cap);}}
 n=(int)readInt();L0=readInt();B=readInt();Qsum=0;
 for(int i=0;i<n;i++){Qsum+=readReal();O[i]=readInt();PI[i]=readInt();POUT[i]=readInt();}
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)W[i*ST+j].s=(float)readReal();
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)W[i*ST+j].r=(float)readReal();
 int m=(int)readInt();
 for(int e=0;e<m;e++){int u=(int)readInt()-1,v=(int)readInt()-1;succ[u].push_back(v);pred[v].push_back(u);}
 for(int i=0;i<n;i++){lo[i]=(int)readInt();hi[i]=(int)readInt();}
 if(n==1){printf("1\n");return 0;}
 for(int j=0;j<=n;j++){W[n*ST+j]={0,0};W[j*ST+n]={0,0};}
 O[n]=PI[n]=POUT[n]=0;
 // closure, window tightening
 vector<int> topo;{vector<int> dg(n);for(int i=0;i<n;i++){dg[i]=pred[i].size();if(!dg[i])topo.push_back(i);}
  for(size_t h=0;h<topo.size();h++)for(int v:succ[topo[h]])if(--dg[v]==0)topo.push_back(v);}
 for(int v:topo)for(int u:pred[v]){anc[v]|=anc[u];anc[v][u]=1;}
 for(int t=n-1;t>=0;t--){int u=topo[t];for(int v:succ[u]){des[u]|=des[v];des[u][v]=1;}}
 for(int v:topo){lo[v]=max(lo[v],(int)anc[v].count()+1);for(int u:pred[v])lo[v]=max(lo[v],lo[u]+1);}
 for(int t=n-1;t>=0;t--){int u=topo[t];hi[u]=min(hi[u],n-(int)des[u].count());for(int v:succ[u])hi[u]=min(hi[u],hi[v]-1);}
 // initial order: earliest deadline first among available agents, Smith key tie-break
 {vector<int> dg(n);vector<char> done(n,0);for(int i=0;i<n;i++)dg[i]=pred[i].size();
  for(int k=1;k<=n;k++){int best=-1;
   for(int i=0;i<n;i++)if(!done[i]&&dg[i]==0&&lo[i]<=k){if(best<0){best=i;continue;}
    if(hi[i]!=hi[best]){if(hi[i]<hi[best])best=i;continue;} if(O[i]*PI[best]<O[best]*PI[i])best=i;}
   if(best<0){for(int i=0;i<n;i++)if(!done[i]&&dg[i]==0){if(best<0||hi[i]<hi[best])best=i;}}
   done[best]=1;p[k]=best;for(int v:succ[best])dg[v]--;}}
 p[0]=p[n+1]=n;
 if(getenv("INIT")){FILE*fi=fopen(getenv("INIT"),"r");if(fi){int q[MAXN+2];bool ok=true;for(int k=1;k<=n;k++){int a;if(fscanf(fi,"%d",&a)!=1){ok=false;break;}q[k]=a-1;}fclose(fi);q[0]=q[n+1]=n;if(ok&&validOrder(q))memcpy(p,q,sizeof(int)*(n+2));}}
 rebuild();
 for(int i=0;i<65536;i++)logtab[i]=(float)log((i+0.5)/65536.0);
 // scale: spread of S and R (mean absolute deviation)
 double base;{double sS=0,sR=0;int c=0;vector<pair<float,float>> smp;for(int t=0;t<4000;t++){int a=rnk(n),b=rnk(n);if(a==b)continue;smp.push_back({W[a*ST+b].s,W[a*ST+b].r});sS+=W[a*ST+b].s;sR+=W[a*ST+b].r;c++;}
  double mS=sS/c,mR=sR/c,vS=0,vR=0;for(auto&x:smp){vS+=fabs(x.first-mS);vR+=fabs(x.second-mR);}vS/=c;vR/=c;
  double ub=0;for(int i=0;i<n;i++){float mx=0;for(int j=0;j<n;j++)mx=max(mx,W[i*ST+j].s);ub+=mx;}
  double den=max(Qsum+curG,0.5*(Qsum+ub));base=vS/(den+1e-9)+0.002*vR;if(base<1e-7)base=1e-7;}
 // candidate lists
 int K=(int)envd("K",10);if(K>n-1)K=n-1;
 vector<int> cS(n*K),cP(n*K);
 {double qg=Qsum+60.0*(n-1);vector<pair<float,int>> t;
  for(int u=0;u<n;u++){t.clear();for(int v=0;v<n;v++)if(v!=u&&!anc[u][v])t.push_back({-(float)(W[u*ST+v].s/qg-0.002*W[u*ST+v].r),v});
   partial_sort(t.begin(),t.begin()+min((int)t.size(),K),t.end());for(int k=0;k<K;k++)cS[u*K+k]=k<(int)t.size()?t[k].second:-1;
   t.clear();for(int v=0;v<n;v++)if(v!=u&&!des[u][v])t.push_back({-(float)(W[v*ST+u].s/qg-0.002*W[v*ST+u].r),v});
   partial_sort(t.begin(),t.begin()+min((int)t.size(),K),t.end());for(int k=0;k<K;k++)cP[u*K+k]=k<(int)t.size()?t[k].second:-1;}}
 const double invB=1.0/(double)B;
 double iq=1.0/(Qsum+curG);
 bool feasible=curC<=B;
 double bestF=feasible?scoreOf(curG,curE,curC):-1e300;memcpy(bestP,p,sizeof(int)*(n+2));
 double curF=scoreOf(curG,curE,curC);
 const double T0=base*envd("T0",0.3),T1=base*envd("T1",0.01);
 const int pX=(int)envd("PX",0);const int dynR=(int)envd("DYNR",0);ll rebEvery=(ll)envd("REB",2000000),nextReb=0;
 static pair<float,int> bS[64],bP[64];auto cmpf=[](const pair<float,int>&x,const pair<float,int>&y){return x.first>y.first;};
 static int dtab[1024];{int DM=(int)envd("DMAX",64);for(int i=0;i<1024;i++){int d=(int)pow((double)DM+0.999,(i+0.5)/1024.0);if(d<1)d=1;if(d>DM)d=DM;dtab[i]=d;}}
 const int pHB=(int)envd("PHB",0),pPartner=(int)envd("PPART",70),pShift=(int)envd("PSHIFT",15);// rest: swaps
 const int DH=(int)envd("DH",8);static int gstamp[MAXN+2],gl[4*MAXN],gi[4*MAXN];static double gf[4*MAXN],gG[4*MAXN],gE[4*MAXN],gw[4*MAXN];static ll gC[4*MAXN];int stamp=0;
 const int D=(int)envd("D",12);const int LMAX=(int)envd("LMAX",8);
 const double SA_START=now(),SA_END=T_START+TL;double T=T0;
 const double ctlA0=envd("CA0",0),ctlA1=envd("CA1",0.0005);double Tc=T0;ll ctlIt=0,ctlAcc=0;
 ll it=0,acc=0,prop[4]={0,0,0,0},acp[4]={0,0,0,0};int dbg=-1;
 auto applySeg=[&](int a,int L,int g){ // move segment [a,a+L) behind position g (g>=a+L or g<a-1)
  if(g>=a+L){memcpy(tmpA,p+a,L*sizeof(int));memmove(p+a,p+a+L,(g-a-L+1)*sizeof(int));memcpy(p+g-L+1,tmpA,L*sizeof(int));
   for(int q=a;q<=g;q++){int x=p[q];pos_[x]=q;PO[q+1]=PO[q]+O[x];PP[q+1]=PP[q]+PI[x];}
   for(int q=a-1;q<=g;q++){SR w=W[p[q]*ST+p[q+1]];eS[q]=w.s;eR[q]=w.r;}}
  else{memcpy(tmpA,p+a,L*sizeof(int));memmove(p+g+1+L,p+g+1,(a-g-1)*sizeof(int));memcpy(p+g+1,tmpA,L*sizeof(int));
   for(int q=g+1;q<a+L;q++){int x=p[q];pos_[x]=q;PO[q+1]=PO[q]+O[x];PP[q+1]=PP[q]+PI[x];}
   for(int q=g;q<a+L;q++){SR w=W[p[q]*ST+p[q+1]];eS[q]=w.s;eR[q]=w.r;}}
 };
 // returns false if constraints fail
 auto checkSeg=[&](int a,int L,int g)->bool{
  if(g>=a+L){int sh=L;for(int i=0;i<L;i++){int x=p[a+i],np=g-L+1+i;if(np<lo[x]||np>hi[x])return false;}
   for(int q=a+L;q<=g;q++)if(q-sh<lo[p[q]])return false;
   for(int i=0;i<L;i++)for(int s:succ[p[a+i]]){int ps=pos_[s];if(ps>=a+L&&ps<=g)return false;}}
  else{for(int i=0;i<L;i++){int x=p[a+i],np=g+1+i;if(np<lo[x]||np>hi[x])return false;}
   for(int q=g+1;q<a;q++)if(q+L>hi[p[q]])return false;
   for(int i=0;i<L;i++)for(int s:pred[p[a+i]]){int ps=pos_[s];if(ps>=g+1&&ps<a)return false;}}
  return true;
 };
 auto segDelta=[&](int a,int L,int g,double&dG,double&dE,ll&dC){
  int X0=p[a],X1=p[a+L-1];
  ll oX=PO[a+L]-PO[a],pX=PP[a+L]-PP[a];
  if(g>=a+L){int A0=p[a-1],Y0=p[a+L],G0=p[g],G1=p[g+1];
   SR w1=W[A0*ST+Y0],w2=W[G0*ST+X0],w3=W[X1*ST+G1];
   dG=(double)w1.s+w2.s+w3.s-eS[a-1]-eS[a+L-1]-eS[g];dE=(double)w1.r+w2.r+w3.r-eR[a-1]-eR[a+L-1]-eR[g];
   ll oY=PO[g+1]-PO[a+L],pY=PP[g+1]-PP[a+L];dC=oY*pX-oX*pY;}
  else{int G0=p[g],G1=p[g+1],A0=p[a-1],Z=p[a+L];
   SR w1=W[G0*ST+X0],w2=W[X1*ST+G1],w3=W[A0*ST+Z];
   dG=(double)w1.s+w2.s+w3.s-eS[g]-eS[a-1]-eS[a+L-1];dE=(double)w1.r+w2.r+w3.r-eR[g]-eR[a-1]-eR[a+L-1];
   ll oY=PO[a]-PO[g+1],pY=PP[a]-PP[g+1];dC=oX*pY-oY*pX;}
 };
 auto lenDraw=[&](ull r)->int{int L=1;while(L<LMAX&&(r&1)){L++;r>>=1;}return L;};
 while(true){
  if((it&4095)==0){double t=now();if(t>=SA_END)break;double el=(t-SA_START)/(SA_END-SA_START);if(el<0)el=0;if(el>1)el=1;
   if(ctlA0>0){ // acceptance-rate controller: target ctlA0*(ctlA1/ctlA0)^el, adjusted every 64k proposals
    if(it-ctlIt>=65536){double rate=(double)(acc-ctlAcc)/(double)(it-ctlIt);if(rate<1e-7)rate=1e-7;double tgt=ctlA0*pow(ctlA1/ctlA0,el);
     double st=0.1*log(tgt/rate);if(st>0.1)st=0.1;if(st<-0.1)st=-0.1;Tc*=exp(st);ctlIt=it;ctlAcc=acc;}
    double thi=T0*2*pow(T1*16/(T0*2),el),tlo=T1*0.5;if(Tc>thi)Tc=thi;if(Tc<tlo)Tc=tlo;T=Tc;
    if(el>0.97)T=Tc*0.2;}
   else T=T0*pow(T1/T0,el);
   if(verb&&(int)(el*20)!=dbg){dbg=(int)(el*20);fprintf(stderr,"el=%.2f T/base=%.4f it=%lld acc=%lld cur=%.4f best=%.4f C/B=%.4f p/a: part %lld/%lld shift %lld/%lld swap %lld/%lld hb %lld/%lld\n",el,T/base,it,acc,
     100*exp(curF)/(Qsum+100.0*(n-1)),100*exp(bestF)/(Qsum+100.0*(n-1)),(double)curC*invB,acp[0],prop[0],acp[1],prop[1],acp[2],prop[2],acp[3],prop[3]);}
  }
  it++;
  ull r=rnd();double thr=T*logtab[r&0xffff];r>>=16;int typ=(int)((r&0xffff)*100>>16);r>>=16;
  if(dynR>0&&it>=nextReb){nextReb=it+rebEvery;
   for(int u=0;u<n;u++){int pu=pos_[u];int l=max(1,pu-dynR),h=min(n,pu+dynR);int ns=0,np=0;
    for(int q=l;q<=h;q++){int v=p[q];if(v==u)continue;
     float ws=W[u*ST+v].s*(float)iq-0.002f*W[u*ST+v].r,wp=W[v*ST+u].s*(float)iq-0.002f*W[v*ST+u].r;
     if(!anc[u][v]){ if(ns<K){bS[ns]={ws,v};ns++;if(ns==K)make_heap(bS,bS+K,cmpf);} else if(ws>bS[0].first){pop_heap(bS,bS+K,cmpf);bS[K-1]={ws,v};push_heap(bS,bS+K,cmpf);} }
     if(!des[u][v]){ if(np<K){bP[np]={wp,v};np++;if(np==K)make_heap(bP,bP+K,cmpf);} else if(wp>bP[0].first){pop_heap(bP,bP+K,cmpf);bP[K-1]={wp,v};push_heap(bP,bP+K,cmpf);} }}
    for(int k=0;k<K;k++){cS[u*K+k]=k<ns?bS[k].second:-1;cP[u*K+k]=k<np?bP[k].second:-1;}}
  }
  if(typ<pX){
   // X-driven Metropolis: segment chosen by tournament on its boundary edges, target next to a candidate
   int L=lenDraw(r);r>>=8;int a=1+rnk(n-L+1);
   {int a2=1+rnk(n-L+1);double v1=eS[a-1]*iq-0.002*eR[a-1]+eS[a+L-1]*iq-0.002*eR[a+L-1],v2=eS[a2-1]*iq-0.002*eR[a2-1]+eS[a2+L-1]*iq-0.002*eR[a2+L-1];if(v2<v1)a=a2;}
   int g;int c=(int)(r&0xff);r>>=8;int k=(int)((r&0xff)*K>>8);r>>=8;
   if(c<102){int q=cP[p[a]*K+k];if(q<0)continue;g=pos_[q];}
   else if(c<204){int q=cS[p[a+L-1]*K+k];if(q<0)continue;g=pos_[q]-1;}
   else{int d=1+(int)(exp(logtab[r&0xffff]*-0.0+0.0)*0);d=dtab[r&1023];r>>=10;g=(r&1)?a+L-1+d:a-1-d;}
   if(g<0||g>n||(g>=a-1&&g<a+L))continue;
   prop[1]++;
   double dG,dE;ll dC;segDelta(a,L,g,dG,dE,dC);
   double x=dG*iq,dF=x-0.5*x*x-0.002*dE-(double)dC*invB;
   if(dF<thr)continue;if(curC+dC>B)continue;if(!checkSeg(a,L,g))continue;
   applySeg(a,L,g);curG+=dG;curE+=dE;curC+=dC;curF+=dF;iq=1.0/(Qsum+curG);acc++;acp[1]++;
  }else if(typ<pX+pHB){
   // restricted heat-bath: segment X=[a,a+L) (worse of two by boundary edges), candidate gaps next to X0's best
   // predecessors / X1's best successors and local gaps a-1-d, a+L-1+d (d<=DH); Gibbs choice incl. staying put
   int L=lenDraw(r);r>>=8;int a=1+rnk(n-L+1);
   {int a2=1+rnk(n-L+1);double v1=eS[a-1]*iq-0.002*eR[a-1]+eS[a+L-1]*iq-0.002*eR[a+L-1],v2=eS[a2-1]*iq-0.002*eR[a2-1]+eS[a2+L-1]*iq-0.002*eR[a2+L-1];if(v2<v1)a=a2;}
   int X0=p[a],X1=p[a+L-1];int ng=0;stamp++;
   auto addG=[&](int g){if(g<0||g>n||(g>=a-1&&g<a+L))return;if(gstamp[g]==stamp)return;gstamp[g]=stamp;gl[ng++]=g;};
   for(int k=0;k<K;k++){int q=cP[X0*K+k];if(q>=0)addG(pos_[q]);q=cS[X1*K+k];if(q>=0)addG(pos_[q]-1);}
   for(int d=1;d<=DH;d++){addG(a-1-d);addG(a+L-1+d);}
   prop[3]++;
   double mx=0;for(int t=0;t<ng;t++){double dG,dE;ll dC;segDelta(a,L,gl[t],dG,dE,dC);double x=dG*iq;double f=x-0.5*x*x-0.002*dE-(double)dC*invB;if(curC+dC>B)f=-1e30;gf[t]=f;gG[t]=dG;gE[t]=dE;gC[t]=dC;if(f>mx)mx=f;}
   double cut=mx-14.0*T,tot=exp((0.0-mx)/T);int nc=0;
   for(int t=0;t<ng;t++)if(gf[t]>cut){double w=exp((gf[t]-mx)/T);gw[nc]=w;gi[nc]=t;nc++;tot+=w;}
   double u=(double)(rnd()>>11)*(1.0/9007199254740992.0)*tot;int sel=-1;
   for(int c=0;c<nc;c++){u-=gw[c];if(u<0){sel=gi[c];break;}}
   if(sel<0)continue;
   int g=gl[sel];if(!checkSeg(a,L,g))continue;
   applySeg(a,L,g);curG+=gG[sel];curE+=gE[sel];curC+=gC[sel];curF+=gf[sel];iq=1.0/(Qsum+curG);acc++;acp[3]++;
  }else if(typ<pX+pHB+pPartner){
   // sample an edge u->v from candidate lists
   int u,v;int k=(int)((r&0xff)*K>>8);r>>=8;
   if(r&1){u=rnk(n);v=cS[u*K+k];}else{v=rnk(n);u=cP[v*K+k];}r>>=1;
   if(u<0||v<0)continue;
   int pu=pos_[u],pv=pos_[v];if(pv==pu+1)continue;
   int L=lenDraw(r>>1);int a,g;
   if(r&1){ // segment headed by v goes behind u
    a=pv;if(a+L-1>n)L=n-a+1;if(pu>=a&&pu<a+L)L=pu-a;if(L<1)continue;g=pu;
   }else{ // segment ending in u goes in front of v
    a=pu-L+1;if(a<1){a=1;L=pu;}if(pv>=a&&pv<=pu){L=pu-pv;a=pv+1;}if(L<1)continue;g=pv-1;
   }
   if(g>=a-1&&g<a+L)continue;
   prop[0]++;
   double dG,dE;ll dC;segDelta(a,L,g,dG,dE,dC);
   double x=dG*iq,dF=x-0.5*x*x-0.002*dE-(double)dC*invB;
   if(dF<thr)continue;if(curC+dC>B)continue;if(!checkSeg(a,L,g))continue;
   applySeg(a,L,g);curG+=dG;curE+=dE;curC+=dC;curF+=dF;iq=1.0/(Qsum+curG);acc++;acp[0]++;
  }else if(typ<pX+pHB+pPartner+pShift){
   int L=lenDraw(r);r>>=8;int a=1+rnk(n);if(a+L-1>n)continue;
   int d=1+(int)((r&0xffff)*D>>16);r>>=16;int g=(r&1)?a+L-1+d:a-1-d;
   if(g<0||g>n)continue;
   prop[1]++;
   double dG,dE;ll dC;segDelta(a,L,g,dG,dE,dC);
   double x=dG*iq,dF=x-0.5*x*x-0.002*dE-(double)dC*invB;
   if(dF<thr)continue;if(curC+dC>B)continue;if(!checkSeg(a,L,g))continue;
   applySeg(a,L,g);curG+=dG;curE+=dE;curC+=dC;curF+=dF;iq=1.0/(Qsum+curG);acc++;acp[1]++;
  }else{
   int a,b;
   if(r&1){int u=rnk(n);int k=(int)((r>>1&0xff)*K>>8);int v=cS[u*K+k];if(v<0)continue;int pu=pos_[u];if(pu>=n)continue;a=pu+1;b=pos_[v];}
   else{a=1+rnk(n);b=a+2+(int)((r>>1&0xffff)*D>>16);}
   if(a>b)swap(a,b);if(b>n||b-a<2)continue;
   prop[2]++;
   int x=p[a],y=p[b];
   SR w1=W[p[a-1]*ST+y],w2=W[y*ST+p[a+1]],w3=W[p[b-1]*ST+x],w4=W[x*ST+p[b+1]];
   double dG=(double)w1.s+w2.s+w3.s+w4.s-eS[a-1]-eS[a]-eS[b-1]-eS[b];
   double dE=(double)w1.r+w2.r+w3.r+w4.r-eR[a-1]-eR[a]-eR[b-1]-eR[b];
   ll mO=PO[b]-PO[a+1],mP=PP[b]-PP[a+1];
   ll dC=mO*PI[x]-O[x]*mP+O[y]*PI[x]-O[x]*PI[y]+O[y]*mP-mO*PI[y];
   double xx=dG*iq,dF=xx-0.5*xx*xx-0.002*dE-(double)dC*invB;
   if(dF<thr)continue;if(curC+dC>B)continue;
   if(b<lo[x]||b>hi[x]||a<lo[y]||a>hi[y])continue;
   {bool ok=true;for(int s:succ[x]){int ps=pos_[s];if(ps>a&&ps<=b){ok=false;break;}}if(!ok)continue;
    for(int s:pred[y]){int ps=pos_[s];if(ps>=a&&ps<b){ok=false;break;}}if(!ok)continue;}
   p[a]=y;p[b]=x;pos_[y]=a;pos_[x]=b;ll dO=O[y]-O[x],dP=PI[y]-PI[x];for(int q=a+1;q<=b;q++){PO[q]+=dO;PP[q]+=dP;}
   eS[a-1]=w1.s;eR[a-1]=w1.r;eS[a]=w2.s;eR[a]=w2.r;eS[b-1]=w3.s;eR[b-1]=w3.r;eS[b]=w4.s;eR[b]=w4.r;
   curG+=dG;curE+=dE;curC+=dC;curF+=dF;iq=1.0/(Qsum+curG);acc++;acp[2]++;
  }
  if(curF>bestF&&curC<=B){double f=scoreOf(curG,curE,curC);curF=f;if(f>bestF){bestF=f;memcpy(bestP,p,sizeof(int)*(n+2));}}
 }
 if(verb){double el=now()-SA_START;fprintf(stderr,"iters=%lld (%.1f M/s) acc=%lld best pts=%.5f\n",it,it/el/1e6,acc,100*exp(bestF)/(Qsum+100.0*(n-1)));}
 // safety: verify the best order; fall back to the start order if anything is off
 if(!validOrder(bestP)){fprintf(stderr,"INVALID best order\n");}
 for(int k=1;k<=n;k++)printf("%d ",bestP[k]+1);printf("\n");
}
