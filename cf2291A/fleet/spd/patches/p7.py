# Patch 7 (statistically equivalent, not bit-exact): pickCut draws its candidate cuts from a separate RNG stream,
# one call ahead, and prefetches their V entries so the next call finds them in cache.
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
rep("""auto pickCut=[&](int&aR,int&lenR){
if(phase0||tries<=0||(int)rnk(100)>=tryFreq)return;
auto val=[&](int x,int y){return V[pl[x-1]*ST+pl[y]]-weight*(eV[x-1]+eV[y-1]);};
int a=aR,len=lenR;
double h=val(a,a+len);
const int limit=min(tryMax,n-1);
ull s=rs;
if(openRoute){
for(int t=0;t<tries;t++){
s^=s<<7;s^=s>>9;const ull code=s;
const int l=1+((unsigned(code)*ull(limit))>>32);
const int x=1+(((code>>32&65535)*(n-l+1))>>16),y=x+l;
const double z=val(x,y);
const int bm=-(int)(z>h);h=_mm_cvtsd_f64(_mm_max_sd(_mm_set_sd(h),_mm_set_sd(z)));a=(x&bm)|(a&~bm);len=(l&bm)|(len&~bm);
}}else{
for(int t=0;t<tries;t++){
s^=s<<7;s^=s>>9;const ull code=s;
const int l=1+((unsigned(code)*ull(limit))>>32);
const int x=1+(((code>>32&65535)*(n-l+1))>>16),y=x+l;
if(!((y<=n&&sl[y]>=l&&sr[x]&&sr[y-1])||(x>1&&sr[x-1]>=l&&sl[x]&&sl[y-1])))continue;
const double z=val(x,y);
const int bm=-(int)(z>h);h=_mm_cvtsd_f64(_mm_max_sd(_mm_set_sd(h),_mm_set_sd(z)));a=(x&bm)|(a&~bm);len=(l&bm)|(len&~bm);
}}
rs=s;aR=a;lenR=len;
};""", """// candidate cuts for the next pickCut call, drawn from their own stream and prefetched one call ahead
if(tries>64)tries=64;
static int pcX[64],pcL[64];ull rsC=rs^0x6A09E667F3BCC909ULL;for(int i=0;i<10;i++){rsC^=rsC<<7;rsC^=rsC>>9;}
const int pcLimit=min(tryMax,n-1);
auto genCut=[&](){ull s=rsC;
for(int t=0;t<tries;t++){s^=s<<7;s^=s>>9;const ull code=s;
const int l=1+((unsigned(code)*ull(pcLimit))>>32);
const int x=1+(((code>>32&65535)*(n-l+1))>>16);
pcX[t]=x;pcL[t]=l;__builtin_prefetch(V+pl[x-1]*ST+pl[x+l]);}
rsC=s;};
if(tries>0)genCut();
auto pickCut=[&](int&aR,int&lenR){
if(phase0||tries<=0||(int)rnk(100)>=tryFreq)return;
auto val=[&](int x,int y){return V[pl[x-1]*ST+pl[y]]-weight*(eV[x-1]+eV[y-1]);};
int a=aR,len=lenR;
double h=val(a,a+len);
if(openRoute){
for(int t=0;t<tries;t++){
const int l=pcL[t],x=pcX[t],y=x+l;
const double z=val(x,y);
const int bm=-(int)(z>h);h=_mm_cvtsd_f64(_mm_max_sd(_mm_set_sd(h),_mm_set_sd(z)));a=(x&bm)|(a&~bm);len=(l&bm)|(len&~bm);
}}else{
for(int t=0;t<tries;t++){
const int l=pcL[t],x=pcX[t],y=x+l;
if(!((y<=n&&sl[y]>=l&&sr[x]&&sr[y-1])||(x>1&&sr[x-1]>=l&&sl[x]&&sl[y-1])))continue;
const double z=val(x,y);
const int bm=-(int)(z>h);h=_mm_cvtsd_f64(_mm_max_sd(_mm_set_sd(h),_mm_set_sd(z)));a=(x&bm)|(a&~bm);len=(l&bm)|(len&~bm);
}}
aR=a;lenR=len;
genCut();
};""")
open(sys.argv[2], 'w').write(src)
print('ok')
