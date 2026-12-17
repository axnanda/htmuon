// gpx INST A B : alternating-cycle crossover between two orders (as in the solver's hI); report best child vs parents
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int N; ll L0; ll B; vector<double> Q; vector<ll> O,pin,pout; vector<vector<float>> S,R; int M; vector<vector<int>> preds; vector<int> lo,hi; double Qs;
bool evalOrd(const vector<int>&o,double&F){
  vector<int> pos(N,-1); for(int k=0;k<N;k++){ if(o[k]<0||o[k]>=N||pos[o[k]]>=0) return false; pos[o[k]]=k; }
  for(int v=0;v<N;v++) for(int u:preds[v]) if(pos[u]>=pos[v]) return false;
  for(int i=0;i<N;i++) if(pos[i]+1<lo[i]||pos[i]+1>hi[i]) return false;
  long double T=L0,c=0; double G=0,E=0; for(int k=0;k<N;k++){ int a=o[k]; c+=(long double)pin[a]*T+(long double)pout[a]*O[a]; T+=O[a]; if(k+1<N){G+=S[a][o[k+1]];E+=R[a][o[k+1]];} }
  if((double)c>(double)B) return false; F=log(Qs+G)-(double)c/(double)B-0.002*E; return true; }
vector<int> rd(const char*fn){ vector<int> o; FILE*g=fopen(fn,"r"); int x; while(fscanf(g,"%d",&x)==1) o.push_back(x-1); fclose(g); return o; }
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); if(fscanf(f,"%d %lld %lld",&N,&L0,&B)!=3) return 1;
  Q.resize(N);O.resize(N);pin.resize(N);pout.resize(N);
  for(int i=0;i<N;i++) if(fscanf(f,"%lf %lld %lld %lld",&Q[i],&O[i],&pin[i],&pout[i])!=4) return 1;
  S.assign(N,vector<float>(N)); R=S;
  for(auto&r:S) for(auto&x:r){double y; if(fscanf(f,"%lf",&y)!=1) return 1; x=y;}
  for(auto&r:R) for(auto&x:r){double y; if(fscanf(f,"%lf",&y)!=1) return 1; x=y;}
  if(fscanf(f,"%d",&M)!=1) return 1; preds.assign(N,{}); for(int e=0;e<M;e++){int u,v; if(fscanf(f,"%d %d",&u,&v)!=2) return 1; preds[v-1].push_back(u-1);}
  lo.resize(N);hi.resize(N); for(int i=0;i<N;i++) if(fscanf(f,"%d %d",&lo[i],&hi[i])!=2) return 1; fclose(f);
  Qs=0; for(double q:Q) Qs+=q;
  vector<int> A=rd(argv[2]),Y=rd(argv[3]); double FA,FY; evalOrd(A,FA); evalOrd(Y,FY);
  int n=N; vector<int> hA(n+1),hB(n+1),hP(n+1),hT(n+2),hS(n+2); vector<char> hV(n+1);
  hA[n]=A[0];hB[n]=Y[0]; for(int k=0;k+1<n;k++){hA[A[k]]=A[k+1];hB[Y[k]]=Y[k+1];} hA[A[n-1]]=n;hB[Y[n-1]]=n;
  int common=0; for(int u=0;u<=n;u++) common+=hA[u]==hB[u];
  int c=0,t=0; for(int u=0;u<=n;u++) hP[hB[u]]=u,hV[u]=hA[u]==hB[u];
  for(int s=0;s<=n;s++) if(!hV[s]){ hS[c++]=t; int u=s; do hV[u]=1,hT[t++]=u,u=hP[hA[u]]; while(u!=s&&t<=n);} hS[c]=t;
  printf("parents F %.6f %.6f  common succ %d/%d  alt cycles %d\n",FA,FY,common,n+1,c);
  // single cycle flips and best
  double best=max(FA,FY); int nvalid=0,nbetter=0;
  auto tg=[&](int j){ for(int i=hS[j];i<hS[j+1];i++) swap(hA[hT[i]],hB[hT[i]]); };
  auto test=[&](double&F)->bool{ vector<int> o; int v=hA[n]; while(v!=n&&(int)o.size()<n){o.push_back(v);v=hA[v];} if((int)o.size()!=n||v!=n) return false; return evalOrd(o,F); };
  for(int j=0;j<c;j++){ tg(j); double F; if(test(F)){nvalid++; if(F>max(FA,FY)+1e-12) nbetter++; best=max(best,F);} tg(j); }
  printf("single flips: valid %d better-than-both %d  best child %.6f (gain over best parent %+.4f%%)\n",nvalid,nbetter,best,100*(best-max(FA,FY)));
}
