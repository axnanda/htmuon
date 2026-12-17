// ap INST [Rprice] : assignment bound on v' = S - Rprice*R (path => n-1 arcs + dummy); prints mean v' of AP
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"r"); int n; ll L0,B; if(fscanf(f,"%d %lld %lld",&n,&L0,&B)!=3)return 1;
 vector<double>Q(n);vector<ll>O(n),PI(n),PO(n);
 for(int i=0;i<n;i++)if(fscanf(f,"%lf %lld %lld %lld",&Q[i],&O[i],&PI[i],&PO[i])!=4)return 1;
 vector<double>S(n*n),R(n*n); for(auto&x:S)if(fscanf(f,"%lf",&x)!=1)return 1; for(auto&x:R)if(fscanf(f,"%lf",&x)!=1)return 1; fclose(f);
 double rp=argc>2?atof(argv[2]):87.0;
 int N=n+1; // node n = dummy (start/end)
 vector<vector<double>>a(N+1,vector<double>(N+1,0));
 for(int i=0;i<N;i++)for(int j=0;j<N;j++){double c; if(i==j)c=1e9; else if(i==n||j==n)c=0; else c=-(S[i*n+j]-rp*R[i*n+j]); a[i+1][j+1]=c;}
 // hungarian (min cost), 1-indexed
 vector<double>u(N+1),v(N+1); vector<int>p(N+1),way(N+1);
 for(int i=1;i<=N;i++){p[0]=i;int j0=0;vector<double>minv(N+1,1e18);vector<char>used(N+1,false);
  do{used[j0]=true;int i0=p[j0],j1=0;double delta=1e18;for(int j=1;j<=N;j++)if(!used[j]){double cur=a[i0][j]-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}if(minv[j]<delta){delta=minv[j];j1=j;}}
  for(int j=0;j<=N;j++)if(used[j]){u[p[j]]+=delta;v[j]-=delta;}else minv[j]-=delta;j0=j1;}while(p[j0]!=0);
  do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
 double tot=0; int cyc=0; vector<int>nx(N); for(int j=1;j<=N;j++)nx[p[j]-1]=j-1;
 double sS=0,sR=0; for(int i=0;i<n;i++)if(nx[i]!=n){tot+=S[i*n+nx[i]]-rp*R[i*n+nx[i]];sS+=S[i*n+nx[i]];sR+=R[i*n+nx[i]];}
 vector<char>vis(N,0); for(int i=0;i<N;i++)if(!vis[i]){cyc++;int j=i;while(!vis[j]){vis[j]=1;j=nx[j];}}
 printf("AP: sum v' %.1f mean per arc (n-1) %.2f  meanS %.2f meanR %.4f cycles %d\n",tot,tot/(n-1),sS/(n-1),sR/(n-1),cyc);
}
