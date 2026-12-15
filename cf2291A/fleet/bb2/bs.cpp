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

static vector<int> bsLex(const vector<int>&c,int K,double invQG,ll&costOut){
  const int H=K-1;const int NX=1<<H;const int NL=2*K;const int NS=K+1;
  vector<ll>dc((size_t)NS*NX*NL,LLONG_MAX);vector<double>dv((size_t)NS*NX*NL,-INFINITY);
  vector<signed char>from((size_t)(n+2)*NX*NL,0);
  auto idx=[&](int m,int X,int off){return ((size_t)m*NX+X)*NL+(off+K);};
  auto sid=[&](int m,int X,int off){return ((size_t)(m%NS)*NX+X)*NL+(off+K);};
  vector<ll>pre(n+2,0);for(int i=1;i<=n;i++)pre[i]=pre[i-1]+O[c[i-1]];
  vector<int>cpos(n);for(int i=1;i<=n;i++)cpos[c[i-1]]=i;
  vector<unsigned>pm(n+2,0);
  for(int j=1;j<=n;j++){int a=c[j-1];for(int u:pred[a]){int d=j-cpos[u];if(d<=K-1)pm[j]|=1u<<(d-1);}}
  vector<ll>sumO(NX);
  auto w=[&](int a,int b)->double{ if(a<0)return 0.0; return (double)S[a*n+b]*invQG-0.002*(double)R[a*n+b];};
  dc[sid(1,0,-1)]=0;dv[sid(1,0,-1)]=0;
  for(int m=1;m<=n;m++){
    sumO[0]=0;for(int X=1;X<NX;X++){int b=__builtin_ctz(X);int j=m+b+1;sumO[X]=sumO[X&(X-1)]+(j<=n?O[c[j-1]]:0);}
    for(int X=0;X<NX;X++){
      int hb=X?32-__builtin_clz(X):0; if(m+hb>n&&X)continue;
      int p=m+__builtin_popcount(X);ll T=L0+pre[m-1]+sumO[X];
      for(int off=-K;off<K;off++){
        if(off>0&&!(X>>(off-1)&1))continue; if(off==0)continue;
        size_t cs=sid(m,X,off);ll cc=dc[cs];if(cc==LLONG_MAX)continue;double cv=dv[cs];
        int li=m+off;int la=(li>=1&&li<=n)?c[li-1]:-1;
        for(int d=0;d<K;d++){
          if(d>0&&(X>>(d-1)&1))continue;int j=m+d;if(j>n)break;int b=c[j-1];
          if(p<lo[b]||p>hi[b])continue;
          bool ok=true;for(unsigned t=pm[j];t;t&=t-1){int e=__builtin_ctz(t)+1;int ix=j-e;if(ix<m)continue;if(ix==m){ok=false;break;}if(!(X>>(ix-m-1)&1)){ok=false;break;}}
          if(!ok)continue;
          ll nc=cc+PI[b]*T;double nv=cv+w(la,b);
          int nm,nX,noff;
          if(d==0){int t=__builtin_ctz(~(unsigned)X);nm=m+1+t;nX=X>>(t+1);noff=-(1+t);}else{nm=m;nX=X|(1<<(d-1));noff=d;}
          size_t id=sid(nm,nX,noff);
          if(nc<dc[id]||(nc==dc[id]&&nv>dv[id])){dc[id]=nc;dv[id]=nv;from[idx(nm,nX,noff)]=(signed char)off;}
        }
      }
    }
    size_t b0=(size_t)(m%NS)*NX*NL;fill(dc.begin()+b0,dc.begin()+b0+(size_t)NX*NL,LLONG_MAX);fill(dv.begin()+b0,dv.begin()+b0+(size_t)NX*NL,-INFINITY);
  }
  int bo=0;ll bc=LLONG_MAX;double bv=-INFINITY;for(int off=-K;off<0;off++){size_t s2=sid(n+1,0,off);if(dc[s2]<bc||(dc[s2]==bc&&dv[s2]>bv)){bc=dc[s2];bv=dv[s2];bo=off;}}
  costOut=bc;if(bc==LLONG_MAX)return c;
  vector<int>res(n);int m=n+1,X=0,off=bo;
  for(int p=n;p>=1;p--){int j=m+off;res[p-1]=c[j-1];int poff=from[idx(m,X,off)];
    if(off>0){X&=~(1<<(off-1));}else{int t=-off-1;int pm_=m-1-t;X=(X<<(t+1))|((1<<t)-1);m=pm_;}off=poff;}
  return res;
}
int main(int argc,char**argv){
  if(argc<3){fprintf(stderr,"usage: bs INSTANCE ORDER [K] [passes]\n");return 2;}
  int K=argc>3?atoi(argv[3]):8;int passes=argc>4?atoi(argv[4]):20;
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
  double F0=F;double t0=nowS();
  fprintf(stderr,"start F=%.6f pts=%.5f C/B=%.6f K=%d\n",F,pts(F),(double)C/B,K);
  if(getenv("LEX")){for(int ps=0;ps<passes;ps++){ll cc;vector<int>r=bsLex(c,K,1.0/(Qs+G),cc);double F1,G1,E1;ll C1;evalOrder(r,F1,C1,G1,E1);
      fprintf(stderr,"lex pass %d F pts=%.5f C/B=%.9f C-B=%lld\n",ps,pts(F1),(double)C1/B,C1-B);if(C1<=B&&F1>F+1e-12){c=r;F=F1;G=G1;E=E1;C=C1;}else break;}
    fprintf(stderr,"final gain %.4f%%  pts %.5f -> %.5f  time %.2fs\n",100*(F-F0),pts(F0),pts(F),nowS()-t0);printf("%.6f %.6f\n",pts(F0),pts(F));return 0;}
  for(int ps=0;ps<passes;ps++){
    double invQG=1.0/(Qs+G);
    // mu search: try mu=1; if infeasible, bisect upward
    double v;vector<int>r=bsDP(c,K,invQG,1.0,v);
    double F1,G1,E1;ll C1;bool ok=evalOrder(r,F1,C1,G1,E1);
    if(!ok){fprintf(stderr,"BUG: dp returned invalid order\n");return 5;}
    double muUsed=1.0;
    if(C1>B){
      double lo_=1.0,hi_=2.0;vector<int>best=c;double bestF=F;
      for(int it=0;it<30;it++){vector<int>r2=bsDP(c,K,invQG,hi_,v);double F2,G2,E2;ll C2;evalOrder(r2,F2,C2,G2,E2);if(C2<=B)break;lo_=hi_;hi_*=2;if(hi_>1e6)break;}
      for(int it=0;it<14;it++){double mid=0.5*(lo_+hi_);vector<int>r2=bsDP(c,K,invQG,mid,v);double F2,G2,E2;ll C2;evalOrder(r2,F2,C2,G2,E2);
        if(C2<=B){hi_=mid;if(F2>bestF){bestF=F2;best=r2;}}else lo_=mid;}
      {vector<int>r2=bsDP(c,K,invQG,hi_,v);double F2,G2,E2;ll C2;evalOrder(r2,F2,C2,G2,E2);if(C2<=B&&F2>bestF){bestF=F2;best=r2;}}
      r=best;evalOrder(r,F1,C1,G1,E1);muUsed=hi_;
    }
    fprintf(stderr,"pass %d mu=%.4f F=%.6f pts=%.5f C/B=%.6f (%.2fs)\n",ps,muUsed,F1,pts(F1),(double)C1/B,nowS()-t0);
    if(F1>F+1e-12){c=r;F=F1;G=G1;E=E1;C=C1;}else break;
  }
  fprintf(stderr,"final gain %.4f%%  pts %.5f -> %.5f  time %.2fs\n",100*(F-F0),pts(F0),pts(F),nowS()-t0);
  if(getenv("OUT")){FILE*o=fopen(getenv("OUT"),"w");for(int k=0;k<n;k++)fprintf(o,"%d%c",c[k]+1,k+1<n?' ':'\n');fclose(o);}
  printf("%.6f %.6f\n",pts(F0),pts(F));
}
