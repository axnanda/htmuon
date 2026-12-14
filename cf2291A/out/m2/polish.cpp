// standalone window-DP polish: polish INSTANCE PERM K -> prints before/after points
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int n; ll L0,B; vector<double> Q; vector<ll> O,PI,PO; vector<vector<double>> S,R; vector<int> lo,hi; vector<vector<char>> anc;
double Qs;
double score(const vector<int>&p, ll*Cout=nullptr){ double G=0,E=0; ll C=0,T=L0; for(int k=0;k<n;k++){int a=p[k]; C+=PI[a]*T+PO[a]*O[a]; T+=O[a]; if(k){G+=S[p[k-1]][a];E+=R[p[k-1]][a];}} if(Cout)*Cout=C; return log(Qs+G)-(double)C/B-0.002*E; }
int main(int argc,char**argv){ ifstream f(argv[1]); f>>n>>L0>>B; Q.resize(n);O.resize(n);PI.resize(n);PO.resize(n); Qs=0; for(int i=0;i<n;i++){f>>Q[i]>>O[i]>>PI[i]>>PO[i];Qs+=Q[i];}
 S.assign(n,vector<double>(n));R=S; for(auto&r:S)for(auto&x:r)f>>x; for(auto&r:R)for(auto&x:r)f>>x; int m; f>>m; anc.assign(n,vector<char>(n,0)); vector<pair<int,int>> ed(m); for(auto&e:ed){f>>e.first>>e.second;e.first--;e.second--;anc[e.second][e.first]=1;}
 for(int k=0;k<n;k++)for(int i=0;i<n;i++)if(anc[i][k])for(int j=0;j<n;j++)if(anc[k][j])anc[i][j]=1;
 lo.resize(n);hi.resize(n); for(int i=0;i<n;i++){f>>lo[i]>>hi[i];}
 ifstream g(argv[2]); vector<int>p(n); for(auto&x:p){g>>x;x--;} int K=atoi(argv[3]);
 ll C; double F0=score(p,&C), F=F0; int improved=0;
 vector<double> dp; vector<signed char> par;
 bool any=true; int sweeps=0;
 while(any){ any=false; sweeps++;
  for(int a=0;a+2<=n;a++){ int k=min(K,n-a); if(k<2)break;
   double G=0; for(int i=1;i<n;i++)G+=S[p[i-1]][p[i]]; double lam=1.0/(Qs+G);
   ll T=L0; for(int i=0;i<a;i++)T+=O[p[i]];
   vector<int> e(p.begin()+a,p.begin()+a+k); vector<int> pm(k,0); for(int i=0;i<k;i++)for(int j=0;j<k;j++)if(anc[e[i]][e[j]])pm[i]|=1<<j;
   vector<ll> om(1<<k,0); for(int s=1;s<(1<<k);s++){int b=__builtin_ctz(s); om[s]=om[s&(s-1)]+O[e[b]];}
   dp.assign((size_t)k<<k,-1e300); par.assign((size_t)k<<k,-1);
   auto ev=[&](int x,int y){return lam*S[x][y]-0.002*R[x][y];};
   for(int j=0;j<k;j++){ if(pm[j])continue; if(a+1<lo[e[j]]||a+1>hi[e[j]])continue; dp[((size_t)(1<<j))*k+j]=(a?ev(p[a-1],e[j]):0)-(double)(PI[e[j]]*T)/B; }
   for(int s=1;s<(1<<k);s++){ int pc=__builtin_popcount(s); int posn=a+pc+1; for(int l=0;l<k;l++){ double v=dp[(size_t)s*k+l]; if(v<-1e299)continue; for(int j=0;j<k;j++){ if(s>>j&1)continue; if((pm[j]&s)!=pm[j])continue; if(posn<lo[e[j]]||posn>hi[e[j]])continue; double nv=v+ev(e[l],e[j])-(double)(PI[e[j]]*(T+om[s]))/B; size_t id=(size_t)(s|1<<j)*k+j; if(nv>dp[id]){dp[id]=nv;par[id]=l;} } } }
   int full=(1<<k)-1; double bv=-1e300; int bl=-1; for(int l=0;l<k;l++){ double v=dp[(size_t)full*k+l]; if(v<-1e299)continue; if(a+k<n)v+=ev(e[l],p[a+k]); if(v>bv){bv=v;bl=l;} }
   if(bl<0)continue; vector<int> q=p; int s=full,l=bl; for(int t=k-1;t>=0;t--){ q[a+t]=e[l]; int pl=par[(size_t)s*k+l]; s^=1<<l; l=pl; }
   ll C2; double F2=score(q,&C2); if(C2<=B&&F2>F+1e-12){ p=q;F=F2;any=true;improved++; }
  } }
 printf("%.6f %.6f gain%% %.5f moves %d sweeps %d\n",100*exp(F0)/(Qs+100.0*(n-1)),100*exp(F)/(Qs+100.0*(n-1)),100*(exp(F-F0)-1),improved,sweeps);
}
