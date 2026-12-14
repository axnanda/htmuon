// offline: window DP polish of a solution. usage: wdp INST OUT K
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int n; ll L0,B; vector<double> Q; vector<ll> O,PI,PO_; vector<vector<double>> S,R; vector<int> lo,hi; vector<vector<char>> before;
int main(int argc,char**argv){ ifstream in(argv[1]); in>>n>>L0>>B; Q.resize(n);O.resize(n);PI.resize(n);PO_.resize(n); double Qs=0;
 for(int i=0;i<n;i++){in>>Q[i]>>O[i]>>PI[i]>>PO_[i];Qs+=Q[i];}
 S.assign(n,vector<double>(n));R=S; for(auto&r:S)for(auto&x:r)in>>x; for(auto&r:R)for(auto&x:r)in>>x;
 int m;in>>m; before.assign(n,vector<char>(n,0)); for(int e=0;e<m;e++){int u,v;in>>u>>v;before[u-1][v-1]=1;}
 lo.resize(n);hi.resize(n);for(int i=0;i<n;i++)in>>lo[i]>>hi[i];
 vector<int> p(n); ifstream o(argv[2]); for(int&x:p){o>>x;x--;} int K=atoi(argv[3]);
 auto eval=[&](double&G,double&E,ll&C){G=E=0;C=0;ll T=L0;for(int i=0;i<n;i++){C+=PI[p[i]]*T+PO_[p[i]]*O[p[i]];T+=O[p[i]];if(i){G+=S[p[i-1]][p[i]];E+=R[p[i-1]][p[i]];}}};
 double G,E;ll C; eval(G,E,C); auto F=[&](){return log(Qs+G)-(double)C/B-0.002*E;}; double F0=F(); printf("start F=%.6f pts=%.4f\n",F0,100*exp(F0)/(Qs+100.0*(n-1)));
 double t0=clock(); int passes=0;
 for(int pass=0;pass<50;pass++){ int improved=0; passes++;
  for(int s=0;s+K<=n;s++){ double iq=1.0/(Qs+G); auto V=[&](int a,int b){return S[a][b]*iq-0.002*R[a][b];};
   int el[16]; for(int t=0;t<K;t++)el[t]=p[s+t]; ll T0=L0; for(int i=0;i<s;i++)T0+=O[p[i]];
   int pm[16]; for(int j=0;j<K;j++){pm[j]=0;for(int i=0;i<K;i++)if(before[el[i]][el[j]])pm[j]|=1<<i;}
   ll osum[1<<12]; osum[0]=0; for(int mk=1;mk<(1<<K);mk++){int b=__builtin_ctz(mk);osum[mk]=osum[mk&(mk-1)]+O[el[b]];}
   static double dp[1<<12][12]; static signed char par[1<<12][12]; int full=(1<<K)-1;
   for(int mk=0;mk<=full;mk++)for(int j=0;j<K;j++)dp[mk][j]=-1e300;
   for(int j=0;j<K;j++){ if(pm[j])continue; int ps=s+1; if(ps<lo[el[j]]||ps>hi[el[j]])continue; dp[1<<j][j]=(s?V(p[s-1],el[j]):0)-(double)(PI[el[j]]*T0)/B; }
   for(int mk=1;mk<=full;mk++){int c=__builtin_popcount(mk);int ps=s+c+1; for(int l=0;l<K;l++){double d=dp[mk][l];if(d<-1e200)continue;
     for(int j=0;j<K;j++){ if(mk>>j&1)continue; if((pm[j]&mk)!=pm[j])continue; if(ps<lo[el[j]]||ps>hi[el[j]])continue;
       double v=d+V(el[l],el[j])-(double)(PI[el[j]]*(T0+osum[mk]))/B; if(v>dp[mk|1<<j][j]){dp[mk|1<<j][j]=v;par[mk|1<<j][j]=l;} } } }
   double best=-1e300;int bl=-1; for(int l=0;l<K;l++){double v=dp[full][l]+(s+K<n?V(el[l],p[s+K]):0); if(v>best){best=v;bl=l;}}
   // current value
   double cur=0;{ll T=T0;int prev=s?p[s-1]:-1;for(int t=0;t<K;t++){if(prev>=0)cur+=V(prev,el[t]);cur-=(double)(PI[el[t]]*T)/B;T+=O[el[t]];prev=el[t];} if(s+K<n)cur+=V(prev,p[s+K]);}
   if(best>cur+1e-12){ vector<int> np(K); int mk=full,l=bl; for(int t=K-1;t>=0;t--){np[t]=el[l];int pl=par[mk][l];mk^=1<<l;l=pl;}
     vector<int> old(p.begin()+s,p.begin()+s+K); double oG=G,oE=E;ll oC=C; double oF=F();
     for(int t=0;t<K;t++)p[s+t]=np[t]; eval(G,E,C); if(C>B||F()<=oF){for(int t=0;t<K;t++)p[s+t]=old[t];G=oG;E=oE;C=oC;} else improved++; }
  }
  if(!improved)break; }
 double F1=F(); printf("K=%d passes=%d time=%.2fs F=%.6f pts=%.4f gain=%.4f%%\n",K,passes,(clock()-t0)/CLOCKS_PER_SEC,F1,100*exp(F1)/(Qs+100.0*(n-1)),100*(exp(F1-F0)-1));
}
