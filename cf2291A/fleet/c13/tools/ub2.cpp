// ub2 INST OUT: upper bound on lin. objective  sum v(edges) - (C-Csmith)/B  via AP with per-edge displacement charge
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int N; ll L0; double B; vector<double> Q; vector<ll> O,pin,pout; vector<vector<double>> S,R;
double hung(const vector<vector<double>>&a,int n,vector<int>&ans){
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
  vector<int> o; { FILE*g=fopen(argv[2],"r"); int x; while(fscanf(g,"%d",&x)==1) o.push_back(x-1); fclose(g);}
  double G=0,E=0; for(int k=0;k+1<N;k++){ G+=S[o[k]][o[k+1]]; E+=R[o[k]][o[k+1]]; }
  double den=Qs+G;
  vector<int> sm(N); iota(sm.begin(),sm.end(),0); sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)O[a]*pin[b]<(__int128)O[b]*pin[a];});
  vector<int> rk(N); for(int k=0;k<N;k++) rk[sm[k]]=k;
  auto costOf=[&](const vector<int>&oo){ long double T=L0,c=0; for(int k=0;k<N;k++){ int a=oo[k]; c+=(long double)pin[a]*T+(long double)pout[a]*O[a]; T+=O[a];} return (double)c; };
  double cs=costOf(sm), co=costOf(o);
  auto val=[&](int i,int j){ return S[i][j]/den-0.002*R[i][j]; };
  double pv=0; for(int k=0;k+1<N;k++) pv+=val(o[k],o[k+1]);
  printf("solution: pair %.6f  costexcess %.6f  F %.6f\n",pv,(co-cs)/B,pv-(co-cs)/B);
  // LB_i(delta): cheapest |delta| inversions
  vector<vector<double>> LBR(N),LBL(N);
  for(int i=0;i<N;i++){ vector<double> wr,wl; for(int j=0;j<N;j++) if(j!=i){ double w=fabs((double)O[i]*pin[j]-(double)O[j]*pin[i])/B; if(rk[j]>rk[i]) wr.push_back(w); else wl.push_back(w);} 
    sort(wr.begin(),wr.end()); sort(wl.begin(),wl.end());
    LBR[i].assign(wr.size()+1,0); for(size_t k=0;k<wr.size();k++) LBR[i][k+1]=LBR[i][k]+wr[k];
    LBL[i].assign(wl.size()+1,0); for(size_t k=0;k<wl.size();k++) LBL[i][k+1]=LBL[i][k]+wl[k]; }
  auto LB=[&](int i,int d)->double{ if(d>0){ if(d>=(int)LBR[i].size()) return 1e9; return LBR[i][d];} if(d<0){ d=-d; if(d>=(int)LBL[i].size()) return 1e9; return LBL[i][d];} return 0; };
  // check: true displacement LB of solution
  { vector<int> pos(N); for(int k=0;k<N;k++) pos[o[k]]=k; double s=0; for(int i=0;i<N;i++) s+=0.5*LB(i,pos[i]-rk[i]); printf("solution: 0.5*sum LB(disp) %.6f (<= costexcess)\n",s); }
  for(double fac: {0.25,0.5}){
    int n=N+1; vector<vector<double>> a(n,vector<double>(n,1e3));
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) if(i!=j){
      int D=rk[j]-rk[i]; double best=1e9;
      // delta_b = delta_a + 1 - D ; search delta_a in [min(0,D-1), max(0,D-1)]
      int lo=min(0,D-1),hi=max(0,D-1);
      for(int da=lo;da<=hi;da++){ double c=fac*(LB(i,da)+LB(j,da+1-D)); if(c<best) best=c; }
      a[i][j]=-(val(i,j)-best);
    }
    for(int i=0;i<N;i++){ a[i][N]=0; a[N][i]=0; }
    vector<int> ans; double c=hung(a,n,ans);
    printf("UB (fac %.2f): %.6f   gap to solution F: %.6f\n",fac,-c,-c-(pv-(co-cs)/B));
  }
}
