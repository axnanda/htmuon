# spd2 lever 1 (exact): prefetch the first scan blocks of the segment's rows (both orientations) and of the
# position-indexed arrays right after the segment is fixed, ~150-250 cycles before the scans.
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
K = int(sys.argv[3]) if len(sys.argv) > 3 else 2
rep("""pickCut(a,len);lsP[len>3]++;
int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
precBounds(a,len);""", """pickCut(a,len);lsP[len>3]++;
int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
{const int q1=a+len,q2=a-2,lf=lab[fN],ll=lab[lN];
const float*r0=VT+lf*ST,*r1=V+ll*ST;
for(int k=0;k<%d;k++){__builtin_prefetch(r0+pl[q1+8*k]);__builtin_prefetch(r1+pl[q1+8*k+1]);__builtin_prefetch(r0+pl[q2-8*k]);__builtin_prefetch(r1+pl[q2-8*k+1]);}
__builtin_prefetch(eV+q1);__builtin_prefetch(sl+q1);__builtin_prefetch(POf+q1+1);__builtin_prefetch(PPf+q1+1);
__builtin_prefetch(eV+q2-7);__builtin_prefetch(sr+q2-6);__builtin_prefetch(POf+q2-6);__builtin_prefetch(PPf+q2-6);
if(len>1&&len<=revMax){const float*r2=VT+ll*ST,*r3=V+lf*ST;
for(int k=0;k<%d;k++){__builtin_prefetch(r2+pl[q1+8*k]);__builtin_prefetch(r3+pl[q1+8*k+1]);__builtin_prefetch(r2+pl[q2-8*k]);__builtin_prefetch(r3+pl[q2-8*k+1]);}}}
precBounds(a,len);""" % (K, K))
open(sys.argv[2], 'w').write(src)
print('ok')
