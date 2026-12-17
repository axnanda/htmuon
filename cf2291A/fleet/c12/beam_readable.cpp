// ---- c12 beam over precedence ideals (readable reference version) ----
// slot colouring of the windows [lo,hi]; returns false if more than 64 windows overlap
static int bSl[MAXN];
static bool bSlots(){
  static int id[MAXN];for(int i=0;i<n;i++)id[i]=i;
  sort(id,id+n,[](int a,int b){return lo[a]<lo[b];});
  int fr[64];for(int k=0;k<64;k++)fr[k]=0;
  for(int t=0;t<n;t++){int x=id[t],s=0;while(s<64&&fr[s]>=lo[x])s++;if(s==64)return false;bSl[x]=s;fr[s]=hi[x];}
  return true;
}
// beam: R = injected route (1-based, feasible), CAP = beam width, tEnd = deadline; writes a better route into R; returns true if improved
struct BCh{double v;int p,c;};
static bool bBeam(int*R,int CAP,double tEnd){
  double t0=now();
  vector<int>sm(n),rk(n);for(int i=0;i<n;i++)sm[i]=i;
  stable_sort(sm.begin(),sm.end(),[](int i,int j){return Ov[i]*PIv[j]<Ov[j]*PIv[i];});
  for(int i=0;i<n;i++)rk[sm[i]]=i;
  vector<double>fP(n+1,0),fO(n+1,0);for(int i=0;i<n;i++)fP[i+1]=fP[i]+PIv[sm[i]],fO[i+1]=fO[i]+Ov[sm[i]];
  double G0=0;for(int k=1;k<n;k++)G0+=W[R[k]*ST+R[k+1]].s;
  double iQ=1/(Qsum+G0),iB=1/(double)B;
  auto V=[&](int a,int b){const SR&w=W[a*ST+b];return w.s*iQ-.002*w.r;};
  // regret shaping: half of the best in/out edge value over compatible partners
  vector<double>bI(n,0),bO(n,0);
  for(int y=0;y<n;y++){double a=-1e9,b=-1e9;for(int x=0;x<n;x++)if(x!=y){
    if(!reach[y][x]&&lo[x]<hi[y])a=max(a,V(x,y));
    if(!reach[x][y]&&hi[x]>lo[y])b=max(b,V(y,x));}
    bI[y]=a>-1e8?a/2:0;bO[y]=b>-1e8?b/2:0;}
  vector<vector<int>>cd(n+2);vector<ull>lv(n+2,0);
  for(int x=0;x<n;x++){for(int k=lo[x];k<=hi[x];k++)cd[k].push_back(x);lv[hi[x]]|=1ULL<<bSl[x];}
  vector<double>wP(n+1,0),wO(n+1,0);  // Fenwick over Smith rank of forced agents (hi<=k)
  vector<vector<int>>byH(n+2);for(int x=0;x<n;x++)byH[hi[x]].push_back(x);
  vector<ull>cm{0};vector<short>cl{-1};vector<double>cv{0};
  vector<vector<int>>pa(n+1);vector<vector<short>>la(n+1);
  vector<BCh>ch;vector<int>hv;int rP=0;short ag[64];double tS=now();
  for(int k=0;k<n;k++){
    int ps=k+1;
    for(int x:byH[k]){for(int i=rk[x]+1;i<=n;i+=i&-i)wP[i]+=PIv[x],wO[i]+=Ov[x];}
    for(int s=0;s<64;s++)ag[s]=-1;
    if(k)for(int x:cd[k])if(hi[x]>=ps)ag[bSl[x]]=x;
    int al[64],na=0;for(int s=0;s<64;s++)if(ag[s]>=0)al[na++]=s;
    sort(al,al+na,[&](int a,int b){return rk[ag[a]]<rk[ag[b]];});
    const vector<int>&C=cd[ps];int nc=C.size();ull L=lv[ps];
    vector<ull>xb(nc),pm(nc,0),lm(nc,0);vector<double>bc(nc),ox(nc),px(nc);
    for(int c=0;c<nc;c++){int x=C[c];xb[c]=1ULL<<bSl[x];for(int u:pred[x])if(hi[u]>=ps)pm[c]|=1ULL<<bSl[u];
      double sP=0,sO=0;for(int i=rk[x];i>0;i-=i&-i)sP+=wP[i],sO+=wO[i];
      bc[c]=((double)Ov[x]*(fP[rk[x]]-sP)-(double)PIv[x]*(fO[rk[x]]-sO))*iB+bI[x];
      for(int j=0;j<na;j++)if(rk[ag[al[j]]]<rk[x])lm[c]|=1ULL<<al[j];
      ox[c]=Ov[x]*iB;px[c]=PIv[x]*iB;}
    ch.clear();BCh rc{0,-1,0};double cP[66],cO[66];
    for(size_t si=0;si<cm.size();si++){
      ull mk=cm[si],ms=L&~mk;int nm=__builtin_popcountll(ms);if(nm>1)continue;
      int la0=cl[si];double v0=cv[si]-(la0>=0?bO[la0]:0);
      int j=0;cP[0]=cO[0]=0;
      for(int a=0;a<na;a++){int s=al[a],y=ag[s];cP[j+1]=cP[j]+PIv[y];cO[j+1]=cO[j]+Ov[y];j+=mk>>s&1;}
      for(int c=0;c<nc;c++){
        if(mk&xb[c]||(mk&pm[c])!=pm[c]||(nm&&xb[c]!=ms))continue;
        int q=__builtin_popcountll(mk&lm[c]);
        double v=v0+(la0>=0?V(la0,C[c]):0)-bc[c]+ox[c]*cP[q]-px[c]*cO[q];
        ch.push_back({v,(int)si,c});
        if((int)si==rP&&C[c]==R[ps])rc=ch.back();
      }
    }
    if(ch.empty())return false;
    if((int)ch.size()>2*CAP){nth_element(ch.begin(),ch.begin()+2*CAP,ch.end(),[](const BCh&a,const BCh&b){return a.v>b.v;});ch.resize(2*CAP);if(rc.p>=0)ch.push_back(rc);}
    size_t hc=1;while(hc<2*ch.size()+16)hc<<=1;hv.assign(hc,-1);
    vector<ull>nm;vector<short>nl;vector<double>nv;vector<int>np;int ri=-1;
    for(auto&h:ch){int x=C[h.c];ull m2=(cm[h.p]|xb[h.c])&~L;
      size_t i=(m2*0x9E3779B97F4A7C15ULL^(ull)x*0xC2B2AE3D27D4EB4FULL)>>20&(hc-1);
      while(hv[i]>=0&&!(nm[hv[i]]==m2&&nl[hv[i]]==x))i=(i+1)&(hc-1);
      if(hv[i]<0){hv[i]=nm.size();nm.push_back(m2);nl.push_back(x);nv.push_back(h.v);np.push_back(h.p);}
      else if(nv[hv[i]]<h.v)nv[hv[i]]=h.v,np[hv[i]]=h.p;
      if(h.p==rP&&x==R[ps])ri=hv[i];}
    if((int)nm.size()>CAP){vector<int>id(nm.size());for(size_t i=0;i<id.size();i++)id[i]=i;
      nth_element(id.begin(),id.begin()+CAP,id.end(),[&](int a,int b){return nv[a]>nv[b];});id.resize(CAP);
      int at=-1;for(int i=0;i<CAP;i++)if(id[i]==ri)at=i;if(ri>=0&&at<0)id[CAP-1]=ri,at=CAP-1;ri=at;
      vector<ull>a1(CAP);vector<short>a2(CAP);vector<double>a3(CAP);vector<int>a4(CAP);
      for(int i=0;i<CAP;i++)a1[i]=nm[id[i]],a2[i]=nl[id[i]],a3[i]=nv[id[i]],a4[i]=np[id[i]];
      nm.swap(a1);nl.swap(a2);nv.swap(a3);np.swap(a4);}
    rP=ri;pa[ps]=np;la[ps]=nl;cm.swap(nm);cl.swap(nl);cv.swap(nv);
    // adaptive width: keep the projected finish inside tEnd
    double t=now(),per=(t-tS)/(k+1),need=per*(n-k-1);
    if(need>tEnd-t){CAP=max(1,(int)(CAP*0.8));}
  }
  // best few final states, verified exactly
  vector<int>id(cm.size());for(size_t i=0;i<id.size();i++)id[i]=i;
  sort(id.begin(),id.end(),[&](int a,int b){return cv[a]-bO[cl[a]]>cv[b]-bO[cl[b]];});
  double f0;ll c0;if(!evaluateOrder(R,f0,c0))return false;
  static int T[MAXN+2];bool imp=false;
  for(int t=0;t<(int)id.size()&&t<4;t++){
    int ci=id[t];for(int k=n;k>=1;k--){T[k]=la[k][ci];ci=pa[k][ci];}
    double f;ll c;if(evaluateOrder(T,f,c)&&c<=B&&f>f0+1e-12){f0=f;memcpy(R+1,T+1,4*n);imp=true;}
  }
  return imp;
}
