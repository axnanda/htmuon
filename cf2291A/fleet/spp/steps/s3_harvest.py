#!/usr/bin/env python3
"""S3: record harvest (hI) children walked and evaluated at segment level.
Base: every child (subset of toggled difference cycles) is made by swapping successors in hA, walked node by node
(O(n)) to test that it is a single tour, and every Hamiltonian child is copied and scored by evaluateOrder
(O(n + preds), random W reads).
Now, once per round: the parent tour A is cut after every disagreeing node, after the depot and after A[n]. Between cuts
the successor of every node is the same in every child, so a child is a sequence of these segments. Per segment we keep
first/last node, length, sum O, sum PIv, internal cost (sum PIv*O-before + POUT*O), the interval of start positions
allowed by all windows, both possible next segments (A side / B side) with the component of its last node, and the
distinct other segments holding a reduced predecessor of one of its nodes; plus the total S and R of all internal edges.
A child (bit mask of toggled components) is walked in O(#segments) without touching hA; a Hamiltonian child is scored in
O(#segments + #cross-segment pred pairs):
- Hamiltonian <=> the walk from the depot visits all segments (the segment-level successor map is a bijection);
- windows/precedence: same boolean (within a segment A's order is kept and A is legal);
- cost: integer, exact; G and E: every S and R float is a multiple of 2^-33 (inputs have at most 3 decimals, smallest
  non-zero value 0.001 > 2^-10) and every partial sum stays below 2^20, so double sums are exact in any order and equal
  the base's sequential sums bit for bit; the score goes through the same scoreOf.
Children are enumerated in the base order (Gray code / single components), the strict '>' keeps the first best, and the
chosen subset is applied with the base's toggles and rebuild. hE (the evaluation budget that gates harvest calls) counts
exactly the same children. Rounds with more than 63 components (never seen) use the base code.
-DS3CHECK builds a self-check that also runs the base walk + evaluateOrder per child and aborts on any difference."""
import sys, os; sys.path.insert(0, os.path.dirname(__file__)); from common import *
s = load()
s = rep(s, 'static int hR[MAXN+2],hC[MAXN+2],hD[MAXN+2],hA[MAXN+1],hB[MAXN+1],hP[MAXN+1],hT[MAXN+1],hS[MAXN+2];static char hV[MAXN+1];',
        'static int hR[MAXN+2],hC[MAXN+2],hD[MAXN+2],hA[MAXN+1],hB[MAXN+1],hP[MAXN+1],hT[MAXN+1],hS[MAXN+2];static char hV[MAXN+1];'
        'static ll sgO[MAXN+2],sgPI[MAXN+2],sgCi[MAXN+2];'
        'static int sgF[MAXN+2],sgL[MAXN+2],sgLen[MAXN+2],sgLo[MAXN+2],sgHi[MAXN+2],sgOf[MAXN+1],sgSt[MAXN+1],sgSq[MAXN+2],sgPo[MAXN+3],sgPx[5016],sgMk[MAXN+2],'
        'sgNA[MAXN+2],sgNB[MAXN+2],sgCm[MAXN+2],hCm[MAXN+1];int sgMkC=0;')
old_round = '''int c=0,t=0;unsigned b=0;double f=F+1e-10;
for(int u=0;u<=n;u++)hP[hB[u]]=u,hV[u]=hA[u]==hB[u];
for(int s=0;s<=n;s++)if(!hV[s]){hS[c++]=t;int u=s;do hV[u]=1,hT[t++]=u,u=hP[hA[u]];while(u!=s&&t<=n);}
hS[c]=t;
auto tg=[&](int j){for(int i=hS[j];i<hS[j+1];i++)swap(hA[hT[i]],hB[hT[i]]);};
auto ts=[&](unsigned m){int v=hA[n],k=0;while(v!=n&&k<n)hC[++k]=v,v=hA[v];double q;ll z;if(k==n&&v==n&&(hE++,evaluateOrder(hC,q,z))&&z<=B&&q>f)f=q,b=m;};
if(c>8)for(int j=0;j<c;j++)tg(j),ts(j+1),tg(j);
else if(c){for(unsigned i=1;i<1u<<c;i++){tg(__builtin_ctz(i));unsigned m=i^i>>1;if(m+1<1u<<c)ts(m);}tg(c-1);}'''
new_round = '''int c=0,t=0;unsigned b=0;double f=F+1e-10;
for(int u=0;u<=n;u++)hP[hB[u]]=u,hV[u]=hA[u]==hB[u],hCm[u]=63;
for(int s=0;s<=n;s++)if(!hV[s]){hS[c++]=t;int u=s;do hV[u]=1,hT[t++]=u,hCm[u]=c-1,u=hP[hA[u]];while(u!=s&&t<=n);}
hS[c]=t;
auto tg=[&](int j){for(int i=hS[j];i<hS[j+1];i++)swap(hA[hT[i]],hB[hT[i]]);};
if(c>63){
auto ts=[&](unsigned m){int v=hA[n],k=0;while(v!=n&&k<n)hC[++k]=v,v=hA[v];double q;ll z;if(k==n&&v==n&&(hE++,evaluateOrder(hC,q,z))&&z<=B&&q>f)f=q,b=m;};
for(int j=0;j<c;j++)tg(j),ts(j+1),tg(j);
}else if(c){
int ns=0;double GI=0,EI=0;
{int cur=-1,pv=-1;
for(int k=1;k<=n;k++){const int u=A[k];
if(cur<0){cur=ns++;sgF[cur]=u;sgLen[cur]=0;sgO[cur]=0;sgPI[cur]=0;sgCi[cur]=0;sgLo[cur]=-(1<<30);sgHi[cur]=1<<30;sgSt[u]=cur;}
else{const SR w=W[pv*ST+u];GI+=w.s;EI+=w.r;}
const int off=sgLen[cur];
if(lo[u]-off>sgLo[cur])sgLo[cur]=lo[u]-off;
if(hi[u]-off<sgHi[cur])sgHi[cur]=hi[u]-off;
sgCi[cur]+=PIv[u]*sgO[cur]+POUTv[u]*Ov[u];sgO[cur]+=Ov[u];sgPI[cur]+=PIv[u];
sgOf[u]=cur;sgLen[cur]=off+1;pv=u;
if(hCm[u]!=63||k==n){sgL[cur]=u;cur=-1;}}}
const int DEP=ns;sgSt[n]=DEP;sgL[DEP]=n;
for(int j=0;j<=ns;j++){const int e=sgL[j];sgNA[j]=sgSt[hA[e]];sgNB[j]=sgSt[hB[e]];sgCm[j]=hCm[e];}
{int e=0,j=-1;
for(int k=1;k<=n;k++){const int v=A[k],sj=sgOf[v];
if(sj!=j){j=sj;sgPo[j]=e;sgMkC++;}
for(int u:pred[v]){const int su=sgOf[u];if(su!=sj&&sgMk[su]!=sgMkC){sgMk[su]=sgMkC;sgPx[e++]=su;}}}
sgPo[ns]=e;}
auto ts=[&](unsigned long long mk,unsigned m){
int cs=(mk>>sgCm[DEP]&1)?sgNB[DEP]:sgNA[DEP],nv=0;
while(cs!=DEP&&nv<ns){sgSq[nv++]=cs;cs=(mk>>sgCm[cs]&1)?sgNB[cs]:sgNA[cs];}
#ifdef S3CHECK
{for(int j=0;j<c;j++)if(mk>>j&1)tg(j);
int v=hA[n],k=0;while(v!=n&&k<n)hC[++k]=v,v=hA[v];bool h0=k==n&&v==n,h1=cs==DEP&&nv==ns;if(h0!=h1){fprintf(stderr,"S3CHECK ham mismatch\\n");abort();}
if(h0){double q0;ll z0;bool ok0=evaluateOrder(hC,q0,z0);bool ok1=true;
sgMkC++;ll P=L0,C=0;int pos=1;double g=GI,e=EI;int pl_=n;
for(int i=0;i<ns&&ok1;i++){const int j=sgSq[i];
if(pos<sgLo[j]||pos>sgHi[j]){ok1=false;break;}
for(int x=sgPo[j];x<sgPo[j+1];x++)if(sgMk[sgPx[x]]!=sgMkC){ok1=false;break;}
sgMk[j]=sgMkC;C+=sgPI[j]*P+sgCi[j];P+=sgO[j];pos+=sgLen[j];
const SR w=W[pl_*ST+sgF[j]];g+=w.s;e+=w.r;pl_=sgL[j];}
if(ok0!=ok1){fprintf(stderr,"S3CHECK valid mismatch %d %d\\n",ok0,ok1);abort();}
if(ok0){double q1=scoreOf(g,e,C);if(C!=z0||memcmp(&q0,&q1,8)){fprintf(stderr,"S3CHECK value mismatch %lld %lld %.17g %.17g\\n",z0,C,q0,q1);abort();}}}
for(int j=0;j<c;j++)if(mk>>j&1)tg(j);}
#endif
if(cs!=DEP||nv!=ns)return;
hE++;
sgMkC++;ll P=L0,C=0;int pos=1;double g=GI,e=EI;int pl_=n;
for(int i=0;i<ns;i++){const int j=sgSq[i];
if(pos<sgLo[j]||pos>sgHi[j])return;
for(int x=sgPo[j];x<sgPo[j+1];x++)if(sgMk[sgPx[x]]!=sgMkC)return;
sgMk[j]=sgMkC;C+=sgPI[j]*P+sgCi[j];P+=sgO[j];pos+=sgLen[j];
const SR w=W[pl_*ST+sgF[j]];g+=w.s;e+=w.r;pl_=sgL[j];}
if(C<=B){const double q=scoreOf(g,e,C);if(q>f)f=q,b=m;}};
if(c>8)for(int j=0;j<c;j++)ts(1ULL<<j,(unsigned)j+1);
else for(unsigned i=1;i<1u<<c;i++){unsigned m=i^i>>1;if(m+1<1u<<c)ts(m,m);}
}'''
s = rep(s, old_round, new_round)
save(s)
