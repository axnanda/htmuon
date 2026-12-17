// st INST OUT : structure stats of a solution
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"r"); int n; ll L0,B; if(fscanf(f,"%d %lld %lld",&n,&L0,&B)!=3)return 1;
 vector<double>Q(n);vector<ll>O(n),PI(n),PO(n);
 for(int i=0;i<n;i++)if(fscanf(f,"%lf %lld %lld %lld",&Q[i],&O[i],&PI[i],&PO[i])!=4)return 1;
 vector<double>S(n*n),R(n*n); for(auto&x:S)if(fscanf(f,"%lf",&x)!=1)return 1; for(auto&x:R)if(fscanf(f,"%lf",&x)!=1)return 1;
 int m; if(fscanf(f,"%d",&m)!=1)return 1; vector<pair<int,int>>E(m); for(auto&e:E){if(fscanf(f,"%d %d",&e.first,&e.second)!=2)return 1;e.first--;e.second--;}
 vector<int>lo(n),hi(n); for(int i=0;i<n;i++)if(fscanf(f,"%d %d",&lo[i],&hi[i])!=2)return 1; fclose(f);
 FILE*g=fopen(argv[2],"r"); vector<int>p(n),pos(n); for(int k=0;k<n;k++){if(fscanf(g,"%d",&p[k])!=1)return 1;p[k]--;pos[p[k]]=k;} fclose(g);
 double G=0; for(int k=0;k+1<n;k++)G+=S[p[k]*n+p[k+1]];
 double rc=argc>3?atof(argv[3]):0.002*G; // R in S-units
 auto v=[&](int i,int j){return S[i*n+j]-rc*R[i*n+j];};
 // smith rank
 vector<int>id(n);iota(id.begin(),id.end(),0); stable_sort(id.begin(),id.end(),[&](int i,int j){return (__int128)O[i]*PI[j]<(__int128)O[j]*PI[i];});
 vector<int>sr(n); for(int k=0;k<n;k++)sr[id[k]]=k;
 // ranks of solution arcs among out-arcs / in-arcs
 vector<int>rk; vector<int>rkin; double sv=0;
 for(int k=0;k+1<n;k++){int i=p[k],j=p[k+1]; double x=v(i,j); sv+=x; int r=0,ri=0; for(int t=0;t<n;t++){if(t!=i&&v(i,t)>x)r++; if(t!=j&&v(t,j)>x)ri++;} rk.push_back(r); rkin.push_back(ri);}
 sort(rk.begin(),rk.end()); sort(rkin.begin(),rkin.end());
 auto q=[&](vector<int>&a,double f){return a[(int)(f*(a.size()-1))];};
 printf("G %.0f meanS %.2f mean v' %.2f (R price %.1f S-units)\n",G,G/(n-1),sv/(n-1),rc);
 printf("out-rank quantiles 10/25/50/75/90/max: %d %d %d %d %d %d\n",q(rk,.1),q(rk,.25),q(rk,.5),q(rk,.75),q(rk,.9),rk.back());
 printf("in-rank  quantiles 10/25/50/75/90/max: %d %d %d %d %d %d\n",q(rkin,.1),q(rkin,.25),q(rkin,.5),q(rkin,.75),q(rkin,.9),rkin.back());
 // displacement vs smith
 vector<int>d; for(int i=0;i<n;i++)d.push_back(abs(pos[i]-sr[i])); sort(d.begin(),d.end());
 printf("|pos-smithRank| quantiles 50/75/90/99/max: %d %d %d %d %d\n",q(d,.5),q(d,.75),q(d,.9),q(d,.99),d.back());
 // smith rank step of arcs
 vector<int>st; for(int k=0;k+1<n;k++)st.push_back(sr[p[k+1]]-sr[p[k]]); vector<int>sa=st; for(auto&x:sa)x=abs(x); sort(sa.begin(),sa.end());
 printf("|smith step| per arc quantiles 50/75/90/99/max: %d %d %d %d %d\n",q(sa,.5),q(sa,.75),q(sa,.9),q(sa,.99),sa.back());
 // best possible per-node: top-1 out v'
 double top1=0,top2=0,top3=0,top5=0; for(int i=0;i<n;i++){vector<double>a; for(int t=0;t<n;t++)if(t!=i)a.push_back(v(i,t)); sort(a.rbegin(),a.rend()); top1+=a[0];top2+=a[1];top3+=a[2];top5+=a[4];}
 printf("mean v' of k-th best out-arc: 1st %.1f 2nd %.1f 3rd %.1f 5th %.1f\n",top1/n,top2/n,top3/n,top5/n);
 // windows / prec
 int full=0; for(int i=0;i<n;i++)full+=lo[i]==1&&hi[i]==n; printf("full windows %d, M %d\n",full,m);
 // O, pin stats
 double co=0; { double a=0,b=0,aa=0,bb=0,ab=0; for(int i=0;i<n;i++){a+=O[i];b+=PI[i];aa+=1.0*O[i]*O[i];bb+=1.0*PI[i]*PI[i];ab+=1.0*O[i]*PI[i];} a/=n;b/=n;co=(ab/n-a*b)/sqrt((aa/n-a*a)*(bb/n-b*b)); }
 printf("corr(O,pin) %.3f\n",co);
}
