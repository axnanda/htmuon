// Balas–Simonetti bounded-displacement DP ("BS(K)") on a window [L,R] of the current order.
//
// Neighbourhood: all orders of the items p[L..R] in which the item at reference position i precedes the item at
// reference position j whenever i + K <= j  (everything outside [L,R] stays fixed).  The DP returns the best order of
// that (exponentially large) set for the *linearised* objective
//        sum_edges V[u][v]  -  lam * Cost / B
// subject to position windows and precedence.  Cost is exact: the DP state knows the set of placed items, hence the
// token prefix T before every position.
//
// State: (m, mask): m = smallest unplaced reference position, mask = which of the positions m+1..m+K-1 are already
// placed (bit b <-> m+1+b).  Number placed = (m-L) + popcount(mask), so the layer (= absolute position to fill next,
// t = m + popcount(mask)) is implied.  For every state the value is kept per "last placed item": slot s <-> reference
// position j = m-K+s  (2K slots, contiguous => the max over the last item is a SIMD max-plus over two contiguous
// float arrays: the state's values and a pre-gathered local edge table).
// Each (state, last) pair has exactly one predecessor state, so the forward pass "pushes" plain stores and records one
// byte of back-pointer (the arg-max slot in the predecessor state).
//
// Values are renormalised against the reference path (the reference has value 0 at every layer) so that float32 is
// more than accurate enough; the caller re-evaluates the returned order exactly anyway.
//
// Requires these globals (same names as in sol.cpp):
//   int n; const int ST; int p[] (1-based, p[0]=p[n+1]=n sentinel); float VT[] (transpose of the linearised matrix,
//   VT[v*ST+u] = value of edge u->v, sentinel row/col zero); long long PO[] (PO[x] = sum of O over positions < x);
//   long long Ov[], PIv[]; int lo[], hi[] (1-based windows); bitset<MAXN> anc[] (anc[v][u] = u must precede v);
//   long long L0, B.
#include <immintrin.h>

namespace bsdp {
static const int KMAX = 12;
static const int EW = 40;                 // row width of the local edge table (>= K-1+SL)
static const float NEG = -1e30f;
static float *ringV = nullptr;            // (K+1) rows x NM x SL
static float *ringTd = nullptr;           // (K+1) x NM : sum O(placed) - sum O(reference prefix)
static unsigned char *ringAl = nullptr;   // (K+1) x NM : state reachable
static unsigned char *bp = nullptr; static size_t bpCap = 0;
static float Etab[(MAXN + 2) * EW];
static float refInc[MAXN + 2], TLf[MAXN + 2], pinBf[MAXN + 2], Ofl[MAXN + 2];
static unsigned char pcTab[1 << (KMAX - 1)];
static int ringK = 0;
static long long statStates = 0, statTargets = 0;   // instrumentation

static void ensure(int K, int len, int SL) {
    if (!pcTab[1]) for (int i = 1; i < (1 << (KMAX - 1)); i++) pcTab[i] = (unsigned char)(pcTab[i >> 1] + (i & 1));
    const int NM = 1 << (K - 1);
    if (K > ringK) {   // allocate for the widest slot layout (32) so that the same buffers serve every kernel
        if (ringV) { _mm_free(ringV); _mm_free(ringTd); _mm_free(ringAl); }
        ringV = (float *)_mm_malloc(sizeof(float) * (size_t)(K + 1) * NM * 32, 32);
        ringTd = (float *)_mm_malloc(sizeof(float) * (size_t)(K + 1) * NM, 32);
        ringAl = (unsigned char *)_mm_malloc((size_t)(K + 1) * NM, 32);
        ringK = K;
    }
    size_t need = (size_t)(len + 2) * NM * SL;
    if (need > bpCap) { if (bp) _mm_free(bp); bp = (unsigned char *)_mm_malloc(need, 32); bpCap = need; }
}

// ---- max-plus kernels: best = max_s (v[s] + e[s]), arg = an index attaining it ----
static inline float maxplusScalar(const float *v, const float *e, int SL, int &arg) {
    float best = v[0] + e[0]; int a = 0;
    for (int s = 1; s < SL; s++) { float x = v[s] + e[s]; if (x > best) { best = x; a = s; } }
    arg = a; return best;
}
__attribute__((target("avx2"))) static inline float hmax8(__m256 mx) {
    __m128 h = _mm_max_ps(_mm256_castps256_ps128(mx), _mm256_extractf128_ps(mx, 1));
    h = _mm_max_ps(h, _mm_movehl_ps(h, h)); h = _mm_max_ss(h, _mm_shuffle_ps(h, h, 1));
    return _mm_cvtss_f32(h);
}

// The forward pass. Template parameter-free: `simd` selects the AVX2 kernels (caller checks CPU support).
// lam: Lagrangian multiplier on the cost term (1 = the true objective).
// out[L..R] receives the new order. Returns the linearised improvement over the reference (>= ~0).
#define BSDP_BODY(SLV, MAXPLUS_A, MAXPLUS_B, PREP)                                                                     \
    const int NM = 1 << (K - 1), SL = (SLV), RING = K + 1;                                                             \
    const int len = R - L + 1;                                                                                         \
    ensure(K, len, SL);                                                                                                \
    const double invB = lam / (double)B;                                                                               \
    for (int x = L; x <= R; x++) {                                                                                     \
        int y = p[x]; float *e = Etab + x * EW; const float *vt = VT + y * ST; int j0 = x - 2 * K + 1;                 \
        for (int o = 0; o < K - 1 + SL; o++) { int j = j0 + o; e[o] = (j >= L - 1 && j <= R) ? vt[p[j]] : 0.f; }       \
        pinBf[x] = (float)((double)PIv[y] * invB); Ofl[x] = (float)Ov[y];                                              \
        double TLd = (double)(L0 + PO[x]);                                                                             \
        TLf[x] = (float)(TLd - (double)(L0 + PO[L]));                                                                  \
        refInc[x] = (float)((double)pinBf[x] * (double)TLf[x] - (double)vt[p[x - 1]]);                                 \
    }                                                                                                                  \
    for (size_t i = 0, e = (size_t)RING * NM * SL; i < e; i++) ringV[i] = NEG;                                         \
    memset(ringAl, 0, (size_t)RING * NM);                                                                              \
    ringV[K - 1] = 0.f; ringAl[0] = 1; ringTd[0] = 0.f;                                                                \
    unsigned winmask[KMAX + 1]; unsigned need[KMAX + 1]; bool okA[KMAX + 1];                                           \
    for (int m = L; m <= R; m++) {                                                                                     \
        const int ri = (m - L) % RING;                                                                                 \
        float *rowV = ringV + (size_t)ri * NM * SL; float *rowTd = ringTd + (size_t)ri * NM;                           \
        unsigned char *rowAl = ringAl + (size_t)ri * NM;                                                               \
        const int am = p[m];                                                                                           \
        bool anyNeed = false;                                                                                          \
        for (int b = 0; b < K - 1; b++) {                                                                              \
            need[b] = 0; int y = m + 1 + b; if (y > R) continue;                                                       \
            const bitset<MAXN> &an = anc[p[y]];                                                                        \
            if (an[am]) { need[b] = 1u << (K - 1); anyNeed = true; continue; }                                         \
            unsigned nd = 0; for (int b2 = 0; b2 < b; b2++) if (an[p[m + 1 + b2]]) nd |= 1u << b2;                     \
            need[b] = nd; if (nd) anyNeed = true;                                                                      \
        }                                                                                                              \
        for (int pc = 0; pc < K; pc++) {                                                                               \
            int t = m + pc; unsigned wm = 0; okA[pc] = t <= R && hi[am] >= t;                                          \
            if (t <= R) for (int b = 0; b < K - 1; b++) { int y = m + 1 + b; if (y > R) break;                         \
                int it = p[y]; if (lo[it] <= t && t <= hi[it] && !(need[b] >> (K - 1))) wm |= 1u << b; }               \
            winmask[pc] = wm;                                                                                          \
        }                                                                                                              \
        unsigned char *bpRowSame = bp + (size_t)(m - L) * NM * SL;                                                     \
        for (int mask = 0; mask < NM; mask++) {                                                                        \
            if (!rowAl[mask]) continue;                                                                                \
            statStates++;                                                                                              \
            const int pc = pcTab[mask]; const int t = m + pc;                                                          \
            const float td = rowTd[mask]; const float tl = TLf[t] + td; const float rinc = refInc[t];                  \
            const float tdBase = td - Ofl[t];                                                                          \
            const float *v = rowV + (size_t)mask * SL;                                                                 \
            PREP                                                                                                       \
            if (okA[pc]) {                                                                                             \
                int arg; float best; MAXPLUS_A                                                                         \
                int tz1 = __builtin_ctz(~(unsigned)mask); int m2 = m + 1 + tz1; int mask2 = mask >> (tz1 + 1);         \
                int slot2 = K - 1 - tz1; int r2 = (m2 - L) % RING;                                                     \
                ringV[((size_t)r2 * NM + mask2) * SL + slot2] = best - pinBf[m] * tl + rinc;                           \
                ringTd[(size_t)r2 * NM + mask2] = tdBase + Ofl[m]; ringAl[(size_t)r2 * NM + mask2] = 1;                \
                bp[((size_t)(m2 - L) * NM + mask2) * SL + slot2] = (unsigned char)arg; statTargets++;                  \
            }                                                                                                          \
            unsigned cand = winmask[pc] & ~(unsigned)mask;                                                             \
            while (cand) {                                                                                             \
                int b = __builtin_ctz(cand); cand &= cand - 1;                                                         \
                if (anyNeed && (need[b] & ~(unsigned)mask)) continue;                                                  \
                int y = m + 1 + b; int arg; float best; MAXPLUS_B                                                      \
                int mask2 = mask | (1 << b); int slot2 = K + 1 + b;                                                    \
                rowV[(size_t)mask2 * SL + slot2] = best - pinBf[y] * tl + rinc;                                        \
                rowTd[mask2] = tdBase + Ofl[y]; rowAl[mask2] = 1;                                                      \
                bpRowSame[(size_t)mask2 * SL + slot2] = (unsigned char)arg; statTargets++;                             \
            }                                                                                                          \
            { float *vw = rowV + (size_t)mask * SL; for (int s = 0; s < SL; s++) vw[s] = NEG; rowAl[mask] = 0; }       \
        }                                                                                                              \
    }                                                                                                                  \
    /* final state: m = R+1, mask = 0; add the edge to the fixed successor */                                          \
    {                                                                                                                  \
        const int m = R + 1; const int ri = (m - L) % RING; const float *v = ringV + (size_t)ri * NM * SL;             \
        if (!ringAl[(size_t)ri * NM]) return -1.f;                                                                     \
        const float *vt = VT + p[R + 1] * ST; float refE = vt[p[R]];                                                   \
        float best = NEG; int arg = -1;                                                                                \
        for (int s = 0; s < K; s++) { int j = m - K + s; if (j < L - 1) continue; float x = v[s] + vt[p[j]] - refE;    \
            if (x > best) { best = x; arg = s; } }                                                                     \
        /* traceback */                                                                                                \
        int cm = m, cmask = 0, cs = arg;                                                                               \
        for (int t = R; t >= L; t--) {                                                                                 \
            int y = cm - K + cs; out[t] = p[y];                                                                        \
            int ps = bp[((size_t)(cm - L) * NM + cmask) * SL + cs];                                                    \
            if (cs > K) { cmask ^= 1 << (cs - K - 1); }                                                                \
            else { int tz1 = K - 1 - cs; cmask = (cmask << (tz1 + 1)) | ((1 << tz1) - 1); cm = y; }                    \
            cs = ps;                                                                                                   \
        }                                                                                                              \
        return best;                                                                                                   \
    }

static float runScalar(int K, int L, int R, double lam, int *out) {
    BSDP_BODY(2 * K, best = maxplusScalar(v, Etab + m * EW + (K - 1), SL, arg);,
              best = maxplusScalar(v, Etab + y * EW + (K - 2 - b), SL, arg);, )
}

#define BSDP_MP16(EPTR)                                                                                                \
    { const float *e_ = (EPTR);                                                                                        \
      __m256 s0 = _mm256_add_ps(v0, _mm256_loadu_ps(e_)), s1 = _mm256_add_ps(v1, _mm256_loadu_ps(e_ + 8));             \
      best = hmax8(_mm256_max_ps(s0, s1)); __m256 bb = _mm256_set1_ps(best);                                           \
      unsigned mk = (unsigned)_mm256_movemask_ps(_mm256_cmp_ps(s0, bb, _CMP_EQ_OQ)) |                                  \
                    ((unsigned)_mm256_movemask_ps(_mm256_cmp_ps(s1, bb, _CMP_EQ_OQ)) << 8);                            \
      arg = __builtin_ctz(mk); }
#define BSDP_MP24(EPTR)                                                                                                \
    { const float *e_ = (EPTR);                                                                                        \
      __m256 s0 = _mm256_add_ps(v0, _mm256_loadu_ps(e_)), s1 = _mm256_add_ps(v1, _mm256_loadu_ps(e_ + 8));             \
      __m256 s2 = _mm256_add_ps(v2, _mm256_loadu_ps(e_ + 16));                                                         \
      best = hmax8(_mm256_max_ps(_mm256_max_ps(s0, s1), s2)); __m256 bb = _mm256_set1_ps(best);                        \
      unsigned mk = (unsigned)_mm256_movemask_ps(_mm256_cmp_ps(s0, bb, _CMP_EQ_OQ)) |                                  \
                    ((unsigned)_mm256_movemask_ps(_mm256_cmp_ps(s1, bb, _CMP_EQ_OQ)) << 8) |                           \
                    ((unsigned)_mm256_movemask_ps(_mm256_cmp_ps(s2, bb, _CMP_EQ_OQ)) << 16);                           \
      arg = __builtin_ctz(mk); }

__attribute__((target("avx2"))) static float runAvx16(int K, int L, int R, double lam, int *out) {
    BSDP_BODY(16, BSDP_MP16(Etab + m * EW + (K - 1)), BSDP_MP16(Etab + y * EW + (K - 2 - b)),
              const __m256 v0 = _mm256_load_ps(v); const __m256 v1 = _mm256_load_ps(v + 8);)
}
__attribute__((target("avx2"))) static float runAvx24(int K, int L, int R, double lam, int *out) {
    BSDP_BODY(24, BSDP_MP24(Etab + m * EW + (K - 1)), BSDP_MP24(Etab + y * EW + (K - 2 - b)),
              const __m256 v0 = _mm256_load_ps(v); const __m256 v1 = _mm256_load_ps(v + 8);
              const __m256 v2 = _mm256_load_ps(v + 16);)
}

static int useSimd = -1;
// K in [2, KMAX]; window [L,R] within [1,n]; out[L..R] <- best order. Returns linearised gain (float precision).
static float run(int K, int L, int R, double lam, int *out) {
    if (useSimd < 0) useSimd = __builtin_cpu_supports("avx2") ? 1 : 0;
    if (K > R - L + 1) K = R - L + 1 < 2 ? 2 : R - L + 1;
    if (K > KMAX) K = KMAX;
    if (!useSimd) return runScalar(K, L, R, lam, out);
    return K <= 8 ? runAvx16(K, L, R, lam, out) : runAvx24(K, L, R, lam, out);
}
} // namespace bsdp
