// ===================== VLSN module (fleet/vlsn) =====================
// Exact large neighbourhoods on the linearised objective  v(a,b) = S[a][b]/(Q+G) - 0.002 R[a][b],  cost weight cw = 1/B
// (cost changes are exact: interval moves only change pairwise orders inside the interval).
//  A: dynasearch  - best / Boltzmann-sampled set of independent (gap >= 1 position) segment-forward, segment-backward
//                   and swap moves, one O(N * W * Lmax) DP per sweep (max-DP at T = 0, forward-filter backward-sample at T > 0)
//  B: assignment  - k pairwise non-adjacent, pairwise incomparable agents removed and reinserted into the vacated slots
//                   by one linear assignment (Hungarian); gain and risk exact, cost linearised at the current order;
//                   perturb-and-MAP (Gumbel noise * T) at temperature; every cycle verified exactly before it is kept
//  C: cyclic exchange - ejection chains on the improvement graph (arc a->b: a takes b's slot), positive partial gain,
//                   closed when the chain returns; exact verification
namespace VL{
static int N;
static int q[MAXN+2],ps[MAXN+1];
static ll PO[MAXN+3],PP[MAXN+3];
static double G,E,F;static ll C;
static double iq,iqRef=-1,cw;static ll Blim=0;
static float VE[MAXN*ST];
static ull vr=0x243F6A8885A308D3ULL;
static inline ull rn(){vr^=vr<<7;vr^=vr>>9;return vr;}
static inline unsigned rk(unsigned m){return (unsigned)(((rn()&0xffffffffULL)*m)>>32);}
static inline double ru(){return ((double)(rn()>>11)+0.5)*(1.0/9007199254740992.0);}
static inline double ev(int a,int b){return (double)VE[a*ST+b];}
static void rebuildVE(){iqRef=iq;for(int i=0;i<=N;i++)for(int j=0;j<=N;j++){SR w=W[i*ST+j];VE[i*ST+j]=(float)(w.s*iq-0.002*w.r);}}
static void full(){
  PO[1]=PP[1]=0;
  for(int x=1;x<=N;x++){int a=q[x];PO[x+1]=PO[x]+Ov[a];PP[x+1]=PP[x]+PIv[a];ps[a]=x;}
  G=E=0;for(int x=0;x<=N;x++){SR w=W[q[x]*ST+q[x+1]];G+=w.s;E+=w.r;}
  C=0;for(int x=1;x<=N;x++){int a=q[x];C+=PIv[a]*(L0+PO[x])+POUTv[a]*Ov[a];}
  F=scoreOf(G,E,C);
}
static bool feasibleQ(){
  static int loc[MAXN];for(int i=0;i<N;i++)loc[i]=0;
  for(int x=1;x<=N;x++){int u=q[x];if(u<0||u>=N||loc[u]||x<lo[u]||x>hi[u])return false;for(int v:pred[u])if(!loc[v])return false;loc[u]=x;}
  return C<=B;
}
// ---------- statistics ----------
static ll nEval=0,nSweep=0,nAccMoves=0,nAccNb=0,nRejBudget=0;static double tEng=0;
// =============== A: dynasearch ===============
struct Mv{short i,j,l;char t;float g;};
static vector<Mv> mv,mvB;static vector<int> cnt;
static double lz_[MAXN+3];static double*const lz=lz_+1;
static int Wd=30,Lmax=3;
static void genMoves(double gmin){
  mv.clear();
  ll PPt=PP[N+1];(void)PPt;
  // segment forward: block [i,i+l-1] moves to end at j
  for(int i=1;i<=N;i++){
    bitset<MAXN> RX;int minSr=1<<30;ll OX=0,PX=0;
    for(int l=1;l<=Lmax&&i+l-1<N;l++){
      int xe=i+l-1,a=q[xe];RX|=reach[a];minSr=min(minSr,hi[a]-xe);OX+=Ov[a];PX+=PIv[a];
      const double base0=-ev(q[i-1],q[i])-ev(q[xe],q[xe+1]);
      for(int j=xe+1;j<=N&&j<=xe+Wd;j++){
        int y=q[j];if(RX[y])break;if(j-lo[y]<l)break;if(j-xe>minSr)break;
        double dV=base0+ev(q[i-1],q[xe+1])+ev(q[j],q[i])+ev(q[xe],q[j+1])-ev(q[j],q[j+1]);
        if(j==xe+1)dV=-ev(q[i-1],q[i])-ev(q[xe],q[j])-ev(q[j],q[j+1])+ev(q[i-1],q[j])+ev(q[j],q[i])+ev(q[xe],q[j+1]);
        ll OY=PO[j+1]-PO[xe+1],PY=PP[j+1]-PP[xe+1];
        double g=dV-cw*(double)(OY*PX-OX*PY);
        nEval++;
        if(g>gmin)mv.push_back(Mv{(short)i,(short)j,(short)l,0,(float)g});
      }
    }
  }
  // segment backward: block [j-l+1,j] moves to start at i  (l>=2 only; l=1 equals segF with block length j-i)
  for(int j=2;j<=N;j++){
    bitset<MAXN> AX;int minSl=1<<30;ll OX=0,PX=0;
    for(int l=1;l<=Lmax&&j-l>=1;l++){
      int xs=j-l+1,a=q[xs];AX|=anc[a];minSl=min(minSl,xs-lo[a]);OX+=Ov[a];PX+=PIv[a];
      if(l==1)continue;
      const double base0=-ev(q[xs-1],q[xs])-ev(q[j],q[j+1]);
      for(int i=xs-1;i>=1&&i>=xs-Wd;i--){
        int y=q[i];if(AX[y])break;if(hi[y]-i<l)break;if(xs-i>minSl)break;
        double dV;
        if(i==xs-1)dV=-ev(q[i-1],q[i])-ev(q[i],q[xs])-ev(q[j],q[j+1])+ev(q[i-1],q[xs])+ev(q[j],q[i])+ev(q[i],q[j+1]);
        else dV=base0-ev(q[i-1],q[i])+ev(q[i-1],q[xs])+ev(q[j],q[i])+ev(q[xs-1],q[j+1]);
        ll OY=PO[xs]-PO[i],PY=PP[xs]-PP[i];
        double g=dV-cw*(double)(OX*PY-OY*PX);
        nEval++;
        if(g>gmin)mv.push_back(Mv{(short)i,(short)j,(short)l,1,(float)g});
      }
    }
  }
  // swap (i,j), j>=i+2
  for(int i=1;i<=N;i++){
    int a=q[i];bitset<MAXN> M;M[a]=1;M[q[i+1]]=1;
    if(i+1<=N&&reach[a][q[i+1]])continue;
    for(int j=i+2;j<=N&&j<=i+Wd;j++){
      int b=q[j];if(reach[a][b])break;if(j>hi[a])break;
      if(lo[b]<=i&&!(anc[b]&M).any()){
        double dV=ev(q[i-1],b)+ev(b,q[i+1])+ev(q[j-1],a)+ev(a,q[j+1])-ev(q[i-1],a)-ev(a,q[i+1])-ev(q[j-1],b)-ev(b,q[j+1]);
        ll OM=PO[j]-PO[i+1],PM=PP[j]-PP[i+1];
        ll dC=(Ov[b]-Ov[a])*PM+(PIv[a]-PIv[b])*OM+Ov[b]*PIv[a]-Ov[a]*PIv[b];
        double g=dV-cw*(double)dC;
        nEval++;
        if(g>gmin)mv.push_back(Mv{(short)i,(short)j,0,2,(float)g});
      }
      M[b]=1;
    }
  }
  // bucket by end position j
  cnt.assign(N+2,0);for(auto&m:mv)cnt[m.j+1]++;
  for(int j=1;j<=N+1;j++)cnt[j]+=cnt[j-1];
  mvB.resize(mv.size());{vector<int> c2(cnt.begin(),cnt.end());for(auto&m:mv)mvB[c2[m.j]++]=m;}
}
static void applyMv(const Mv&m){
  if(m.t==0)rotate(q+m.i,q+m.i+m.l,q+m.j+1);
  else if(m.t==1)rotate(q+m.i,q+m.j-m.l+1,q+m.j+1);
  else swap(q[m.i],q[m.j]);
}
// one sweep; T==0: best set of independent improving moves; T>0: Boltzmann sample over sets of independent moves
static vector<int> chosen;
static int dynSweep(double T){
  double gmin=T>0?-25.0*T:1e-12;
  genMoves(gmin);nSweep++;
  lz[-1]=0;lz[0]=0;
  if(T<=0){
    static int arg[MAXN+2];
    for(int j=1;j<=N;j++){double b=lz[j-1];int am=-1;
      for(int k=cnt[j];k<cnt[j+1];k++){const Mv&m=mvB[k];double v=m.g+lz[m.i-2];if(v>b){b=v;am=k;}}
      lz[j]=b;arg[j]=am;}
    chosen.clear();for(int j=N;j>=1;){if(arg[j]<0){j--;continue;}chosen.push_back(arg[j]);j=mvB[arg[j]].i-2;}
  }else{
    const double iT=1.0/T;
    for(int j=1;j<=N;j++){double mx=lz[j-1];
      for(int k=cnt[j];k<cnt[j+1];k++){const Mv&m=mvB[k];double v=m.g*iT+lz[m.i-2];if(v>mx)mx=v;}
      double s=exp(lz[j-1]-mx);
      for(int k=cnt[j];k<cnt[j+1];k++){const Mv&m=mvB[k];s+=exp(m.g*iT+lz[m.i-2]-mx);}
      lz[j]=mx+log(s);}
    chosen.clear();
    for(int j=N;j>=1;){
      double u=ru()*exp(0.0),acc=exp(lz[j-1]-lz[j]);
      if(u<acc||cnt[j]==cnt[j+1]){j--;continue;}
      int pick=-1;
      for(int k=cnt[j];k<cnt[j+1];k++){const Mv&m=mvB[k];acc+=exp(m.g*iT+lz[m.i-2]-lz[j]);if(u<acc){pick=k;break;}}
      if(pick<0){j--;continue;}
      chosen.push_back(pick);j=mvB[pick].i-2;
    }
  }
  if(chosen.empty())return 0;
  static int bak[MAXN+2];memcpy(bak,q,sizeof(int)*(N+2));
  double F0=F;ll C0=C;(void)F0;(void)C0;
  for(int k:chosen)applyMv(mvB[k]);
  full();
  if(C>Blim){memcpy(q,bak,sizeof(int)*(N+2));full();nRejBudget++;return -1;}
  if(T<=0&&F<F0-1e-12){memcpy(q,bak,sizeof(int)*(N+2));full();return -2;}
  nAccMoves+=chosen.size();nAccNb++;
  return (int)chosen.size();
}
// =============== B: assignment ===============
static double am[MAXN+1][MAXN+1];
static int hungarian(int k,int*ans){ // min cost, am[1..k][1..k]; ans[row]=col
  static double u[MAXN+2],v[MAXN+2],mn[MAXN+2];static int p2[MAXN+2],way[MAXN+2];static char used[MAXN+2];
  for(int i=0;i<=k;i++){u[i]=v[i]=0;p2[i]=0;way[i]=0;}
  for(int i=1;i<=k;i++){
    p2[0]=i;int j0=0;
    for(int j=0;j<=k;j++){mn[j]=1e300;used[j]=0;}
    do{used[j0]=1;int i0=p2[j0],j1=0;double d=1e300;
      for(int j=1;j<=k;j++)if(!used[j]){double c=am[i0][j]-u[i0]-v[j];if(c<mn[j]){mn[j]=c;way[j]=j0;}if(mn[j]<d){d=mn[j];j1=j;}}
      for(int j=0;j<=k;j++)if(used[j]){u[p2[j]]+=d;v[j]-=d;}else mn[j]-=d;
      j0=j1;}while(p2[j0]!=0);
    do{int j1=way[j0];p2[j0]=p2[j1];j0=j1;}while(j0);
  }
  for(int j=1;j<=k;j++)ans[p2[j]]=j;
  return 0;
}
static int Kas=60;
static int slot_[MAXN+2],agt[MAXN+2],lowX[MAXN+2],highX[MAXN+2];
static int pickSlots(int k,int lo_,int hi_){
  static int perm_[MAXN+2];static char mark[MAXN+3];
  int m=0;for(int x=lo_;x<=hi_;x++)perm_[m++]=x;
  for(int x=0;x<=N+1;x++)mark[x]=0;
  bitset<MAXN> CH;int c=0;
  for(int t=0;t<m&&c<k;t++){
    int r=t+rk(m-t);swap(perm_[t],perm_[r]);int x=perm_[t];
    if(mark[x-1]||mark[x+1])continue;int a=q[x];
    if((reach[a]&CH).any()||(anc[a]&CH).any())continue;
    mark[x]=1;CH[a]=1;c++;
  }
  c=0;for(int x=lo_;x<=hi_;x++)if(mark[x]){slot_[++c]=x;}
  return c;
}
static int asgStep(double T,int k,int span){
  int lo_=1,hi_=N;
  if(span>0&&span<N){lo_=1+rk(N-span+1);hi_=lo_+span-1;}
  int kk=pickSlots(k,lo_,hi_);if(kk<2)return 0;
  ll PPt=PP[N+1];
  for(int s=1;s<=kk;s++){int a=q[slot_[s]];agt[s]=a;
    int L=lo[a],H=hi[a];for(int u:pred[a])L=max(L,ps[u]+1);for(int v:succ[a])H=min(H,ps[v]-1);lowX[s]=L;highX[s]=H;}
  for(int s=1;s<=kk;s++){int a=agt[s];
    for(int t=1;t<=kk;t++){int x=slot_[t];
      if(x<lowX[s]||x>highX[s]){am[s][t]=1e18;continue;}
      double c=(double)(PIv[a]*PO[x]+Ov[a]*(PPt-PP[x+1])-(x!=slot_[s]?Ov[a]*PIv[a]:0));
      double val=ev(q[x-1],a)+ev(a,q[x+1])-cw*c;
      if(T>0&&t!=s)val+=T*(-log(-log(ru())));
      else if(T>0)val+=T*(-log(-log(ru())));
      am[s][t]=-val;nEval++;}}
  static int ans[MAXN+2];hungarian(kk,ans);nSweep++;
  // apply cycle by cycle, exact check
  static char seen[MAXN+2];for(int s=1;s<=kk;s++)seen[s]=0;
  int moved=0;
  for(int s=1;s<=kk;s++){if(seen[s]||ans[s]==s){seen[s]=1;continue;}
    static int cyc[MAXN+2];int len=0;int t=s;while(!seen[t]){seen[t]=1;cyc[len++]=t;t=ans[t];}
    double F0=F;
    for(int z=0;z<len;z++){int r=cyc[z];q[slot_[ans[r]]]=agt[r];}
    full();
    bool ok=C<=Blim&&(T>0?F>F0-T*(-log(ru())):F>F0+1e-12);
    if(!ok){bool bb=C>Blim;for(int z=0;z<len;z++){int r=cyc[z];q[slot_[r]]=agt[r];}full();if(bb)nRejBudget++;}
    else{moved+=len;nAccMoves++;}
  }
  if(moved)nAccNb++;
  return moved;
}

// =============== D: block reordering (Held-Karp over K blocks of a region, exact cost/windows/precedence) ===============
static int Kb=8,SpanB=60;static bool cutWeak=false;
static int bSt[16],bLen[16],bFi[16],bLa[16],sLo[16],sHi[16];static ll bO[16],bP[16];static unsigned need[16];
static float jv[17][16],endv[16];
static float dpf[1<<13][13];static ll sumO[1<<13];static int sumL[1<<13];
static int blockStep(double T){
  int K=Kb,span=min(SpanB,N);if(K>13)K=13;if(K>span)K=span;if(K<2)return 0;
  int l=1+rk(N-span+1),r=l+span-1;
  // K-1 distinct cut positions in [l+1,r]
  static int cuts[16];int nc=0;
  if(cutWeak){ // cut preferentially at weak edges: tournament of 2 by current edge value
    static char used[MAXN+3];for(int x=l;x<=r+1;x++)used[x]=0;
    int guard=0;while(nc<K-1&&guard<1000){guard++;int x=l+1+rk(r-l),y=l+1+rk(r-l);if(ev(q[y-1],q[y])<ev(q[x-1],q[x]))x=y;if(used[x])continue;used[x]=1;cuts[nc++]=x;}
    K=nc+1;
  }else{
    static int pool[MAXN+3];int m=0;for(int x=l+1;x<=r;x++)pool[m++]=x;
    for(int t=0;t<K-1;t++){int z=t+rk(m-t);swap(pool[t],pool[z]);cuts[nc++]=pool[t];}
  }
  sort(cuts,cuts+nc);
  int st=l;for(int b=0;b<K;b++){int en=b<K-1?cuts[b]-1:r;bSt[b]=st;bLen[b]=en-st+1;st=en+1;}
  static bitset<MAXN> RB[16],SB[16];
  for(int b=0;b<K;b++){bO[b]=PO[bSt[b]+bLen[b]]-PO[bSt[b]];bP[b]=PP[bSt[b]+bLen[b]]-PP[bSt[b]];bFi[b]=q[bSt[b]];bLa[b]=q[bSt[b]+bLen[b]-1];
    int L=-(1<<30),H=1<<30;RB[b].reset();SB[b].reset();
    for(int t=0;t<bLen[b];t++){int a=q[bSt[b]+t];L=max(L,lo[a]-t);H=min(H,hi[a]-t);RB[b]|=reach[a];SB[b][a]=1;}
    sLo[b]=L;sHi[b]=H;}
  for(int j=0;j<K;j++){need[j]=0;for(int i=0;i<K;i++)if(i!=j&&(RB[i]&SB[j]).any())need[j]|=1u<<i;}
  for(int i=0;i<K;i++){for(int j=0;j<K;j++)jv[i][j]=(float)ev(bLa[i],bFi[j]);endv[i]=(float)ev(bLa[i],q[r+1]);}
  for(int j=0;j<K;j++)jv[K][j]=(float)ev(q[l-1],bFi[j]);
  const int FULL=(1<<K)-1;
  sumO[0]=0;sumL[0]=0;for(int S=1;S<=FULL;S++){int b=__builtin_ctz(S);sumO[S]=sumO[S&(S-1)]+bO[b];sumL[S]=sumL[S&(S-1)]+bLen[b];}
  const float NEG=-1e30f;const double iT=T>0?1.0/T:0.0;
  for(int S=1;S<=FULL;S++)for(int j=0;j<K;j++)dpf[S][j]=NEG;
  // value of block j placed after set S: junction + (-cw * P_j * O(S)); start position l+sumL[S]
  for(int j=0;j<K;j++){if(need[j])continue;if(l<sLo[j]||l>sHi[j])continue;double v=jv[K][j];dpf[1<<j][j]=(float)(T>0?v*iT:v);}
  for(int S=1;S<FULL;S++){
    const int pos0=l+sumL[S];const double cS=cw*(double)sumO[S];
    for(int j=0;j<K;j++){if(S>>j&1)continue;if((need[j]&S)!=need[j])continue;if(pos0<sLo[j]||pos0>sHi[j])continue;
      const double add=-(double)bP[j]*cS;const int S2=S|1<<j;
      if(T<=0){float best=dpf[S2][j];for(int i=0;i<K;i++){if(!(S>>i&1))continue;float v=dpf[S][i];if(v<=NEG)continue;float c=(float)(v+jv[i][j]+add);if(c>best)best=c;}dpf[S2][j]=best;}
      else{float mx=NEG;for(int i=0;i<K;i++){if(!(S>>i&1))continue;float v=dpf[S][i];if(v<=NEG)continue;float c=(float)(v+(jv[i][j]+add)*iT);if(c>mx)mx=c;}
        if(mx<=NEG)continue;double sm=0;for(int i=0;i<K;i++){if(!(S>>i&1))continue;float v=dpf[S][i];if(v<=NEG)continue;sm+=exp((double)(v+(jv[i][j]+add)*iT)-mx);}
        dpf[S2][j]=(float)(mx+log(sm));}
      nEval+=__builtin_popcount(S);
    }
  }
  nSweep++;
  // final: choose last block
  static int ord[16];
  {double fin[16];double mx=-1e300;for(int i=0;i<K;i++){fin[i]=dpf[FULL][i]<=NEG?-1e300:(double)dpf[FULL][i]+(T>0?endv[i]*iT:endv[i]);if(fin[i]>mx)mx=fin[i];}
   if(mx<=-1e299)return 0;
   int last=-1;
   if(T<=0){for(int i=0;i<K;i++)if(fin[i]==mx){last=i;break;}}
   else{double sm=0;for(int i=0;i<K;i++)if(fin[i]>-1e299)sm+=exp(fin[i]-mx);double u=ru()*sm;for(int i=0;i<K;i++)if(fin[i]>-1e299){u-=exp(fin[i]-mx);if(u<=0){last=i;break;}}if(last<0)for(int i=K-1;i>=0;i--)if(fin[i]>-1e299){last=i;break;}}
   // backtrack
   int S=FULL,j=last;
   for(int t=K-1;t>=0;t--){ord[t]=j;int S0=S&~(1<<j);if(!S0)break;
     const double add=-(double)bP[j]*cw*(double)sumO[S0];
     int pick=-1;
     if(T<=0){float target=dpf[S][j];float bestd=1e30f;for(int i=0;i<K;i++){if(!(S0>>i&1))continue;float v=dpf[S0][i];if(v<=NEG)continue;float c=(float)(v+jv[i][j]+add);float d=fabsf(c-target);if(d<bestd){bestd=d;pick=i;}}}
     else{double w[16];double mx2=-1e300;for(int i=0;i<K;i++){w[i]=-1e300;if(!(S0>>i&1))continue;float v=dpf[S0][i];if(v<=NEG)continue;w[i]=(double)v+(jv[i][j]+add)*iT;if(w[i]>mx2)mx2=w[i];}
       double sm=0;for(int i=0;i<K;i++)if(w[i]>-1e299)sm+=exp(w[i]-mx2);double u=ru()*sm;for(int i=0;i<K;i++)if(w[i]>-1e299){u-=exp(w[i]-mx2);if(u<=0){pick=i;break;}}
       if(pick<0)for(int i=K-1;i>=0;i--)if(w[i]>-1e299){pick=i;break;}}
     if(pick<0)return 0;
     S=S0;j=pick;}
  }
  bool ident=true;for(int t=0;t<K;t++)if(ord[t]!=t)ident=false;
  if(ident)return 0;
  static int tmp[MAXN+2];int w=0;for(int t=0;t<K;t++){int b=ord[t];for(int u=0;u<bLen[b];u++)tmp[w++]=q[bSt[b]+u];}
  static int bak[MAXN+2];memcpy(bak+l,q+l,sizeof(int)*span);
  double F0=F;memcpy(q+l,tmp,sizeof(int)*span);full();
  if(C>Blim||(T<=0&&F<=F0+1e-12)){memcpy(q+l,bak+l,sizeof(int)*span);full();if(C>Blim)nRejBudget++;return -1;}
  nAccNb++;int mvd=0;for(int t=0;t<K;t++)if(ord[t]!=t)mvd++;nAccMoves+=mvd;
  return mvd;
}

// =============== iterated dynasearch (ILS): FFBS kick at T_kick, max-DP descent to a local optimum, accept if not worse ===============
static int ilsQ[MAXN+2];static double ilsF;static bool ilsInit=false;static ll nKick=0,nKickAcc=0;
static void ilsStep(double Tk,char deng){
  if(!ilsInit){ilsInit=true;memcpy(ilsQ,q,sizeof(int)*(N+2));ilsF=F;}
  dynSweep(Tk);nKick++;
  for(int it=0;it<200;it++){int r=deng=='D'?blockStep(0):dynSweep(0);if(deng=='D'){if(it>=30)break;}else if(r<=0)break;}
  if(F>=ilsF-1e-12){memcpy(ilsQ,q,sizeof(int)*(N+2));ilsF=F;nKickAcc++;}
  else{memcpy(q,ilsQ,sizeof(int)*(N+2));full();}
}
// =============== driver ===============
static int bestQ[MAXN+2];static double bestF;
static void track(){if(C<=B&&F>bestF){bestF=F;memcpy(bestQ,q,sizeof(int)*(N+2));}}
// eng: 'A' dynasearch, 'B' assignment; T schedule geometric T0->T1 over [tS,tE]
static void run(int*perm,double tS,double tE,double base,bool verb){
  N=n;memcpy(q,perm,sizeof(int)*(N+2));q[0]=q[N+1]=N;full();
  bestF=-1e300;track();
  const char*eg=getenv("VENG");char eng=eg?eg[0]:'A';
  double T0=base*(getenv("VT0")?atof(getenv("VT0")):0.1),T1=base*(getenv("VT1")?atof(getenv("VT1")):0.005);
  if(getenv("VW"))Wd=atoi(getenv("VW"));if(getenv("VL"))Lmax=atoi(getenv("VL"));
  if(getenv("VKB"))Kb=atoi(getenv("VKB"));if(getenv("VSB"))SpanB=atoi(getenv("VSB"));cutWeak=getenv("VWEAK")&&atoi(getenv("VWEAK"));
  if(getenv("VK"))Kas=atoi(getenv("VK"));int span=getenv("VSPAN")?atoi(getenv("VSPAN")):0;
  bool greedy=getenv("VGREEDY")&&atoi(getenv("VGREEDY"));
  cw=1.0/(double)B;Blim=B;iq=1.0/(Qsum+G);rebuildVE();
  double F_in=F;ll it=0;double t0=now();
  if(verb)fprintf(stderr,"VLSN eng=%c start F=%.6f T0=%.3e T1=%.3e W=%d L=%d K=%d span=%d dur=%.3f\n",eng,F,T0,T1,Wd,Lmax,Kas,span,tE-tS);
  int lastRep=-1;
  while(true){
    double t=now();if(t>=tE)break;
    double el=(t-tS)/(tE-tS);if(el<0)el=0;
    double T=greedy?0.0:T0*pow(T1/T0,el);
    iq=1.0/(Qsum+G);if(fabs(iq/iqRef-1.0)>0.01)rebuildVE();
    if(eng=='A')dynSweep(T);
    else if(eng=='B')asgStep(T,Kas,span);
    else if(eng=='D')blockStep(T);
    else if(eng=='I')ilsStep(T,'A');
    else if(eng=='J')ilsStep(T,'D');
    track();it++;
    if(verb&&(int)(el*10)!=lastRep){lastRep=(int)(el*10);fprintf(stderr,"  VL el=%.2f T/base=%.4f F=%.6f best=%.6f sweeps=%lld evals=%lld accNb=%lld accMoves=%lld rejB=%lld\n",el,T/base,F,bestF,nSweep,nEval,nAccNb,nAccMoves,nRejBudget);}
  }
  tEng=now()-t0;
  if(verb&&(eng=='I'||eng=='J'))fprintf(stderr,"ILS kicks=%lld accepted=%lld\n",nKick,nKickAcc);
  if(verb)fprintf(stderr,"VLSN done: F_in=%.6f best=%.6f gain=%.4f%% sweeps=%lld (%.1f us/sweep) evals=%lld (%.2f ns/eval) accNb=%lld accMoves=%lld\n",F_in,bestF,100*(bestF-F_in),nSweep,1e6*tEng/max(1LL,nSweep),nEval,1e9*tEng/max(1LL,nEval),nAccNb,nAccMoves);
  memcpy(q,bestQ,sizeof(int)*(N+2));full();
  if(!feasibleQ()){if(verb)fprintf(stderr,"VLSN BUG: infeasible best\n");return;}
  memcpy(perm,bestQ,sizeof(int)*(N+2));
}
static char sEng='A';static int sSpan=0;static bool sInit=false;
static void slice(int*perm,double T,double cwIn,ll Bl,double tE){
  if(!sInit){sInit=true;const char*eg=getenv("VENG");sEng=eg?eg[0]:'A';if(getenv("VW"))Wd=atoi(getenv("VW"));if(getenv("VL"))Lmax=atoi(getenv("VL"));
    if(getenv("VK"))Kas=atoi(getenv("VK"));sSpan=getenv("VSPAN")?atoi(getenv("VSPAN")):0;if(getenv("VKB"))Kb=atoi(getenv("VKB"));if(getenv("VSB"))SpanB=atoi(getenv("VSB"));cutWeak=getenv("VWEAK")&&atoi(getenv("VWEAK"));}
  N=n;memcpy(q,perm,sizeof(int)*(N+2));q[0]=q[N+1]=N;full();
  cw=cwIn;Blim=Bl;iq=1.0/(Qsum+G);if(iqRef<0||fabs(iq/iqRef-1.0)>0.01)rebuildVE();
  double t0=now();
  while(now()<tE){if(sEng=='A')dynSweep(T);else if(sEng=='D')blockStep(T);else asgStep(T,Kas,sSpan);}
  tEng+=now()-t0;
  memcpy(perm,q,sizeof(int)*(N+2));
}
}
// =================== end VLSN module ===================
