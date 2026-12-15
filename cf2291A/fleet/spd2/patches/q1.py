# spd2 lever 4 (exact): whole file compiled for AVX2 (no FMA: identical rounding); kernels no longer forced out of line,
# so GCC can inline them into the main loop (no call / Windows xmm6-15 save-restore per scan).
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
mode = sys.argv[3] if len(sys.argv) > 3 else 'inline'
rep("#include <immintrin.h>\n", "#include <immintrin.h>\n#pragma GCC target(\"avx2\")\n")
if mode == 'inline':
    rep('#define AVX2FN __attribute__((target("avx2"), noinline))', '#define AVX2FN __attribute__((target("avx2")))')
elif mode == 'always':
    rep('#define AVX2FN __attribute__((target("avx2"), noinline))', '#define AVX2FN __attribute__((target("avx2"),always_inline)) inline')
open(sys.argv[2], 'w').write(src)
print('ok')
