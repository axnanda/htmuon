// bs.cpp — Balas–Simonetti restricted-displacement DP polisher (standalone experiment tool).
// usage: bs INSTANCE ORDER [K] [maxPasses]   -> prints before/after score, writes improved order to stdout? (env OUT=file)
// Neighbourhood N_K(c): every order in which c_i precedes c_j whenever j >= i+K (each agent moves < K positions).
// Exact DP over that neighbourhood for the linearised objective  sum_edges (S/(Q+G0) - 0.002 R) - mu*Cost/B,
// with windows and precedence enforced exactly; mu >= 1 searched so that Cost <= B.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static int n;static ll L0,B;static vector<ll>O,PI,PO;static double Qs;static vector<float>S,R;
static vector<int>lo,hi;static vector<vector<int>>pred,succ;
static double nowS(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
static bool evalOrder(const vector<int>&o,double&F,ll&C,double&G,double&E){
  vector<int>pos(n,-1);for(int k=0;k<n;k++){if(o[k]<0||o[k]>=n||pos[o[k]]>=0)return false;pos[o[k]]=k+1;}
  for(int i=0;i<n;i++){if(pos[i]<lo[i]||pos[i]>hi[i])return false;for(int u:pred[i])if(pos[u]>pos[i])return false;}
  C=0;ll T=L0;G=0;E=0;for(int k=0;k<n;k++){int i=o[k];C+=PI[i]*T+PO[i]*O[i];T+=O[i];if(k){G+=S[o[k-1]*n+i];E+=R[o[k-1]*n+i];}}
  F=log(Qs+G)-(double)C/B-0.002*E;return true;
}
// DP. c = current order (0-based agents), positions 1..n. returns new order (may equal c).
// state at "m" (smallest unplaced current index, 1-based), X subset of offsets 1..K-1 (bit d-1), last offset in [-K..-1] U X.
static vector<int> bsDP(const vector<int>&c,int K,double invQG,double mu,double&valOut){
  const int H=K-1;const int NX=1<<H;const int NL=2*K; // last slot: off+K in [0,2K-1], off in [-K, K-1]
  // value arrays per m: dp[m][X][slot]
  const int NS=K+1; // rolling slices of m
  vector<double>dpv((size_t)NS*NX*NL,-INFINITY);
  vector<signed char>from((size_t)(n+2)*NX*NL,0);
  auto idx=[&](int m,int X,int off){return ((size_t)m*NX+X)*NL+(off+K);};
  auto sid=[&](int m,int X,int off){return ((size_t)(m%NS)*NX+X)*NL+(off+K);};
  // agent at 1-based current index i: c[i-1]; index 0 / > n: sentinel
  vector<ll>pre(n+2,0);for(int i=1;i<=n;i++)pre[i]=pre[i-1]+O[c[i-1]];
  vector<int>cpos(n);for(int i=1;i<=n;i++)cpos[c[i-1]]=i;
  // pred offsets mask: for agent at index j, preds at indices j-d (1<=d<=K-1)  -> bitmask over d; also flag if a pred is farther (must be < m -> always true as j-d<m?)
  vector<unsigned>pm(n+2,0);
  for(int j=1;j<=n;j++){int a=c[j-1];for(int u:pred[a]){int d=j-cpos[u];if(d<=0){fprintf(stderr,"order infeasible\n");exit(1);}if(d<=K-1)pm[j]|=1u<<(d-1);}}
  vector<ll>sumO(NX);
  auto w=[&](int a,int b)->double{ if(a<0)return 0.0; return (double)S[a*n+b]*invQG-0.002*(double)R[a*n+b];};
  dpv[sid(1,0,-1)]=0.0; // last = index 0 (sentinel)
  const double muB=mu/(double)B;
  for(int m=1;m<=n;m++){
    // sumO over X (offset d -> index m+d)
    sumO[0]=0;for(int X=1;X<NX;X++){int b=__builtin_ctz(X);int j=m+b+1;sumO[X]=sumO[X&(X-1)]+(j<=n?O[c[j-1]]:0);}
    for(int X=0;X<NX;X++){
      // any offset in X beyond n -> invalid state
      int hb=X?32-__builtin_clz(X):0; if(m+hb>n&&X)continue;
      int p=m+__builtin_popcount(X); // position of next placement
      ll T=L0+pre[m-1]+sumO[X];
      for(int off=-K;off<K;off++){
        if(off>0&&!(X>>(off-1)&1))continue; if(off==0)continue;
        double cur=dpv[sid(m,X,off)];if(cur==-INFINITY)continue;
        int li=m+off;int la=(li>=1&&li<=n)?c[li-1]:-1;
        // candidates: d=0 (index m) or d in 1..K-1 not in X
        for(int d=0;d<K;d++){
          if(d>0&&(X>>(d-1)&1))continue;
          int j=m+d;if(j>n)break;
          int b=c[j-1];
          if(p<lo[b]||p>hi[b])continue;
          // preds: all preds at index in [m, j) must be in X (and not index m itself)
          unsigned need=pm[j]; // offsets e=j-idx in 1..K-1 -> idx=j-e ; need idx<m or idx-m in X (offset idx-m>=1)
          bool ok=true;
          if(need){
            for(unsigned t=need;t;t&=t-1){int e=__builtin_ctz(t)+1;int ix=j-e;if(ix<m)continue;if(ix==m){ok=false;break;}if(!(X>>(ix-m-1)&1)){ok=false;break;}}
          }
          if(!ok)continue;
          double v=cur+w(la,b)-muB*(double)PI[b]*(double)T;
          int nm,nX,noff;
          if(d==0){int t=__builtin_ctz(~(unsigned)X);nm=m+1+t;nX=X>>(t+1);noff=-(1+t);}
          else{nm=m;nX=X|(1<<(d-1));noff=d;}
          size_t id=sid(nm,nX,noff);
          if(v>dpv[id]){dpv[id]=v;from[idx(nm,nX,noff)]=(signed char)off;}
        }
      }
    }
    if(m<=n){size_t b0=(size_t)(m%NS)*NX*NL;fill(dpv.begin()+b0,dpv.begin()+b0+(size_t)NX*NL,-INFINITY);}
  }
  // terminal: m=n+1, X=0, best over off in [-K,-1]
  int bo=0;double bv=-INFINITY;for(int off=-K;off<0;off++){double v=dpv[sid(n+1,0,off)];if(v>bv){bv=v;bo=off;}}
  valOut=bv;
  if(bv==-INFINITY)return c;
  // backtrack
  vector<int>res(n);int m=n+1,X=0,off=bo;
  for(int p=n;p>=1;p--){
    int j=m+off;res[p-1]=c[j-1];
    int poff=from[idx(m,X,off)];
    if(off>0){X&=~(1<<(off-1));}
    else{int t=-off-1;int pm_=m-1-t;X=(X<<(t+1))|((1<<t)-1);m=pm_;}
    off=poff;
  }
  return res;
}

// Boltzmann sampler over N_K(c): backward log-partition DP, forward sampling. Returns sampled order.
static vector<double>betaBuf;
static vector<int> bsSample(const vector<int>&c,int K,double invQG,double mu,double invT,mt19937_64&rng){
  const int H=K-1;const int NX=1<<H;const int NL=2*K;
  betaBuf.assign((size_t)(n+2)*NX*NL,-INFINITY);
  auto idx=[&](int m,int X,int off){return ((size_t)m*NX+X)*NL+(off+K);};
  vector<ll>pre(n+2,0);for(int i=1;i<=n;i++)pre[i]=pre[i-1]+O[c[i-1]];
  vector<int>cpos(n);for(int i=1;i<=n;i++)cpos[c[i-1]]=i;
  vector<unsigned>pm(n+2,0);
  for(int j=1;j<=n;j++){int a=c[j-1];for(int u:pred[a]){int d=j-cpos[u];if(d<=K-1)pm[j]|=1u<<(d-1);}}
  const double muB=mu/(double)B;
  auto w=[&](int a,int b)->double{ if(a<0)return 0.0; return (double)S[a*n+b]*invQG-0.002*(double)R[a*n+b];};
  for(int off=-K;off<0;off++)betaBuf[idx(n+1,0,off)]=0.0;
  vector<ll>sumO(NX);
  double base[32];int nxt[32];size_t nid[32];
  auto trans=[&](int m,int X,int&cnt){ // fills base/nid for valid d
    cnt=0;int p=m+__builtin_popcount(X);ll T=L0+pre[m-1]+sumO[X];
    for(int d=0;d<K;d++){
      if(d>0&&(X>>(d-1)&1))continue;
      int j=m+d;if(j>n)break;int b=c[j-1];
      if(p<lo[b]||p>hi[b])continue;
      unsigned need=pm[j];bool ok=true;
      for(unsigned t=need;t;t&=t-1){int e=__builtin_ctz(t)+1;int ix=j-e;if(ix<m)continue;if(ix==m){ok=false;break;}if(!(X>>(ix-m-1)&1)){ok=false;break;}}
      if(!ok)continue;
      int nm,nX,noff;
      if(d==0){int t=__builtin_ctz(~(unsigned)X);nm=m+1+t;nX=X>>(t+1);noff=-(1+t);}
      else{nm=m;nX=X|(1<<(d-1));noff=d;}
      size_t id=idx(nm,nX,noff);double bn=betaBuf[id];if(bn==-INFINITY)continue;
      base[cnt]=-muB*(double)PI[b]*(double)T*invT+bn;nxt[cnt]=b;nid[cnt]=id;cnt++;
    }
  };
  for(int m=n;m>=1;m--){
    sumO[0]=0;for(int X=1;X<NX;X++){int b=__builtin_ctz(X);int j=m+b+1;sumO[X]=sumO[X&(X-1)]+(j<=n?O[c[j-1]]:0);}
    for(int X=NX-1;X>=0;X--){
      int hb=X?32-__builtin_clz(X):0; if(m+hb>n&&X)continue;
      int cnt;trans(m,X,cnt);if(!cnt)continue;
      for(int off=-K;off<K;off++){
        if(off>0&&!(X>>(off-1)&1))continue; if(off==0)continue;
        int li=m+off;if(li<0)continue;int la=(li>=1&&li<=n)?c[li-1]:-1;
        double mx=-INFINITY,v[32];
        for(int t=0;t<cnt;t++){v[t]=w(la,nxt[t])*invT+base[t];if(v[t]>mx)mx=v[t];}
        double sm=0;for(int t=0;t<cnt;t++)sm+=exp(v[t]-mx);
        betaBuf[idx(m,X,off)]=mx+log(sm);
      }
    }
  }
  // forward sampling
  vector<int>res;res.reserve(n);int m=1,X=0,off=-1;
  uniform_real_distribution<double>U01(0,1);
  for(int p=1;p<=n;p++){
    sumO[0]=0;for(int Y=1;Y<(1<<H);Y++){int b=__builtin_ctz(Y);int j=m+b+1;sumO[Y]=sumO[Y&(Y-1)]+(j<=n?O[c[j-1]]:0);}
    int cnt;trans(m,X,cnt);
    int li=m+off;int la=(li>=1&&li<=n)?c[li-1]:-1;
    double mx=-INFINITY,v[32];for(int t=0;t<cnt;t++){v[t]=w(la,nxt[t])*invT+base[t];if(v[t]>mx)mx=v[t];}
    double sm=0;for(int t=0;t<cnt;t++){v[t]=exp(v[t]-mx);sm+=v[t];}
    double u=U01(rng)*sm;int ch=cnt-1;for(int t=0;t<cnt;t++){u-=v[t];if(u<0){ch=t;break;}}
    int b=nxt[ch];res.push_back(b);
    int j=cpos[b];int d=j-m;
    if(d==0){int t=__builtin_ctz(~(unsigned)X);m=m+1+t;X=X>>(t+1);off=-(1+t);}
    else{X|=1<<(d-1);off=d;}
  }
  return res;
}
int main(int argc,char**argv){
  if(argc<3){fprintf(stderr,"usage: bss INSTANCE ORDER K sweeps Thi Tlo [polishEvery]\n");return 2;}
  int K=atoi(argv[3]);int sweeps=atoi(argv[4]);double Thi=atof(argv[5]),Tlo=atof(argv[6]);int pe=argc>7?atoi(argv[7]):5;
  FILE*f=fopen(argv[1],"r");if(fscanf(f,"%d %lld %lld",&n,&L0,&B)!=3)return 2;
  O.resize(n);PI.resize(n);PO.resize(n);Qs=0;
  for(int i=0;i<n;i++){double q;if(fscanf(f,"%lf %lld %lld %lld",&q,&O[i],&PI[i],&PO[i])!=4)return 2;Qs+=q;}
  S.resize((size_t)n*n);R.resize((size_t)n*n);
  for(auto&x:S){double v;if(fscanf(f,"%lf",&v)!=1)return 2;x=(float)v;}
  for(auto&x:R){double v;if(fscanf(f,"%lf",&v)!=1)return 2;x=(float)v;}
  int m;if(fscanf(f,"%d",&m)!=1)return 2;pred.assign(n,{});succ.assign(n,{});
  for(int e=0;e<m;e++){int u,v;if(fscanf(f,"%d %d",&u,&v)!=2)return 2;u--;v--;succ[u].push_back(v);pred[v].push_back(u);}
  lo.resize(n);hi.resize(n);for(int i=0;i<n;i++)if(fscanf(f,"%d %d",&lo[i],&hi[i])!=2)return 2;fclose(f);
  vector<int>c(n);FILE*g=fopen(argv[2],"r");for(int k=0;k<n;k++){if(fscanf(g,"%d",&c[k])!=1)return 3;c[k]--;}fclose(g);
  double F,G,E;ll C;if(!evalOrder(c,F,C,G,E)){fprintf(stderr,"input order invalid\n");return 4;}
  double U=Qs+100.0*(n-1);auto pts=[&](double F){return 100*exp(F)/U;};
  double F0=F,bestF=F;vector<int>best=c;double t0=nowS();mt19937_64 rng(12345);
  double mu=1.0;
  auto polish=[&](vector<int>x){ // max-DP with mu bisection, repeated to fixpoint
    double Fx,Gx,Ex;ll Cx;evalOrder(x,Fx,Cx,Gx,Ex);if(Cx>B)return; 
    for(int ps=0;ps<6;ps++){double v;double invQG=1.0/(Qs+Gx);vector<int>r=bsDP(x,K,invQG,1.0,v);double F1,G1,E1;ll C1;evalOrder(r,F1,C1,G1,E1);
      if(C1>B){double a=1,b=2;vector<int>bb=x;double bF=Fx;for(int it=0;it<20;it++){vector<int>r2=bsDP(x,K,invQG,b,v);double F2,G2,E2;ll C2;evalOrder(r2,F2,C2,G2,E2);if(C2<=B){if(F2>bF){bF=F2;bb=r2;}break;}a=b;b*=2;}
        for(int it=0;it<8;it++){double md=.5*(a+b);vector<int>r2=bsDP(x,K,invQG,md,v);double F2,G2,E2;ll C2;evalOrder(r2,F2,C2,G2,E2);if(C2<=B){b=md;if(F2>bF){bF=F2;bb=r2;}}else a=md;}
        r=bb;evalOrder(r,F1,C1,G1,E1);}
      if(F1>Fx+1e-12){x=r;Fx=F1;Gx=G1;Cx=C1;}else break;}
    if(Fx>bestF){bestF=Fx;best=x;}
  };
  for(int s=0;s<sweeps;s++){
    double T=sweeps>1?Thi*pow(Tlo/Thi,(double)s/(sweeps-1)):Thi;
    vector<int>x=bsSample(c,K,1.0/(Qs+G),mu,1.0/T,rng);
    double F1,G1,E1;ll C1;if(!evalOrder(x,F1,C1,G1,E1)){fprintf(stderr,"BUG sample invalid\n");return 5;}
    if(C1>B){mu*=1.03;} else {mu=max(1.0,mu/1.01);}
    c=x;F=F1;G=G1;C=C1;
    if(C<=B&&F>bestF){bestF=F;best=c;}
    if((s+1)%pe==0||s==sweeps-1)polish(c);
    if((s+1)%pe==0)fprintf(stderr,"s=%d T=%.2e mu=%.3f cur pts=%.5f C/B=%.5f best pts=%.5f (%.2fs)\n",s,T,mu,pts(F),(double)C/B,pts(bestF),nowS()-t0);
  }
  fprintf(stderr,"final %.5f -> %.5f (%+.4f%%) time %.2fs\n",pts(F0),pts(bestF),100*(bestF-F0),nowS()-t0);
  printf("%.6f %.6f\n",pts(F0),pts(bestF));
}
