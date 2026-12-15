// band.cpp — exact band DP (bitmask over agents active at each position boundary) for narrow-window instances.
// usage: band INSTANCE [ORDER] [stateCap]
// Inner problem for fixed (G*, mu):  max_pi  G/(Q+G*) - 0.002 E - mu*C/B   (exact over ALL feasible orders: windows + precedence)
// Upper bound on the true optimum:  UB = ln(Q+G*) - G*/(Q+G*) + (mu-1) + inner   (tangent bound on ln, Lagrangian on C<=B)
// Iterates G* and mu; prints UB, best feasible found, and compares with ORDER.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;typedef unsigned long long ull;
static int n;static ll L0,B;static vector<ll>O,PI,PO;static double Qs;static vector<float>S,R;
static vector<int>lo,hi;static vector<vector<int>>pred,succ;
static double nowS(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
static bool evalOrder(const vector<int>&o,double&F,ll&C,double&G,double&E){
  vector<int>pos(n,-1);for(int k=0;k<n;k++){if(o[k]<0||o[k]>=n||pos[o[k]]>=0)return false;pos[o[k]]=k+1;}
  for(int i=0;i<n;i++){if(pos[i]<lo[i]||pos[i]>hi[i])return false;for(int u:pred[i])if(pos[u]>pos[i])return false;}
  C=0;ll T=L0;G=0;E=0;for(int k=0;k<n;k++){int i=o[k];C+=PI[i]*T+PO[i]*O[i];T+=O[i];if(k){G+=S[o[k-1]*n+i];E+=R[o[k-1]*n+i];}}
  F=log(Qs+G)-(double)C/B-0.002*E;return true;
}
struct St{ull mask;int last;double v;int back;}; // mask over active list of the layer; last = agent id (or -1 at p=0)
static vector<vector<int>>act;          // act[p] = agents with lo<=p<hi (p = number placed)
static vector<vector<int>>actIdx;       // actIdx[p][agent] = bit or -1
static vector<ll>forcedO;               // sum O of agents with hi<=p
static ll capStates=40000000;
// returns inner value, fills order; false if cap exceeded / infeasible
static bool solve(double invQG,double mu,vector<int>&order,double&val){
  vector<vector<St>>L(n+1);
  L[0].push_back({0,-1,0.0,-1});
  ll tot=1;const double muB=mu/(double)B;
  for(int p=0;p<n;p++){
    const auto&A=act[p];const auto&Ai=actIdx[p];const auto&A1i=actIdx[p+1];
    // candidates b for position p+1: in A (not in mask) or lo_b==p+1
    vector<int>newc;for(int b=0;b<n;b++)if(lo[b]==p+1)newc.push_back(b);
    // agents that must be placed by p+1: hi==p+1, in A
    ull mustMask=0;for(size_t t=0;t<A.size();t++)if(hi[A[t]]==p+1)mustMask|=1ULL<<t;
    int mustNew=-1,mustNewCnt=0;for(int b:newc)if(hi[b]==p+1){mustNew=b;mustNewCnt++;}
    unordered_map<ull,int>idx;idx.reserve(L[p].size()*2+16);vector<vector<int>>grp;
    vector<St>&nl=L[p+1];
    for(int si=0;si<(int)L[p].size();si++){
      const St st=L[p][si];
      ll Tsum=L0+forcedO[p];for(ull t=st.mask;t;t&=t-1)Tsum+=O[A[__builtin_ctzll(t)]];
      auto placed=[&](int u)->bool{ if(hi[u]<=p)return true; if(lo[u]>p)return false; int bi=Ai[u]; return (st.mask>>bi)&1;};
      auto tryB=[&](int b,bool inA,int bi){
        // must-constraint: all agents with hi==p+1 placed after this step
        ull mm=mustMask&~st.mask; if(inA)mm&=~(1ULL<<bi); if(mm)return;
        if(mustNewCnt>1)return; if(mustNewCnt==1&&mustNew!=b)return;
        for(int u:pred[b])if(!placed(u))return;
        double w=0;if(st.last>=0)w=(double)S[st.last*n+b]*invQG-0.002*(double)R[st.last*n+b];
        double v=st.v+w-muB*(double)PI[b]*(double)Tsum;
        // new mask over act[p+1]: placed agents among act[p+1]
        ull nm=0;
        for(ull t=st.mask;t;t&=t-1){int a=A[__builtin_ctzll(t)];int j=A1i[a];if(j>=0)nm|=1ULL<<j;}
        {int j=A1i[b];if(j>=0)nm|=1ULL<<j;}
        auto it=idx.find(nm);int g;
        if(it==idx.end()){g=grp.size();idx[nm]=g;grp.push_back({});}else g=it->second;
        int found=-1;for(int s2:grp[g])if(nl[s2].last==b){found=s2;break;}
        if(found<0){grp[g].push_back(nl.size());nl.push_back({nm,b,v,si});}
        else if(v>nl[found].v){nl[found].v=v;nl[found].back=si;}
      };
      for(size_t t=0;t<A.size();t++)if(!((st.mask>>t)&1))tryB(A[t],true,(int)t);
      for(int b:newc)tryB(b,false,-1);
    }
    tot+=nl.size();
    if(tot>capStates){fprintf(stderr,"state cap exceeded at p=%d\n",p);return false;}
  }
  if(L[n].empty())return false;
  int bi=0;for(int i=1;i<(int)L[n].size();i++)if(L[n][i].v>L[n][bi].v)bi=i;
  val=L[n][bi].v;order.assign(n,-1);int si=bi;
  for(int p=n;p>=1;p--){order[p-1]=L[p][si].last;si=L[p][si].back;}
  return true;
}
int main(int argc,char**argv){
  if(argc<2)return 2;if(argc>3)capStates=atoll(argv[3]);
  FILE*f=fopen(argv[1],"r");if(fscanf(f,"%d %lld %lld",&n,&L0,&B)!=3)return 2;
  O.resize(n);PI.resize(n);PO.resize(n);Qs=0;
  for(int i=0;i<n;i++){double q;if(fscanf(f,"%lf %lld %lld %lld",&q,&O[i],&PI[i],&PO[i])!=4)return 2;Qs+=q;}
  S.resize((size_t)n*n);R.resize((size_t)n*n);
  for(auto&x:S){double v;if(fscanf(f,"%lf",&v)!=1)return 2;x=(float)v;}
  for(auto&x:R){double v;if(fscanf(f,"%lf",&v)!=1)return 2;x=(float)v;}
  int m;if(fscanf(f,"%d",&m)!=1)return 2;pred.assign(n,{});succ.assign(n,{});
  vector<vector<int>>rs0(n),rp0(n);
  for(int e=0;e<m;e++){int u,v;if(fscanf(f,"%d %d",&u,&v)!=2)return 2;u--;v--;rs0[u].push_back(v);rp0[v].push_back(u);}
  lo.resize(n);hi.resize(n);for(int i=0;i<n;i++)if(fscanf(f,"%d %d",&lo[i],&hi[i])!=2)return 2;fclose(f);
  // closure + reduction + tightening (iterate)
  vector<int>deg(n),topo;for(int i=0;i<n;i++)deg[i]=rp0[i].size();for(int i=0;i<n;i++)if(!deg[i])topo.push_back(i);
  for(size_t h=0;h<topo.size();h++)for(int v:rs0[topo[h]])if(--deg[v]==0)topo.push_back(v);
  vector<bitset<512>>reach(n),anc(n);
  for(int t=n-1;t>=0;t--){int u=topo[t];for(int v:rs0[u]){reach[u]|=reach[v];reach[u][v]=1;}}
  for(int t=0;t<n;t++){int v=topo[t];for(int u:rp0[v]){anc[v]|=anc[u];anc[v][u]=1;}}
  for(int u=0;u<n;u++){bitset<512>ds;for(int v:rs0[u])ds[v]=1;for(int v:rs0[u])if(!(ds&anc[v]).any()){succ[u].push_back(v);pred[v].push_back(u);}}
  for(int it=0;it<100;it++){bool ch=false;
    for(int t=0;t<n;t++){int v=topo[t];int nl=max(lo[v],(int)anc[v].count()+1);for(int u:pred[v])nl=max(nl,lo[u]+1);if(nl!=lo[v]){lo[v]=nl;ch=true;}}
    for(int t=n-1;t>=0;t--){int u=topo[t];int nh=min(hi[u],n-(int)reach[u].count());for(int v:succ[u])nh=min(nh,hi[v]-1);if(nh!=hi[u]){hi[u]=nh;ch=true;}}
    if(!ch)break;}
  act.assign(n+1,{});actIdx.assign(n+1,vector<int>(n,-1));forcedO.assign(n+1,0);
  int maxA=0;
  for(int p=0;p<=n;p++){for(int i=0;i<n;i++){if(lo[i]<=p&&p<hi[i]){actIdx[p][i]=act[p].size();act[p].push_back(i);}if(hi[i]<=p)forcedO[p]+=O[i];}maxA=max(maxA,(int)act[p].size());}
  fprintf(stderr,"n=%d maxActive=%d\n",n,maxA);
  if(maxA>63){printf("band too wide %d\n",maxA);return 0;}
  double U=Qs+100.0*(n-1);auto pts=[&](double F){return 100*exp(F)/U;};
  double Fin=-1e300;double Gs;
  vector<int>c;
  if(argc>2){c.resize(n);FILE*g=fopen(argv[2],"r");for(int k=0;k<n;k++){if(fscanf(g,"%d",&c[k])!=1)return 3;c[k]--;}fclose(g);
    double F,G,E;ll C;if(!evalOrder(c,F,C,G,E)){fprintf(stderr,"input order invalid\n");return 4;}Fin=F;Gs=G;
    fprintf(stderr,"input: pts=%.6f C/B=%.6f G=%.2f\n",pts(F),(double)C/B,G);}
  else Gs=60.0*(n-1);
  ll Cconst=0;for(int i=0;i<n;i++)Cconst+=PO[i]*O[i];
  double t0=nowS();
  double bestUB=1e300,bestF=-1e300;vector<int>bestO;
  auto inner=[&](double Gstar,double mu,vector<int>&o,double&ub,double&F,ll&C,double&G)->bool{
    double val;if(!solve(1.0/(Qs+Gstar),mu,o,val))return false;
    ub=log(Qs+Gstar)-Gstar/(Qs+Gstar)+(mu-1)+val-mu*(double)Cconst/B;
    double E;if(!evalOrder(o,F,C,G,E)){fprintf(stderr,"BUG invalid\n");exit(5);}
    return true;};
  double mu=1.0;
  for(int it=0;it<8;it++){
    vector<int>o;double ub,F,G;ll C;
    if(!inner(Gs,mu,o,ub,F,C,G)){printf("cap/infeasible\n");return 0;}
    if(C<=B&&F>bestF){bestF=F;bestO=o;}
    bestUB=min(bestUB,ub);
    fprintf(stderr,"it %d mu=%.4f G*=%.2f -> ub=%.6f (pts %.6f) found F pts=%.6f C/B=%.6f G=%.2f (%.1fs)\n",it,mu,Gs,ub,pts(ub),pts(F),(double)C/B,G,nowS()-t0);
    if(C>B){ // raise mu: bisection for smallest feasible mu
      double a=mu,b=mu*2;vector<int>o2;double ub2,F2,G2;ll C2;
      for(int k=0;k<20;k++){inner(Gs,b,o2,ub2,F2,C2,G2);bestUB=min(bestUB,ub2);if(C2<=B){if(F2>bestF){bestF=F2;bestO=o2;}break;}a=b;b*=2;}
      for(int k=0;k<16;k++){double md=0.5*(a+b);inner(Gs,md,o2,ub2,F2,C2,G2);bestUB=min(bestUB,ub2);if(C2<=B){b=md;if(F2>bestF){bestF=F2;bestO=o2;}}else a=md;}
      mu=b;fprintf(stderr,"   mu bisect -> %.5f ub=%.6f bestF pts=%.6f\n",mu,pts(bestUB),pts(bestF));
    }
    if(fabs(G-Gs)<1e-6)break;Gs=G;
  }
  printf("UB pts=%.6f  best found pts=%.6f  input pts=%.6f  gap(UB-in)=%.4f%%  (%.1fs)\n",pts(bestUB),pts(bestF),Fin>-1e299?pts(Fin):0,Fin>-1e299?100*(bestUB-Fin):0,nowS()-t0);
}
