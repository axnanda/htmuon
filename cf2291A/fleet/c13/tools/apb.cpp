// apb INST [OUT...]: assignment-problem upper bound of the pairing value v=S/den-0.002R (den from first OUT or Q+55(N-1))
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int N; ll L0; double B; vector<double> Q; vector<ll> O,pin,pout; vector<vector<double>> S,R;
// Hungarian for max weight (min of -w), square n
double hung(const vector<vector<double>>&a,int n,vector<int>&ans){ // minimize
  const double INF=1e18; vector<double> u(n+1),v(n+1); vector<int> p(n+1),way(n+1);
  for(int i=1;i<=n;i++){ p[0]=i; int j0=0; vector<double> minv(n+1,INF); vector<char> used(n+1,0);
    do{ used[j0]=1; int i0=p[j0],j1=0; double delta=INF;
      for(int j=1;j<=n;j++) if(!used[j]){ double cur=a[i0-1][j-1]-u[i0]-v[j]; if(cur<minv[j]){minv[j]=cur;way[j]=j0;} if(minv[j]<delta){delta=minv[j];j1=j;} }
      for(int j=0;j<=n;j++) if(used[j]){u[p[j]]+=delta;v[j]-=delta;} else minv[j]-=delta;
      j0=j1; } while(p[j0]!=0);
    do{ int j1=way[j0]; p[j0]=p[j1]; j0=j1;} while(j0);
  }
  ans.assign(n,-1); for(int j=1;j<=n;j++) if(p[j]) ans[p[j]-1]=j-1;
  double c=0; for(int i=0;i<n;i++) c+=a[i][ans[i]]; return c;
}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); if(fscanf(f,"%d %lld %lf",&N,&L0,&B)!=3) return 1;
  Q.resize(N);O.resize(N);pin.resize(N);pout.resize(N);
  for(int i=0;i<N;i++) if(fscanf(f,"%lf %lld %lld %lld",&Q[i],&O[i],&pin[i],&pout[i])!=4) return 1;
  S.assign(N,vector<double>(N)); R=S;
  for(auto&r:S) for(auto&x:r) if(fscanf(f,"%lf",&x)!=1) return 1;
  for(auto&r:R) for(auto&x:r) if(fscanf(f,"%lf",&x)!=1) return 1;
  fclose(f);
  double Qs=0; for(double q:Q) Qs+=q;
  double den=Qs+55.0*(N-1);
  vector<int> o;
  if(argc>2){ FILE*g=fopen(argv[2],"r"); int x; while(fscanf(g,"%d",&x)==1) o.push_back(x-1); fclose(g);
    double G=0; for(int k=0;k+1<N;k++) G+=S[o[k]][o[k+1]]; den=Qs+G; }
  vector<int> sm(N); iota(sm.begin(),sm.end(),0); sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)O[a]*pin[b]<(__int128)O[b]*pin[a];});
  vector<int> rk(N); for(int k=0;k<N;k++) rk[sm[k]]=k;
  auto val=[&](int i,int j){ return S[i][j]/den-0.002*R[i][j]; };
  // path value of solution
  if(!o.empty()){ double pv=0; for(int k=0;k+1<N;k++) pv+=val(o[k],o[k+1]); printf("solution pair sum %.6f (den %.1f)\n",pv,den); }
  for(int D: {500,200,100,50,25,10}){
    int n=N+1; vector<vector<double>> a(n,vector<double>(n,1e3));
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) if(i!=j && abs(rk[i]-rk[j])<=D) a[i][j]=-val(i,j);
    for(int i=0;i<N;i++){ a[i][N]=0; a[N][i]=0; }
    vector<int> ans; double c=hung(a,n,ans);
    // count cycles
    vector<char> vis(n,0); int cyc=0; for(int i=0;i<n;i++) if(!vis[i]){cyc++; int u=i; while(!vis[u]){vis[u]=1;u=ans[u];}}
    printf("AP bound band D=%d: %.6f  cycles %d\n",D,-c,cyc);
  }
}
