// ana.cpp — instance / solution analysis for the constrained regime.
// usage: ana INSTANCE [ORDER]
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(int argc,char**argv){
  if(argc<2){fprintf(stderr,"usage: ana INSTANCE [ORDER]\n");return 2;}
  FILE*f=fopen(argv[1],"r");int n;ll L0,B;if(fscanf(f,"%d %lld %lld",&n,&L0,&B)!=3)return 2;
  vector<double>Q(n);vector<ll>O(n),PI(n),PO(n);
  for(int i=0;i<n;i++){if(fscanf(f,"%lf %lld %lld %lld",&Q[i],&O[i],&PI[i],&PO[i])!=4)return 2;}
  vector<vector<double>>S(n,vector<double>(n)),R(n,vector<double>(n));
  for(auto&r:S)for(auto&x:r)if(fscanf(f,"%lf",&x)!=1)return 2;
  for(auto&r:R)for(auto&x:r)if(fscanf(f,"%lf",&x)!=1)return 2;
  int m;if(fscanf(f,"%d",&m)!=1)return 2;vector<vector<int>>sc(n),pr(n);
  for(int e=0;e<m;e++){int u,v;if(fscanf(f,"%d %d",&u,&v)!=2)return 2;u--;v--;sc[u].push_back(v);pr[v].push_back(u);}
  vector<int>lo(n),hi(n);for(int i=0;i<n;i++)if(fscanf(f,"%d %d",&lo[i],&hi[i])!=2)return 2;
  fclose(f);
  vector<int>lo0=lo,hi0=hi;
  // topo + closure
  vector<int>deg(n),topo;for(int i=0;i<n;i++)deg[i]=pr[i].size();for(int i=0;i<n;i++)if(!deg[i])topo.push_back(i);
  for(size_t h=0;h<topo.size();h++)for(int v:sc[topo[h]])if(--deg[v]==0)topo.push_back(v);
  vector<bitset<512>>reach(n),anc(n);
  for(int t=n-1;t>=0;t--){int u=topo[t];for(int v:sc[u]){reach[u]|=reach[v];reach[u][v]=1;}}
  for(int t=0;t<n;t++){int v=topo[t];for(int u:pr[v]){anc[v]|=anc[u];anc[v][u]=1;}}
  int red=0;for(int u=0;u<n;u++){bitset<512>ds;for(int v:sc[u])ds[v]=1;for(int v:sc[u])if(!(ds&anc[v]).any())red++;}
  // iterate window tightening to fixpoint (lo via preds, hi via succs) + count-based bounds
  for(int it=0;it<50;it++){bool ch=false;
    for(int t=0;t<n;t++){int v=topo[t];int nl=max(lo[v],(int)anc[v].count()+1);for(int u:pr[v])nl=max(nl,lo[u]+1);if(nl!=lo[v]){lo[v]=nl;ch=true;}}
    for(int t=n-1;t>=0;t--){int u=topo[t];int nh=min(hi[u],n-(int)reach[u].count());for(int v:sc[u])nh=min(nh,hi[v]-1);if(nh!=hi[u]){hi[u]=nh;ch=true;}}
    if(!ch)break;}
  vector<int>w(n),w0(n);for(int i=0;i<n;i++){w[i]=hi[i]-lo[i]+1;w0[i]=hi0[i]-lo0[i]+1;}
  auto q=[&](vector<int>v,double p){sort(v.begin(),v.end());return v[min(n-1,(int)(p*n))];};
  int full=0;for(int i=0;i<n;i++)full+=(w0[i]==n);
  printf("N=%d M=%d reducedM=%d full0=%.3f\n",n,m,red,(double)full/n);
  printf("width0 q10 %d q25 %d q50 %d q75 %d q90 %d | tightened q10 %d q25 %d q50 %d q75 %d q90 %d\n",q(w0,.1),q(w0,.25),q(w0,.5),q(w0,.75),q(w0,.9),q(w,.1),q(w,.25),q(w,.5),q(w,.75),q(w,.9));
  // band: agents whose (tightened) window contains k
  vector<int>band(n+2,0);for(int i=0;i<n;i++)for(int k=lo[i];k<=hi[i];k++)band[k]++;
  int mx=0;double mean=0;for(int k=1;k<=n;k++){mx=max(mx,band[k]);mean+=band[k];}mean/=n;
  // band among narrow agents only (width < n/2)
  vector<int>bandN(n+2,0);int nN=0;for(int i=0;i<n;i++)if(w[i]<n/2){nN++;for(int k=lo[i];k<=hi[i];k++)bandN[k]++;}
  int mxN=0;double meanN=0;for(int k=1;k<=n;k++){mxN=max(mxN,bandN[k]);meanN+=bandN[k];}meanN/=n;
  printf("band all: mean %.1f max %d | narrow agents %d band mean %.1f max %d\n",mean,mx,nN,meanN,mxN);
  // precedence density: pairs comparable
  ll comp=0;for(int i=0;i<n;i++)comp+=reach[i].count();
  printf("comparable pairs frac %.4f\n",2.0*comp/((double)n*(n-1)));
  // Smith cost
  auto costOf=[&](const vector<int>&ord){ll c=0,T=L0;for(int i:ord){c+=PI[i]*T+PO[i]*O[i];T+=O[i];}return c;};
  vector<int>sm(n);iota(sm.begin(),sm.end(),0);stable_sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)O[a]*PI[b]<(__int128)O[b]*PI[a];});
  ll cs=costOf(sm);
  double qs=0;for(double x:Q)qs+=x;
  printf("smith/B=%.5f Qmean=%.2f\n",(double)cs/B,qs/n);
  if(argc>=3){
    FILE*g=fopen(argv[2],"r");vector<int>ord(n);for(int k=0;k<n;k++){if(fscanf(g,"%d",&ord[k])!=1)return 3;ord[k]--;}fclose(g);
    ll c=costOf(ord);double G=0,E=0;for(int k=0;k+1<n;k++){G+=S[ord[k]][ord[k+1]];E+=R[ord[k]][ord[k+1]];}
    double U=qs+100.0*(n-1);double pts=100*(qs+G)/U*exp(-(double)c/B)*exp(-0.002*E);
    // per-agent slack in window
    double ms=0;int atEdge=0;for(int k=0;k<n;k++){int i=ord[k];int p=k+1;atEdge+=(p==lo[i]||p==hi[i])&&w[i]<n/2;}
    printf("order: S/edge=%.3f R/edge=%.4f C/B=%.5f (C-smith)/B=%.5f pts=%.5f narrowAtEdge=%d\n",G/(n-1),E/(n-1),(double)c/B,(double)(c-cs)/B,pts,atEdge);
    // decomposition of log points
    printf("logterms: ln((Q+G)/U)=%.5f  -C/B=%.5f  -0.002E=%.5f\n",log((qs+G)/U),-(double)c/B,-0.002*E);
  }
}
