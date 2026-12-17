// ev INST OUT [OUT2 ...]: per output print points, ln terms: lnQG, cost/B, 0.002E, S/edge, R/edge, smith/B
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N; ll L0; double B; vector<double> Q; vector<ll> O,pin,pout; vector<vector<float>> S,R; int M; vector<pair<int,int>> P; vector<int> l,r;
static char buf[1<<25];
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); 
  if(fscanf(f,"%d %lld %lf",&N,&L0,&B)!=3) return 1;
  Q.resize(N);O.resize(N);pin.resize(N);pout.resize(N);
  for(int i=0;i<N;i++){ if(fscanf(f,"%lf %lld %lld %lld",&Q[i],&O[i],&pin[i],&pout[i])!=4) return 1;}
  S.assign(N,vector<float>(N));R.assign(N,vector<float>(N));
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){double x; if(fscanf(f,"%lf",&x)!=1) return 1; S[i][j]=x;}
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){double x; if(fscanf(f,"%lf",&x)!=1) return 1; R[i][j]=x;}
  if(fscanf(f,"%d",&M)!=1) return 1; P.resize(M); for(auto&e:P){ if(fscanf(f,"%d %d",&e.first,&e.second)!=2) return 1; e.first--; e.second--;}
  l.resize(N); r.resize(N); for(int i=0;i<N;i++){ if(fscanf(f,"%d %d",&l[i],&r[i])!=2) return 1;}
  fclose(f);
  double Qs=0; for(double q:Q) Qs+=q; double U=Qs+100.0*(N-1);
  // smith min cost
  vector<int> sm(N); iota(sm.begin(),sm.end(),0);
  sort(sm.begin(),sm.end(),[&](int a,int b){ return (__int128)O[a]*pin[b] < (__int128)O[b]*pin[a];});
  auto costOf=[&](const vector<int>&o){ long double T=L0,c=0; for(int k=0;k<N;k++){ int a=o[k]; c+=(long double)pin[a]*T+(long double)pout[a]*O[a]; T+=O[a];} return (double)c; };
  double smc=costOf(sm);
  // corr S,R
  double sx=0,sy=0,sxx=0,syy=0,sxy=0; ll cnt=0;
  for(int i=0;i<N;i++)for(int j=0;j<N;j++) if(i!=j){ double x=S[i][j],y=R[i][j]; sx+=x;sy+=y;sxx+=x*x;syy+=y*y;sxy+=x*y;cnt++;}
  double mx=sx/cnt,my=sy/cnt; double cov=sxy/cnt-mx*my, vx=sxx/cnt-mx*mx, vy=syy/cnt-my*my;
  printf("# N=%d M=%d smith/B=%.4f corrSR=%.4f meanS=%.2f meanR=%.4f Qsum=%.1f\n",N,M,smc/B,cov/sqrt(vx*vy),mx,my,Qs);
  for(int a=2;a<argc;a++){
    FILE*g=fopen(argv[a],"r"); vector<int> o; int x; while(g && fscanf(g,"%d",&x)==1) o.push_back(x-1); if(g) fclose(g);
    bool ok=(int)o.size()==N; vector<int> pos(N,-1);
    if(ok) for(int k=0;k<N;k++){ if(o[k]<0||o[k]>=N||pos[o[k]]>=0){ok=false;break;} pos[o[k]]=k;}
    if(ok) for(auto&e:P) if(pos[e.first]>=pos[e.second]) ok=false;
    if(ok) for(int i=0;i<N;i++) if(pos[i]+1<l[i]||pos[i]+1>r[i]) ok=false;
    double c=ok?costOf(o):0; if(ok && c>B) ok=false;
    if(!ok){ printf("%s INVALID\n",argv[a]); continue;}
    double G=0,E=0; for(int k=0;k+1<N;k++){ G+=S[o[k]][o[k+1]]; E+=R[o[k]][o[k+1]]; }
    double pts=100*(Qs+G)/U*exp(-c/B)*exp(-0.002*E);
    printf("%s pts=%.5f lnQG=%.6f cB=%.6f rE=%.6f Sedge=%.3f Redge=%.4f log=%.6f\n",argv[a],pts,log(Qs+G),c/B,0.002*E,G/(N-1),E/(N-1),log(pts));
  }
}
