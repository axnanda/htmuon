// beamdp.cpp: offline beam search over order ideals (prefix sets) for precedence-dense instances.
// usage: beamdp INST K [G0] [SCANW] > order      (K = beam width per level; G0 = gain used to linearize ln(Q+G))
// State = (placed set, last agent). Priority = edge values so far - (cost so far + Smith-relaxed cost of the rest)/B.
// Deduplicates identical (set,last). Prints the best complete order (1-based) and stats to stderr.
#include <bits/stdc++.h>
using namespace std; typedef long long ll; typedef unsigned long long ull;
static const int W8=8;
struct BS{ull w[W8];};
int n; ll L0,B; vector<double> Q; vector<ll> O,PI,PO; vector<float> S,R; vector<int> lo,hi;
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); int K=atoi(argv[2]); double G0=argc>3?atof(argv[3]):-1; int scanW=argc>4?atoi(argv[4]):120;
  fscanf(f,"%d %lld %lld",&n,&L0,&B); Q.resize(n);O.resize(n);PI.resize(n);PO.resize(n); double Qs=0;
  for(int i=0;i<n;i++){fscanf(f,"%lf %lld %lld %lld",&Q[i],&O[i],&PI[i],&PO[i]);Qs+=Q[i];}
  S.resize((size_t)n*n);R.resize((size_t)n*n); for(auto&x:S)fscanf(f,"%f",&x); for(auto&x:R)fscanf(f,"%f",&x);
  int m;fscanf(f,"%d",&m); vector<vector<int>> pr(n),su(n); for(int e=0;e<m;e++){int u,v;fscanf(f,"%d %d",&u,&v);u--;v--;su[u].push_back(v);pr[v].push_back(u);}
  lo.resize(n);hi.resize(n); for(int i=0;i<n;i++)fscanf(f,"%d %d",&lo[i],&hi[i]); fclose(f);
  // closure counts to tighten windows
  vector<int> indeg(n),topo; for(int v=0;v<n;v++){indeg[v]=pr[v].size();if(!indeg[v])topo.push_back(v);}
  for(size_t h=0;h<topo.size();h++)for(int w:su[topo[h]])if(--indeg[w]==0)topo.push_back(w);
  vector<bitset<512>> anc(n),des(n);
  for(int v:topo)for(int u:pr[v]){anc[v]|=anc[u];anc[v][u]=1;}
  for(int t=n-1;t>=0;t--){int u=topo[t];for(int w:su[u]){des[u]|=des[w];des[u][w]=1;}}
  for(int v:topo){lo[v]=max(lo[v],(int)anc[v].count()+1);for(int u:pr[v])lo[v]=max(lo[v],lo[u]+1);}
  for(int t=n-1;t>=0;t--){int u=topo[t];hi[u]=min(hi[u],n-(int)des[u].count());for(int w:su[u])hi[u]=min(hi[u],hi[w]-1);}
  vector<BS> pm(n); for(int v=0;v<n;v++){memset(pm[v].w,0,sizeof(pm[v].w));for(int u:pr[v])pm[v].w[u>>6]|=1ULL<<(u&63);}
  // deadline sets: agents with hi<=k must be placed after k steps
  vector<BS> dl(n+1); for(int k=0;k<=n;k++){memset(dl[k].w,0,sizeof(dl[k].w));for(int v=0;v<n;v++)if(hi[v]<=k)dl[k].w[v>>6]|=1ULL<<(v&63);}
  vector<int> sm(n); iota(sm.begin(),sm.end(),0); stable_sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)O[a]*PI[b]<(__int128)O[b]*PI[a];});
  vector<int> rk(n); for(int r=0;r<n;r++)rk[sm[r]]=r;
  ll smithC=0;{ll T=L0;for(int r=0;r<n;r++){int a=sm[r];smithC+=PI[a]*T+PO[a]*O[a];T+=O[a];}}
  if(G0<0)G0=60.0*(n-1);
  double iq=1.0/(Qs+G0);
  struct St{BS s;int last,base;ll cost,Osum;double val,rel;int par;};
  vector<St> cur,nxt; vector<vector<pair<int,int>>> hist; // per level: (parent index, agent)
  St s0; memset(s0.s.w,0,sizeof(s0.s.w)); s0.last=-1;s0.base=0;s0.cost=0;s0.Osum=0;s0.val=0;s0.rel=(double)smithC;s0.par=-1; cur.push_back(s0);
  hist.resize(n+1); hist[0].push_back({-1,-1});
  auto has=[&](const BS&b,int v){return (b.w[v>>6]>>(v&63))&1ULL;};
  size_t maxUniq=0; int truncLevels=0;
  for(int k=0;k<n;k++){
    nxt.clear();
    for(int si=0;si<(int)cur.size();si++){const St&st=cur[si];
      int pos=k+1; int scanned=0;
      for(int r=st.base;r<n&&scanned<scanW;r++){int y=sm[r]; if(has(st.s,y))continue; scanned++;
        if(lo[y]>pos||hi[y]<pos)continue;
        bool ok=true; for(int w=0;w<W8;w++)if(pm[y].w[w]&~st.s.w[w]){ok=false;break;} if(!ok)continue;
        BS ns=st.s; ns.w[y>>6]|=1ULL<<(y&63);
        for(int w=0;w<W8;w++)if(dl[pos].w[w]&~ns.w[w]){ok=false;break;} if(!ok)continue;
        // relaxed cost increment: O_y*pin(rem before y) - pin_y*O(rem before y), rem = unplaced excluding y, Smith-before y
        ll sO=0,sP=0; for(int q=st.base;q<r;q++){int z=sm[q]; if(!has(st.s,z)){sO+=O[z];sP+=PI[z];}}
        double drel=(double)O[y]*sP-(double)PI[y]*sO;
        ll T=L0+st.Osum; ll c=st.cost+PI[y]*T+PO[y]*O[y];
        // budget pruning below (relaxed total cost is a lower bound on the final cost)
        St t; t.s=ns; t.last=y; t.cost=c; t.Osum=st.Osum+O[y];
        t.val=st.val+(st.last>=0?S[(size_t)st.last*n+y]*iq-0.002*R[(size_t)st.last*n+y]:0.0);
        t.rel=st.rel+drel; t.par=si; if(t.rel>(double)B*(1+1e-12))continue;
        int b=st.base; if(b==r){b++; while(b<n&&has(ns,sm[b]))b++;} t.base=b;
        nxt.push_back(t);
      }
    }
    if(nxt.empty()){fprintf(stderr,"dead end at level %d\n",k);return 1;}
    // dedupe by (set,last): keep best val-cost
    auto pri=[&](const St&a){return a.val-a.rel/(double)B;};
    vector<int> idx(nxt.size()); iota(idx.begin(),idx.end(),0);
    sort(idx.begin(),idx.end(),[&](int a,int b){return pri(nxt[a])>pri(nxt[b]);});
    unordered_set<ull> seen; vector<St> keep; keep.reserve(min((size_t)K,nxt.size())); size_t uniq=0;
    for(int id:idx){const St&a=nxt[id]; ull h=1469598103934665603ULL; for(int w=0;w<W8;w++){h^=a.s.w[w];h*=1099511628211ULL;h^=h>>29;} h^=(ull)(a.last+1)*0x9E3779B97F4A7C15ULL;
      if(!seen.insert(h).second)continue; uniq++; if((int)keep.size()<K)keep.push_back(a);}
    if(uniq>maxUniq)maxUniq=uniq; if(uniq>(size_t)K)truncLevels++;
    hist[k+1].clear(); for(auto&a:keep)hist[k+1].push_back({a.par,a.last});
    cur.swap(keep);
  }
  // best complete: true objective
  int bi=-1; double bf=-1e300;
  for(int i=0;i<(int)cur.size();i++){ // reconstruct and evaluate exactly
    vector<int> ord(n); int idx=i; for(int k=n;k>=1;k--){ord[k-1]=hist[k][idx].second; idx=hist[k][idx].first;}
    double G=0,E=0; ll C=0,T=L0; for(int t=0;t<n;t++){int a=ord[t];C+=PI[a]*T+PO[a]*O[a];T+=O[a];if(t){G+=S[(size_t)ord[t-1]*n+a];E+=R[(size_t)ord[t-1]*n+a];}}
    if(C>B)continue; double F=log(Qs+G)-(double)C/B-0.002*E; if(F>bf){bf=F;bi=i;}
  }
  if(bi<0){fprintf(stderr,"no feasible complete state\n");return 1;}
  vector<int> ord(n); int idx=bi; for(int k=n;k>=1;k--){ord[k-1]=hist[k][idx].second; idx=hist[k][idx].first;}
  double G=0,E=0; ll C=0,T=L0; for(int t=0;t<n;t++){int a=ord[t];C+=PI[a]*T+PO[a]*O[a];T+=O[a];if(t){G+=S[(size_t)ord[t-1]*n+a];E+=R[(size_t)ord[t-1]*n+a];}}
  fprintf(stderr,"maxUniq=%zu truncatedLevels=%d\n",maxUniq,truncLevels);
  fprintf(stderr,"K=%d G0=%.0f -> pts %.4f C/B %.4f S/e %.2f R/e %.4f\n",K,G0,100*exp(log(Qs+G)-(double)C/B-0.002*E)/(Qs+100.0*(n-1)),(double)C/B,G/(n-1),E/(n-1));
  for(int t=0;t<n;t++)printf("%d ",ord[t]+1); printf("\n");
}
