# Patch 8 (exact): pickCut evaluates all candidate values first, then a tree max and a first-index select
# (same result as the sequential strict '>' argmax), removing the serial max dependency chain.
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
rep("""if(openRoute){
for(int t=0;t<tries;t++){
s^=s<<7;s^=s>>9;const ull code=s;
const int l=1+((unsigned(code)*ull(limit))>>32);
const int x=1+(((code>>32&65535)*(n-l+1))>>16),y=x+l;
const double z=val(x,y);
const int bm=-(int)(z>h);h=_mm_cvtsd_f64(_mm_max_sd(_mm_set_sd(h),_mm_set_sd(z)));a=(x&bm)|(a&~bm);len=(l&bm)|(len&~bm);
}}else{""", """if(openRoute){
static double zv[64];static int xv[64],lv[64];
const int T2=tries<64?tries:64;
for(int t=0;t<T2;t++){
s^=s<<7;s^=s>>9;const ull code=s;
const int l=1+((unsigned(code)*ull(limit))>>32);
const int x=1+(((code>>32&65535)*(n-l+1))>>16),y=x+l;
zv[t]=val(x,y);xv[t]=x;lv[t]=l;
}
if(T2>0){
// maximum of zv[0..T2) by a pairwise tree; then the first index attaining it (strict '>' sequential semantics)
__m128d m0=_mm_set_sd(zv[0]),m1=_mm_set_sd(T2>1?zv[1]:zv[0]),m2=_mm_set_sd(T2>2?zv[2]:zv[0]),m3=_mm_set_sd(T2>3?zv[3]:zv[0]);
for(int t=4;t+3<T2;t+=4){m0=_mm_max_sd(m0,_mm_set_sd(zv[t]));m1=_mm_max_sd(m1,_mm_set_sd(zv[t+1]));m2=_mm_max_sd(m2,_mm_set_sd(zv[t+2]));m3=_mm_max_sd(m3,_mm_set_sd(zv[t+3]));}
for(int t=(T2>=4?(T2&~3):T2);t<T2;t++)m0=_mm_max_sd(m0,_mm_set_sd(zv[t]));
const double zmax=_mm_cvtsd_f64(_mm_max_sd(_mm_max_sd(m0,m1),_mm_max_sd(m2,m3)));
if(zmax>h){int bt=T2-1;for(int t=T2-2;t>=0;t--){const int bm=-(int)(zv[t]==zmax);bt=(t&bm)|(bt&~bm);}
if(zv[bt]>h){a=xv[bt];len=lv[bt];h=zv[bt];}}
}
}else{""")
rep('int tryMax=param("TRYMAX"', 'if(tries>64)tries=64;\nint tryMax=param("TRYMAX"')
open(sys.argv[2], 'w').write(src)
print('ok')
