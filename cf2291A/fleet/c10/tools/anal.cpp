// anal INST OUT1 [OUT2...]: per output: valid, G, E, C/B, Smith/B, zero-S arcs, mean S, mean R, log terms
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int n; ll L0,B; vector<double>Q; vector<ll>O,PI,PO; vector<float>S,R; vector<int>lo,hi; vector<pair<int,int>>E;
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"r"); fscanf(f,"%d %lld %lld",&n,&L0,&B); Q.resize(n);O.resize(n);PI.resize(n);PO.resize(n);
 for(int i=0;i<n;i++)fscanf(f,"%lf %lld %lld %lld",&Q[i],&O[i],&PI[i],&PO[i]);
 S.resize(n*n);R.resize(n*n); for(auto&x:S)fscanf(f,"%f",&x); for(auto&x:R)fscanf(f,"%f",&x);
 int m; fscanf(f,"%d",&m); E.resize(m); for(auto&e:E){fscanf(f,"%d %d",&e.first,&e.second);e.first--;e.second--;}
 lo.resize(n);hi.resize(n); for(int i=0;i<n;i++)fscanf(f,"%d %d",&lo[i],&hi[i]); fclose(f);
 vector<int>id(n);iota(id.begin(),id.end(),0); stable_sort(id.begin(),id.end(),[&](int i,int j){return (__int128)O[i]*PI[j]<(__int128)O[j]*PI[i];});
 ll ctx=L0,sc=0; for(int i:id){sc+=PI[i]*ctx+PO[i]*O[i];ctx+=O[i];}
 double Qs=0;for(double q:Q)Qs+=q;
 for(int a=2;a<argc;a++){
  FILE*g=fopen(argv[a],"r"); vector<int>p(n); for(int k=0;k<n;k++){if(fscanf(g,"%d",&p[k])!=1){printf("%s short\n",argv[a]);return 0;}p[k]--;} fclose(g);
  ll c=0;ctx=L0; double G=0,Er=0; int z=0; for(int k=0;k<n;k++){int u=p[k];c+=PI[u]*ctx+PO[u]*O[u];ctx+=O[u]; if(k+1<n){G+=S[u*n+p[k+1]];Er+=R[u*n+p[k+1]];z+=S[u*n+p[k+1]]==0;}}
  double U=Qs+100.0*(n-1); double pts=100*(Qs+G)/U*exp(-(double)c/B)*exp(-0.002*Er);
  printf("%-40s pts %.4f lnG %.5f E %.3f 0.002E %.5f C/B %.5f smith/B %.5f excess %.5f zeroArcs %d meanS %.2f meanR %.4f\n",argv[a],pts,log(Qs+G),Er,0.002*Er,(double)c/B,(double)sc/B,(double)(c-sc)/B,z,G/(n-1),Er/(n-1));
 }
}
