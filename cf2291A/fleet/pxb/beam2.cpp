// beam2.cpp: faster beam search over order ideals (same model as beamdp.cpp).
// usage: beam2 INST K [G0] [SCANW] > order
// Candidates are light records (parent, agent, priority, zobrist hash); top-K selected with nth_element + dedupe,
// only survivors are materialised. Relaxed cost-to-go = Smith order of the remaining agents (lower bound).
#include <bits/stdc++.h>
using namespace std; typedef long long ll; typedef unsigned long long ull;
static const int W8=8;
int n; ll L0,B;
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); int K=atoi(argv[2]); double G0=argc>3?atof(argv[3]):-1; int scanW=argc>4?atoi(argv[4]):96;
  auto rd=[&](const char*fmt,auto*p){if(fscanf(f,fmt,p)!=1)exit(2);};
  rd("%d",&n);rd("%lld",&L0);rd("%lld",&B);
  vector<double> Q(n); vector<ll> O(n),PI(n),PO(n); double Qs=0;
  for(int i=0;i<n;i++){rd("%lf",&Q[i]);rd("%lld",&O[i]);rd("%lld",&PI[i]);rd("%lld",&PO[i]);Qs+=Q[i];}
  vector<float> S((size_t)n*n),R((size_t)n*n); for(auto&x:S)rd("%f",&x); for(auto&x:R)rd("%f",&x);
  int m;rd("%d",&m); vector<vector<int>> pr(n),su(n); for(int e=0;e<m;e++){int u,v;rd("%d",&u);rd("%d",&v);u--;v--;su[u].push_back(v);pr[v].push_back(u);}
  vector<int> lo(n),hi(n); for(int i=0;i<n;i++){rd("%d",&lo[i]);rd("%d",&hi[i]);} fclose(f);
  auto t0=chrono::steady_clock::now();
  vector<int> indeg(n),topo; for(int v=0;v<n;v++){indeg[v]=pr[v].size();if(!indeg[v])topo.push_back(v);}
  for(size_t h=0;h<topo.size();h++)for(int w:su[topo[h]])if(--indeg[w]==0)topo.push_back(w);
  vector<bitset<512>> anc(n),des(n);
  for(int v:topo)for(int u:pr[v]){anc[v]|=anc[u];anc[v][u]=1;}
  for(int t=n-1;t>=0;t--){int u=topo[t];for(int w:su[u]){des[u]|=des[w];des[u][w]=1;}}
  for(int v:topo){lo[v]=max(lo[v],(int)anc[v].count()+1);for(int u:pr[v])lo[v]=max(lo[v],lo[u]+1);}
  for(int t=n-1;t>=0;t--){int u=topo[t];hi[u]=min(hi[u],n-(int)des[u].count());for(int w:su[u])hi[u]=min(hi[u],hi[w]-1);}
  vector<array<ull,W8>> pm(n); for(int v=0;v<n;v++){pm[v].fill(0);for(int u:pr[v])pm[v][u>>6]|=1ULL<<(u&63);}
  vector<int> sm(n); iota(sm.begin(),sm.end(),0); stable_sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)O[a]*PI[b]<(__int128)O[b]*PI[a];});
  ll smithC=0;{ll T=L0;for(int r=0;r<n;r++){int a=sm[r];smithC+=PI[a]*T+PO[a]*O[a];T+=O[a];}}
  // deadline: number of agents with hi<=k, as list per k; a state at level k must contain all agents with hi<=k
  vector<vector<int>> dueAt(n+2); for(int v=0;v<n;v++)dueAt[min(hi[v],n+1)].push_back(v);
  if(G0<0)G0=60.0*(n-1); const double iq=1.0/(Qs+G0), invB=1.0/(double)B;
  mt19937_64 zr(12345); vector<ull> zob(n); for(auto&z:zob)z=zr();
  struct St{array<ull,W8> s; ull h; int last,base; ll cost,Osum; double val,rel;};
  struct Cd{double pri; ull h; int par,y; double drel;};
  vector<St> cur(1),nxt; cur[0].s.fill(0); cur[0].h=0; cur[0].last=-1; cur[0].base=0; cur[0].cost=0; cur[0].Osum=0; cur[0].val=0; cur[0].rel=(double)smithC;
  vector<vector<pair<int,int>>> hist(n+1);
  vector<Cd> cd; vector<int> idx; unordered_set<ull> seen;
  for(int k=0;k<n;k++){
    cd.clear(); int pos=k+1;
    for(int si=0;si<(int)cur.size();si++){const St&st=cur[si];
      // agents due at position pos (hi==pos) must be placed now if unplaced
      int forced=-1,nForced=0;
      for(int v:dueAt[pos]) if(!((st.s[v>>6]>>(v&63))&1)){forced=v;nForced++;}
      if(nForced>1)continue;
      ll sO=0,sP=0; int scanned=0;
      for(int r=st.base;r<n&&scanned<scanW;r++){int y=sm[r]; if((st.s[y>>6]>>(y&63))&1)continue; scanned++;
        if(!(forced<0||forced==y)){sO+=O[y];sP+=PI[y];continue;}
        if(lo[y]>pos||hi[y]<pos){sO+=O[y];sP+=PI[y];continue;}
        bool ok=true; for(int w=0;w<W8;w++)if(pm[y][w]&~st.s[w]){ok=false;break;}
        if(ok){
          double drel=(double)O[y]*sP-(double)PI[y]*sO;
          double nrel=st.rel+drel;
          if(nrel<=(double)B){
            double v=st.val+(st.last>=0?S[(size_t)st.last*n+y]*iq-0.002*R[(size_t)st.last*n+y]:0.0);
            cd.push_back({v-nrel*invB, st.h^zob[y]^((ull)(y+1)*0x9E3779B97F4A7C15ULL), si, y, drel});
          }
        }
        sO+=O[y];sP+=PI[y];
      }
    }
    if(cd.empty()){fprintf(stderr,"dead end at level %d\n",k);return 1;}
    idx.resize(cd.size()); iota(idx.begin(),idx.end(),0);
    size_t take=min(cd.size(),(size_t)K*2);
    if(take<cd.size())nth_element(idx.begin(),idx.begin()+take,idx.end(),[&](int a,int b){return cd[a].pri>cd[b].pri;});
    idx.resize(take); sort(idx.begin(),idx.end(),[&](int a,int b){return cd[a].pri>cd[b].pri;});
    seen.clear(); nxt.clear(); hist[k+1].clear();
    for(int id:idx){const Cd&c=cd[id]; if(!seen.insert(c.h).second)continue;
      const St&st=cur[c.par]; St t; t.s=st.s; int y=c.y; t.s[y>>6]|=1ULL<<(y&63); t.h=st.h^zob[y]; t.last=y;
      t.cost=st.cost+PI[y]*(L0+st.Osum)+PO[y]*O[y]; t.Osum=st.Osum+O[y];
      t.val=st.val+(st.last>=0?S[(size_t)st.last*n+y]*iq-0.002*R[(size_t)st.last*n+y]:0.0); t.rel=st.rel+c.drel;
      int b=st.base; while(b<n&&((t.s[sm[b]>>6]>>(sm[b]&63))&1))b++; t.base=b;
      nxt.push_back(t); hist[k+1].push_back({c.par,y}); if((int)nxt.size()>=K)break;}
    cur.swap(nxt);
  }
  int bi=-1; double bf=-1e300;
  for(int i=0;i<(int)cur.size();i++){ if(cur[i].cost>B)continue; double F=cur[i].val-(double)cur[i].cost*invB; if(F>bf){bf=F;bi=i;} }
  if(bi<0){fprintf(stderr,"no feasible\n");return 1;}
  vector<int> ord(n); int ix=bi; for(int k=n;k>=1;k--){ord[k-1]=hist[k][ix].second; ix=hist[k][ix].first;}
  double G=0,E=0; ll C=0,T=L0; for(int t=0;t<n;t++){int a=ord[t];C+=PI[a]*T+PO[a]*O[a];T+=O[a];if(t){G+=S[(size_t)ord[t-1]*n+a];E+=R[(size_t)ord[t-1]*n+a];}}
  double secs=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
  fprintf(stderr,"K=%d %.2fs -> pts %.4f C/B %.4f S/e %.2f R/e %.4f\n",K,secs,100*exp(log(Qs+G)-(double)C/B-0.002*E)/(Qs+100.0*(n-1)),(double)C/B,G/(n-1),E/(n-1));
  for(int t=0;t<n;t++)printf("%d ",ord[t]+1); printf("\n");
}
