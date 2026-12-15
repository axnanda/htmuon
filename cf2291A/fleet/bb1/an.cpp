// analyzer: an INSTANCE OUTPUT  -> one line: N M smith/B cost/B S/edge R/edge points valid
// an INSTANCE -          -> instance stats only (smith/B, cost of identity irrelevant)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(int argc,char**argv){
    if(argc<2){fprintf(stderr,"usage: an INSTANCE [OUTPUT]\n");return 2;}
    FILE*f=fopen(argv[1],"r");if(!f)return 2;
    int n;ll L0,B;if(fscanf(f,"%d %lld %lld",&n,&L0,&B)!=3)return 2;
    vector<double>q(n);vector<ll>O(n),pin(n),pout(n);double Q=0;
    for(int i=0;i<n;i++){if(fscanf(f,"%lf %lld %lld %lld",&q[i],&O[i],&pin[i],&pout[i])!=4)return 2;Q+=q[i];}
    vector<float>S((size_t)n*n),R((size_t)n*n);
    for(size_t i=0;i<(size_t)n*n;i++){double x;if(fscanf(f,"%lf",&x)!=1)return 2;S[i]=(float)x;}
    for(size_t i=0;i<(size_t)n*n;i++){double x;if(fscanf(f,"%lf",&x)!=1)return 2;R[i]=(float)x;}
    int m;if(fscanf(f,"%d",&m)!=1)return 2;vector<pair<int,int>>E(m);
    for(auto&e:E){if(fscanf(f,"%d %d",&e.first,&e.second)!=2)return 2;e.first--;e.second--;}
    vector<int>lo(n),hi(n);for(int i=0;i<n;i++)if(fscanf(f,"%d %d",&lo[i],&hi[i])!=2)return 2;
    fclose(f);
    auto costOf=[&](const vector<int>&o){__int128 c=0;ll T=L0;for(int k=0;k<n;k++){int a=o[k];c+=(__int128)pin[a]*T+(__int128)pout[a]*O[a];T+=O[a];}return (ll)c;};
    vector<int>sm(n);iota(sm.begin(),sm.end(),0);
    stable_sort(sm.begin(),sm.end(),[&](int i,int j){return (__int128)O[i]*pin[j]<(__int128)O[j]*pin[i];});
    double smith=(double)costOf(sm)/(double)B;
    int full=0,narrow=0;double ww=0;for(int i=0;i<n;i++){if(lo[i]==1&&hi[i]==n)full++;ww+=hi[i]-lo[i]+1;}
    if(argc<3||string(argv[2])=="-"){printf("N=%d M=%d smith/B=%.5f full=%.3f meanW=%.3f smithC=%lld B=%lld\n",n,m,smith,(double)full/n,ww/n/n,costOf(sm),B);return 0;}
    FILE*g=fopen(argv[2],"r");if(!g){printf("N=%d M=%d smith/B=%.5f cost/B=nan S/e=nan R/e=nan pts=0 valid=0\n",n,m,smith);return 0;}
    vector<int>o;int x;while(fscanf(g,"%d",&x)==1)o.push_back(x-1);fclose(g);
    bool ok=(int)o.size()==n;vector<int>pos(n,-1);
    if(ok)for(int k=0;k<n;k++){int a=o[k];if(a<0||a>=n||pos[a]>=0||k+1<lo[a]||k+1>hi[a]){ok=false;break;}pos[a]=k;}
    if(ok)for(auto&e:E)if(pos[e.first]>=pos[e.second]){ok=false;break;}
    double G=0,Ee=0;ll C=0;
    if((int)o.size()==n){bool inr=true;for(int a:o)if(a<0||a>=n)inr=false;if(inr){C=costOf(o);for(int k=0;k+1<n;k++){G+=S[(size_t)o[k]*n+o[k+1]];Ee+=R[(size_t)o[k]*n+o[k+1]];}}}
    bool sok=ok;if(C>B)ok=false;
    double U=Q+100.0*(n-1);
    double pts=ok?100.0*(U==0?1.0:(Q+G)/U)*exp(-(double)C/(double)B)*exp(-0.002*Ee):0.0;
    if(argc>3){printf("%lld %d\n",C,(int)sok);return 0;}  // raw: cost, valid-ignoring-budget
    printf("N=%d M=%d smith/B=%.5f cost/B=%.5f S/e=%.2f R/e=%.4f pts=%.4f valid=%d\n",n,m,smith,(double)C/(double)B,G/(n-1),Ee/(n-1),pts,(int)ok);
}
