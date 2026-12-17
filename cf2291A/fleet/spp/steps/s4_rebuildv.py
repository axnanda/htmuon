#!/usr/bin/env python3
"""S4: rebuildV builds V with AVX2 gathers and writes VT as its transpose in the same pass.
Base: for every (i,j) both V[i][j] = W[li][lj].s*iv - rm*W[li][lj].r and VT[i][j] (same formula on WT) are computed
from scattered reads (li = labInv[i]) of W and WT (4 MB read, 2 MB written per rebuild); glue and threshold bonuses are
then added to V[x][y] and VT[y][x].
VT[i][j] uses exactly the operands of V[j][i] (WT[a][b] = W[b][a]), so before the bonuses VT is V transposed bit for
bit. Now each 8x8 block of V is computed from 8-lane gathers of W (same float mul/mul/sub: the avx2 target enables no
FMA and ISO mode does not contract), stored, transposed in registers and stored into VT (W read once: 2 MB read,
2 MB written). Edge rows/columns (n+1 not a multiple of 8) use the scalar formula and mirror the value. The bonus loops
are unchanged and still update both mirror elements in the same order. Padding entries are not written, as before."""
import sys, os; sys.path.insert(0, os.path.dirname(__file__)); from common import *
s = load()
old = '''for(int i=0;i<=n;i++){const SR*w=W+labInv[i]*ST,*wt=WT+labInv[i]*ST;float*v=V+i*ST,*vt=VT+i*ST;for(int j=0;j<=n;j++){int c=labInv[j];v[j]=w[c].s*iv-rm*w[c].r;vt[j]=wt[c].s*iv-rm*wt[c].r;}}'''
new = '''{const int N1=n+1,NB=N1&~7;const __m256 viv=_mm256_set1_ps(iv),vrm=_mm256_set1_ps(rm);
for(int i0=0;i0<NB;i0+=8){const float*w0=(const float*)(W+labInv[i0]*ST),*w1=(const float*)(W+labInv[i0+1]*ST),*w2=(const float*)(W+labInv[i0+2]*ST),*w3=(const float*)(W+labInv[i0+3]*ST),
*w4=(const float*)(W+labInv[i0+4]*ST),*w5=(const float*)(W+labInv[i0+5]*ST),*w6=(const float*)(W+labInv[i0+6]*ST),*w7=(const float*)(W+labInv[i0+7]*ST);
for(int j0=0;j0<NB;j0+=8){const __m256i id=_mm256_slli_epi32(_mm256_loadu_si256((const __m256i*)(labInv+j0)),1);
#define RVG(w) _mm256_sub_ps(_mm256_mul_ps(_mm256_i32gather_ps(w,id,4),viv),_mm256_mul_ps(vrm,_mm256_i32gather_ps(w+1,id,4)))
const __m256 r0=RVG(w0),r1=RVG(w1),r2=RVG(w2),r3=RVG(w3),r4=RVG(w4),r5=RVG(w5),r6=RVG(w6),r7=RVG(w7);
#undef RVG
_mm256_storeu_ps(V+(i0+0)*ST+j0,r0);_mm256_storeu_ps(V+(i0+1)*ST+j0,r1);_mm256_storeu_ps(V+(i0+2)*ST+j0,r2);_mm256_storeu_ps(V+(i0+3)*ST+j0,r3);
_mm256_storeu_ps(V+(i0+4)*ST+j0,r4);_mm256_storeu_ps(V+(i0+5)*ST+j0,r5);_mm256_storeu_ps(V+(i0+6)*ST+j0,r6);_mm256_storeu_ps(V+(i0+7)*ST+j0,r7);
const __m256 t0=_mm256_unpacklo_ps(r0,r1),t1=_mm256_unpackhi_ps(r0,r1),t2=_mm256_unpacklo_ps(r2,r3),t3=_mm256_unpackhi_ps(r2,r3),
t4=_mm256_unpacklo_ps(r4,r5),t5=_mm256_unpackhi_ps(r4,r5),t6=_mm256_unpacklo_ps(r6,r7),t7=_mm256_unpackhi_ps(r6,r7);
const __m256 u0=_mm256_shuffle_ps(t0,t2,0x44),u1=_mm256_shuffle_ps(t0,t2,0xEE),u2=_mm256_shuffle_ps(t1,t3,0x44),u3=_mm256_shuffle_ps(t1,t3,0xEE),
u4=_mm256_shuffle_ps(t4,t6,0x44),u5=_mm256_shuffle_ps(t4,t6,0xEE),u6=_mm256_shuffle_ps(t5,t7,0x44),u7=_mm256_shuffle_ps(t5,t7,0xEE);
_mm256_storeu_ps(VT+(j0+0)*ST+i0,_mm256_permute2f128_ps(u0,u4,0x20));_mm256_storeu_ps(VT+(j0+1)*ST+i0,_mm256_permute2f128_ps(u1,u5,0x20));
_mm256_storeu_ps(VT+(j0+2)*ST+i0,_mm256_permute2f128_ps(u2,u6,0x20));_mm256_storeu_ps(VT+(j0+3)*ST+i0,_mm256_permute2f128_ps(u3,u7,0x20));
_mm256_storeu_ps(VT+(j0+4)*ST+i0,_mm256_permute2f128_ps(u0,u4,0x31));_mm256_storeu_ps(VT+(j0+5)*ST+i0,_mm256_permute2f128_ps(u1,u5,0x31));
_mm256_storeu_ps(VT+(j0+6)*ST+i0,_mm256_permute2f128_ps(u2,u6,0x31));_mm256_storeu_ps(VT+(j0+7)*ST+i0,_mm256_permute2f128_ps(u3,u7,0x31));}}
for(int i=0;i<N1;i++){const SR*w=W+labInv[i]*ST;for(int j=(i<NB?NB:0);j<N1;j++){int c=labInv[j];const float x=w[c].s*iv-rm*w[c].r;V[i*ST+j]=x;VT[j*ST+i]=x;}}}'''
s = rep(s, old, new)
save(s)
