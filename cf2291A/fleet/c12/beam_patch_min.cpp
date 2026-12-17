static int bSl[MAXN];static bool bSlots(){static int d[MAXN];for(int i=0;i<n;i++)d[i]=i;sort(d,d+n,[](int a,int b){return lo[a]<lo[b];});int f[64]={};for(int t=0;t<n;t++){int x=d[t],s=0;while(s<64&&f[s]>=lo[x])s++;if(s>63)return 0;bSl[x]=s;f[s]=hi[x];}return 1;}
struct BC{double v;int p,c;};
static void bBeam(int*R,int K,double tE){int rk[MAXN],sm[MAXN];for(int i=0;i<n;i++)sm[i]=i;stable_sort(sm,sm+n,[](int i,int j){return Ov[i]*PIv[j]<Ov[j]*PIv[i];});for(int i=0;i<n;i++)rk[sm[i]]=i;
double G0=0,iB=1./B,bI[MAXN],bO[MAXN];for(int k=1;k<n;k++)G0+=W[R[k]*ST+R[k+1]].s;double iQ=1/(Qsum+G0);auto V=[&](int a,int b){SR w=W[a*ST+b];return w.s*iQ-.002*w.r;};
for(int y=0;y<n;y++){double a=-1e9,b=-1e9;for(int x=0;x<n;x++)if(x!=y){if(!reach[y][x]&&lo[x]<hi[y])a=max(a,V(x,y));if(!reach[x][y]&&hi[x]>lo[y])b=max(b,V(y,x));}bI[y]=a>-1e8?a/2:0;bO[y]=b>-1e8?b/2:0;}
vector<ull>cm{0},nm;vector<short>cl{-1},nl;vector<double>cv{0},nv;vector<int>np,hv;vector<vector<int>>pa(n+1);vector<vector<short>>la(n+1);vector<BC>ch;int rP=0;double tS=now();
for(int k=0;k<n;k++){int ps=k+1,al[64],na=0,C[MAXN],nc=0;short ag[64];ull L=0;for(int s=0;s<64;s++)ag[s]=-1;
for(int x=0;x<n;x++){if(k&&lo[x]<=k&&hi[x]>k)ag[bSl[x]]=x;if(lo[x]<=ps&&ps<=hi[x])C[nc++]=x;if(hi[x]==ps)L|=1ULL<<bSl[x];}
for(int s=0;s<64;s++)if(ag[s]>=0)al[na++]=s;sort(al,al+na,[&](int a,int b){return rk[ag[a]]<rk[ag[b]];});
vector<ull>xb(nc),pm(nc),lm(nc);vector<double>bc(nc);
for(int c=0;c<nc;c++){int x=C[c];xb[c]=1ULL<<bSl[x];pm[c]=lm[c]=0;for(int u:pred[x])if(hi[u]>=ps)pm[c]|=1ULL<<bSl[u];double s=0;for(int y=0;y<n;y++)if(hi[y]>k&&rk[y]<rk[x])s+=(double)Ov[x]*PIv[y]-(double)PIv[x]*Ov[y];bc[c]=s*iB+bI[x];
for(int j=0;j<na;j++)if(rk[ag[al[j]]]<rk[x])lm[c]|=1ULL<<al[j];}
ch.clear();BC rc{0,-1,0};double cP[66],cO[66];
for(size_t i=0;i<cm.size();i++){ull mk=cm[i],ms=L&~mk;int m1=__builtin_popcountll(ms),l=cl[i],j=0;if(m1>1)continue;double v0=cv[i]-(l>=0?bO[l]:0);cP[0]=cO[0]=0;
for(int a=0;a<na;a++){int s=al[a],y=ag[s];cP[j+1]=cP[j]+PIv[y];cO[j+1]=cO[j]+Ov[y];j+=mk>>s&1;}
for(int c=0;c<nc;c++){if(mk&xb[c]||(mk&pm[c])!=pm[c]||(m1&&xb[c]!=ms))continue;int q=__builtin_popcountll(mk&lm[c]);
ch.push_back({v0+(l>=0?V(l,C[c]):0)-bc[c]+(Ov[C[c]]*cP[q]-PIv[C[c]]*cO[q])*iB,(int)i,c});if((int)i==rP&&C[c]==R[ps])rc=ch.back();}}
if(ch.empty())return;
if((int)ch.size()>2*K){nth_element(ch.begin(),ch.begin()+2*K,ch.end(),[](const BC&a,const BC&b){return a.v>b.v;});ch.resize(2*K);if(rc.p>=0)ch.push_back(rc);}
size_t h=1;while(h<2*ch.size()+16)h*=2;hv.assign(h,-1);nm.clear();nl.clear();nv.clear();np.clear();int ri=-1;
for(auto&e:ch){int x=C[e.c];ull m=(cm[e.p]|xb[e.c])&~L;size_t i=(m*0x9E3779B97F4A7C15ULL^x*0xC2B2AE3D27D4EB4FULL)>>20&(h-1);
while(hv[i]>=0&&!(nm[hv[i]]==m&&nl[hv[i]]==x))i=(i+1)&(h-1);
if(hv[i]<0)hv[i]=nm.size(),nm.push_back(m),nl.push_back(x),nv.push_back(e.v),np.push_back(e.p);else if(nv[hv[i]]<e.v)nv[hv[i]]=e.v,np[hv[i]]=e.p;if(e.p==rP&&x==R[ps])ri=hv[i];}
if((int)nm.size()>K){vector<int>d(nm.size());iota(d.begin(),d.end(),0);nth_element(d.begin(),d.begin()+K,d.end(),[&](int a,int b){return nv[a]>nv[b];});d.resize(K);
int at=-1;for(int i=0;i<K;i++)if(d[i]==ri)at=i;if(ri>=0&&at<0)d[K-1]=ri,at=K-1;ri=at;
vector<ull>a1;vector<short>a2;vector<double>a3;vector<int>a4;for(int i:d)a1.push_back(nm[i]),a2.push_back(nl[i]),a3.push_back(nv[i]),a4.push_back(np[i]);nm=a1;nl=a2;nv=a3;np=a4;}
rP=ri;pa[ps]=np;la[ps]=nl;cm.swap(nm);cl.swap(nl);cv.swap(nv);
double t=now(),r=(tE-t)/(n-k)/(t-tS+1e-9);tS=t;if(k&&(r<.9||r>1.25))K=(int)min(2e4,max(1.,K*min(1.25,max(.5,r))));}
vector<int>d(cm.size());iota(d.begin(),d.end(),0);sort(d.begin(),d.end(),[&](int a,int b){return cv[a]-bO[cl[a]]>cv[b]-bO[cl[b]];});
double f0,f;ll c;if(!evaluateOrder(R,f0,c))return;static int T[MAXN+2];
for(int t=0;t<(int)d.size()&&t<4;t++){int i=d[t];for(int k=n;k;k--)T[k]=la[k][i],i=pa[k][i];if(evaluateOrder(T,f,c)&&c<=B&&f>f0)f0=f,memcpy(R+1,T+1,4*n);}}
