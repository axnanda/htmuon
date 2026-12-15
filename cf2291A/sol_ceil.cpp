// sol_ceil: plain "textbook" simulated annealing for CF 2291A, written for raw speed.
// Moves (Metropolis, O(1) delta from prefix sums + a flat linearized edge-value matrix):
//   pair swap (any distance), single-agent insertion, or-opt of a 2..3 segment.
// Feasibility (windows of every moved/shifted agent, precedence, budget) is checked only after the Metropolis test
// accepts, so rejected proposals cost a handful of loads. Apply is O(distance). Geometric cooling T0 -> T1.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef unsigned long long ull;
static const int MAXN=502,ST=512;
static int n; static ll L0,B; static ll Ov[MAXN+1],PIv[MAXN+1],POUTv[MAXN+1]; static double Qsum;
static float Sm[MAXN*ST],Rm[MAXN*ST],V[MAXN*ST];
static int lo[MAXN+1],hi[MAXN+1]; static vector<int> succ[MAXN],pred[MAXN]; static bitset<MAXN> reach[MAXN],anc[MAXN];
static int p[MAXN+3],pos[MAXN+1],bestP[MAXN+3]; static ll PO[MAXN+4],PP[MAXN+4];
static double G,E; static ll C;
static ull rs=0x9E3779B97F4A7C15ULL;
static inline ull rnd(){rs^=rs<<7;rs^=rs>>9;return rs;}
static inline unsigned rnk(unsigned m){return (unsigned)(((rnd()&0xffffffffULL)*m)>>32);}
static long long LC[10],LA[10];
#define LONGC(d) do{int _d=(d);int _q=(int)(el*10);if(_q>9)_q=9;if(_q<0)_q=0;LA[_q]++;if(_d>30)LC[_q]++;}while(0)
static float logtab[4096];static const int KM=16;static uint16_t predL[MAXN*KM],succL[MAXN*KM];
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
static char*ibuf;static size_t ilen,ipos;
static inline void skipws(){while(ipos<ilen&&(unsigned char)ibuf[ipos]<=' ')ipos++;}
static ll readInt(){skipws();ll v=0;while(ipos<ilen&&ibuf[ipos]>='0'&&ibuf[ipos]<='9')v=v*10+(ibuf[ipos++]-'0');return v;}
static double readReal(){skipws();ll v=0;while(ipos<ilen&&ibuf[ipos]>='0'&&ibuf[ipos]<='9')v=v*10+(ibuf[ipos++]-'0');double r=(double)v;
 if(ipos<ilen&&ibuf[ipos]=='.'){ipos++;double f=0.1;while(ipos<ilen&&ibuf[ipos]>='0'&&ibuf[ipos]<='9'){r+=f*(ibuf[ipos++]-'0');f*=0.1;}}return r;}
static void rebuild(){ // from p[1..n]
 p[0]=p[n+1]=n;PO[1]=PP[1]=0;C=0;G=E=0;ll T=L0;
 for(int x=1;x<=n;x++){int a=p[x];pos[a]=x;PO[x+1]=PO[x]+Ov[a];PP[x+1]=PP[x]+PIv[a];C+=PIv[a]*T+POUTv[a]*Ov[a];T+=Ov[a];}
 for(int x=0;x<=n;x++){G+=Sm[p[x]*ST+p[x+1]];E+=Rm[p[x]*ST+p[x+1]];}
}
static void buildV(double invQG){for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)V[i*ST+j]=(float)(Sm[i*ST+j]*invQG-0.002*Rm[i*ST+j]);}
static bool feasibleOrder(const int*o){static int loc[MAXN];for(int i=0;i<n;i++)loc[i]=0;
 for(int k=1;k<=n;k++){int u=o[k];if(u<0||u>=n||loc[u]||k<lo[u]||k>hi[u])return false;for(int v:pred[u])if(!loc[v])return false;loc[u]=k;}return true;}
static ll costOf(const int*o){ll T=L0,c=0;for(int k=1;k<=n;k++){int u=o[k];c+=PIv[u]*T+POUTv[u]*Ov[u];T+=Ov[u];}return c;}
int main(){
 double T_START=now();double TL=4.6;if(getenv("TL"))TL=atof(getenv("TL"));
 auto par=[](const char*k,double v){return getenv(k)?atof(getenv(k)):v;};
 bool verbose=getenv("VERB")!=nullptr;if(getenv("SEED")){rs^=(ull)atoll(getenv("SEED"))*0x2545F4914F6CDD1DULL;for(int i=0;i<10;i++)rnd();}
 {size_t cap=1<<22;ibuf=(char*)malloc(cap);ilen=0;while(true){size_t g=fread(ibuf+ilen,1,cap-ilen,stdin);ilen+=g;if(ilen<cap)break;cap*=2;ibuf=(char*)realloc(ibuf,cap);}}
 n=(int)readInt();L0=readInt();B=readInt();Qsum=0;
 for(int i=0;i<n;i++){Qsum+=readReal();Ov[i]=readInt();PIv[i]=readInt();POUTv[i]=readInt();}
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)Sm[i*ST+j]=(float)readReal();
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)Rm[i*ST+j]=(float)readReal();
 int m=(int)readInt();vector<vector<int>>rs0(n),rp0(n);
 for(int e=0;e<m;e++){int u=(int)readInt()-1,v=(int)readInt()-1;rs0[u].push_back(v);rp0[v].push_back(u);}
 for(int i=0;i<n;i++){lo[i]=(int)readInt();hi[i]=(int)readInt();}
 if(n==1){printf("1\n");return 0;}
 Ov[n]=PIv[n]=POUTv[n]=0;
 vector<int>topo;{vector<int>deg(n);for(int i=0;i<n;i++)deg[i]=rp0[i].size();for(int i=0;i<n;i++)if(!deg[i])topo.push_back(i);
  for(size_t h=0;h<topo.size();h++)for(int v:rs0[topo[h]])if(--deg[v]==0)topo.push_back(v);}
 for(int t=n-1;t>=0;t--){int u=topo[t];for(int v:rs0[u]){reach[u]|=reach[v];reach[u][v]=1;}}
 for(int t=0;t<n;t++){int v=topo[t];for(int u:rp0[v]){anc[v]|=anc[u];anc[v][u]=1;}}
 for(int u=0;u<n;u++){bitset<MAXN>ds;for(int v:rs0[u])ds[v]=1;for(int v:rs0[u])if(!(ds&anc[v]).any()){succ[u].push_back(v);pred[v].push_back(u);}}
 for(int t=0;t<n;t++){int v=topo[t];lo[v]=max(lo[v],(int)anc[v].count()+1);for(int u:rp0[v])lo[v]=max(lo[v],lo[u]+1);}
 for(int t=n-1;t>=0;t--){int u=topo[t];hi[u]=min(hi[u],n-(int)reach[u].count());for(int v:rs0[u])hi[u]=min(hi[u],hi[v]-1);}
 lo[n]=0;hi[n]=n+1;
 // start: earliest-deadline-first respecting precedence, Smith tie-break (as sol_g4)
 {vector<int>deg(n);vector<char>done(n,0);for(int i=0;i<n;i++)deg[i]=pred[i].size();
  for(int k=1;k<=n;k++){int best=-1;
   for(int i=0;i<n;i++)if(!done[i]&&deg[i]==0&&lo[i]<=k){if(best<0){best=i;continue;}if(hi[i]!=hi[best]){if(hi[i]<hi[best])best=i;continue;}if(Ov[i]*PIv[best]<Ov[best]*PIv[i])best=i;}
   if(best<0){for(int i=0;i<n;i++)if(!done[i]&&deg[i]==0){if(best<0||hi[i]<hi[best])best=i;}}
   done[best]=1;p[k]=best;for(int v:succ[best])deg[v]--;}}
 {static int sm[MAXN+3];for(int k=1;k<=n;k++)sm[k]=p[k];sm[0]=sm[n+1]=n;stable_sort(sm+1,sm+n+1,[](int i,int j){return Ov[i]*PIv[j]<Ov[j]*PIv[i];});
  if(feasibleOrder(sm)&&costOf(sm)<costOf(p)&&costOf(p)>B)memcpy(p,sm,sizeof(int)*(n+2));}
 for(int j=0;j<=n;j++){Sm[n*ST+j]=Rm[n*ST+j]=0;Sm[j*ST+n]=Rm[j*ST+n]=0;}
 rebuild();
 for(int i=0;i<4096;i++)logtab[i]=(float)log((i+0.5)/4096.0);
 // temperature base (spread of edge values), as in sol_g4
 double base;{double sS=0,sR=0;int cnt=0;for(int t=0;t<4000;t++){int a=rnk(n),b=rnk(n);if(a==b)continue;sS+=Sm[a*ST+b];sR+=Rm[a*ST+b];cnt++;}
  double mS=sS/cnt,mR=sR/cnt,vS=0,vR=0,qS=0,qR=0;for(int t=0;t<4000;t++){int a=rnk(n),b=rnk(n);if(a==b)continue;double x=Sm[a*ST+b]-mS,y=Rm[a*ST+b]-mR;vS+=fabs(x);vR+=fabs(y);qS+=x*x;qR+=y*y;}
  vS/=cnt;vR/=cnt;qS=.75*sqrt(qS/cnt);qR=.75*sqrt(qR/cnt);vS=max(vS,qS);vR=max(vR,qR);
  double ub=0;for(int i=0;i<n;i++){float mx=0;for(int j=0;j<n;j++)mx=max(mx,Sm[i*ST+j]);ub+=mx;}double den=max(Qsum+G,.5*(Qsum+ub));base=vS/(den+1e-9)+0.002*vR;if(base<1e-7)base=1e-7;}
 const double T0=base*par("T0M",3),T1=base*par("T1M",0.05);
 const int pSw=(int)par("PSW",35),pIn=(int)par("PIN",45);const int Dsh=(int)par("DSH",12),pFar=(int)par("PFAR",30);
 const int pCand=(int)par("PCAND",80),KC=max(1,min(KM,(int)par("KC",16))),pCandS=(int)par("PCANDS",50),pCandO=(int)par("PCANDO",50);
 {vector<int>idx(n);const int kk=min(KM,n-1);for(int a=0;a<n;a++){ // candidate lists: best predecessors / successors of a by edge value
   for(int b=0;b<n;b++)idx[b]=b;partial_sort(idx.begin(),idx.begin()+kk,idx.end(),[&](int x,int y){double vx=x==a?-1e9:Sm[x*ST+a]*(1.0/(Qsum+G))-0.002*Rm[x*ST+a],vy=y==a?-1e9:Sm[y*ST+a]*(1.0/(Qsum+G))-0.002*Rm[y*ST+a];return vx>vy;});
   for(int k=0;k<KM;k++)predL[a*KM+k]=idx[k%kk];
   for(int b=0;b<n;b++)idx[b]=b;partial_sort(idx.begin(),idx.begin()+kk,idx.end(),[&](int x,int y){double vx=x==a?-1e9:Sm[a*ST+x]*(1.0/(Qsum+G))-0.002*Rm[a*ST+x],vy=y==a?-1e9:Sm[a*ST+y]*(1.0/(Qsum+G))-0.002*Rm[a*ST+y];return vx>vy;});
   for(int k=0;k<KM;k++)succL[a*KM+k]=idx[k%kk];}}
 const double invB=1.0/(double)B;double invQG=1.0/(Qsum+G),Glin=G;buildV(invQG);
 double bestF=-1e300;bool haveBest=false;
 auto Fnow=[&](){return log(Qsum+G+1e-9)-(double)C*invB-0.002*E;};
 if(C<=B){bestF=Fnow();memcpy(bestP,p,sizeof(int)*(n+2));haveBest=true;}
 const double SA0=now(),DUR=max(0.01,TL-(SA0-T_START));
 const double elStop=par("ELSTOP",1.0);const bool fluidOut=getenv("FLUIDOUT")!=nullptr;
 double T=T0,el=0;int blk=0,btyp=0,bsub=0,bdir=0,bL=2;const uint16_t*bList=predL;const int thS=pSw*65536/100,thI=(pSw+pIn)*65536/100;ll it=0,acc=0,longAcc=0,longAccF=0,prop=0,passM=0;double tFluid=0;bool phase0=C>B;
 while(true){
  if((it&1023)==0){double t=now();el=(t-SA0)/DUR;if(el>=1.0)break;T=T0*pow(T1/T0,el*elStop);
   if(el<0.6)tFluid=t-SA0;
   if(fabs(G-Glin)>0.01*(Qsum+Glin)){Glin=G;invQG=1.0/(Qsum+G);buildV(invQG);}
   if(phase0&&C<=B)phase0=false;}
  it++;
  if(--blk<0){blk=31;ull rb=rnd();int t=(int)(rb&0xffff);btyp=t<thS?0:(t<thI?1:2);int pc=btyp==0?pCandS:(btyp==1?pCand:pCandO);
   bsub=((int)(rb>>16&127)<pc*128/100)?0:(((int)(rb>>23&127)<pFar*128/100)?1:2);bdir=(int)(rb>>30&1);bL=2+(int)(rb>>31&1);bList=bdir?predL:succL;}
  const ull r=rnd();const double thr=T*logtab[r&4095];
  const unsigned r1=(unsigned)(r>>12)&0xfffffu,r2=(unsigned)(r>>32)&0xfffffu,r3=(unsigned)(r>>52)&0xfffu;
  if(btyp==0){ // pair swap
   int i=1+(int)((r1*(unsigned)n)>>20),j;
   if(bsub==0){int pb=pos[bList[p[i]*KM+((r3*(unsigned)KC)>>12)]];j=bdir?pb+1:pb-1;if(j<1||j>n||j==i)continue;}
   else if(bsub==1){j=1+(int)((r2*(unsigned)n)>>20);if(j==i)continue;}
   else{j=i+1+(int)((r2*(unsigned)Dsh)>>20);if(j>n)continue;}
   {int l_=min(i,j),h_=max(i,j);i=l_;j=h_;}int d=j-i;
   int a=p[i],b=p[j],pa=p[i-1],nb=p[j+1];double dV;
   if(d==1)dV=(double)V[pa*ST+b]+V[b*ST+a]+V[a*ST+nb]-V[pa*ST+a]-V[a*ST+b]-V[b*ST+nb];
   else{int na=p[i+1],pb=p[j-1];dV=(double)V[pa*ST+b]+V[b*ST+na]+V[pb*ST+a]+V[a*ST+nb]-V[pa*ST+a]-V[a*ST+na]-V[pb*ST+b]-V[b*ST+nb];}
   ll SO=PO[j]-PO[i+1],SP=PP[j]-PP[i+1];
   ll dC=(PIv[a]*SO-Ov[a]*SP)+(Ov[b]*SP-PIv[b]*SO)+(Ov[b]*PIv[a]-Ov[a]*PIv[b]);
   double dF=(phase0?0.0:dV)-(double)dC*invB;prop++;
   if(phase0?dC>=0:dF<thr)continue;
   passM++;
   if(j<lo[a]||j>hi[a]||i<lo[b]||i>hi[b]||reach[a][b])continue;
   {bool ok=true;for(int s:succ[a])if(pos[s]<=j){ok=false;break;}if(!ok)continue;for(int q:pred[b])if(pos[q]>=i){ok=false;break;}if(!ok)continue;}
   if(!phase0&&C+dC>B)continue;
   double dG,dE;
   if(d==1){dG=(double)Sm[pa*ST+b]+Sm[b*ST+a]+Sm[a*ST+nb]-Sm[pa*ST+a]-Sm[a*ST+b]-Sm[b*ST+nb];dE=(double)Rm[pa*ST+b]+Rm[b*ST+a]+Rm[a*ST+nb]-Rm[pa*ST+a]-Rm[a*ST+b]-Rm[b*ST+nb];}
   else{int na=p[i+1],pb=p[j-1];dG=(double)Sm[pa*ST+b]+Sm[b*ST+na]+Sm[pb*ST+a]+Sm[a*ST+nb]-Sm[pa*ST+a]-Sm[a*ST+na]-Sm[pb*ST+b]-Sm[b*ST+nb];
    dE=(double)Rm[pa*ST+b]+Rm[b*ST+na]+Rm[pb*ST+a]+Rm[a*ST+nb]-Rm[pa*ST+a]-Rm[a*ST+na]-Rm[pb*ST+b]-Rm[b*ST+nb];}
   p[i]=b;p[j]=a;pos[b]=i;pos[a]=j;ll dO=Ov[b]-Ov[a],dP=PIv[b]-PIv[a];for(int k=i+1;k<=j;k++){PO[k]+=dO;PP[k]+=dP;}
   G+=dG;E+=dE;C+=dC;acc++;LONGC(d);
  }else if(btyp==1){ // single insertion
   int i=1+(int)((r1*(unsigned)n)>>20),j;
   if(bsub==0){int pb=pos[bList[p[i]*KM+((r3*(unsigned)KC)>>12)]];j=pb+(pb<i)-1+bdir;}
   else if(bsub==1)j=1+(int)((r2*(unsigned)n)>>20);
   else{int d=1+(int)((r2*(unsigned)Dsh)>>20);j=bdir?i+d:i-d;}
   if(j<1||j>n||j==i)continue;
   const int a=p[i],pa=p[i-1],na=p[i+1],sg=j>i;const int u1=p[j-1+sg],u2=p[j+sg];const int l_=sg?i+1:j,h_=sg?j+1:i;
   const ll SO=PO[h_]-PO[l_],SP=PP[h_]-PP[l_],t0=PIv[a]*SO-Ov[a]*SP,dC=sg?t0:-t0;
   const double dV=(double)V[pa*ST+na]-V[pa*ST+a]-V[a*ST+na]+V[u1*ST+a]+V[a*ST+u2]-V[u1*ST+u2];
   double dF=(phase0?0.0:dV)-(double)dC*invB;prop++;
   if(phase0?dC>=0:dF<thr)continue;
   passM++;
   if(j<lo[a]||j>hi[a])continue;
   bool ok=true;
   if(j>i){for(int x=i+1;x<=j;x++)if(lo[p[x]]>x-1){ok=false;break;}if(ok)for(int s:succ[a])if(pos[s]<=j){ok=false;break;}}
   else{for(int x=j;x<i;x++)if(hi[p[x]]<x+1){ok=false;break;}if(ok)for(int q:pred[a])if(pos[q]>=j){ok=false;break;}}
   if(!ok||(!phase0&&C+dC>B))continue;
   double dG=(double)Sm[pa*ST+na]-Sm[pa*ST+a]-Sm[a*ST+na]+Sm[u1*ST+a]+Sm[a*ST+u2]-Sm[u1*ST+u2];
   double dE=(double)Rm[pa*ST+na]-Rm[pa*ST+a]-Rm[a*ST+na]+Rm[u1*ST+a]+Rm[a*ST+u2]-Rm[u1*ST+u2];
   if(j>i){for(int x=i;x<j;x++){int v=p[x+1];p[x]=v;pos[v]=x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];}p[j]=a;pos[a]=j;PO[j+1]=PO[j]+Ov[a];PP[j+1]=PP[j]+PIv[a];}
   else{for(int x=i;x>j;x--){int v=p[x-1];p[x]=v;pos[v]=x;}p[j]=a;pos[a]=j;for(int x=j;x<=i;x++){PO[x+1]=PO[x]+Ov[p[x]];PP[x+1]=PP[x]+PIv[p[x]];}}
   G+=dG;E+=dE;C+=dC;acc++;LONGC(abs(j-i));
  }else{ // or-opt: segment [i,i+L) moved to after position j
   const int L=bL;if(n<L+2)continue;int i=1+(int)((r1*(unsigned)(n-L+1))>>20);int j;
   if(bsub==0){int k=(int)((r3*(unsigned)KC)>>12);j=bdir?pos[predL[p[i]*KM+k]]:pos[succL[p[i+L-1]*KM+k]]-1;}
   else if(bsub==1)j=(int)((r2*(unsigned)(n+1))>>20);
   else{int d=1+(int)((r2*(unsigned)Dsh)>>20);j=bdir?i+L-1+d:i-1-d;}
   if(j<0||j>n||(j>=i-1&&j<=i+L-1))continue;
   int s1=p[i],sL=p[i+L-1],pa=p[i-1],nx=p[i+L],u1=p[j],u2=p[j+1];
   double dV=(double)V[pa*ST+nx]-V[pa*ST+s1]-V[sL*ST+nx]+V[u1*ST+s1]+V[sL*ST+u2]-V[u1*ST+u2];
   const int sg=j>i,l_=sg?i+L:j+1,h_=sg?j+1:i;
   const ll SOs=PO[i+L]-PO[i],SPs=PP[i+L]-PP[i],SO=PO[h_]-PO[l_],SP=PP[h_]-PP[l_],t0=SPs*SO-SOs*SP,dC=sg?t0:-t0;
   double dF=(phase0?0.0:dV)-(double)dC*invB;prop++;
   if(phase0?dC>=0:dF<thr)continue;
   passM++;
   bool ok=true;
   if(j>i){int sh=j-(i+L-1);for(int t=0;t<L&&ok;t++){int u=p[i+t];if(i+t+sh>hi[u])ok=false;for(int s:succ[u])if(pos[s]>=i+L&&pos[s]<=j){ok=false;break;}}
    if(ok)for(int x=i+L;x<=j;x++)if(lo[p[x]]>x-L){ok=false;break;}}
   else{int sh=i-(j+1);for(int t=0;t<L&&ok;t++){int u=p[i+t];if(i+t-sh<lo[u])ok=false;for(int q:pred[u])if(pos[q]>j&&pos[q]<i){ok=false;break;}}
    if(ok)for(int x=j+1;x<i;x++)if(hi[p[x]]<x+L){ok=false;break;}}
   if(!ok||(!phase0&&C+dC>B))continue;
   double dG=(double)Sm[pa*ST+nx]-Sm[pa*ST+s1]-Sm[sL*ST+nx]+Sm[u1*ST+s1]+Sm[sL*ST+u2]-Sm[u1*ST+u2];
   double dE=(double)Rm[pa*ST+nx]-Rm[pa*ST+s1]-Rm[sL*ST+nx]+Rm[u1*ST+s1]+Rm[sL*ST+u2]-Rm[u1*ST+u2];
   int lo_,hi_;if(j>i){rotate(p+i,p+i+L,p+j+1);lo_=i;hi_=j;}else{rotate(p+j+1,p+i,p+i+L);lo_=j+1;hi_=i+L-1;}
   for(int x=lo_;x<=hi_;x++){int v=p[x];pos[v]=x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];}
   G+=dG;E+=dE;C+=dC;acc++;LONGC(abs(j-i));
  }
  if(!phase0&&C<=B&&el>0.3){double f=Fnow();if(f>bestF+1e-12){bestF=f;memcpy(bestP,p,sizeof(int)*(n+2));haveBest=true;}}
 }
 if(!phase0&&C<=B){double f=Fnow();if(f>bestF){bestF=f;memcpy(bestP,p,sizeof(int)*(n+2));haveBest=true;}}
 const int*out=(haveBest&&!(fluidOut&&!phase0&&C<=B))?bestP:p;
 if(verbose){double tt=now()-SA0;double g=0,e=0;for(int x=1;x<n;x++){g+=Sm[out[x]*ST+out[x+1]];e+=Rm[out[x]*ST+out[x+1]];}ll c=costOf(out);
  double U=Qsum+100.0*(n-1),pts=100*(Qsum+g)/U*exp(-(double)c/B)*exp(-0.002*e);bool ok=feasibleOrder(out)&&c<=B;
  fprintf(stderr,"n=%d prop=%lld (%.3g/s) iters=%lld (%.3g/s) passM=%lld acc=%lld longAcc=%lld fluid(el<0.6) longAcc=%lld (%.3g/s) pts=%.5f %s base=%.3g\n",
  n,prop,prop/tt,it,it/tt,passM,acc,longAcc,longAccF,longAccF/max(1e-9,tFluid),ok?pts:0.0,ok?"OK":"INVALID",base);
  fprintf(stderr,"LC dur=%.3f long:",DUR);for(int q=0;q<10;q++)fprintf(stderr," %lld",LC[q]);fprintf(stderr," acc:");for(int q=0;q<10;q++)fprintf(stderr," %lld",LA[q]);fprintf(stderr,"\n");}
 string s;for(int x=1;x<=n;x++){s+=to_string(out[x]+1);s+=x==n?'\n':' ';}fwrite(s.data(),1,s.size(),stdout);
 return 0;
}
