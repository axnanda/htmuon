// sc INST OUT : prints "pts lnG E CB valid" (full validity check like the local scorer)
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"r"); int n; ll L0,B; if(fscanf(f,"%d %lld %lld",&n,&L0,&B)!=3)return 1;
 vector<double>Q(n);vector<ll>O(n),PI(n),PO(n);
 for(int i=0;i<n;i++)if(fscanf(f,"%lf %lld %lld %lld",&Q[i],&O[i],&PI[i],&PO[i])!=4)return 1;
 vector<double>S(n*n),R(n*n); for(auto&x:S)if(fscanf(f,"%lf",&x)!=1)return 1; for(auto&x:R)if(fscanf(f,"%lf",&x)!=1)return 1;
 int m; if(fscanf(f,"%d",&m)!=1)return 1; vector<pair<int,int>>E(m); for(auto&e:E){if(fscanf(f,"%d %d",&e.first,&e.second)!=2)return 1;e.first--;e.second--;}
 vector<int>lo(n),hi(n); for(int i=0;i<n;i++)if(fscanf(f,"%d %d",&lo[i],&hi[i])!=2)return 1; fclose(f);
 double Qs=0;for(double q:Q)Qs+=q;
 FILE*g=fopen(argv[2],"r"); vector<int>p(n),pos(n,-1); bool ok=g!=nullptr;
 for(int k=0;k<n&&ok;k++){int v; if(fscanf(g,"%d",&v)!=1||v<1||v>n){ok=false;break;} v--; if(pos[v]>=0){ok=false;break;} pos[v]=k; p[k]=v; if(k+1<lo[v]||k+1>hi[v])ok=false;}
 if(ok){int extra; if(fscanf(g,"%d",&extra)==1)ok=false;}
 if(g)fclose(g);
 if(ok)for(auto&e:E)if(pos[e.first]>=pos[e.second])ok=false;
 ll c=0,ctx=L0; double G=0,Er=0;
 if(ok){for(int k=0;k<n;k++){int u=p[k];c+=PI[u]*ctx+PO[u]*O[u];ctx+=O[u]; if(k+1<n){G+=S[u*n+p[k+1]];Er+=R[u*n+p[k+1]];}} if(c>B)ok=false;}
 if(!ok){printf("0 0 0 0 0\n");return 0;}
 double U=Qs+100.0*(n-1); double pts=100*(Qs+G)/U*exp(-(double)c/B)*exp(-0.002*Er);
 printf("%.10f %.7f %.5f %.7f 1\n",pts,log(Qs+G),Er,(double)c/B);
}
