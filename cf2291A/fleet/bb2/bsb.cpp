// bsb.cpp — Balas–Simonetti DP over BLOCKS of the current order (units of s consecutive agents, random offset).
// usage: bsb INSTANCE ORDER K rounds [smax]
// Each round: pick block size s in 1..smax and offset r; units = maximal runs of s consecutive agents of the current order;
// exact DP over N_K(units) (each unit moves < K units), true cost/windows/precedence, mu searched for Cost<=B.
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
struct Unit{int st,sz,first,last;ll so,sp,ic;double iv;int loU,hiU;};
// DP over units u=1..M (1-based), returns order of agents
static vector<int> dpUnits(const vector<int>&c,const vector<Unit>&U,int K,double invQG,double mu,bool&ok){
  int M=U.size()-1;const int H=K-1,NX=1<<H,NL=2*K,NS=K+1;
  vector<double>dpv((size_t)NS*NX*NL,-INFINITY);vector<signed char>from((size_t)(M+2)*NX*NL,0);
  auto idx=[&](int m,int X,int off){return ((size_t)m*NX+X)*NL+(off+K);};
  auto sid=[&](int m,int X,int off){return ((size_t)(m%NS)*NX+X)*NL+(off+K);};
  vector<ll>preO(M+2,0);vector<int>preS(M+2,0);for(int u=1;u<=M;u++){preO[u]=preO[u-1]+U[u].so;preS[u]=preS[u-1]+U[u].sz;}
  // unit of each agent
  vector<int>uof(n);for(int u=1;u<=M;u++)for(int t=0;t<U[u].sz;t++)uof[c[U[u].st+t]]=u;
  vector<unsigned>pm(M+2,0);
  for(int u=1;u<=M;u++)for(int t=0;t<U[u].sz;t++){int a=c[U[u].st+t];for(int v:pred[a]){int pu=uof[v];if(pu==u)continue;int d=u-pu;if(d<=0){ok=false;return c;}if(d<=K-1)pm[u]|=1u<<(d-1);}}
  vector<ll>sumO(NX);vector<int>sumS(NX);
  const double muB=mu/(double)B;
  dpv[sid(1,0,-1)]=0.0;
  for(int m=1;m<=M;m++){
    sumO[0]=0;sumS[0]=0;for(int X=1;X<NX;X++){int b=__builtin_ctz(X);int j=m+b+1;sumO[X]=sumO[X&(X-1)]+(j<=M?U[j].so:0);sumS[X]=sumS[X&(X-1)]+(j<=M?U[j].sz:0);}
    for(int X=0;X<NX;X++){
      int hb=X?32-__builtin_clz(X):0;if(X&&m+hb>M)continue;
      int p=preS[m-1]+sumS[X]+1;ll T=L0+preO[m-1]+sumO[X];
      // precompute transitions for this (m,X)
      int cnt=0;int dd[32];double base[32];int fa[32];
      for(int d=0;d<K;d++){
        if(d>0&&(X>>(d-1)&1))continue;int j=m+d;if(j>M)break;
        const Unit&u=U[j];if(p<u.loU||p>u.hiU)continue;
        bool okp=true;for(unsigned t=pm[j];t;t&=t-1){int e=__builtin_ctz(t)+1;int ix=j-e;if(ix<m)continue;if(ix==m){okp=false;break;}if(!(X>>(ix-m-1)&1)){okp=false;break;}}
        if(!okp)continue;
        dd[cnt]=d;base[cnt]=u.iv-muB*((double)u.sp*(double)T+(double)u.ic);fa[cnt]=u.first;cnt++;
      }
      if(!cnt)continue;
      for(int off=-K;off<K;off++){
        if(off==0)continue;if(off>0&&!(X>>(off-1)&1))continue;
        double cur=dpv[sid(m,X,off)];if(cur==-INFINITY)continue;
        int li=m+off;int la=(li>=1&&li<=M)?U[li].last:-1;
        for(int t=0;t<cnt;t++){
          int d=dd[t];double w=la<0?0.0:(double)S[la*n+fa[t]]*invQG-0.002*(double)R[la*n+fa[t]];
          double v=cur+w+base[t];
          int nm,nX,noff;
          if(d==0){int tt=__builtin_ctz(~(unsigned)X);nm=m+1+tt;nX=X>>(tt+1);noff=-(1+tt);}else{nm=m;nX=X|(1<<(d-1));noff=d;}
          size_t id=sid(nm,nX,noff);if(v>dpv[id]){dpv[id]=v;from[idx(nm,nX,noff)]=(signed char)off;}
        }
      }
    }
    size_t b0=(size_t)(m%NS)*NX*NL;fill(dpv.begin()+b0,dpv.begin()+b0+(size_t)NX*NL,-INFINITY);
  }
  int bo=0;double bv=-INFINITY;for(int off=-K;off<0;off++){double v=dpv[sid(M+1,0,off)];if(v>bv){bv=v;bo=off;}}
  if(bv==-INFINITY){ok=false;return c;}
  vector<int>units(M);int m=M+1,X=0,off=bo;
  for(int q=M;q>=1;q--){int j=m+off;units[q-1]=j;int poff=from[idx(m,X,off)];
    if(off>0)X&=~(1<<(off-1));else{int t=-off-1;int pm_=m-1-t;X=(X<<(t+1))|((1<<t)-1);m=pm_;}off=poff;}
  vector<int>res;res.reserve(n);for(int j:units)for(int t=0;t<U[j].sz;t++)res.push_back(c[U[j].st+t]);
  ok=true;return res;
}
static vector<Unit> mkUnits(const vector<int>&c,int s,int r,double invQG){
  vector<Unit>U(1);int st=0;
  auto add=[&](int a,int b){ // agents c[a..b)
    Unit u;u.st=a;u.sz=b-a;u.first=c[a];u.last=c[b-1];u.so=0;u.sp=0;u.ic=0;u.iv=0;u.loU=-1000000;u.hiU=1000000;
    for(int t=a;t<b;t++){int x=c[t];u.ic+=u.so*PI[x];u.so+=O[x];u.sp+=PI[x];int ofs=t-a;u.loU=max(u.loU,lo[x]-ofs);u.hiU=min(u.hiU,hi[x]-ofs);
      if(t>a){int y=c[t-1];u.iv+=(double)S[y*n+x]*invQG-0.002*(double)R[y*n+x];}}
    U.push_back(u);};
  if(r>0){add(0,min(r,n));st=min(r,n);}
  while(st<n){int e=min(n,st+s);add(st,e);st=e;}
  return U;
}
int main(int argc,char**argv){
  if(argc<5){fprintf(stderr,"usage: bsb INSTANCE ORDER K rounds [smax]\n");return 2;}
  int K=atoi(argv[3]);int rounds=atoi(argv[4]);int smax=argc>5?atoi(argv[5]):4;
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
  double F,G,E;ll C;if(!evalOrder(c,F,C,G,E)||C>B){fprintf(stderr,"input order invalid\n");return 4;}
  double Uu=Qs+100.0*(n-1);auto pts=[&](double F){return 100*exp(F)/Uu;};
  double F0=F;double t0=nowS();mt19937 rng(7);int imp=0;
  for(int rd=0;rd<rounds;rd++){
    int s=1+rng()%smax;int r=s>1?rng()%s:0;double invQG=1.0/(Qs+G);
    auto U=mkUnits(c,s,r,invQG);bool ok;
    auto tryMu=[&](double mu,vector<int>&o,double&F1,ll&C1,double&G1,double&E1)->bool{o=dpUnits(c,U,K,invQG,mu,ok);if(!ok)return false;return evalOrder(o,F1,C1,G1,E1);};
    vector<int>o;double F1,G1,E1;ll C1;if(!tryMu(1.0,o,F1,C1,G1,E1))continue;
    vector<int>bo=c;double bF=F;double bG=G,bE=E;ll bC=C;
    if(C1<=B){if(F1>bF){bF=F1;bo=o;bG=G1;bE=E1;bC=C1;}}
    else{double a=1,b=2;for(int it=0;it<20;it++){tryMu(b,o,F1,C1,G1,E1);if(C1<=B){if(F1>bF){bF=F1;bo=o;bG=G1;bE=E1;bC=C1;}break;}a=b;b*=2;}
      for(int it=0;it<6;it++){double md=.5*(a+b);tryMu(md,o,F1,C1,G1,E1);if(C1<=B){b=md;if(F1>bF){bF=F1;bo=o;bG=G1;bE=E1;bC=C1;}}else a=md;}}
    if(bF>F+1e-12){c=bo;F=bF;G=bG;E=bE;C=bC;imp++;fprintf(stderr,"round %d s=%d r=%d -> pts %.5f\n",rd,s,r,pts(F));}
  }
  fprintf(stderr,"final %.5f -> %.5f (%+.4f%%) improvements %d time %.2fs\n",pts(F0),pts(F),100*(F-F0),imp,nowS()-t0);
  printf("%.6f %.6f\n",pts(F0),pts(F));
}
