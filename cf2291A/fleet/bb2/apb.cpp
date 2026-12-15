// apb.cpp — decoupled relaxation bound: assignment (successor) relaxation for ln(Q+G)-0.002E  +  pairwise cost lower bound.
// usage: apb INSTANCE [ORDER]
// UB = [ln(Q+G*) - G*/(Q+G*) + AP(G*)] - Clb/B, AP over arcs a->b allowed by windows (lo_b<=hi_a+1, hi_b>=lo_a+1) and precedence
// (b not an ancestor of a; a->b skipping a forced intermediate is still allowed), with a dummy start/end node.
// Clb = constant part + sum over unordered pairs of (forced order ? O_a pin_b : min(O_a pin_b, O_b pin_a)),
// forced = precedence path or hi_a < lo_b (tightened windows).
#include <bits/stdc++.h>
using namespace std;typedef long long ll;
int n;ll L0,B;vector<ll>O,PI,PO;double Qs;vector<double>S,R;vector<int>lo,hi;
// Hungarian (min cost), square matrix a[1..N][1..N]
static double hung(int N,const vector<vector<double>>&a,vector<int>&asg){
  vector<double>u(N+1),v(N+1);vector<int>p(N+1),way(N+1);
  for(int i=1;i<=N;i++){p[0]=i;int j0=0;vector<double>minv(N+1,1e18);vector<char>used(N+1,0);
    do{used[j0]=1;int i0=p[j0],j1=0;double d=1e18;
      for(int j=1;j<=N;j++)if(!used[j]){double cur=a[i0][j]-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}if(minv[j]<d){d=minv[j];j1=j;}}
      for(int j=0;j<=N;j++)if(used[j]){u[p[j]]+=d;v[j]-=d;}else minv[j]-=d;j0=j1;}while(p[j0]!=0);
    do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
  asg.assign(N+1,0);for(int j=1;j<=N;j++)asg[p[j]]=j;
  double c=0;for(int i=1;i<=N;i++)c+=a[i][asg[i]];return c;
}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r");if(fscanf(f,"%d %lld %lld",&n,&L0,&B)!=3)return 2;
  O.resize(n);PI.resize(n);PO.resize(n);Qs=0;
  for(int i=0;i<n;i++){double q;if(fscanf(f,"%lf %lld %lld %lld",&q,&O[i],&PI[i],&PO[i])!=4)return 2;Qs+=q;}
  S.resize((size_t)n*n);R.resize((size_t)n*n);for(auto&x:S)if(fscanf(f,"%lf",&x)!=1)return 2;for(auto&x:R)if(fscanf(f,"%lf",&x)!=1)return 2;
  int m;if(fscanf(f,"%d",&m)!=1)return 2;vector<vector<int>>sc(n),pr(n);
  for(int e=0;e<m;e++){int u,v;if(fscanf(f,"%d %d",&u,&v)!=2)return 2;u--;v--;sc[u].push_back(v);pr[v].push_back(u);}
  lo.resize(n);hi.resize(n);for(int i=0;i<n;i++)if(fscanf(f,"%d %d",&lo[i],&hi[i])!=2)return 2;fclose(f);
  vector<int>deg(n),topo;for(int i=0;i<n;i++)deg[i]=pr[i].size();for(int i=0;i<n;i++)if(!deg[i])topo.push_back(i);
  for(size_t h=0;h<topo.size();h++)for(int v:sc[topo[h]])if(--deg[v]==0)topo.push_back(v);
  vector<bitset<512>>reach(n),anc(n);
  for(int t=n-1;t>=0;t--){int u=topo[t];for(int v:sc[u]){reach[u]|=reach[v];reach[u][v]=1;}}
  for(int t=0;t<n;t++){int v=topo[t];for(int u:pr[v]){anc[v]|=anc[u];anc[v][u]=1;}}
  for(int it=0;it<100;it++){bool ch=false;
    for(int t=0;t<n;t++){int v=topo[t];int nl=max(lo[v],(int)anc[v].count()+1);for(int u:pr[v])nl=max(nl,lo[u]+1);if(nl!=lo[v]){lo[v]=nl;ch=true;}}
    for(int t=n-1;t>=0;t--){int u=topo[t];int nh=min(hi[u],n-(int)reach[u].count());for(int v:sc[u])nh=min(nh,hi[v]-1);if(nh!=hi[u]){hi[u]=nh;ch=true;}}
    if(!ch)break;}
  // cost lower bound
  long double clb=0;for(int i=0;i<n;i++)clb+=(long double)PO[i]*O[i]+(long double)PI[i]*L0;
  long double smith=clb;
  for(int a=0;a<n;a++)for(int b=a+1;b<n;b++){
    long double ab=(long double)O[a]*PI[b],ba=(long double)O[b]*PI[a];smith+=min(ab,ba);
    bool fab=reach[a][b]||hi[a]<lo[b],fba=reach[b][a]||hi[b]<lo[a];
    clb+= fab?ab:(fba?ba:min(ab,ba));}
  // AP bound on gain part, node n = dummy (start/end)
  int N=n+1;double Gs=0.85*100*(n-1);double ubg=0;double Gap=0,Eap=0;
  for(int it=0;it<6;it++){
    vector<vector<double>>a(N+1,vector<double>(N+1,1e9));
    double iq=1.0/(Qs+Gs);
    for(int i=0;i<n;i++)for(int j=0;j<n;j++){if(i==j)continue;if(reach[j][i])continue;if(lo[j]>hi[i]+1||hi[j]<lo[i]+1)continue;
      a[i+1][j+1]=-(S[(size_t)i*n+j]*iq-0.002*R[(size_t)i*n+j]);}
    for(int j=0;j<n;j++){if(lo[j]==1)a[N][j+1]=0;if(hi[j]==n)a[j+1][N]=0;}
    vector<int>asg;double c=hung(N,a,asg);
    Gap=0;Eap=0;for(int i=1;i<=n;i++){int j=asg[i];if(j<=n&&j>=1){Gap+=S[(size_t)(i-1)*n+j-1];Eap+=R[(size_t)(i-1)*n+j-1];}}
    ubg=log(Qs+Gs)-Gs/(Qs+Gs)+(-c);
    if(fabs(Gap-Gs)<1e-3)break;Gs=Gap;}
  double U=Qs+100.0*(n-1);
  double ubF=ubg-(double)(clb/B);
  printf("AP: S/edge %.2f R/edge %.4f | smith/B %.5f Clb/B %.5f | UB pts %.4f",Gap/(n-1),Eap/(n-1),(double)(smith/B),(double)(clb/B),100*exp(ubF)/U);
  if(argc>2){vector<int>o(n);FILE*g=fopen(argv[2],"r");for(int k=0;k<n;k++){if(fscanf(g,"%d",&o[k])!=1)return 3;o[k]--;}fclose(g);
    ll c=0,T=L0;double G=0,E=0;for(int k=0;k<n;k++){int i=o[k];c+=PI[i]*T+PO[i]*O[i];T+=O[i];if(k){G+=S[(size_t)o[k-1]*n+i];E+=R[(size_t)o[k-1]*n+i];}}
    double F=log(Qs+G)-(double)c/B-0.002*E;printf(" | order pts %.4f gap %.2f%%",100*exp(F)/U,100*(ubF-F));}
  printf("\n");
}
