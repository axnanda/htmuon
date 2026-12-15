# spd2 (exact): Metropolis threshold computed as (float)log((i+0.5)/65536) instead of a 256 KB table lookup
# (the table holds exactly that value), avoiding a cache miss per Metropolis move.
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
rep("int i,j,k;const double thr=T*logtab[thrI];", "int i,j,k;const double thr=T*(double)(float)log((thrI+0.5)/65536.0);")
rep("__builtin_prefetch(logtab+(typ2>=pHB+pHS?thrI:0));\n", "")
open(sys.argv[2], 'w').write(src)
print('ok')
