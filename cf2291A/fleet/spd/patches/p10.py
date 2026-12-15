# Patch 10 (exact): branch-free compaction of prefilter survivors in filtInsR/filtInsL; exact double test after the loop.
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
rep("""int rem=qmax-q;mk&=(2<<(rem<7?rem:7))-1;
mk&=(brk&-brk)-1;
if(mk){
float gs[8];_mm256_storeu_ps(gs,g);
do{int j=__builtin_ctz(mk);mk&=mk-1;
double tt=POd[q+j+1]*aP-PPd[q+j+1]*bO,dd=(c0+(double)gs[j])-tt;
if(dd>cut&&tt<=lim){cq[nc]=q+j;cF[nc]=dd;nc++;}}while(mk);
}
if(brk)break;
}
return nc;
}""", """int rem=qmax-q;mk&=(2<<(rem<7?rem:7))-1;
mk&=(brk&-brk)-1;
{const int m0=mk&15,m1=mk>>4;
__m128i qv=_mm_add_epi32(_mm_set1_epi32(q),_mm_setr_epi32(0,1,2,3));
__m128i pm=_mm_load_si128((const __m128i*)cmpA4[m0]);
_mm_storeu_si128((__m128i*)(fbQ+nb),_mm_castps_si128(_mm_permutevar_ps(_mm_castsi128_ps(qv),pm)));
_mm_storeu_ps(fbG+nb,_mm_permutevar_ps(_mm256_castps256_ps128(g),pm));nb+=cnt4[m0];
qv=_mm_add_epi32(qv,_mm_set1_epi32(4));pm=_mm_load_si128((const __m128i*)cmpA4[m1]);
_mm_storeu_si128((__m128i*)(fbQ+nb),_mm_castps_si128(_mm_permutevar_ps(_mm_castsi128_ps(qv),pm)));
_mm_storeu_ps(fbG+nb,_mm_permutevar_ps(_mm256_extractf128_ps(g,1),pm));nb+=cnt4[m1];}
if(brk)break;
}
for(int c=0;c<nb;c++){const int qq=fbQ[c];const double tt=POd[qq+1]*aP-PPd[qq+1]*bO,dd=(c0+(double)fbG[c])-tt;
if(dd>cut&&tt<=lim){cq[nc]=qq;cF[nc]=dd;nc++;}}
return nc;
}""")
rep("""int cutl=qmin-b;mk&=-(1<<(cutl>0?cutl:0));
mk&=aboveTop[brk];
if(mk){
float gs[8];_mm256_storeu_ps(gs,g);
do{int j=31-__builtin_clz(mk);mk^=1<<j;
double tt=POd[b+j+1]*aP-PPd[b+j+1]*bO,dd=(c0+(double)gs[j])-tt;
if(dd>cut&&tt<=lim){cq[nc]=b+j;cF[nc]=dd;nc++;}}while(mk);
}
if(brk)break;
}
return nc;
}""", """int cutl=qmin-b;mk&=-(1<<(cutl>0?cutl:0));
mk&=aboveTop[brk];
{const int m0=mk&15,m1=mk>>4;
__m128i qv=_mm_add_epi32(_mm_set1_epi32(b+4),_mm_setr_epi32(0,1,2,3));
__m128i pm=_mm_load_si128((const __m128i*)cmpD4[m1]);
_mm_storeu_si128((__m128i*)(fbQ+nb),_mm_castps_si128(_mm_permutevar_ps(_mm_castsi128_ps(qv),pm)));
_mm_storeu_ps(fbG+nb,_mm_permutevar_ps(_mm256_extractf128_ps(g,1),pm));nb+=cnt4[m1];
qv=_mm_sub_epi32(qv,_mm_set1_epi32(4));pm=_mm_load_si128((const __m128i*)cmpD4[m0]);
_mm_storeu_si128((__m128i*)(fbQ+nb),_mm_castps_si128(_mm_permutevar_ps(_mm_castsi128_ps(qv),pm)));
_mm_storeu_ps(fbG+nb,_mm_permutevar_ps(_mm256_castps256_ps128(g),pm));nb+=cnt4[m0];}
if(brk)break;
}
for(int c=0;c<nb;c++){const int qq=fbQ[c];const double tt=POd[qq+1]*aP-PPd[qq+1]*bO,dd=(c0+(double)fbG[c])-tt;
if(dd>cut&&tt<=lim){cq[nc]=qq;cF[nc]=dd;nc++;}}
return nc;
}""")
rep("AVX2FN static int filtInsR(", "static int fbQ[MAXN+24];static float fbG[MAXN+24];\nAVX2FN static int filtInsR(")
# per-call candidate buffer count
def rep_in(fn_start, fn_end, old, new):
    global src
    i = src.index(fn_start); j = src.index(fn_end, i)
    body = src[i:j]
    assert body.count(old) == 1, (body.count(old), old[:60])
    src = src[:i] + body.replace(old, new) + src[j:]
rep_in("AVX2FN static int filtInsR(", "AVX2FN static int filtInsL(", "for(;q<=qmax;q+=8){", "int nb=0;\nfor(;q<=qmax;q+=8){")
rep_in("AVX2FN static int filtInsL(", "AVX2FN static int skipScanR(", "for(;q>=qmin;q-=8){", "int nb=0;\nfor(;q>=qmin;q-=8){")
open(sys.argv[2], 'w').write(src)
print('ok')
