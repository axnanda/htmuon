// sa2 research solver: plain simulated annealing on the permutation with O(1) deltas.
// Written from the statement only (PROBLEM.md + local_scorer.cpp).
// Moves: block transposition [i,j)[j,k) -> [j,k)[i,j) (insert / or-opt / adjacent swap), single swap at distance.
// Objective (maximise): ln(Q+G) - Cost/B - 0.002 E, linearised in G with w = 1/(Q+G) refreshed on the fly.
// Cost = const + sum_{x before y} O_x pin_y; with prefix sums PO, PP over positions every move delta is O(1).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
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
static inline ull rng(){rs^=rs<<7;rs^=rs>>9;return rs;}
static inline uint32_t rndN(uint32_t n){return (uint32_t)(((rng()>>32)*(ull)n)>>32);}

static vector<char> inb; static size_t ip=0;
static inline void sk(){while(ip<inb.size()&&(unsigned char)inb[ip]<=' ')ip++;}
static ll rdI(){sk();ll v=0;while(ip<inb.size()&&inb[ip]>='0'&&inb[ip]<='9'){v=v*10+(inb[ip]-'0');ip++;}return v;}
static double rdR(){sk();ll a=0;while(ip<inb.size()&&inb[ip]>='0'&&inb[ip]<='9'){a=a*10+(inb[ip]-'0');ip++;}
  double v=(double)a;if(ip<inb.size()&&inb[ip]=='.'){ip++;ll f=0,d=1;while(ip<inb.size()&&inb[ip]>='0'&&inb[ip]<='9'){f=f*10+(inb[ip]-'0');d*=10;ip++;}v+=(double)f/d;}return v;}

static int N; static ll L0,B;
static vector<double> Qv,S,R; static vector<ll> O,Pin,Pout;
static vector<int> lo,hi; // 0-indexed allowed positions
static vector<int> sOff,sAdj,pOff,pAdj;
static double Qsum;

static double envd(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}

// exact evaluation
static void evalPerm(const vector<int>&p,ll&cost,double&G,double&E){
  ll T=L0;cost=0;G=0;E=0;
  for(int k=0;k<N;k++){int a=p[k];cost+=Pin[a]*T+Pout[a]*O[a];T+=O[a];if(k+1<N){G+=S[a*N+p[k+1]];E+=R[a*N+p[k+1]];}}
}
static bool validPerm(const vector<int>&p){
  vector<int> ps(N,-1);for(int k=0;k<N;k++){if(p[k]<0||p[k]>=N||ps[p[k]]>=0)return false;ps[p[k]]=k;}
  for(int a=0;a<N;a++){if(ps[a]<lo[a]||ps[a]>hi[a])return false;for(int e=sOff[a];e<sOff[a+1];e++)if(ps[sAdj[e]]<=ps[a])return false;}
  ll c;double g,e;evalPerm(p,c,g,e);return c<=B;
}
static double score(ll cost,double G,double E){
  double U=Qsum+100.0*(N-1);double q=U==0?1:(Qsum+G)/U;return 100*q*exp(-(double)cost/B)*exp(-0.002*E);
}

// EDF feasibility from a partial state: placed[] marks scheduled agents, slots [s,N) remain.
static vector<int> rel,dl,indeg0;
static bool edfFeasible(int s,const vector<char>&placed,vector<int>*outOrder){
  vector<int> deg(N,0);
  for(int v=0;v<N;v++)if(!placed[v]){for(int e=pOff[v];e<pOff[v+1];e++)if(!placed[pAdj[e]])deg[v]++;}
  priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> rq,aq; // (rel,v) waiting release, (dl,v) ready
  for(int v=0;v<N;v++)if(!placed[v]&&deg[v]==0)rq.push({rel[v],v});
  for(int t=s;t<N;t++){
    while(!rq.empty()&&rq.top().first<=t){int v=rq.top().second;rq.pop();aq.push({dl[v],v});}
    if(aq.empty())return false;
    int v=aq.top().second;aq.pop();if(dl[v]<t)return false;
    if(outOrder)outOrder->push_back(v);
    for(int e=sOff[v];e<sOff[v+1];e++){int w=sAdj[e];if(--deg[w]==0)rq.push({rel[w],w});}
  }
  return true;
}

int main(){
  {char tmp[1<<16];size_t r;while((r=fread(tmp,1,sizeof tmp,stdin))>0)inb.insert(inb.end(),tmp,tmp+r);}
  N=(int)rdI();L0=rdI();B=rdI();
  Qv.resize(N);O.resize(N);Pin.resize(N);Pout.resize(N);
  for(int i=0;i<N;i++){Qv[i]=rdR();O[i]=rdI();Pin[i]=rdI();Pout[i]=rdI();}
  S.resize((size_t)N*N);R.resize((size_t)N*N);
  for(size_t i=0;i<(size_t)N*N;i++)S[i]=rdR();
  for(size_t i=0;i<(size_t)N*N;i++)R[i]=rdR();
  int M=(int)rdI();vector<pair<int,int>> ed(M);for(auto&e:ed){e.first=(int)rdI()-1;e.second=(int)rdI()-1;}
  lo.resize(N);hi.resize(N);for(int i=0;i<N;i++){lo[i]=(int)rdI()-1;hi[i]=(int)rdI()-1;}
  Qsum=0;for(double q:Qv)Qsum+=q;
  if(N==1){printf("1\n");return 0;}
  double TL=envd("TL",4.6);
  if(getenv("SEED")){rs^=(ull)atoll(getenv("SEED"))*0x2545F4914F6CDD1DULL;for(int i=0;i<20;i++)rng();}
  bool verb=getenv("VERB")!=nullptr;
  // CSR adjacency
  sOff.assign(N+1,0);pOff.assign(N+1,0);
  for(auto&e:ed){sOff[e.first+1]++;pOff[e.second+1]++;}
  for(int i=0;i<N;i++){sOff[i+1]+=sOff[i];pOff[i+1]+=pOff[i];}
  sAdj.resize(M);pAdj.resize(M);{vector<int> a(sOff.begin(),sOff.end()-1),b(pOff.begin(),pOff.end()-1);for(auto&e:ed){sAdj[a[e.first]++]=e.second;pAdj[b[e.second]++]=e.first;}}
  // topological order, adjusted release / deadline
  vector<int> topo;{vector<int> d(N);for(int v=0;v<N;v++)d[v]=pOff[v+1]-pOff[v];for(int v=0;v<N;v++)if(!d[v])topo.push_back(v);
    for(size_t h=0;h<topo.size();h++){int u=topo[h];for(int e=sOff[u];e<sOff[u+1];e++)if(--d[sAdj[e]]==0)topo.push_back(sAdj[e]);}}
  rel=lo;dl=hi;
  for(int u:topo)for(int e=sOff[u];e<sOff[u+1];e++)rel[sAdj[e]]=max(rel[sAdj[e]],rel[u]+1);
  for(int h=N-1;h>=0;h--){int u=topo[h];for(int e=sOff[u];e<sOff[u+1];e++)dl[u]=min(dl[u],dl[sAdj[e]]-1);}
  // construction: Smith-priority list scheduling guarded by EDF feasibility of the rest
  vector<int> perm;perm.reserve(N);
  {
    vector<char> placed(N,0);vector<int> deg(N);for(int v=0;v<N;v++)deg[v]=pOff[v+1]-pOff[v];
    auto smithLess=[&](int a,int b){return (__int128)O[a]*Pin[b]<(__int128)O[b]*Pin[a];};
    for(int s=0;s<N;s++){
      vector<int> av;for(int v=0;v<N;v++)if(!placed[v]&&deg[v]==0&&rel[v]<=s)av.push_back(v);
      sort(av.begin(),av.end(),smithLess);
      int pick=-1;int tries=0;
      for(int c:av){if(tries++>=4)break;placed[c]=1;for(int e=sOff[c];e<sOff[c+1];e++)deg[sAdj[e]]--;
        bool ok=edfFeasible(s+1,placed,nullptr);placed[c]=0;for(int e=sOff[c];e<sOff[c+1];e++)deg[sAdj[e]]++;
        if(ok){pick=c;break;}}
      if(pick<0){int best=-1;for(int c:av)if(best<0||dl[c]<dl[best])best=c;pick=best;}
      if(pick<0){ // should not happen; fall back to plain EDF of everything
        perm.clear();vector<char> z(N,0);edfFeasible(0,z,&perm);break;}
      placed[pick]=1;perm.push_back(pick);for(int e=sOff[pick];e<sOff[pick+1];e++)deg[sAdj[e]]--;
    }
  }
  if(getenv("INIT")){FILE*f=fopen(getenv("INIT"),"r");vector<int> q;int x;while(fscanf(f,"%d",&x)==1)q.push_back(x-1);fclose(f);if((int)q.size()==N)perm=q;}
  // ---------------- SA state ----------------
  const int NN=N+1;
  vector<float> Wv((size_t)NN*NN,0.f);float*W=Wv.data();
  vector<int> pos(N);vector<ll> PO(N+1),PP(N+1);
  for(int k=0;k<N;k++)pos[perm[k]]=k;
  auto rebuildPrefix=[&](){PO[0]=PP[0]=0;for(int k=0;k<N;k++){PO[k+1]=PO[k]+O[perm[k]];PP[k+1]=PP[k]+Pin[perm[k]];}};
  rebuildPrefix();
  ll cost;double G,E;evalPerm(perm,cost,G,E);
  double invB=1.0/(double)B;
  double wS=1.0/max(Qsum+G,1.0);double wRef=Qsum+G;
  auto buildW=[&](){for(int a=0;a<N;a++){float*row=W+(size_t)a*NN;const double*sr=&S[(size_t)a*N];const double*rr=&R[(size_t)a*N];
      for(int b=0;b<N;b++)row[b]=(float)(wS*sr[b]-0.002*rr[b]);row[N]=0.f;}
    for(int b=0;b<=N;b++)W[(size_t)N*NN+b]=0.f;};
  buildW();
  if(verb)fprintf(stderr,"init cost/B=%.4f G/edge=%.2f E/edge=%.3f score=%.4f valid=%d\n",(double)cost/B,G/(N-1),E/(N-1),score(cost,G,E),(int)validPerm(perm));
  // budget repair: cost-only descent if over budget
  if(cost>B){
    // simple: transposition moves accepting cost decrease, respecting windows/precedence
    double tr=now()+0.25*TL;ll it=0;
    while(cost>B&&now()<tr){
      for(int rep=0;rep<100000&&cost>B;rep++){
        it++;int a=1+rndN(4),d=1+rndN(min(N-1,60));int span=a+d;if(span>N)continue;
        int i=rndN(N-span+1);bool left=rng()>>63;int j=i+(left?a:d),k=i+span;
        ll SOA=PO[j]-PO[i],SPA=PP[j]-PP[i],SOX=PO[k]-PO[j],SPX=PP[k]-PP[j];ll dC=SOX*SPA-SOA*SPX;if(dC>=0)continue;
        bool ok=true;int sh=k-j,sl=j-i;
        for(int x=i;x<j&&ok;x++)if(x+sh>hi[perm[x]])ok=false;
        for(int x=j;x<k&&ok;x++)if(x-sl<lo[perm[x]])ok=false;
        if(!ok)continue;
        for(int x=i;x<j&&ok;x++){int u=perm[x];for(int e=sOff[u];e<sOff[u+1];e++){int p=pos[sAdj[e]];if(p>=j&&p<k){ok=false;break;}}}
        if(!ok)continue;
        rotate(perm.begin()+i,perm.begin()+j,perm.begin()+k);for(int x=i;x<k;x++)pos[perm[x]]=x;
        for(int x=i+1;x<k;x++){PO[x]=PO[x-1]+O[perm[x-1]];PP[x]=PP[x-1]+Pin[perm[x-1]];}
        cost+=dC;
      }
    }
    evalPerm(perm,cost,G,E);
    if(verb)fprintf(stderr,"repair cost/B=%.6f\n",(double)cost/B);
  }
  vector<int> best=perm;double bestF=log(max(Qsum+G,1e-300))-(double)cost/B-0.002*E;bool bestValid=cost<=B;
  // ---------------- annealing ----------------
  double T0s=envd("T0",30),T1s=envd("T1",4); // in S-units (one point of S on one edge)
  int D=(int)envd("D",40);D=max(1,min(D,N-1));
  int maxA=(int)envd("MAXA",6);maxA=max(1,min(maxA,N-1));
  double pOne=envd("PONE",0.6);uint32_t pOneT=(uint32_t)(pOne*65536);
  double pSwap=envd("PSW",0.0);uint32_t pSwT=(uint32_t)(pSwap*65536);
  double pNb=envd("PNB",0.7);uint32_t pNbT=(uint32_t)(pNb*65536);
  int K=(int)envd("K",10);K=max(1,min(K,N-1));
  int Lnb=(int)envd("LNB",8);Lnb=max(1,Lnb);
  int tourK=(int)envd("TOURK",0);double pTour=envd("PTOUR",0.5);uint32_t pTourT=(uint32_t)(pTour*65536);int Dt=(int)envd("DT",60);
  int Dsw=(int)envd("DSW",D);Dsw=max(2,min(Dsw,N-1));
  int rebEvery=(int)envd("REB",65536);
  static float LT[65536];for(int i=0;i<65536;i++)LT[i]=(float)log((i+0.5)/65536.0);
  // candidate lists: best successors / predecessors by W
  vector<int> SC((size_t)N*K),PC((size_t)N*K);double wCand=0;
  auto buildCand=[&](){wCand=wS;vector<pair<float,int>> v(N);
    for(int a=0;a<N;a++){int m=0;for(int b=0;b<N;b++)if(b!=a)v[m++]={-W[(size_t)a*NN+b],b};partial_sort(v.begin(),v.begin()+K,v.begin()+m);for(int t=0;t<K;t++)SC[(size_t)a*K+t]=v[t].second;
      m=0;for(int b=0;b<N;b++)if(b!=a)v[m++]={-W[(size_t)b*NN+a],b};partial_sort(v.begin(),v.begin()+K,v.begin()+m);for(int t=0;t<K;t++)PC[(size_t)a*K+t]=v[t].second;}};
  buildCand();
  vector<float> EWv(N+2,0.f);float*EW=EWv.data()+1; // EW[t]=W[perm[t]][perm[t+1]], EW[-1]=0
  auto rebuildEW=[&](){EW[-1]=0.f;for(int t=0;t<N-1;t++)EW[t]=W[(size_t)perm[t]*NN+perm[t+1]];EW[N-1]=0.f;};
  rebuildEW();
  static float GT[65536];for(int i=0;i<65536;i++)GT[i]=(float)(-log(-log((i+0.5)/65536.0)));
  double pScan=envd("PSCAN",0.0);uint32_t pScT=(uint32_t)(pScan*65536);
  int Dsc=(int)envd("DSC",100);Dsc=max(1,min(Dsc,N));
  int Lsc=(int)envd("LSC",4);Lsc=max(1,Lsc);double pOneSc=envd("PONESC",0.6);uint32_t pOneScT=(uint32_t)(pOneSc*65536);
  vector<int> markS(N,0),markP(N,0);int stamp=0;ll nSc=0,aSc=0;
  double tStart=now(),tEnd=TL-0.03;if(tEnd<tStart+0.01)tEnd=tStart+0.01;
  double T=T0s*wS;ll it=0,acc=0,nT=0,nS=0,aT=0,aS=0,nN=0,aN=0;
  const ll*po=PO.data();const ll*pp=PP.data();int*pm=perm.data();int*ps=pos.data();
  const ll*Op=O.data();const ll*Pp=Pin.data();
  double bestFrom=envd("BESTFROM",0.5);
  double lam0=envd("LAM",4.0),lamEnd=envd("LAMEND",0.95);double lamB=invB*lam0;
  static ll hist[11][6][8];
  double frac=0,nextRep=0;ll accLast=0,itLast=0,l_aT=0,l_nT=0,l_aS=0,l_nS=0,l_aN=0,l_nN=0;
  auto Sx=[&](int u,int v)->double{return (u<N&&v<N)?S[(size_t)u*N+v]:0.0;};
  auto Rx=[&](int u,int v)->double{return (u<N&&v<N)?R[(size_t)u*N+v]:0.0;};
  for(;;){
    if((it&255)==0){
      double tm=now();if(tm>=tEnd)break;frac=(tm-tStart)/(tEnd-tStart);
      T=T0s*pow(T1s/T0s,frac)*wS;
      lamB=invB*pow(lam0,max(0.0,1.0-frac/lamEnd));
      if((it&(rebEvery-1))==0&&fabs(Qsum+G-wRef)>0.005*wRef){wRef=Qsum+G;wS=1.0/max(wRef,1.0);buildW();rebuildEW();if(fabs(wS-wCand)>0.05*wCand)buildCand();}
      if(verb&&frac>=nextRep){nextRep+=0.1;fprintf(stderr,"  f=%.2f T=%.3f acc=%lld/%lld [T %lld/%lld S %lld/%lld N %lld/%lld] cost/B=%.4f G/e=%.2f E/e=%.4f sc=%.4f\n",frac,T/wS,acc-accLast,it-itLast,aT-l_aT,nT-l_nT,aS-l_aS,nS-l_nS,aN-l_aN,nN-l_nN,(double)cost/B,G/(N-1),E/(N-1),score(cost,G,E));accLast=acc;itLast=it;l_aT=aT;l_nT=nT;l_aS=aS;l_nS=nS;l_aN=aN;l_nN=nN;}
    }
    it++;
    ull r1=rng();
    uint32_t sel=(uint32_t)(r1&0xFFFF);
    int i,j,k;bool nb=false;
    if(sel>=65536-pScT){
      // heat-bath scan: move segment [s,e] to the best Gumbel-perturbed position within +-Dsc
      nSc++;
      int L=((uint32_t)((r1>>16)&0xFFFF)<pOneScT)?1:2+(int)((((r1>>32)&0xFFFF)*(ull)(Lsc-1))>>16);if(L>=N)continue;
      int sP=(int)(((r1>>48)*(ull)(N-L+1))>>16);int e=sP+L-1;
      int fa=pm[sP],la=pm[e];int p=sP>0?pm[sP-1]:N,n=e<N-1?pm[e+1]:N;
      ll Oseg=po[e+1]-po[sP],Pseg=pp[e+1]-pp[sP];
      float rem=W[(size_t)p*NN+n]-W[(size_t)p*NN+fa]-W[(size_t)la*NN+n];
      int maxR=N,maxL=N;stamp++;
      for(int x=sP;x<=e;x++){int ag=pm[x];maxR=min(maxR,hi[ag]-x);maxL=min(maxL,x-lo[ag]);
        for(int q=sOff[ag];q<sOff[ag+1];q++)markS[sAdj[q]]=stamp;for(int q=pOff[ag];q<pOff[ag+1];q++)markP[pAdj[q]]=stamp;}
      const float*Wf=W+(size_t)fa*NN;const float*Wl=W+(size_t)la*NN;
      ull gr=rng();
      float bestV=(float)(T*GT[gr&0xFFFF]);int bestU=-1;bool bestRight=false;
      int uEnd=min(N-1,e+Dsc);
      for(int u=e+1;u<=uEnd;u++){int y=pm[u];if(markS[y]==stamp||u-L<lo[y]||u-e>maxR)break;
        ll dC=Pseg*(po[u+1]-po[e+1])-Oseg*(pp[u+1]-pp[e+1]);
        if(cost+dC>B)continue;
        int nx=u+1<N?pm[u+1]:N;
        float v=rem+W[(size_t)y*NN+fa]+Wl[nx]-EW[u]-(float)(dC*lamB);
        gr^=gr<<7;gr^=gr>>9;v+=(float)(T*GT[gr&0xFFFF]);
        if(v>bestV){bestV=v;bestU=u;bestRight=true;}}
      int uBeg=max(0,sP-Dsc);
      for(int u=sP-1;u>=uBeg;u--){int y=pm[u];if(markP[y]==stamp||u+L>hi[y]||sP-u>maxL)break;
        ll dC=Oseg*(pp[sP]-pp[u])-Pseg*(po[sP]-po[u]);
        if(cost+dC>B)continue;
        int pv=u>0?pm[u-1]:N;
        float v=rem+W[(size_t)pv*NN+fa]+Wl[y]-EW[u-1]-(float)(dC*lamB);
        gr^=gr<<7;gr^=gr>>9;v+=(float)(T*GT[gr&0xFFFF]);
        if(v>bestV){bestV=v;bestU=u;bestRight=false;}}
      if(bestU<0)continue;
      if(bestRight){i=sP;j=e+1;k=bestU+1;}else{i=bestU;j=sP;k=e+1;}
      // apply transposition (i,j,k) directly (feasibility already guaranteed by the scan)
      int p2=i>0?pm[i-1]:N,a0=pm[i],a1=pm[j-1],x0=pm[j],x1=pm[k-1],nn=k<N?pm[k]:N;
      ll SOA=po[j]-po[i],SPA=pp[j]-pp[i],SOX=po[k]-po[j],SPX=pp[k]-pp[j];ll dC=SOX*SPA-SOA*SPX;
      G+=Sx(p2,x0)+Sx(x1,a0)+Sx(a1,nn)-Sx(p2,a0)-Sx(a1,x0)-Sx(x1,nn);
      E+=Rx(p2,x0)+Rx(x1,a0)+Rx(a1,nn)-Rx(p2,a0)-Rx(a1,x0)-Rx(x1,nn);
      rotate(pm+i,pm+j,pm+k);for(int x=i;x<k;x++)ps[pm[x]]=x;
      for(int x=i+1;x<k;x++){PO[x]=PO[x-1]+Op[pm[x-1]];PP[x]=PP[x-1]+Pp[pm[x-1]];}
      for(int t=max(i-1,0);t<=k-1&&t<N;t++)EW[t]=t+1<N?W[(size_t)pm[t]*NN+pm[t+1]]:0.f;
      cost+=dC;acc++;aSc++;
      if(frac>bestFrom){double f=log(max(Qsum+G,1e-300))-(double)cost/B-0.002*E;if(f>bestF){bestF=f;best=perm;}}
      continue;
    }
    if(sel<pSwT){
      // swap two single agents at distance d>=2
      nS++;
      int d=2+(int)((((r1>>16)&0xFFFFFFFFULL)*(ull)(Dsw-1))>>32);if(d>=N)continue;
      int p=(int)(((r1>>48)*(ull)(N-d))>>16);int q=p+d;
      int a=pm[p],b=pm[q];int pa=p>0?pm[p-1]:N,na=pm[p+1],pb=pm[q-1],nb=q<N-1?pm[q+1]:N;
      const float*Wa=W+(size_t)a*NN,*Wb=W+(size_t)b*NN;
      float dW=W[(size_t)pa*NN+b]+Wb[na]+W[(size_t)pb*NN+a]+Wa[nb]-W[(size_t)pa*NN+a]-Wa[na]-W[(size_t)pb*NN+b]-Wb[nb];
      ll SOX=po[q]-po[p+1],SPX=pp[q]-pp[p+1];
      ll dC=Op[b]*Pp[a]-Op[a]*Pp[b]+(Pp[a]-Pp[b])*SOX+(Op[b]-Op[a])*SPX;
      double df=dW-dC*lamB;
      if(df<T*LT[rng()>>48])continue;
      if(cost+dC>B)continue;
      if(q<lo[a]||q>hi[a]||p<lo[b]||p>hi[b])continue;
      bool ok=true;
      for(int e=sOff[a];e<sOff[a+1];e++)if(ps[sAdj[e]]<=q){ok=false;break;}
      if(!ok)continue;
      for(int e=pOff[b];e<pOff[b+1];e++)if(ps[pAdj[e]]>=p){ok=false;break;}
      if(!ok)continue;
      G+=Sx(pa,b)+Sx(b,na)+Sx(pb,a)+Sx(a,nb)-Sx(pa,a)-Sx(a,na)-Sx(pb,b)-Sx(b,nb);
      E+=Rx(pa,b)+Rx(b,na)+Rx(pb,a)+Rx(a,nb)-Rx(pa,a)-Rx(a,na)-Rx(pb,b)-Rx(b,nb);
      pm[p]=b;pm[q]=a;ps[a]=q;ps[b]=p;
      ll dO=Op[b]-Op[a],dP=Pp[b]-Pp[a];for(int x=p+1;x<=q;x++){PO[x]+=dO;PP[x]+=dP;}
      for(int t=max(p-1,0);t<=q&&t<N;t++)EW[t]=t+1<N?W[(size_t)pm[t]*NN+pm[t+1]]:0.f;
      cost+=dC;acc++;aS++;
      continue;
    }
    nb=sel<pSwT+pNbT;
    if(!nb){
      nT++;
      int a=((uint32_t)((r1>>16)&0xFFFF)<pOneT)?1:2+(int)((((r1>>32)&0xFFFF)*(ull)(maxA-1))>>16);
      int d=1+(int)(((r1>>48)*(ull)D)>>16);
      int span=a+d;if(span>N)continue;
      ull r2=rng();
      i=(int)(((r2>>32)*(ull)(N-span+1))>>32);
      j=i+((r2&1)?a:d);k=i+span;
    }else{
      nN++;
      // target edge x->y from a candidate list
      int u=(int)(((r1>>16)&0xFFFF)*(ull)N>>16);int c=(int)(((r1>>32)&0xFFFF)*(ull)K>>16);
      int x,y;
      if(tourK>0&&(uint32_t)((r1>>40)&0xFFFF)<pTourT){ // tournament among agents within +-Dt positions
        int pu=ps[u];int lo2=max(0,pu-Dt),hi2=min(N-1,pu+Dt);int span2=hi2-lo2+1;bool fw=r1>>63;int bv=-1;float bw=-1e30f;
        for(int t=0;t<tourK;t++){int q=lo2+(int)rndN(span2);if(q==pu)continue;int v=pm[q];float wv=fw?W[(size_t)u*NN+v]:W[(size_t)v*NN+u];if(wv>bw){bw=wv;bv=v;}}
        if(bv<0)continue;if(fw){x=u;y=bv;}else{x=bv;y=u;}
      }else if(r1>>63){x=u;y=SC[(size_t)u*K+c];}else{y=u;x=PC[(size_t)u*K+c];}
      int px=ps[x],py=ps[y];
      if(py==px+1)continue;
      ull r2=rng();
      int L=((uint32_t)(r2&0xFFFF)<pOneT)?1:2+(int)((((r2>>16)&0xFFFF)*(ull)(Lnb-1))>>16);
      if(px<py){
        if(r2>>63){ // (A) segment starting at y (len L) moves back to right after x
          i=px+1;j=py;k=py+L;if(k>N)k=N;
        }else{ // (C) segment ending at x (len L) moves forward to right before y
          j=px+1;k=py;i=j-L;if(i<0)i=0;
        }
      }else{ // (B) py<px: blocks [py,j) and [j,px+1)
        i=py;k=px+1;int span=k-i;if(span<2)continue;
        int Lc=min(L,span-1);
        j=(r2>>63)?i+Lc:k-Lc;
      }
    }
    int p=i>0?pm[i-1]:N,a0=pm[i],a1=pm[j-1],x0=pm[j],x1=pm[k-1],nn=k<N?pm[k]:N;
    float dW=W[(size_t)p*NN+x0]+W[(size_t)x1*NN+a0]+W[(size_t)a1*NN+nn]-W[(size_t)p*NN+a0]-W[(size_t)a1*NN+x0]-W[(size_t)x1*NN+nn];
    ll SOA=po[j]-po[i],SPA=pp[j]-pp[i],SOX=po[k]-po[j],SPX=pp[k]-pp[j];
    ll dC=SOX*SPA-SOA*SPX;
    double df=dW-dC*lamB;
    if(df<T*LT[rng()>>48])continue;
    if(cost+dC>B)continue;
    bool ok=true;int sh=k-j,sl=j-i;
    for(int x=i;x<j;x++)if(x+sh>hi[pm[x]]){ok=false;break;}
    if(!ok)continue;
    for(int x=j;x<k;x++)if(x-sl<lo[pm[x]]){ok=false;break;}
    if(!ok)continue;
    if(sl<=sh){for(int x=i;x<j&&ok;x++){int u=pm[x];for(int e=sOff[u];e<sOff[u+1];e++){int q=ps[sAdj[e]];if(q>=j&&q<k){ok=false;break;}}}}
    else{for(int x=j;x<k&&ok;x++){int v=pm[x];for(int e=pOff[v];e<pOff[v+1];e++){int q=ps[pAdj[e]];if(q>=i&&q<j){ok=false;break;}}}}
    if(!ok)continue;
    G+=Sx(p,x0)+Sx(x1,a0)+Sx(a1,nn)-Sx(p,a0)-Sx(a1,x0)-Sx(x1,nn);
    E+=Rx(p,x0)+Rx(x1,a0)+Rx(a1,nn)-Rx(p,a0)-Rx(a1,x0)-Rx(x1,nn);
    rotate(pm+i,pm+j,pm+k);for(int x=i;x<k;x++)ps[pm[x]]=x;
    for(int x=i+1;x<k;x++){PO[x]=PO[x-1]+Op[pm[x-1]];PP[x]=PP[x-1]+Pp[pm[x-1]];}
    for(int t=max(i-1,0);t<=k-1&&t<N;t++)EW[t]=t+1<N?W[(size_t)pm[t]*NN+pm[t+1]]:0.f;
    cost+=dC;acc++;if(nb)aN++;else aT++;
    if(verb){int mn=min(sl,sh),mx=max(sl,sh);int lb=mn<=1?0:mn<=2?1:mn<=4?2:mn<=8?3:mn<=16?4:5;int db=mx<=2?0:mx<=4?1:mx<=8?2:mx<=16?3:mx<=32?4:mx<=64?5:mx<=128?6:7;hist[(int)(frac*10)][lb][db]++;}
    if(frac>bestFrom){double f=log(max(Qsum+G,1e-300))-(double)cost/B-0.002*E;if(f>bestF){bestF=f;best=perm;}}
  }
  {double f=log(max(Qsum+G,1e-300))-(double)cost/B-0.002*E;if(f>bestF&&cost<=B){bestF=f;best=perm;}}
  if(verb){for(int f=0;f<10;f++){fprintf(stderr,"tenth %d short\\long(<=2,4,8,16,32,64,128,>):\n",f);for(int a=0;a<6;a++){fprintf(stderr,"  s%d:",a);for(int d=0;d<8;d++)fprintf(stderr," %6lld",hist[f][a][d]);fprintf(stderr,"\n");}}}
  // ---- Balas-Simonetti window DP: best order such that j>=i+k (reference indices) keeps i before j ----
  auto bsdp=[&](vector<int>&pr,int k)->bool{
    k=max(2,min(k,N));
    vector<int> sig=pr,rI(N);for(int r=0;r<N;r++)rI[sig[r]]=r;
    vector<ll> PrefO(N+1,0);for(int r=0;r<N;r++)PrefO[r+1]=PrefO[r]+O[sig[r]];
    ll c0;double g0,e0;evalPerm(sig,c0,g0,e0);double w=1.0/max(Qsum+g0,1.0);
    const int MB=1<<(k-1),NO=2*k,SZ=MB*NO;const double NEG=-1e300;
    vector<double> val((size_t)(k+1)*SZ,NEG);vector<uint8_t> par((size_t)(N+1)*SZ,254);
    auto Wf=[&](int a,int b)->double{return w*S[(size_t)a*N+b]-0.002*R[(size_t)a*N+b];};
    auto predOK=[&](int a,int m,int mask)->bool{for(int e=pOff[a];e<pOff[a+1];e++){int r=rI[pAdj[e]];if(r>=m){if(r==m)return false;int b=r-m-1;if(b>=k-1||!((mask>>b)&1))return false;}}return true;};
    // start transitions
    for(int x=0;x<min(k,N);x++){int a=sig[x];if(0<lo[a]||0>hi[a])continue;if(!predOK(a,0,0))continue;
      int m2,mask2;if(x==0){m2=1;mask2=0;}else{m2=0;mask2=1<<(x-1);}
      int off2=x-(m2-k);double g=-invB*(double)Pin[a]*(double)L0;size_t id=(size_t)(m2%(k+1))*SZ+(size_t)mask2*NO+off2;
      if(g>val[id]){val[id]=g;par[(size_t)m2*SZ+(size_t)mask2*NO+off2]=255;}}
    vector<double> sumO(MB);
    for(int m=0;m<N;m++){
      double*L=&val[(size_t)(m%(k+1))*SZ];
      int lim=min(k-1,N-1-m); // valid bits
      for(int mask=0;mask<MB;mask++){if(mask>>lim)break;double so=(double)PrefO[m];for(int b=0;b<lim;b++)if((mask>>b)&1)so+=(double)O[sig[m+1+b]];sumO[mask]=so;}
      for(int mask=0;mask<(1<<lim);mask++){
        int p=m+__builtin_popcount(mask);double so=sumO[mask];
        for(int off=0;off<NO;off++){double v=L[(size_t)mask*NO+off];if(v<=NEG)continue;int l=m-k+off;int la=sig[l];
          // x=m
          for(int t=-1;t<lim;t++){int x;if(t<0)x=m;else{if((mask>>t)&1)continue;x=m+1+t;}
            int a=sig[x];if(p<lo[a]||p>hi[a])continue;if(!predOK(a,m,mask))continue;
            double g=v+Wf(la,a)-invB*(double)Pin[a]*((double)L0+so);
            int m2,mask2;if(t<0){int tt=__builtin_ctz(~(unsigned)mask);m2=m+1+tt;mask2=mask>>(tt+1);}else{m2=m;mask2=mask|(1<<t);}
            int off2=x-(m2-k);size_t id=(size_t)(m2%(k+1))*SZ+(size_t)mask2*NO+off2;
            if(g>val[id]){val[id]=g;par[(size_t)m2*SZ+(size_t)mask2*NO+off2]=(uint8_t)off;}}
        }
      }
      for(int z=0;z<SZ;z++)L[z]=NEG;
    }
    double*L=&val[(size_t)(N%(k+1))*SZ];int bo=-1;double bv=NEG;for(int off=0;off<NO;off++)if(L[off]>bv){bv=L[off];bo=off;}
    if(bo<0)return false;
    vector<int> seq;int m=N,mask=0,off=bo;
    while(true){int x=m-k+off;seq.push_back(x);int po=par[(size_t)m*SZ+(size_t)mask*NO+off];if(po==255)break;
      int mp,maskp;if(x>m){mp=m;maskp=mask&~(1<<(x-m-1));}else{mp=x;maskp=0;for(int b=0;b<k-1;b++){int idx=x+1+b;if(idx<m)maskp|=1<<b;else if(idx>m&&idx-m-1<k-1&&((mask>>(idx-m-1))&1))maskp|=1<<b;}}
      m=mp;mask=maskp;off=po;if((int)seq.size()>N)break;}
    if((int)seq.size()!=N)return false;
    reverse(seq.begin(),seq.end());vector<int> np(N);for(int r=0;r<N;r++)np[r]=sig[seq[r]];
    if(!validPerm(np))return false;
    ll c1;double g1,e1;evalPerm(np,c1,g1,e1);
    double f0=log(max(Qsum+g0,1e-300))-(double)c0/B-0.002*e0,f1=log(max(Qsum+g1,1e-300))-(double)c1/B-0.002*e1;
    if(verb)fprintf(stderr,"bsdp k=%d: %.5f -> %.5f (score %.4f -> %.4f)\n",k,f0,f1,score(c0,g0,e0),score(c1,g1,e1));
    if(f1>f0+1e-12){pr=np;return true;}return false;
  };
  if(getenv("DPK")){int k=atoi(getenv("DPK"));double t0=now();int rounds=0;while(bsdp(best,k)&&rounds<20)rounds++;if(verb)fprintf(stderr,"dp rounds=%d time=%.3f\n",rounds,now()-t0);}
  if(getenv("ENUM")){ // diagnostic: enumerate full transposition + swap neighbourhood of the final state
    perm=best;for(int k=0;k<N;k++)pos[perm[k]]=k;rebuildPrefix();evalPerm(perm,cost,G,E);wS=1.0/(Qsum+G);buildW();
    ll cntT[6]={0},cntS[6]={0};double thr[6]={0,-1,-2,-4,-8,-16};ll tot=0,totS=0;
    vector<ll> byLen(8,0),byDisp(8,0);
    for(int i=0;i<N;i++)for(int j=i+1;j<N;j++)for(int k=j+1;k<=N;k++){
      int p=i>0?perm[i-1]:N,a0=perm[i],a1=perm[j-1],x0=perm[j],x1=perm[k-1],nn=k<N?perm[k]:N;
      double dW=W[(size_t)p*NN+x0]+W[(size_t)x1*NN+a0]+W[(size_t)a1*NN+nn]-W[(size_t)p*NN+a0]-W[(size_t)a1*NN+x0]-W[(size_t)x1*NN+nn];
      ll SOA=PO[j]-PO[i],SPA=PP[j]-PP[i],SOX=PO[k]-PO[j],SPX=PP[k]-PP[j];ll dC=SOX*SPA-SOA*SPX;
      double df=(dW-dC*invB)/wS;tot++;
      bool feas=true;{int sh=k-j,sl=j-i;for(int x=i;x<j&&feas;x++)if(x+sh>hi[perm[x]])feas=false;for(int x=j;x<k&&feas;x++)if(x-sl<lo[perm[x]])feas=false;
        for(int x=i;x<j&&feas;x++){int u=perm[x];for(int e=sOff[u];e<sOff[u+1];e++){int q=pos[sAdj[e]];if(q>=j&&q<k){feas=false;break;}}}}
      if(!feas||cost+dC>B)continue;
      for(int t=0;t<6;t++)if(df>thr[t])cntT[t]++;
      if(df>-4){int mn=min(j-i,k-j),mx=max(j-i,k-j);int lb=mn<=1?0:mn<=2?1:mn<=4?2:mn<=8?3:mn<=16?4:mn<=32?5:mn<=64?6:7;int db=mx<=4?0:mx<=8?1:mx<=16?2:mx<=32?3:mx<=64?4:mx<=128?5:mx<=256?6:7;byLen[lb]++;byDisp[db]++;}
    }
    { // block exchange A X B -> B X A with |A|,|B|<=4 (|A|=|B|=1 is a swap), any |X|>=1
      ll cnt[4]={0};double th[4]={0,-4,-8,-16};ll tot2=0;
      for(int i=0;i<N;i++)for(int la=1;la<=4;la++){int j=i+la;if(j>=N)break;for(int k=j+1;k<N;k++)for(int lb=1;lb<=4;lb++){int l=k+lb;if(l>N)break;
        int p=i>0?perm[i-1]:N,a0=perm[i],a1=perm[j-1],x0=perm[j],x1=perm[k-1],b0=perm[k],b1=perm[l-1],nn=l<N?perm[l]:N;
        double dW=W[(size_t)p*NN+b0]+W[(size_t)b1*NN+x0]+W[(size_t)x1*NN+a0]+W[(size_t)a1*NN+nn]-W[(size_t)p*NN+a0]-W[(size_t)a1*NN+x0]-W[(size_t)x1*NN+b0]-W[(size_t)b1*NN+nn];
        ll SOA=PO[j]-PO[i],SPA=PP[j]-PP[i],SOX=PO[k]-PO[j],SPX=PP[k]-PP[j],SOB=PO[l]-PO[k],SPB=PP[l]-PP[k];
        ll dC=(SOB*SPA-SOA*SPB)+(SOX*SPA-SOA*SPX)+(SOB*SPX-SOX*SPB);
        double df=(dW-dC*invB)/wS;tot2++;if(cost+dC>B)continue;for(int t=0;t<4;t++)if(df>th[t])cnt[t]++;}}
      fprintf(stderr,"block exchanges %lld (feasibility ignored except budget): improving %lld >-4 %lld >-8 %lld >-16 %lld\n",tot2,cnt[0],cnt[1],cnt[2],cnt[3]);
      // reversal of [i,k) length 2..12 (internal edges reversed), O(L) delta
      ll cr[4]={0};ll tot3=0;
      for(int i=0;i<N;i++)for(int L=3;L<=12&&i+L<=N;L++){int k=i+L;int p=i>0?perm[i-1]:N,nn=k<N?perm[k]:N;
        double dW=W[(size_t)p*NN+perm[k-1]]+W[(size_t)perm[i]*NN+nn]-W[(size_t)p*NN+perm[i]]-W[(size_t)perm[k-1]*NN+nn];
        for(int x=i;x<k-1;x++)dW+=W[(size_t)perm[x+1]*NN+perm[x]]-W[(size_t)perm[x]*NN+perm[x+1]];
        ll dC=0;for(int x=i;x<k;x++)for(int y=x+1;y<k;y++)dC+=O[perm[y]]*Pin[perm[x]]-O[perm[x]]*Pin[perm[y]];
        double df=(dW-dC*invB)/wS;tot3++;for(int t=0;t<4;t++)if(df>th[t])cr[t]++;}
      fprintf(stderr,"reversals L3..12 %lld: improving %lld >-4 %lld >-8 %lld >-16 %lld\n",tot3,cr[0],cr[1],cr[2],cr[3]);
    }
    fprintf(stderr,"transpositions %lld: improving %lld, >-1 %lld, >-2 %lld, >-4 %lld, >-8 %lld, >-16 %lld\n",tot,cntT[0],cntT[1],cntT[2],cntT[3],cntT[4],cntT[5]);
    fprintf(stderr," >-4 by short block len (1,2,<=4,<=8,<=16,<=32,<=64,>64):");for(auto v:byLen)fprintf(stderr," %lld",v);fprintf(stderr,"\n");
    fprintf(stderr," >-4 by long block len (<=4,<=8,<=16,<=32,<=64,<=128,<=256,>256):");for(auto v:byDisp)fprintf(stderr," %lld",v);fprintf(stderr,"\n");
  }
  if(!validPerm(best)){ // safety
    if(verb)fprintf(stderr,"WARNING best invalid\n");
    if(validPerm(perm))best=perm;
  }
  if(verb){ll c;double g,e;evalPerm(best,c,g,e);fprintf(stderr,"it=%lld (%.1fM/s) acc=%lld SC:%lld/%lld T:%lld/%lld S:%lld/%lld N:%lld/%lld cost/B=%.4f G/edge=%.2f E/edge=%.4f score=%.5f\n",it,it/(tEnd-tStart)/1e6,acc,aSc,nSc,aT,nT,aS,nS,aN,nN,(double)c/B,g/(N-1),e/(N-1),score(c,g,e));}
  string out;out.reserve(N*5);for(int k=0;k<N;k++){out+=to_string(best[k]+1);out+=k+1<N?' ':'\n';}
  fputs(out.c_str(),stdout);
}
