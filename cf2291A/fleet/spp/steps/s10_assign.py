#!/usr/bin/env python3
"""S10: the Hungarian part of the assignment start (one-off, 8-23 ms at N=350-500) with AVX2 inner loops.
Per augmenting step the base scans all unvisited columns t: f=(am[a][t]-u[a])-v[t]; if(f<d[t]) d[t]=f, prev[t]=j;
and keeps dx/b with 'd[t]<dx || (d[t]==dx && owner[t]<0)' in index order; then u[owner[t]]+=dx, v[t]-=dx for visited
t and d[t]-=dx for the others. Now: pass 1 does the same element-wise update 4 lanes at a time and takes the minimum M
of the updated d over unvisited columns (min is exact); pass 2 picks b by the base's rule, which for a sequential scan
means: the last unvisited t with d[t]==M and owner[t]<0 if there is one, else the first unvisited t with d[t]==M;
pass 3 applies -dx with masks (v for visited, d for unvisited) and the u updates over the visited list (distinct
owners, one add each). Same operations per element, so u, v, d, prev, owner and the result are identical; the
deadline check is unchanged."""
import sys, os; sys.path.insert(0, os.path.dirname(__file__)); from common import *
s = load()
old = '''for(int i=0;i<=n;i++){
if(!(i&15)&&now()>deadline)return false;
bool visited[MAXN]={};
fill(d,d+MAXN,1e20);
owner[root]=i;
int j=root;
do{
visited[j]=true;
int a=owner[j],b=-1;
double dx=1e30;
for(int t=0;t<=n;t++)if(!visited[t]){
double f=am[a][t]-u[a]-v[t];
if(f<d[t]){d[t]=f;prev[t]=j;}
if(d[t]<dx||(d[t]==dx&&owner[t]<0)){dx=d[t];b=t;}
}
for(int t=0;t<=root;t++){
if(visited[t]){u[owner[t]]+=dx;v[t]-=dx;}
else d[t]-=dx;
}
j=b;
}while(owner[j]!=-1);
while(j!=root){int k=prev[j];owner[j]=owner[k];j=k;}
}'''
new = '''static long long vmk[MAXN+4];static int visL[MAXN+2];
const int N4=(n+1)&~3;
for(int i=0;i<=n;i++){
if(!(i&15)&&now()>deadline)return false;
for(int t=0;t<=n;t++)vmk[t]=0;
fill(d,d+MAXN,1e20);
owner[root]=i;
int j=root,nvis=0;
do{
if(j<=n)vmk[j]=-1;
visL[nvis++]=j;
const int a=owner[j];const double ua=u[a];const double*ar=am[a];
const __m256d vua=_mm256_set1_pd(ua),vinf=_mm256_set1_pd(INFINITY);const __m128i vj=_mm_set1_epi32(j);
__m256d vM=vinf;double M=INFINITY;
int t=0;
for(;t<N4;t+=4){
const __m256d vis=_mm256_castsi256_pd(_mm256_loadu_si256((const __m256i*)(vmk+t)));
const __m256d f=_mm256_sub_pd(_mm256_sub_pd(_mm256_loadu_pd(ar+t),vua),_mm256_loadu_pd(v+t));
const __m256d dd=_mm256_loadu_pd(d+t);
const __m256d up=_mm256_andnot_pd(vis,_mm256_cmp_pd(f,dd,_CMP_LT_OQ));
const __m256d nd=_mm256_blendv_pd(dd,f,up);
_mm256_storeu_pd(d+t,nd);
const __m128i up32=_mm256_castsi256_si128(_mm256_permutevar8x32_epi32(_mm256_castpd_si256(up),_mm256_setr_epi32(0,2,4,6,0,2,4,6)));
_mm_storeu_si128((__m128i*)(prev+t),_mm_blendv_epi8(_mm_loadu_si128((const __m128i*)(prev+t)),vj,up32));
vM=_mm256_min_pd(vM,_mm256_blendv_pd(nd,vinf,vis));}
{__m128d m2=_mm_min_pd(_mm256_castpd256_pd128(vM),_mm256_extractf128_pd(vM,1));M=_mm_cvtsd_f64(_mm_min_sd(m2,_mm_unpackhi_pd(m2,m2)));}
for(;t<=n;t++)if(!vmk[t]){double f=ar[t]-ua-v[t];if(f<d[t]){d[t]=f;prev[t]=j;}if(d[t]<M)M=d[t];}
int bFirst=-1,bLastNeg=-1;
const __m256d vMM=_mm256_set1_pd(M);
for(t=0;t<N4;t+=4){
const __m256d vis=_mm256_castsi256_pd(_mm256_loadu_si256((const __m256i*)(vmk+t)));
const int eq=_mm256_movemask_pd(_mm256_andnot_pd(vis,_mm256_cmp_pd(_mm256_loadu_pd(d+t),vMM,_CMP_EQ_OQ)));
if(eq){if(bFirst<0)bFirst=t+__builtin_ctz(eq);
const int ng=_mm_movemask_ps(_mm_castsi128_ps(_mm_cmplt_epi32(_mm_loadu_si128((const __m128i*)(owner+t)),_mm_setzero_si128())))&eq;
if(ng)bLastNeg=t+31-__builtin_clz(ng);}}
for(;t<=n;t++)if(!vmk[t]&&d[t]==M){if(bFirst<0)bFirst=t;if(owner[t]<0)bLastNeg=t;}
const int b=bLastNeg>=0?bLastNeg:bFirst;
const double dx=M;
const __m256d vdx=_mm256_set1_pd(dx);
for(t=0;t<N4;t+=4){
const __m256d vis=_mm256_castsi256_pd(_mm256_loadu_si256((const __m256i*)(vmk+t)));
const __m256d dd=_mm256_loadu_pd(d+t),vv=_mm256_loadu_pd(v+t);
_mm256_storeu_pd(d+t,_mm256_blendv_pd(_mm256_sub_pd(dd,vdx),dd,vis));
_mm256_storeu_pd(v+t,_mm256_blendv_pd(vv,_mm256_sub_pd(vv,vdx),vis));}
for(;t<=n;t++){if(vmk[t])v[t]-=dx;else d[t]-=dx;}
v[root]-=dx;
for(int q=0;q<nvis;q++)u[owner[visL[q]]]+=dx;
j=b;
}while(owner[j]!=-1);
while(j!=root){int k=prev[j];owner[j]=owner[k];j=k;}
}'''
s = rep(s, old, new)
save(s)
