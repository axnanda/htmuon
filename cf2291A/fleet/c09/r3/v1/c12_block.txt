struct BS{ull m;double v;int p;short l;};static int bSl[MAXN];
static bool bSlots(){int d[MAXN],f[64]={};iota(d,d+n,0);sort(d,d+n,[](int a,int b){return lo[a]<lo[b];});for(int t=0;t<n;t++){int x=d[t],s=0;while(s<64&&f[s]>=lo[x])s++;if(s>63)return 0;bSl[x]=s;f[s]=hi[x];}return 1;}
#define KL(a,b) (Ov[a]*PIv[b]<Ov[b]*PIv[a])
static void bBeam(int*R,int K,double tE){double G=0,iB=1./B,tS=now(),cs=3e-7;for(int k=1;k<n;k++)G+=W[R[k]*ST+R[k+1]].s;double iQ=1/(Qsum+G);
vector<BS>cm{{0,0,0,-1}},ch;vector<vector<int>>pa(n+1);vector<vector<short>>la(n+1);ull rM=0;
for(int k=0;k<n;k++){int ps=k+1,al[64],na=0,C[MAXN],nc=0,rc=-1;short ag[64];ull L=0,xb[MAXN],pm[MAXN],lm[MAXN];double bc[MAXN],cP[66],cO[66];memset(ag,-1,128);
for(int x=0;x<n;x++){if(k&&lo[x]<=k&&hi[x]>k)ag[bSl[x]]=x;if(lo[x]<=ps&&ps<=hi[x])C[nc++]=x;if(hi[x]==ps)L|=1ULL<<bSl[x];}
for(int s=0;s<64;s++)if(ag[s]>=0)al[na++]=s;sort(al,al+na,[&](int a,int b){return KL(ag[a],ag[b]);});
for(int c=0;c<nc;c++){int x=C[c];double s=0;xb[c]=1ULL<<bSl[x];pm[c]=lm[c]=0;for(int u:pred[x])if(hi[u]>=ps)pm[c]|=1ULL<<bSl[u];
for(int y=0;y<n;y++)if(hi[y]>k&&KL(y,x))s+=(double)Ov[x]*PIv[y]-(double)PIv[x]*Ov[y];bc[c]=s*iB;for(int j=0;j<na;j++)if(KL(ag[al[j]],x))lm[c]|=1ULL<<al[j];}
ch.clear();for(int i=0;i<(int)cm.size();i++){ull mk=cm[i].m,ms=L&~mk;int m1=__builtin_popcountll(ms),l=cm[i].l,j=0;if(m1>1)continue;cP[0]=cO[0]=0;
for(int a=0;a<na;a++){int s=al[a],y=ag[s];cP[j+1]=cP[j]+PIv[y];cO[j+1]=cO[j]+Ov[y];j+=mk>>s&1;}
for(int c=0;c<nc;c++){int x=C[c],q=__builtin_popcountll(mk&lm[c]);if(mk&xb[c]||(mk&pm[c])!=pm[c]||(m1&&xb[c]!=ms))continue;if(!i&&x==R[ps])rc=ch.size();
ch.push_back({(mk|xb[c])&~L,cm[i].v+(l<0?0:W[l*ST+x].s*iQ-.002*W[l*ST+x].r)-bc[c]+(Ov[x]*cP[q]-PIv[x]*cO[q])*iB,i,(short)x});}}
if(rc<0)return;BS r0=ch[rc];auto gt=[](const BS&a,const BS&b){return a.v>b.v;};
if((int)ch.size()>2*K)nth_element(ch.begin(),ch.begin()+2*K,ch.end(),gt),ch.resize(2*K),ch.push_back(r0);
size_t H=4;while(H<2*ch.size())H*=2;vector<int>hv(H,-1);cm.clear();
for(auto&e:ch){size_t i=(e.m*0x9E3779B97F4A7C15ULL^e.l*0xC2B2AE3D27D4EB4FULL)>>40&(H-1);while(hv[i]>=0&&(cm[hv[i]].m!=e.m||cm[hv[i]].l!=e.l))i=(i+1)&(H-1);if(hv[i]<0)hv[i]=cm.size(),cm.push_back(e);else if(cm[hv[i]].v<e.v)cm[hv[i]]=e;}
rM=(rM|1ULL<<bSl[R[ps]])&~L;for(auto&e:cm)if(e.m==rM&&e.l==R[ps]){swap(e,cm[0]);break;}
if((int)cm.size()>K)nth_element(cm.begin()+1,cm.begin()+K,cm.end(),gt),cm.resize(K);
for(auto&e:cm)pa[ps].push_back(e.p),la[ps].push_back(e.l);
double t=now();if(cm.size()>99)cs=cs*.7+.3*(t-tS)/cm.size();tS=t;K=min(3e4,max(1.,(tE-t)/(n-k)/cs));}
int i=max_element(cm.begin(),cm.end(),[](const BS&a,const BS&b){return a.v<b.v;})-cm.begin();double f0,f;ll c;static int T[MAXN+2];
for(int k=n;k;k--)T[k]=la[k][i],i=pa[k][i];if(evaluateOrder(R,f0,c)&&evaluateOrder(T,f,c)&&c<=B&&f>f0)memcpy(R+1,T+1,4*n);}
