// CF 2291A - Multi-Agent Collaboration Routing: simulated annealing over permutations.
#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static const int MAXN = 502, ST = 512;

static int n; static ll L0, B;
static ll Ov[MAXN], PIv[MAXN], POUTv[MAXN];
static double Qsum;
struct SR { float s, r; };
static SR W[MAXN * ST], WT[MAXN * ST];
static int cq[4 * MAXN + 16]; static char cOri[4 * MAXN + 16]; static double cF[4 * MAXN + 16], cG[4 * MAXN], cE[4 * MAXN]; static ll cC[4 * MAXN];
static int lo[MAXN], hi[MAXN];
static vector<int> succ[MAXN], pred[MAXN];
static bitset<MAXN> reach[MAXN], anc[MAXN];

// state
// position-indexed arrays carry 16 slots of padding on both sides so that the SIMD scans may read (masked) lanes past the ends
static const int PADV = 16;
static int p_[MAXN + 2 + 2 * PADV], pos[MAXN];
static int *const p = p_ + PADV;
static int sl_[MAXN + 2 + 2 * PADV], sr_[MAXN + 2 + 2 * PADV];
static int *const sl = sl_ + PADV, *const sr = sr_ + PADV;
static ll PO[MAXN + 3], PP[MAXN + 3];
static float eS[MAXN + 2], eR[MAXN + 2];
static double curG, curE; static ll curC;

static ull rs = 0x9E3779B97F4A7C15ULL;
static inline ull rnd() { rs ^= rs << 7; rs ^= rs >> 9; return rs; }
static inline unsigned rnk(unsigned m) { return (unsigned)(((rnd() & 0xffffffffULL) * m) >> 32); }
static float logtab[65536];
static float exptab[2048];
static float V[MAXN * ST], VT[MAXN * ST], eV_[MAXN + 2 + 2 * PADV];
static float *const eV = eV_ + PADV;
static double POd_[MAXN + 3 + 2 * PADV], PPd_[MAXN + 3 + 2 * PADV];
static double *const POd = POd_ + PADV, *const PPd = PPd_ + PADV;
// V/VT are stored in 'label' space: lab[node] = position of the node at the last rebuildV, so that scans over consecutive
// positions touch (nearly) consecutive matrix columns. pl[x] = lab[p[x]].
static int lab[MAXN], labInv[MAXN], pl_[MAXN + 2 + 2 * PADV];
static int *const pl = pl_ + PADV;

static double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }


// ---------- AVX2 candidate scans (8 gaps per step). Only called when the CPU reports AVX2; the scalar code is the fallback. ----------
#define AVX2FN __attribute__((target("avx2"), noinline))
// left-packing tables for a 4-lane mask: A = ascending lane order, D = descending lane order
alignas(32) static const int cmpA8[16][8] = {{0, 1, 0, 1, 0, 1, 0, 1}, {0, 1, 0, 1, 0, 1, 0, 1}, {2, 3, 0, 1, 0, 1, 0, 1}, {0, 1, 2, 3, 0, 1, 0, 1}, {4, 5, 0, 1, 0, 1, 0, 1}, {0, 1, 4, 5, 0, 1, 0, 1}, {2, 3, 4, 5, 0, 1, 0, 1}, {0, 1, 2, 3, 4, 5, 0, 1}, {6, 7, 0, 1, 0, 1, 0, 1}, {0, 1, 6, 7, 0, 1, 0, 1}, {2, 3, 6, 7, 0, 1, 0, 1}, {0, 1, 2, 3, 6, 7, 0, 1}, {4, 5, 6, 7, 0, 1, 0, 1}, {0, 1, 4, 5, 6, 7, 0, 1}, {2, 3, 4, 5, 6, 7, 0, 1}, {0, 1, 2, 3, 4, 5, 6, 7}};
alignas(32) static const int cmpD8[16][8] = {{0, 1, 0, 1, 0, 1, 0, 1}, {0, 1, 0, 1, 0, 1, 0, 1}, {2, 3, 0, 1, 0, 1, 0, 1}, {2, 3, 0, 1, 0, 1, 0, 1}, {4, 5, 0, 1, 0, 1, 0, 1}, {4, 5, 0, 1, 0, 1, 0, 1}, {4, 5, 2, 3, 0, 1, 0, 1}, {4, 5, 2, 3, 0, 1, 0, 1}, {6, 7, 0, 1, 0, 1, 0, 1}, {6, 7, 0, 1, 0, 1, 0, 1}, {6, 7, 2, 3, 0, 1, 0, 1}, {6, 7, 2, 3, 0, 1, 0, 1}, {6, 7, 4, 5, 0, 1, 0, 1}, {6, 7, 4, 5, 0, 1, 0, 1}, {6, 7, 4, 5, 2, 3, 0, 1}, {6, 7, 4, 5, 2, 3, 0, 1}};
alignas(16) static const int cmpA4[16][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {1, 0, 0, 0}, {0, 1, 0, 0}, {2, 0, 0, 0}, {0, 2, 0, 0}, {1, 2, 0, 0}, {0, 1, 2, 0}, {3, 0, 0, 0}, {0, 3, 0, 0}, {1, 3, 0, 0}, {0, 1, 3, 0}, {2, 3, 0, 0}, {0, 2, 3, 0}, {1, 2, 3, 0}, {0, 1, 2, 3}};
alignas(16) static const int cmpD4[16][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}, {2, 0, 0, 0}, {2, 0, 0, 0}, {2, 1, 0, 0}, {2, 1, 0, 0}, {3, 0, 0, 0}, {3, 0, 0, 0}, {3, 1, 0, 0}, {3, 1, 0, 0}, {3, 2, 0, 0}, {3, 2, 0, 0}, {3, 2, 1, 0}, {3, 2, 1, 0}};
static unsigned char aboveTop[256]; // aboveTop[m] = mask of the bits above the highest set bit of m (0xff for m == 0)
static const int cnt4[16] = {0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4};
// insertion gaps q = q0..qmax ascending, stop at the first q with sl[q] < len. Appends (q, dF) to cq/cF for every gap with
// dF = c0 + rowT[pl[q]] + row[pl[q+1]] - eV[q] - t > cut and t <= lim, where t = POd[q+1]*aP - PPd[q+1]*bO. Returns the new count.
AVX2FN static int filtInsR(int q, int qmax, int len, const float *rowT, const float *row, double c0, double aP, double bO, double lim, double cut, int nc) {
    const __m256i vlen = _mm256_set1_epi32(len);
    const __m256d vaP = _mm256_set1_pd(aP), vbO = _mm256_set1_pd(bO), vc = _mm256_set1_pd(c0), vcut = _mm256_set1_pd(cut), vlim = _mm256_set1_pd(lim);
    const __m128i iota = _mm_setr_epi32(0, 1, 2, 3);
    for (; q <= qmax; q += 8) {
        __m256i i0 = _mm256_loadu_si256((const __m256i *)(pl + q)), i1 = _mm256_loadu_si256((const __m256i *)(pl + q + 1));
        __m256 g = _mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT, i0, 4), _mm256_i32gather_ps(row, i1, 4)), _mm256_loadu_ps(eV + q));
        int brk = _mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(vlen, _mm256_loadu_si256((const __m256i *)(sl + q)))));
        __m256d t0 = _mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd + q + 1), vaP), _mm256_mul_pd(_mm256_loadu_pd(PPd + q + 1), vbO));
        __m256d t1 = _mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd + q + 5), vaP), _mm256_mul_pd(_mm256_loadu_pd(PPd + q + 5), vbO));
        __m256d d0 = _mm256_sub_pd(_mm256_add_pd(vc, _mm256_cvtps_pd(_mm256_castps256_ps128(g))), t0), d1 = _mm256_sub_pd(_mm256_add_pd(vc, _mm256_cvtps_pd(_mm256_extractf128_ps(g, 1))), t1);
        __m256d k0 = _mm256_and_pd(_mm256_cmp_pd(d0, vcut, _CMP_GT_OQ), _mm256_cmp_pd(t0, vlim, _CMP_LE_OQ));
        __m256d k1 = _mm256_and_pd(_mm256_cmp_pd(d1, vcut, _CMP_GT_OQ), _mm256_cmp_pd(t1, vlim, _CMP_LE_OQ));
        int mk = _mm256_movemask_pd(k0) | (_mm256_movemask_pd(k1) << 4);
        int rem = qmax - q; mk &= (2 << (rem < 7 ? rem : 7)) - 1;
        mk &= (brk & -brk) - 1; // lanes before the first blocked one (all lanes when brk == 0)
        if (mk) {
            int m0 = mk & 15, m1 = mk >> 4; __m128i qv = _mm_add_epi32(_mm_set1_epi32(q), iota);
            _mm256_storeu_pd(cF + nc, _mm256_castsi256_pd(_mm256_permutevar8x32_epi32(_mm256_castpd_si256(d0), _mm256_loadu_si256((const __m256i *)cmpA8[m0]))));
            _mm_storeu_ps((float *)(cq + nc), _mm_permutevar_ps(_mm_castsi128_ps(qv), _mm_loadu_si128((const __m128i *)cmpA4[m0])));
            nc += cnt4[m0]; qv = _mm_add_epi32(qv, _mm_set1_epi32(4));
            _mm256_storeu_pd(cF + nc, _mm256_castsi256_pd(_mm256_permutevar8x32_epi32(_mm256_castpd_si256(d1), _mm256_loadu_si256((const __m256i *)cmpA8[m1]))));
            _mm_storeu_ps((float *)(cq + nc), _mm_permutevar_ps(_mm_castsi128_ps(qv), _mm_loadu_si128((const __m128i *)cmpA4[m1])));
            nc += cnt4[m1];
        }
        if (brk) break;
    }
    return nc;
}
// insertion gaps q = q0..qmin descending, stop at the first q with sr[q+1] < len. Same test as filtInsR; candidates are appended in descending q.
AVX2FN static int filtInsL(int q, int qmin, int len, const float *rowT, const float *row, double c0, double aP, double bO, double lim, double cut, int nc) {
    const __m256i vlen = _mm256_set1_epi32(len);
    const __m256d vaP = _mm256_set1_pd(aP), vbO = _mm256_set1_pd(bO), vc = _mm256_set1_pd(c0), vcut = _mm256_set1_pd(cut), vlim = _mm256_set1_pd(lim);
    const __m128i iota = _mm_setr_epi32(0, 1, 2, 3);
    for (; q >= qmin; q -= 8) {
        int b = q - 7; // lanes b..q
        __m256i i0 = _mm256_loadu_si256((const __m256i *)(pl + b)), i1 = _mm256_loadu_si256((const __m256i *)(pl + b + 1));
        __m256 g = _mm256_sub_ps(_mm256_add_ps(_mm256_i32gather_ps(rowT, i0, 4), _mm256_i32gather_ps(row, i1, 4)), _mm256_loadu_ps(eV + b));
        int brk = _mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(vlen, _mm256_loadu_si256((const __m256i *)(sr + b + 1)))));
        __m256d t0 = _mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd + b + 1), vaP), _mm256_mul_pd(_mm256_loadu_pd(PPd + b + 1), vbO));
        __m256d t1 = _mm256_sub_pd(_mm256_mul_pd(_mm256_loadu_pd(POd + b + 5), vaP), _mm256_mul_pd(_mm256_loadu_pd(PPd + b + 5), vbO));
        __m256d d0 = _mm256_sub_pd(_mm256_add_pd(vc, _mm256_cvtps_pd(_mm256_castps256_ps128(g))), t0), d1 = _mm256_sub_pd(_mm256_add_pd(vc, _mm256_cvtps_pd(_mm256_extractf128_ps(g, 1))), t1);
        __m256d k0 = _mm256_and_pd(_mm256_cmp_pd(d0, vcut, _CMP_GT_OQ), _mm256_cmp_pd(t0, vlim, _CMP_LE_OQ));
        __m256d k1 = _mm256_and_pd(_mm256_cmp_pd(d1, vcut, _CMP_GT_OQ), _mm256_cmp_pd(t1, vlim, _CMP_LE_OQ));
        int mk = _mm256_movemask_pd(k0) | (_mm256_movemask_pd(k1) << 4);
        int cutl = qmin - b; mk &= -(1 << (cutl > 0 ? cutl : 0));
        mk &= aboveTop[brk]; // lanes above the last blocked one
        if (mk) {
            int m0 = mk & 15, m1 = mk >> 4; __m128i qv = _mm_add_epi32(_mm_set1_epi32(b + 4), iota);
            _mm256_storeu_pd(cF + nc, _mm256_castsi256_pd(_mm256_permutevar8x32_epi32(_mm256_castpd_si256(d1), _mm256_loadu_si256((const __m256i *)cmpD8[m1]))));
            _mm_storeu_ps((float *)(cq + nc), _mm_permutevar_ps(_mm_castsi128_ps(qv), _mm_loadu_si128((const __m128i *)cmpD4[m1])));
            nc += cnt4[m1]; qv = _mm_sub_epi32(qv, _mm_set1_epi32(4));
            _mm256_storeu_pd(cF + nc, _mm256_castsi256_pd(_mm256_permutevar8x32_epi32(_mm256_castpd_si256(d0), _mm256_loadu_si256((const __m256i *)cmpD8[m0]))));
            _mm_storeu_ps((float *)(cq + nc), _mm_permutevar_ps(_mm_castsi128_ps(qv), _mm_loadu_si128((const __m128i *)cmpD4[m0])));
            nc += cnt4[m0];
        }
        if (brk) break;
    }
    return nc;
}
// heat-bath choice among cF[0..nc) with temperature 1/invT, weight exp(dF/T) each and weight 1 for staying; U uniform in [0,1).
// Returns the chosen index or -1 (stay). Overwrites cF with the weights. Same table and cut-offs as the scalar code.
AVX2FN static int sampleAvx(int nc, double invT, double U) {
    for (int c = nc; c < nc + 4; c++) cF[c] = -1e300;
    __m256d vm = _mm256_setzero_pd();
    for (int c = 0; c < nc; c += 4) vm = _mm256_max_pd(vm, _mm256_loadu_pd(cF + c));
    __m128d m2 = _mm_max_pd(_mm256_castpd256_pd128(vm), _mm256_extractf128_pd(vm, 1));
    double mx = _mm_cvtsd_f64(_mm_max_sd(m2, _mm_unpackhi_pd(m2, m2)));
    double tot0 = mx * invT >= 15.9 ? 0.0 : (double)exptab[(int)(mx * invT * 128.0)];
    const __m256d vmx = _mm256_set1_pd(mx), vs = _mm256_set1_pd(invT), vlim = _mm256_set1_pd(15.9), v128 = _mm256_set1_pd(128.0), vcap = _mm256_set1_pd(2047.0);
    __m256d acc = _mm256_setzero_pd();
    for (int c = 0; c < nc; c += 4) {
        __m256d z = _mm256_mul_pd(_mm256_sub_pd(vmx, _mm256_loadu_pd(cF + c)), vs);
        __m256d ok = _mm256_cmp_pd(z, vlim, _CMP_LT_OQ);
        __m128i idx = _mm256_cvttpd_epi32(_mm256_min_pd(_mm256_mul_pd(z, v128), vcap));
        __m256d w = _mm256_and_pd(_mm256_cvtps_pd(_mm_i32gather_ps(exptab, idx, 4)), ok);
        _mm256_storeu_pd(cF + c, w); acc = _mm256_add_pd(acc, w);
    }
    __m128d a2 = _mm_add_pd(_mm256_castpd256_pd128(acc), _mm256_extractf128_pd(acc, 1));
    double S = _mm_cvtsd_f64(_mm_add_sd(a2, _mm_unpackhi_pd(a2, a2)));
    double u = U * (tot0 + S);
    if (u >= S) return -1;
    for (int c = 0; c < nc; c++) { u -= cF[c]; if (u < 0) return c; }
    return -1;
}
// Linearised swap scans that append (b, dF) to cq/cF: dF = c0 + V-terms - ct > cut, ct <= lim, window of p[b] allows position a.
#define SW_GATHER(b) \
    __m256i iy = _mm256_loadu_si256((const __m256i *)(pl + (b))), ip = _mm256_loadu_si256((const __m256i *)(pl + (b) - 1)), in = _mm256_loadu_si256((const __m256i *)(pl + (b) + 1)); \
    __m256 g = _mm256_add_ps(_mm256_add_ps(_mm256_i32gather_ps(rA, iy, 4), _mm256_i32gather_ps(rB, iy, 4)), _mm256_add_ps(_mm256_i32gather_ps(rC, ip, 4), _mm256_i32gather_ps(rD, in, 4))); \
    g = _mm256_sub_ps(g, _mm256_add_ps(_mm256_loadu_ps(eV + (b) - 1), _mm256_loadu_ps(eV + (b))));
#define SW_EMIT(dv, m, qv, T8, T4) \
    _mm256_storeu_pd(cF + nc, _mm256_castsi256_pd(_mm256_permutevar8x32_epi32(_mm256_castpd_si256(dv), _mm256_loadu_si256((const __m256i *)T8[m])))); \
    _mm_storeu_ps((float *)(cq + nc), _mm_permutevar_ps(_mm_castsi128_ps(qv), _mm_loadu_si128((const __m128i *)T4[m]))); nc += cnt4[m];
AVX2FN static int scanSwR(int a, int b, int bhi, const float *rA, const float *rB, const float *rC, const float *rD, double c0, double oxb, double pxb, double invB, double lim, double cut, int nc) {
    const __m256d vox = _mm256_set1_pd(oxb), vpx = _mm256_set1_pd(pxb), vib = _mm256_set1_pd(invB), vc = _mm256_set1_pd(c0), vcut = _mm256_set1_pd(cut), vlim = _mm256_set1_pd(lim);
    const __m256d vPa = _mm256_set1_pd(POd[a + 1]), vQa = _mm256_set1_pd(PPd[a + 1]);
    const __m256i iota = _mm256_setr_epi32(0, 1, 2, 3, 4, 5, 6, 7);
    for (; b <= bhi; b += 8) {
        SW_GATHER(b)
        __m256i dv = _mm256_add_epi32(_mm256_set1_epi32(b - a), iota);
        int skip = _mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(dv, _mm256_loadu_si256((const __m256i *)(sl + b)))));
#define SW_HALF(h, d, k) { const double *Pp = POd + b + 4 * (h), *Qp = PPd + b + 4 * (h); \
            __m256d P0 = _mm256_loadu_pd(Pp), P1 = _mm256_loadu_pd(Pp + 1), Q0 = _mm256_loadu_pd(Qp), Q1 = _mm256_loadu_pd(Qp + 1); \
            __m256d cr = _mm256_sub_pd(_mm256_mul_pd(_mm256_sub_pd(P1, P0), _mm256_sub_pd(Q0, vQa)), _mm256_mul_pd(_mm256_sub_pd(P0, vPa), _mm256_sub_pd(Q1, Q0))); \
            __m256d ct = _mm256_add_pd(_mm256_sub_pd(_mm256_mul_pd(_mm256_sub_pd(P1, vPa), vpx), _mm256_mul_pd(vox, _mm256_sub_pd(Q1, vQa))), _mm256_mul_pd(cr, vib)); \
            d = _mm256_sub_pd(_mm256_add_pd(vc, _mm256_cvtps_pd((h) ? _mm256_extractf128_ps(g, 1) : _mm256_castps256_ps128(g))), ct); \
            k = _mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(d, vcut, _CMP_GT_OQ), _mm256_cmp_pd(ct, vlim, _CMP_LE_OQ))); }
        __m256d d0, d1; int k0, k1;
        SW_HALF(0, d0, k0) SW_HALF(1, d1, k1)
#undef SW_HALF
        int mk = k0 | (k1 << 4);
        mk &= ~skip;
        int rem = bhi - b; mk &= (2 << (rem < 7 ? rem : 7)) - 1;
        if (mk) {
            int m0 = mk & 15, m1 = mk >> 4; __m128i qv = _mm_add_epi32(_mm_set1_epi32(b), _mm256_castsi256_si128(iota));
            SW_EMIT(d0, m0, qv, cmpA8, cmpA4) qv = _mm_add_epi32(qv, _mm_set1_epi32(4));
            SW_EMIT(d1, m1, qv, cmpA8, cmpA4)
        }
    }
    return nc;
}
AVX2FN static int scanSwL(int a, int bq, int blo, const float *rA, const float *rB, const float *rC, const float *rD, double c0, double oxb, double pxb, double invB, double lim, double cut, int nc) {
    const __m256d vox = _mm256_set1_pd(oxb), vpx = _mm256_set1_pd(pxb), vib = _mm256_set1_pd(invB), vc = _mm256_set1_pd(c0), vcut = _mm256_set1_pd(cut), vlim = _mm256_set1_pd(lim);
    const __m256d vPa = _mm256_set1_pd(POd[a]), vQa = _mm256_set1_pd(PPd[a]);
    const __m256i iota = _mm256_setr_epi32(0, 1, 2, 3, 4, 5, 6, 7);
    for (; bq >= blo; bq -= 8) {
        int b = bq - 7; // lanes b..bq
        SW_GATHER(b)
        __m256i dv = _mm256_sub_epi32(_mm256_set1_epi32(a - b), iota);
        int skip = _mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(dv, _mm256_loadu_si256((const __m256i *)(sr + b)))));
#define SW_HALF(h, d, k) { const double *Pp = POd + b + 4 * (h), *Qp = PPd + b + 4 * (h); \
            __m256d P0 = _mm256_loadu_pd(Pp), P1 = _mm256_loadu_pd(Pp + 1), Q0 = _mm256_loadu_pd(Qp), Q1 = _mm256_loadu_pd(Qp + 1); \
            __m256d cr = _mm256_sub_pd(_mm256_mul_pd(_mm256_sub_pd(vPa, P1), _mm256_sub_pd(Q1, Q0)), _mm256_mul_pd(_mm256_sub_pd(P1, P0), _mm256_sub_pd(vQa, Q1))); \
            __m256d ct = _mm256_add_pd(_mm256_sub_pd(_mm256_mul_pd(vox, _mm256_sub_pd(vQa, Q0)), _mm256_mul_pd(vpx, _mm256_sub_pd(vPa, P0))), _mm256_mul_pd(cr, vib)); \
            d = _mm256_sub_pd(_mm256_add_pd(vc, _mm256_cvtps_pd((h) ? _mm256_extractf128_ps(g, 1) : _mm256_castps256_ps128(g))), ct); \
            k = _mm256_movemask_pd(_mm256_and_pd(_mm256_cmp_pd(d, vcut, _CMP_GT_OQ), _mm256_cmp_pd(ct, vlim, _CMP_LE_OQ))); }
        __m256d d0, d1; int k0, k1;
        SW_HALF(0, d0, k0) SW_HALF(1, d1, k1)
#undef SW_HALF
        int mk = k0 | (k1 << 4);
        mk &= ~skip & 0xff;
        int cutl = blo - b; mk &= -(1 << (cutl > 0 ? cutl : 0));
        if (mk) {
            int m0 = mk & 15, m1 = mk >> 4; __m128i qv = _mm_add_epi32(_mm_set1_epi32(b + 4), _mm256_castsi256_si128(iota));
            SW_EMIT(d1, m1, qv, cmpD8, cmpD4) qv = _mm_sub_epi32(qv, _mm_set1_epi32(4));
            SW_EMIT(d0, m0, qv, cmpD8, cmpD4)
        }
    }
    return nc;
}
// heat-bath choice among the candidates cF[0..nc): index chosen with probability proportional to exp(dF/T), or -1 = stay (weight 1)
static inline int sampleHB(int nc, double invT, bool simd) {
    if (simd && nc >= 8) return sampleAvx(nc, invT, (double)(rnd() >> 11) * (1.0 / 9007199254740992.0));
    double mx = 0; for (int c = 0; c < nc; c++) if (cF[c] > mx) mx = cF[c];
    double tot = mx * invT >= 15.9 ? 0.0 : (double)exptab[(int)(mx * invT * 128.0)]; // stay option
    for (int c = 0; c < nc; c++) { double z = (mx - cF[c]) * invT; cF[c] = z >= 15.9 ? 0.0 : (double)exptab[(int)(z * 128.0)]; tot += cF[c]; }
    double u = (double)(rnd() >> 11) * (1.0 / 9007199254740992.0) * tot;
    for (int c = 0; c < nc; c++) { u -= cF[c]; if (u < 0) return c; }
    return -1;
}

// ---------- input ----------
static char *ibuf; static size_t ilen, ipos;
static inline void skipws() { while (ipos < ilen && (unsigned char)ibuf[ipos] <= ' ') ipos++; }
static ll readInt() { skipws(); ll v = 0; while (ipos < ilen && ibuf[ipos] >= '0') v = v * 10 + (ibuf[ipos++] - '0'); return v; }
static double readReal() {
    skipws(); ll v = 0; while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') v = v * 10 + (ibuf[ipos++] - '0');
    double r = (double)v;
    if (ipos < ilen && ibuf[ipos] == '.') { ipos++; double f = 0.1; while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { r += f * (ibuf[ipos++] - '0'); f *= 0.1; } }
    return r;
}

static void rebuildAll() {
    p[0] = p[n + 1] = n;
    PO[0] = PP[0] = 0; PO[1] = PP[1] = 0;
    curG = curE = 0; curC = 0;
    ll ctx = L0;
    for (int x = 1; x <= n; x++) {
        int a = p[x]; pos[a] = x; sl[x] = x - lo[a]; sr[x] = hi[a] - x;
        PO[x + 1] = PO[x] + Ov[a]; PP[x + 1] = PP[x] + PIv[a];
        curC += PIv[a] * ctx + POUTv[a] * Ov[a]; ctx += Ov[a];
    }
    for (int x = 0; x <= n; x++) { SR w = W[p[x] * ST + p[x + 1]]; eS[x] = w.s; eR[x] = w.r; curG += w.s; curE += w.r; }
}

static double PEN = 30.0;
static inline double lg(double x) { return fabs(x) < 0.01 ? x : (x <= -1.0 ? -1e9 : log1p(x)); }
static inline double penOf(ll C) { return C > B ? PEN * (double)(C - B) / (double)B + 1e-3 : 0.0; }
static inline double scoreOf(double G, double E, ll C) { return log(Qsum + G + 1e-9) - (double)C / (double)B - 0.002 * E; }

int main(int argc, char **argv) {
    double T_START = now();
    double TL = 4.6; if (getenv("TL")) TL = atof(getenv("TL"));
    double T0m = 1.0, T1m = 1.0; if (getenv("T0M")) T0m = atof(getenv("T0M")); if (getenv("T1M")) T1m = atof(getenv("T1M"));
    int Dshort = 12; if (getenv("DS")) Dshort = atoi(getenv("DS"));
    int pNb = 25; if (getenv("PNB")) pNb = atoi(getenv("PNB"));
    int pSw = 15; if (getenv("PSW")) pSw = atoi(getenv("PSW"));
    int pRv = 10; if (getenv("PRV")) pRv = atoi(getenv("PRV"));
    int pLong = 15; if (getenv("PLONG")) pLong = atoi(getenv("PLONG"));
    int KN = 8; if (getenv("KN")) KN = atoi(getenv("KN"));
    int pHB = 70; if (getenv("PHB")) pHB = atoi(getenv("PHB"));
    int pHS = 12; if (getenv("PHS")) pHS = atoi(getenv("PHS"));
    int lenMax = 30; if (getenv("LENMAX")) lenMax = atoi(getenv("LENMAX"));
    int pNH = 0; if (getenv("PNH")) pNH = atoi(getenv("PNH"));
    int nearD = 6; if (getenv("NEARD")) nearD = atoi(getenv("NEARD"));
    int hbD = 0; if (getenv("HBD")) hbD = atoi(getenv("HBD"));
    int hbFull = 100; if (getenv("HBFULL")) hbFull = atoi(getenv("HBFULL"));
    bool verbose = getenv("VERB") != nullptr; if (getenv("SEED")) { rs ^= (ull)atoll(getenv("SEED")) * 0x2545F4914F6CDD1DULL; for (int i = 0; i < 10; i++) rnd(); }
    {
        size_t cap = 1 << 22; ibuf = (char *)malloc(cap); ilen = 0;
        while (true) { size_t g = fread(ibuf + ilen, 1, cap - ilen, stdin); ilen += g; if (ilen < cap) break; cap *= 2; ibuf = (char *)realloc(ibuf, cap); }
    }
    n = (int)readInt(); L0 = readInt(); B = readInt();
    Qsum = 0;
    for (int i = 0; i < n; i++) { Qsum += readReal(); Ov[i] = readInt(); PIv[i] = readInt(); POUTv[i] = readInt(); }
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) W[i * ST + j].s = (float)readReal();
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) W[i * ST + j].r = (float)readReal();
    int m = (int)readInt();
    vector<vector<int>> rs0(n), rp0(n);
    for (int e = 0; e < m; e++) { int u = (int)readInt() - 1, v = (int)readInt() - 1; rs0[u].push_back(v); rp0[v].push_back(u); }
    for (int i = 0; i < n; i++) { lo[i] = (int)readInt(); hi[i] = (int)readInt(); }
    if (n == 1) { printf("1\n"); return 0; }
    // topo order
    vector<int> topo; { vector<int> deg(n); for (int i = 0; i < n; i++) deg[i] = rp0[i].size(); for (int i = 0; i < n; i++) if (!deg[i]) topo.push_back(i);
        for (size_t h = 0; h < topo.size(); h++) for (int v : rs0[topo[h]]) if (--deg[v] == 0) topo.push_back(v); }
    for (int t = n - 1; t >= 0; t--) { int u = topo[t]; for (int v : rs0[u]) { reach[u] |= reach[v]; reach[u][v] = 1; } }
    for (int t = 0; t < n; t++) { int v = topo[t]; for (int u : rp0[v]) { anc[v] |= anc[u]; anc[v][u] = 1; } }
    // transitive reduction
    for (int u = 0; u < n; u++) { bitset<MAXN> ds; for (int v : rs0[u]) ds[v] = 1;
        for (int v : rs0[u]) if (!(ds & anc[v]).any()) { succ[u].push_back(v); pred[v].push_back(u); } }
    // tighten windows
    for (int t = 0; t < n; t++) { int v = topo[t]; lo[v] = max(lo[v], (int)anc[v].count() + 1); for (int u : rp0[v]) lo[v] = max(lo[v], lo[u] + 1); }
    for (int t = n - 1; t >= 0; t--) { int u = topo[t]; hi[u] = min(hi[u], n - (int)reach[u].count()); for (int v : rs0[u]) hi[u] = min(hi[u], hi[v] - 1); }
    // initial: EDF
    {
        vector<int> deg(n); vector<char> done(n, 0); for (int i = 0; i < n; i++) deg[i] = pred[i].size();
        for (int k = 1; k <= n; k++) {
            int best = -1;
            for (int i = 0; i < n; i++) if (!done[i] && deg[i] == 0 && lo[i] <= k) {
                if (best < 0) { best = i; continue; }
                if (hi[i] != hi[best]) { if (hi[i] < hi[best]) best = i; continue; }
                // Smith: i before best if O_i * pin_best < O_best * pin_i
                if (Ov[i] * PIv[best] < Ov[best] * PIv[i]) best = i;
            }
            if (best < 0) { for (int i = 0; i < n; i++) if (!done[i] && deg[i] == 0) { if (best < 0 || hi[i] < hi[best]) best = i; } }
            done[best] = 1; p[k] = best; for (int v : succ[best]) deg[v]--;
        }
    }
    for (int j = 0; j <= n; j++) { W[n * ST + j].s = W[n * ST + j].r = 0; W[j * ST + n].s = W[j * ST + n].r = 0; }
    for (int i = 0; i <= n; i++) for (int j = 0; j <= n; j++) WT[j * ST + i] = W[i * ST + j];
    Ov[n] = 0; PIv[n] = 0; lo[n] = 0; hi[n] = n + 1;
    for (int i = 0; i < MAXN + 2 + 2 * PADV; i++) pl_[i] = n;
    for (int i = 0; i < MAXN + 2 + 2 * PADV; i++) if (i < PADV + 1 || i > PADV + n) p_[i] = n; // padding holds the dummy node: always a valid row index
    rebuildAll();
    for (int i = 0; i < 256; i++) { int h = -1; for (int j = 0; j < 8; j++) if (i >> j & 1) h = j; aboveTop[i] = (unsigned char)(h < 0 ? 0xff : 0xff & ~((2 << h) - 1)); }
    for (int i = 0; i < 2048; i++) exptab[i] = (float)exp(-(i + 0.5) / 128.0);
    for (int i = 0; i < 65536; i++) logtab[i] = (float)log((i + 0.5) / 65536.0);

    // neighbor lists (by linearized weight)
    double qg0 = Qsum + 60.0 * (n - 1);
    KN = min(KN, n - 1);
    vector<int> nbS(n * max(KN,1)), nbP(n * max(KN,1));
    {
        vector<pair<float, int>> tmp;
        for (int i = 0; i < n; i++) {
            tmp.clear(); for (int j = 0; j < n; j++) if (j != i && !reach[j][i]) tmp.push_back({-(float)(W[i * ST + j].s / qg0 - 0.002 * W[i * ST + j].r), j});
            sort(tmp.begin(), tmp.end()); for (int k = 0; k < KN; k++) nbS[i * KN + k] = k < (int)tmp.size() ? tmp[k].second : -1;
            tmp.clear(); for (int j = 0; j < n; j++) if (j != i && !reach[i][j]) tmp.push_back({-(float)(W[j * ST + i].s / qg0 - 0.002 * W[j * ST + i].r), j});
            sort(tmp.begin(), tmp.end()); for (int k = 0; k < KN; k++) nbP[i * KN + k] = k < (int)tmp.size() ? tmp[k].second : -1;
        }
    }

    // best
    static int bestP[MAXN + 2]; double bestF = -1e300; bool haveBest = false;
    auto consider = [&]() {
        if (curC > B) return;
        double f = scoreOf(curG, curE, curC);
        if (f > bestF) { bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); }
    };
    consider();
    static int fallbackP[MAXN + 2]; memcpy(fallbackP, p, sizeof(int) * (n + 2));

    // temperature calibration: typical edge delta in log units
    const double invB0 = 1.0 / (double)B; double invB = invB0, mu = 1.0;
    double muR = 0.002, zLo = 3.0, zHi = 10.0, muMax = 1e4; if (getenv("MUR")) muR = atof(getenv("MUR")); if (getenv("ZLO")) zLo = atof(getenv("ZLO")); if (getenv("ZHI")) zHi = atof(getenv("ZHI")); if (getenv("MUMAX")) muMax = atof(getenv("MUMAX"));
    ll Bw = B; double wallW = 50.0; if (getenv("WALL")) wallW = atof(getenv("WALL")); // relaxed budget wall (search only; best is recorded only when Cost <= B)
    double base = 0; double sdK = 0.75; if (getenv("SDK")) sdK = atof(getenv("SDK")); double gFloor = 0.5; if (getenv("GFLOOR")) gFloor = atof(getenv("GFLOOR"));
    int p0Len = n - 1; if (getenv("P0LEN")) p0Len = atoi(getenv("P0LEN")); int p0Lev = 1; while ((4 << (p0Lev - 1)) < p0Len) p0Lev++; int revMax = 8; if (getenv("REVMAX")) revMax = atoi(getenv("REVMAX"));
    { double sS = 0, sR = 0; int cnt = 0; for (int t = 0; t < 2000; t++) { int a = rnk(n), b = rnk(n); if (a == b) continue; sS += W[a * ST + b].s; sR += W[a * ST + b].r; cnt++; }
      double mS = sS / max(cnt, 1), mR = sR / max(cnt, 1); double vS = 0, vR = 0, qS = 0, qR = 0;
      for (int t = 0; t < 2000; t++) { int a = rnk(n), b = rnk(n); if (a == b) continue; vS += fabs(W[a * ST + b].s - mS); vR += fabs(W[a * ST + b].r - mR); qS += (W[a * ST + b].s - mS) * (W[a * ST + b].s - mS); qR += (W[a * ST + b].r - mR) * (W[a * ST + b].r - mR); }
      vS /= max(cnt, 1); vR /= max(cnt, 1);
      // sparse / binary matrices: the mean absolute deviation collapses while the deltas of real moves do not; fall back to the std
      qS = sdK * sqrt(qS / max(cnt, 1)); qR = sdK * sqrt(qR / max(cnt, 1)); if (vS < qS) vS = qS; if (vR < qR) vR = qR;
      // the scale Q+G is the one the search will work at: an initial order with (almost) no gain (Q = 0 and sparse S) must not blow the temperature up
      double ub = 0; for (int i = 0; i < n; i++) { float mx = 0; const SR *w = W + i * ST; for (int j = 0; j < n; j++) if (w[j].s > mx) mx = w[j].s; ub += mx; }
      double den = Qsum + curG, denF = gFloor * (Qsum + ub); if (den < denF) den = denF;
      base = vS / (den + 1e-9) + 0.002 * vR; }
    if (base < 1e-7) base = 1e-7;
    double t0Big = 0.6; if (getenv("T0BIG")) t0Big = atof(getenv("T0BIG")); // start temperature factor for large instances (single run, no restarts)
    double T0 = base * 0.5 * T0m * (n >= 200 ? t0Big : 1.0), T1 = base * 0.016 * T1m;
    if (verbose) fprintf(stderr, "n=%d base=%.3e initC/B=%.4f\n", n, base, (double)curC / B);

    double T = T0; double invQG = 1.0 / (Qsum + curG + 1e-6);
    int fastN = 100; if (getenv("FASTN")) fastN = atoi(getenv("FASTN"));
    bool fast = n >= fastN && Qsum + curG > 8000.0; double invV = 0;
    bool hard = true; if (getenv("HARD")) hard = atoi(getenv("HARD")) != 0;
    bool swLin = true; if (getenv("SWLIN")) swLin = atoi(getenv("SWLIN")) != 0; const bool hasPrec = m > 0;
    __builtin_cpu_init();
    bool relabel = true; if (getenv("RELABEL")) relabel = atoi(getenv("RELABEL")) != 0;
    int simdMin = 3; if (getenv("SIMDMIN")) simdMin = atoi(getenv("SIMDMIN")); // shorter scans stay scalar
    bool simd = __builtin_cpu_supports("avx2"); if (getenv("SIMD")) simd = simd && atoi(getenv("SIMD")) != 0;
    bool phase0 = hard && curC > B; double gm = phase0 ? 0.0 : 1.0;
    double P0_START = now(); ll minC = curC; static int minCP[MAXN + 2]; memcpy(minCP, p, sizeof(int) * (n + 2));
    double Tc0 = 0.5 / ((double)n * n), cyc = n >= 200 ? 0.25 : 0.08; if (getenv("TC0")) Tc0 *= atof(getenv("TC0"));
    auto rebuildV = [&]() {
        invV = invQG;
        float iv = (float)invV, rm = 0.002f; if (phase0) { iv = 0; rm = 0; }
        if (relabel) { for (int x = 1; x <= n; x++) { lab[p[x]] = x - 1; labInv[x - 1] = p[x]; } } else for (int i = 0; i < n; i++) lab[i] = labInv[i] = i;
        lab[n] = labInv[n] = n;
        for (int x = 0; x <= n + 1; x++) pl[x] = lab[p[x]];
        for (int i = 0; i <= n; i++) { const SR *w = W + labInv[i] * ST, *wt = WT + labInv[i] * ST; float *v = V + i * ST, *vt = VT + i * ST; for (int j = 0; j <= n; j++) { int c = labInv[j]; v[j] = w[c].s * iv - rm * w[c].r; vt[j] = wt[c].s * iv - rm * wt[c].r; } }
        for (int x = 0; x <= n; x++) eV[x] = V[pl[x] * ST + pl[x + 1]];
    };
    { rebuildV(); for (int x = 0; x <= n + 1; x++) { POd[x] = (double)PO[x]; PPd[x] = (double)PP[x]; } }
    int lastReb = 0;
    double rebTh = 0.02; if (getenv("REBTH")) rebTh = atof(getenv("REBTH"));
    int runsLeft = n <= 40 ? 8 : n <= 70 ? 5 : n <= 110 ? 3 : n <= 160 ? 2 : 1; if (getenv("RUNS")) runsLeft = atoi(getenv("RUNS"));
    static int startP[MAXN + 2]; bool haveStart = false;
    if (curC <= B) { memcpy(startP, p, sizeof(int) * (n + 2)); haveStart = true; }
    auto syncFast = [&](int i, int k) { for (int x = i; x < k; x++) pl[x] = lab[p[x]]; for (int x = i - 1; x < k; x++) eV[x] = V[pl[x] * ST + pl[x + 1]]; for (int x = i; x < k; x++) { POd[x + 1] = (double)PO[x + 1]; PPd[x + 1] = (double)PP[x + 1]; } };
    bool useSkip = true; if (getenv("SKIP")) useSkip = atoi(getenv("SKIP")) != 0;
    int skipRate = 26; { int tight = 0; for (int i = 0; i < n; i++) if (hi[i] - lo[i] <= 3) tight++; if (tight * 50 >= n) skipRate = 128; }
    if (getenv("SKIPRATE")) skipRate = atoi(getenv("SKIPRATE"));
    static int naR[MAXN + 2], naL[MAXN + 2], tmpP[MAXN + 2];
    ll nRebuild = 0; ll maxIt = 0; if (getenv("MAXIT")) maxIt = atoll(getenv("MAXIT"));
    // long segments (length 4..lenMax): their share of the heat-bath moves follows their measured acceptance relative to the short ones
    ll lsP[2] = {0, 0}, lsA[2] = {0, 0}, lsP0[2] = {0, 0}, lsA0[2] = {0, 0}, lsPw[2] = {0, 0}, lsAw[2] = {0, 0}; double lsEP[2] = {0, 0}, lsEA[2] = {0, 0};
    int pLq = 128; double rhoRef = 0.28, rhoPow = 4.0, pLmin = 0.04, lsDecay = 0.8; bool lsAda = true;
    if (getenv("RHOREF")) rhoRef = atof(getenv("RHOREF")); if (getenv("RHOPOW")) rhoPow = atof(getenv("RHOPOW")); if (getenv("PLMIN")) pLmin = atof(getenv("PLMIN")); if (getenv("LSADA")) lsAda = atoi(getenv("LSADA")) != 0;
    if (getenv("PLQ")) pLq = atoi(getenv("PLQ")); const int pLq0 = pLq;
    ll iters = 0, acc = 0; int dbgLast = -1; ll dbgAcc = 0, dbgIt = 0;
    double SA_START = now(); double SA_DUR = TL - (SA_START - T_START); if (SA_DUR < 0.05) SA_DUR = 0.05;
    SA_DUR /= runsLeft;
    static float tmpS[MAXN + 2], tmpR[MAXN + 2];
    int pCy = 20; if (getenv("PCY")) pCy = atoi(getenv("PCY"));
    int tourP = 128; if (getenv("TOURP")) tourP = atoi(getenv("TOURP")); // % of heat-bath moves whose segment is the worse of two random ones
    int tourK = 2; if (getenv("TOURK")) tourK = atoi(getenv("TOURK")); bool tourHop = false; if (getenv("TOURHOP")) tourHop = atoi(getenv("TOURHOP")) != 0;
    double tEndM = 6.0, qFrac = 0.1; if (getenv("TEM")) tEndM = atof(getenv("TEM")); if (getenv("QF")) qFrac = atof(getenv("QF"));
    int adaN = 200; if (getenv("ADAN")) adaN = atoi(getenv("ADAN"));
    bool ada = n >= adaN; if (getenv("ADA")) ada = atoi(getenv("ADA")) != 0;
    int tourN = 0; if (getenv("TOURN")) tourN = atoi(getenv("TOURN")); if (n < tourN) tourP = 0;
    double adA0 = 0.03, adA1 = 0.004, adG = 0.1, adHi = 2.0, adHi1 = 16.0, adLo = 0.1, adLo1 = 0.5; ll adWin = 16384; double qF = 0.03, qM = 0.2; bool qDone = false; if (getenv("AQF")) qF = atof(getenv("AQF")); if (getenv("AQM")) qM = atof(getenv("AQM")); ll adIt = -1, adAcc = 0; double Tad = T0;
    if (getenv("A0")) adA0 = atof(getenv("A0")); if (getenv("A1")) adA1 = atof(getenv("A1")); if (getenv("AG")) adG = atof(getenv("AG"));
    if (getenv("AHI")) adHi = atof(getenv("AHI")); if (getenv("AHI1")) adHi1 = atof(getenv("AHI1")); if (getenv("ALO")) adLo = atof(getenv("ALO")); if (getenv("ALO1")) adLo1 = atof(getenv("ALO1")); if (getenv("AWIN")) adWin = atoll(getenv("AWIN"));
    const double T0c = T0 / (n >= 200 ? t0Big : 1.0) * (getenv("ADAT0") ? atof(getenv("ADAT0")) : 1.0); // controller clamps/start are relative to this
    const int pBlockEnd = 100 - pSw - pRv - pCy; // [0,pNb) nb-guided, [pNb,pBlockEnd) random block, then swap, then reverse
    while (true) {
        if (phase0) {
            if (curC < minC) { minC = curC; if (curC <= B || (iters & 63) == 0) memcpy(minCP, p, sizeof(int) * (n + 2)); }
            if (curC <= B) {
                phase0 = false; gm = 1.0; SA_START = now(); SA_DUR = TL - (SA_START - T_START); if (SA_DUR < 0.02) SA_DUR = 0.02;
                invQG = 1.0 / (Qsum + curG + 1e-6); rebuildV(); consider(); T = T0; adIt = -1;
                memcpy(startP, p, sizeof(int) * (n + 2)); haveStart = true; SA_DUR /= runsLeft; lastReb = 0;
                if (verbose) fprintf(stderr, "phase0 done at %.3fs iters=%lld\n", SA_START - T_START, iters);
            } else if ((iters & 255) == 0) {
                double t = now(); if (t - T_START > TL) break;
                double ph = fmod(t - P0_START, cyc) / cyc; T = Tc0 * pow(1e-4, ph);
                iters++; goto body;
            } else { iters++; goto body; }
        }
        if ((iters & 255) == 0) {
            double tnow = now();
            double el = maxIt > 0 ? (double)iters / (double)maxIt : (tnow - SA_START) / SA_DUR;
            if (el >= 1.0) {
                runsLeft--; if (runsLeft <= 0 || maxIt > 0) break;
                if (!haveStart) break;
                memcpy(p, startP, sizeof(int) * (n + 2)); rebuildAll(); invQG = 1.0 / (Qsum + curG + 1e-6);
                fast = n >= fastN && Qsum + curG > 8000.0; { rebuildV(); for (int x = 0; x <= n + 1; x++) { POd[x] = (double)PO[x]; PPd[x] = (double)PP[x]; } }
                SA_START = tnow; SA_DUR = (TL - (SA_START - T_START)) / runsLeft; if (SA_DUR < 0.01) break; el = 0; lastReb = 0; adIt = -1; qDone = false; pLq = pLq0; for (int t = 0; t < 2; t++) lsEP[t] = lsEA[t] = 0;
            }
            if (!ada) {
                if (qFrac > 0) { double Te = T1 * tEndM; T = el < 1.0 - qFrac ? T0 * pow(Te / T0, el / (1.0 - qFrac)) : Te * pow(T1 / Te, (el - (1.0 - qFrac)) / qFrac); }
                else T = T0 * pow(T1 / T0, el);
            } else { // acceptance-rate feedback controller
                if (adIt < 0 || iters < adIt) { adIt = iters; adAcc = acc; Tad = T0c; }
                else if (iters - adIt >= adWin) {
                    double rate = (double)(acc - adAcc) / (double)(iters - adIt); if (rate < 1e-5) rate = 1e-5;
                    double tgt = adA0 * pow(adA1 / adA0, el);
                    double st = adG * log(tgt / rate); if (st > 0.1) st = 0.1; if (st < -0.1) st = -0.1;
                    Tad *= exp(st); adIt = iters; adAcc = acc;
                }
                double thi = T0c * adHi * pow(T1 * adHi1 / (T0c * adHi), el), tlo = T0c * adLo * pow(T1 * adLo1 / (T0c * adLo), el);
                if (Tad > thi) Tad = thi; if (Tad < tlo) Tad = tlo;
                T = Tad;
                if (qF > 0 && el > 1.0 - qF) {
                    if (!qDone) { qDone = true; if (haveBest) { memcpy(p, bestP, sizeof(int) * (n + 2)); rebuildAll(); invQG = 1.0 / (Qsum + curG + 1e-6); rebuildV(); for (int x = 0; x <= n + 1; x++) { POd[x] = (double)PO[x]; PPd[x] = (double)PP[x]; } } }
                    T = Tad * qM;
                }
            }
            if (verbose && (int)(el * 20) != dbgLast) { dbgLast = (int)(el * 20); fprintf(stderr, "  short %lld/%lld=%.4f long %lld/%lld=%.4f pL=%.3f\n", lsA[0]-lsA0[0], lsP[0]-lsP0[0], (double)(lsA[0]-lsA0[0])/max(1LL,lsP[0]-lsP0[0]), lsA[1]-lsA0[1], lsP[1]-lsP0[1], (double)(lsA[1]-lsA0[1])/max(1LL,lsP[1]-lsP0[1]), pLq / 512.0); for (int t = 0; t < 2; t++) { lsP0[t] = lsP[t]; lsA0[t] = lsA[t]; } fprintf(stderr, "el=%.2f T/base=%.4f accRate=%.4f cur=%.5f best=%.5f mu=%.3f slack=%.5f\n", el, T / base, (double)(acc - dbgAcc) / max(1LL, iters - dbgIt), scoreOf(curG, curE, curC), bestF, mu, (double)(B - curC) * invB0); dbgAcc = acc; dbgIt = iters; }
            if (muR > 0 && hard) { // Lagrangian cost multiplier: keep the search just inside the budget
                double z = (double)(B - curC) * invB0 * mu / T;
                if (z < zLo) { mu *= 1.0 + muR; if (mu > muMax) mu = muMax; } else if (z > zHi && mu > 1.0) { mu /= 1.0 + muR; if (mu < 1.0) mu = 1.0; }
                invB = invB0 * mu;
                if (wallW > 0) { double ex = wallW * T / mu; if (ex > 0.05) ex = 0.05; ll w = B + (ll)(ex * (double)B); if (ada && qDone) w = B; if (w < curC) w = curC; Bw = w; } }
            if (lsAda && lenMax > 3 && (iters & 16383) == 0) {
                for (int t = 0; t < 2; t++) { lsEP[t] = lsEP[t] * lsDecay + (double)(lsP[t] - lsPw[t]); lsEA[t] = lsEA[t] * lsDecay + (double)(lsA[t] - lsAw[t]); lsPw[t] = lsP[t]; lsAw[t] = lsA[t]; }
                if (lsEP[0] > 2000 && lsEP[1] > 200) {
                    double rho = ((lsEA[1] + 1.0) / lsEP[1]) / ((lsEA[0] + 1.0) / lsEP[0]);
                    double f = pow(rho / rhoRef, rhoPow); if (f > 1.0) f = 1.0; if (f < pLmin) f = pLmin;
                    pLq = (int)(pLq0 * f + 0.5); if (pLq < 1) pLq = 1;
                }
            }
            invQG = 1.0 / (Qsum + curG + 1e-6);
            { bool nf = n >= fastN && Qsum + curG > (fast ? 6000.0 : 8000.0);
              if (nf && !fast) { fast = true; rebuildV(); for (int x = 0; x <= n + 1; x++) { POd[x] = (double)PO[x]; PPd[x] = (double)PP[x]; } }
              else if (!nf) fast = false; }
            if ((fabs(invQG / invV - 1.0) > rebTh || (int)(el * 20) != lastReb)) { lastReb = (int)(el * 20); rebuildV(); nRebuild++; }
        }
        iters++;
        body:;
        ull r = rnd();
        int typ = (int)((r & 0xffff) * 100 >> 16); r >>= 16;
        double thr = T * logtab[r & 0xffff]; r >>= 16;

        int typ2 = (int)rnk(100);
        int lenSel = 1 + (int)(r & 3); if (lenSel == 4) lenSel = 1; if (lenMax > 3 && (int)(r >> 23 & 511) < pLq) lenSel = 1 + rnk(lenMax); if (phase0 && p0Len > 3 && (r >> 2 & 3) == 0) { int L = 4 << rnk(p0Lev); if (L > p0Len) L = p0Len; lenSel = 1 + rnk(L); } // phase 0 (cost-only search): blocks of any length, log-uniform scale
        if (lenSel > n - 1) lenSel = 1;
        if (typ2 < pHB && lenSel == 1 && useSkip && (int)(r >> 8 & 127) < skipRate) {
            // ---- heat-bath single-element insertion that hops over elements unable to shift ----
            int a = 1 + rnk(n);
            if (tourHop && (int)(r >> 16 & 127) < tourP) { int a2 = 1 + rnk(n); if (eV[a2 - 1] + eV[a2] < eV[a - 1] + eV[a]) a = a2; }
            int x = p[a];
            int succMin = n + 1, predMax = 0;
            for (int s : succ[x]) { int ps = pos[s]; if (ps < succMin) succMin = ps; }
            for (int s : pred[x]) { int ps = pos[s]; if (ps > predMax) predMax = ps; }
            double ox = (double)Ov[x] * invB, px = (double)PIv[x] * invB;
            bool overNow = curC > Bw; double slackB = (double)(Bw - curC) * invB;
            const float *rowT = VT + lab[x] * ST, *row = V + lab[x] * ST;
            int nc = 0; double cut = -14.0 * T;
            { // right
                int qmax = min(min(n, succMin - 1), hi[x]);
                int h = a, prevH = p[a - 1], nsk = 0; double Ls = 0, Eq = (double)eV[a - 1] + eV[a], jump = 0, skO = 0, skP = 0, skE = 0;
                double bo = POd[a + 1], bp = PPd[a + 1];
                for (int q = a + 1; q <= qmax; q++) {
                    Eq += eV[q]; int m = p[q];
                    bool can = lo[m] <= h;
                    if (can && nsk) { for (int s : pred[m]) if (pos[s] > h) { can = false; break; } }
                    if (!can) { if (nsk) skE += eV[q - 1]; nsk++; skO += (double)Ov[m]; skP += (double)PIv[m]; naR[q] = m; continue; }
                    if (!nsk) { Ls += (prevH == p[q - 1]) ? (double)eV[q - 1] : (double)V[lab[prevH] * ST + lab[m]]; prevH = m; }
                    else { Ls += (double)V[lab[prevH] * ST + lab[m]] + V[lab[m] * ST + lab[p[h + 1]]] + skE; prevH = p[q - 1]; jump += ((double)Ov[m] * skP - skO * (double)PIv[m]) * invB; nsk = 0; skO = skP = skE = 0; }
                    naR[h] = m; h = q;
                    double ct = (POd[h + 1] - bo) * px - ox * (PPd[h + 1] - bp) + jump;
                    if (ct > slackB && !overNow) continue;
                    double dF = Ls + rowT[lab[prevH]] + row[pl[h + 1]] - Eq - ct;
                    if (dF > cut) { cq[nc] = h; cF[nc] = dF; nc++; }
                }
            }
            { // left
                int qmin = max(max(1, predMax + 1), lo[x]);
                int h = a, nextH = p[a + 1], nsk = 0; double Rs = 0, Eq = (double)eV[a - 1] + eV[a], jump = 0, skO = 0, skP = 0, skE = 0;
                double bo = POd[a], bp = PPd[a];
                for (int q = a - 1; q >= qmin; q--) {
                    Eq += eV[q - 1]; int m = p[q];
                    bool can = hi[m] >= h;
                    if (can && nsk) { for (int s : succ[m]) if (pos[s] < h) { can = false; break; } }
                    if (!can) { if (nsk) skE += eV[q]; nsk++; skO += (double)Ov[m]; skP += (double)PIv[m]; naL[q] = m; continue; }
                    if (!nsk) { Rs += (nextH == p[q + 1]) ? (double)eV[q] : (double)V[lab[m] * ST + lab[nextH]]; nextH = m; }
                    else { Rs += (double)V[lab[m] * ST + lab[nextH]] + V[lab[p[h - 1]] * ST + lab[m]] + skE; nextH = p[q + 1]; jump += (skO * (double)PIv[m] - (double)Ov[m] * skP) * invB; nsk = 0; skO = skP = skE = 0; }
                    naL[h] = m; h = q;
                    double ct = ox * (bp - PPd[h]) - px * (bo - POd[h]) + jump;
                    if (ct > slackB && !overNow) continue;
                    double dF = Rs + row[lab[nextH]] + rowT[pl[h - 1]] - Eq - ct;
                    if (dF > cut) { cq[nc] = h; cF[nc] = dF; nc++; }
                }
            }
            if (nc == 0) continue;
            int ch = sampleHB(nc, 1.0 / T, simd);
            if (ch < 0) continue;
            int h = cq[ch]; int i, k; // affected positions [i,k)
            if (h > a) { i = a; k = h + 1; for (int t = a; t < h; t++) tmpP[t] = naR[t]; tmpP[h] = x; }
            else { i = h; k = a + 1; for (int t = h + 1; t <= a; t++) tmpP[t] = naL[t]; tmpP[h] = x; }
            ll oldCs = 0, newCs = 0, run = PO[i];
            for (int t = i; t < k; t++) { oldCs += PIv[p[t]] * PO[t]; newCs += PIv[tmpP[t]] * run; run += Ov[tmpP[t]]; }
            ll dC = newCs - oldCs;
            if (hard && !overNow && curC + dC > Bw) continue;
            acc++;
            double oldG = 0, oldE = 0, newG = 0, newE = 0;
            for (int t = i - 1; t < k; t++) { oldG += eS[t]; oldE += eR[t]; }
            for (int t = i; t < k; t++) { int v = tmpP[t]; p[t] = v; pl[t] = lab[v]; pos[v] = t; sl[t] = t - lo[v]; sr[t] = hi[v] - t; PO[t + 1] = PO[t] + Ov[v]; PP[t + 1] = PP[t] + PIv[v]; POd[t + 1] = (double)PO[t + 1]; PPd[t + 1] = (double)PP[t + 1]; }
            for (int t = i - 1; t < k; t++) { int u1 = p[t], u2 = p[t + 1]; SR w = W[u1 * ST + u2]; eS[t] = w.s; eR[t] = w.r; eV[t] = V[lab[u1] * ST + lab[u2]]; newG += w.s; newE += w.r; }
            curG += newG - oldG; curE += newE - oldE; curC += dC;
            if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } }
            continue;
        }
        if (fast && typ2 < pHB) {
            // ---- heat-bath segment insertion, linearized fast scan ----
            int len = lenSel; lsP[len > 3]++;
            int a = 1 + rnk(n - len + 1);
            if ((int)(r >> 16 & 127) < tourP) { int a2 = 1 + rnk(n - len + 1); if (eV[a2 - 1] + eV[a2 + len - 1] < eV[a - 1] + eV[a + len - 1]) a = a2;
                if (tourK > 2) { a2 = 1 + rnk(n - len + 1); if (eV[a2 - 1] + eV[a2 + len - 1] < eV[a - 1] + eV[a + len - 1]) a = a2; } }
            int fN = p[a], lN = p[a + len - 1], prevN = p[a - 1], nextN = p[a + len];
            int mSr = 1 << 30, mSl = 1 << 30, succMin = n + 1, predMax = 0, mSrR = 1 << 30, mSlR = 1 << 30;
            for (int t = 0; t < len; t++) { int x = a + t; int u = p[x];
                mSr = min(mSr, sr[x]); mSl = min(mSl, sl[x]);
                int nx = a + len - 1 - t; mSrR = min(mSrR, hi[u] - nx); mSlR = min(mSlR, nx - lo[u]);
                for (int s : succ[u]) { int ps = pos[s]; if (ps >= a + len && ps < succMin) succMin = ps; }
                for (int s : pred[u]) { int ps = pos[s]; if (ps < a && ps > predMax) predMax = ps; } }
            double POS = POd[a + len] - POd[a], PPS = PPd[a + len] - PPd[a];
            double aP = PPS * invB, bO = POS * invB;
            double baseV = (double)V[lab[prevN] * ST + lab[nextN]] - eV[a - 1] - eV[a + len - 1];
            bool overNow = curC > Bw; double penCur = penOf(curC);
            double slackB = (double)(Bw - curC) * invB;
            int nc = 0, ncO0 = 0; double cut = -14.0 * T; // candidates [0,ncO0) keep the orientation, [ncO0,nc) are reversed
            for (int ori = 0; ori < 2; ori++) {
                int f2 = fN, l2 = lN; double iV = 0, iCt = 0; int rSr = mSr, rSl = mSl;
                if (ori == 1) {
                    ncO0 = nc;
                    if (len == 1 || len > revMax) break;
                    bool ok = true;
                    for (int t = 0; t < len && ok; t++) for (int t2 = t + 1; t2 < len; t2++) if (reach[p[a + t]][p[a + t2]]) { ok = false; break; }
                    if (!ok) break;
                    f2 = lN; l2 = fN; rSr = mSrR; rSl = mSlR;
                    ll iC = 0;
                    for (int x = a; x < a + len; x++) { int u = p[x]; iC += Ov[u] * (PP[x] - PP[a]) - PIv[u] * (PO[x] - PO[a]); }
                    iCt = (double)iC * invB;
                    for (int x = a; x < a + len - 1; x++) iV += (double)V[lab[p[x + 1]] * ST + lab[p[x]]] - eV[x];
                    if (rSr >= 0 && rSl >= 0) {
                        double dF = iV + V[lab[prevN] * ST + lab[f2]] + V[lab[l2] * ST + lab[nextN]] - eV[a - 1] - eV[a + len - 1] - iCt;
                        if (hard) { if (iCt > slackB && !overNow) dF = -1e300; } else if (iCt > slackB || overNow) dF -= (iCt > slackB ? PEN * (iCt - slackB) + 1e-3 : 0.0) - penCur;
                        if (dF > cut) { cq[nc] = a - 1; cF[nc] = dF; nc++; }
                    }
                }
                const float *rowT = VT + lab[f2] * ST, *row = V + lab[l2] * ST;
                double bV = baseV + iV - iCt;
                { int qmax = min(min(n, succMin - 1), a + len - 1 + rSr);
                  double bo = POd[a + len], bp = PPd[a + len];
                  int qstart = a + len; if (rSl < 0) qstart = max(qstart, a + len - 1 - rSl);
                  // blocking check for skipped prefix
                  bool blocked = false; for (int q = a + len; q < qstart && q <= qmax; q++) if (sl[q] < len) { blocked = true; break; }
                  if (blocked) {}
                  else if (simd && hard && qmax - qstart >= simdMin) { double kk = bo * aP - bp * bO; nc = filtInsR(qstart, qmax, len, rowT, row, bV + kk, aP, bO, overNow ? 1e300 : slackB - iCt + kk, cut, nc); }
                  else for (int q = qstart; q <= qmax; q++) {
                    if (sl[q] < len) break;
                    double ct = (POd[q + 1] - bo) * aP - (PPd[q + 1] - bp) * bO;
                    double dF = bV + ((double)rowT[pl[q]] + row[pl[q + 1]] - eV[q]) - ct;
                    if (hard) { if (ct + iCt > slackB && !overNow) continue; } else if (ct + iCt > slackB || overNow) dF -= (ct + iCt > slackB ? PEN * (ct + iCt - slackB) + 1e-3 : 0.0) - penCur;
                    if (dF > cut) { cq[nc] = q; cF[nc] = dF; nc++; }
                  } }
                { int qmin = max(predMax, a - 1 - rSl);
                  double bo = POd[a], bp = PPd[a];
                  int qstart = a - 2; if (rSr < 0) qstart = min(qstart, a - 1 + rSr);
                  bool blocked = false; for (int q = a - 2; q > qstart && q >= qmin; q--) if (sr[q + 1] < len) { blocked = true; break; }
                  if (blocked) {}
                  else if (simd && hard && qstart - qmin >= simdMin) { double kk = bo * aP - bp * bO; nc = filtInsL(qstart, qmin, len, rowT, row, bV + kk, aP, bO, overNow ? 1e300 : slackB - iCt + kk, cut, nc); }
                  else for (int q = qstart; q >= qmin; q--) {
                    if (sr[q + 1] < len) break;
                    double ct = (bp - PPd[q + 1]) * bO - (bo - POd[q + 1]) * aP;
                    double dF = bV + ((double)rowT[pl[q]] + row[pl[q + 1]] - eV[q]) - ct;
                    if (hard) { if (ct + iCt > slackB && !overNow) continue; } else if (ct + iCt > slackB || overNow) dF -= (ct + iCt > slackB ? PEN * (ct + iCt - slackB) + 1e-3 : 0.0) - penCur;
                    if (dF > cut) { cq[nc] = q; cF[nc] = dF; nc++; }
                  } }
            }
            if (nc == 0) continue;
            int ch = sampleHB(nc, 1.0 / T, simd);
            if (ch < 0) continue;
            int q = cq[ch], ori = ch >= ncO0;
            int i, k, s0;
            // exact old totals over affected edge slots
            if (q >= a + len) { i = a; k = q + 1; s0 = q + 1 - len; } else if (q <= a - 2) { i = q + 1; k = a + len; s0 = q + 1; } else { i = a; k = a + len; s0 = a; }
            double oldG = 0, oldE = 0;
            for (int x = a; x < a + len - 1; x++) { oldG += eS[x]; oldE += eR[x]; }
            oldG += (double)eS[a - 1] + eS[a + len - 1]; oldE += (double)eR[a - 1] + eR[a + len - 1];
            if (q != a - 1) { oldG += eS[q]; oldE += eR[q]; }
            ll dC = 0;
            if (ori) for (int x = a; x < a + len; x++) { int v = p[x]; dC += Ov[v] * (PP[x] - PP[a]) - PIv[v] * (PO[x] - PO[a]); }
            { ll POSl = PO[a + len] - PO[a], PPSl = PP[a + len] - PP[a];
              if (q >= a + len) dC += (PO[q + 1] - PO[a + len]) * PPSl - POSl * (PP[q + 1] - PP[a + len]);
              else if (q <= a - 2) dC += POSl * (PP[a] - PP[q + 1]) - (PO[a] - PO[q + 1]) * PPSl; }
            if (hard && !overNow && curC + dC > Bw) continue;
            acc++; lsA[len > 3]++;
            if (q >= a + len) { rotate(p + a, p + a + len, p + q + 1); int cnt = q - a - len;
                memmove(eS + a, eS + a + len, sizeof(float) * cnt); memmove(eR + a, eR + a + len, sizeof(float) * cnt); memmove(eV + a, eV + a + len, sizeof(float) * cnt); }
            else if (q <= a - 2) { rotate(p + q + 1, p + a, p + a + len); int cnt = a - q - 2;
                memmove(eS + q + 1 + len, eS + q + 1, sizeof(float) * cnt); memmove(eR + q + 1 + len, eR + q + 1, sizeof(float) * cnt); memmove(eV + q + 1 + len, eV + q + 1, sizeof(float) * cnt); }
            if (ori) reverse(p + s0, p + s0 + len);
            for (int x = i; x < k; x++) { int v = p[x]; pl[x] = lab[v]; pos[v] = x; sl[x] = x - lo[v]; sr[x] = hi[v] - x; PO[x + 1] = PO[x] + Ov[v]; PP[x + 1] = PP[x] + PIv[v]; POd[x + 1] = (double)PO[x + 1]; PPd[x + 1] = (double)PP[x + 1]; }
            double newG = 0, newE = 0;
            auto setE = [&](int x) { int u1 = p[x], u2 = p[x + 1]; SR w = W[u1 * ST + u2]; eS[x] = w.s; eR[x] = w.r; eV[x] = V[lab[u1] * ST + lab[u2]]; newG += w.s; newE += w.r; };
            for (int x = s0 - 1; x < s0 + len; x++) setE(x);
            if (i - 1 != s0 - 1) setE(i - 1);
            if (k - 1 != s0 + len - 1) setE(k - 1);
            curG += newG - oldG; curE += newE - oldE; curC += dC;
            if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } }
            continue;
        }
        if (typ2 < pHB) {
            // ---- heat-bath segment insertion ----
            int len = lenSel; lsP[len > 3]++;
            int a = 1 + rnk(n - len + 1);
            int D = n; if (hbD > 0 && (int)rnk(100) >= hbFull) D = hbD;
            bool nbMode = (int)rnk(100) < pNH; if (nbMode) D = nearD;
            int nearEnd = 0;
            int fN = p[a], lN = p[a + len - 1], prevN = p[a - 1], nextN = p[a + len];
            int mSr = 1 << 30, mSl = 1 << 30, succMin = n + 1, predMax = 0, mSrR = 1 << 30, mSlR = 1 << 30;
            for (int t = 0; t < len; t++) { int x = a + t; int u = p[x];
                mSr = min(mSr, sr[x]); mSl = min(mSl, sl[x]);
                int nx = a + len - 1 - t; mSrR = min(mSrR, hi[u] - nx); mSlR = min(mSlR, nx - lo[u]);
                for (int s : succ[u]) { int ps = pos[s]; if (ps >= a + len && ps < succMin) succMin = ps; }
                for (int s : pred[u]) { int ps = pos[s]; if (ps < a && ps > predMax) predMax = ps; } }
            ll POS = PO[a + len] - PO[a], PPS = PP[a + len] - PP[a];
            SR wb = W[prevN * ST + nextN];
            double baseG = (double)wb.s - eS[a - 1] - eS[a + len - 1], baseE = (double)wb.r - eR[a - 1] - eR[a + len - 1];
            bool overNow = curC > Bw;
            double penCur = penOf(curC);
            int nc = 0; double cut = -14.0 * T;
            for (int ori = 0; ori < 2; ori++) {
                int f2 = fN, l2 = lN; double iG = 0, iE = 0; ll iC = 0; int rSr = mSr, rSl = mSl;
                if (ori == 1) {
                    if (len == 1 || len > revMax) break;
                    bool ok = true;
                    for (int t = 0; t < len && ok; t++) for (int t2 = t + 1; t2 < len; t2++) if (reach[p[a + t]][p[a + t2]]) { ok = false; break; }
                    if (!ok) break;
                    f2 = lN; l2 = fN; rSr = mSrR; rSl = mSlR;
                    for (int x = a; x < a + len; x++) { int u = p[x]; iC += Ov[u] * (PP[x] - PP[a]) - PIv[u] * (PO[x] - PO[a]); }
                    for (int x = a; x < a + len - 1; x++) { SR w = W[p[x + 1] * ST + p[x]]; iG += w.s - eS[x]; iE += w.r - eR[x]; }
                    if (rSr >= 0 && rSl >= 0) { // in-place reversal
                        SR w1 = W[prevN * ST + f2], w2 = W[l2 * ST + nextN];
                        double dG = iG + w1.s + w2.s - eS[a - 1] - eS[a + len - 1], dE = iE + w1.r + w2.r - eR[a - 1] - eR[a + len - 1];
                        double dF = gm * (lg(dG * invQG) - 0.002 * dE) - (double)iC * invB; ll nC = curC + iC;
                        if (hard) { if (nC > Bw && !overNow) dF = -1e300; } else if (nC > B || overNow) dF -= penOf(nC) - penCur;
                        if (dF > cut) { cq[nc] = a - 1; cF[nc] = dF; cOri[nc] = 1; cG[nc] = dG; cE[nc] = dE; cC[nc] = iC; nc++; }
                    }
                }
                const SR *rowT = WT + f2 * ST, *row = W + l2 * ST;
                double bG = baseG + iG, bE = baseE + iE;
                { int qmax = min(min(n, succMin - 1), a + len - 1 + min(rSr, D));
                  ll bo = PO[a + len], bp = PP[a + len];
                  for (int q = a + len; q <= qmax; q++) {
                    if (sl[q] < len) break;
                    if (q - (a + len - 1) < -rSl) continue;
                    SR w1 = rowT[p[q]], w2 = row[p[q + 1]];
                    double dG = bG + w1.s + w2.s - eS[q], dE = bE + w1.r + w2.r - eR[q];
                    ll dC = iC + (PO[q + 1] - bo) * PPS - POS * (PP[q + 1] - bp);
                    double dF = gm * (lg(dG * invQG) - 0.002 * dE) - (double)dC * invB; ll nC = curC + dC;
                    if (hard) { if (nC > Bw && !overNow) continue; } else if (nC > B || overNow) dF -= penOf(nC) - penCur;
                    if (dF > cut) { cq[nc] = q; cF[nc] = dF; cOri[nc] = ori; cG[nc] = dG; cE[nc] = dE; cC[nc] = dC; nc++; }
                  } }
                { int qmin = max(predMax, a - 1 - min(rSl, D));
                  ll bo = PO[a], bp = PP[a];
                  for (int q = a - 2; q >= qmin; q--) {
                    if (sr[q + 1] < len) break;
                    if (a - 1 - q < -rSr) continue;
                    SR w1 = rowT[p[q]], w2 = row[p[q + 1]];
                    double dG = bG + w1.s + w2.s - eS[q], dE = bE + w1.r + w2.r - eR[q];
                    ll dC = iC + POS * (bp - PP[q + 1]) - (bo - PO[q + 1]) * PPS;
                    double dF = gm * (lg(dG * invQG) - 0.002 * dE) - (double)dC * invB; ll nC = curC + dC;
                    if (hard) { if (nC > Bw && !overNow) continue; } else if (nC > B || overNow) dF -= penOf(nC) - penCur;
                    if (dF > cut) { cq[nc] = q; cF[nc] = dF; cOri[nc] = ori; cG[nc] = dG; cE[nc] = dE; cC[nc] = dC; nc++; }
                  } }
                if (ori == 0) nearEnd = nc;
                if (nbMode && KN > 0) {
                    int qmaxR = min(min(n, succMin - 1), a + len - 1 + rSr), qminL = max(predMax, a - 1 - rSl);
                    int nearR = a + len - 1 + D, nearL = a - 1 - D;
                    for (int kk = 0; kk < 2 * KN; kk++) {
                        int q;
                        if (kk < KN) { int y = nbS[l2 * KN + kk]; if (y < 0) continue; q = pos[y] - 1; }
                        else { int y = nbP[f2 * KN + kk - KN]; if (y < 0) continue; q = pos[y]; }
                        double dG, dE; ll dC;
                        if (q > nearR) {
                            if (q > qmaxR || q - (a + len - 1) < -rSl) continue;
                            SR w1 = rowT[p[q]], w2 = row[p[q + 1]];
                            dG = bG + w1.s + w2.s - eS[q]; dE = bE + w1.r + w2.r - eR[q];
                            dC = iC + (PO[q + 1] - PO[a + len]) * PPS - POS * (PP[q + 1] - PP[a + len]);
                        } else if (q < nearL) {
                            if (q < qminL || a - 1 - q < -rSr) continue;
                            SR w1 = rowT[p[q]], w2 = row[p[q + 1]];
                            dG = bG + w1.s + w2.s - eS[q]; dE = bE + w1.r + w2.r - eR[q];
                            dC = iC + POS * (PP[a] - PP[q + 1]) - (PO[a] - PO[q + 1]) * PPS;
                        } else continue;
                        double dF = dG * invQG - (double)dC * invB - 0.002 * dE; ll nC = curC + dC;
                        if (nC > B || overNow) dF -= penOf(nC) - penCur;
                        if (dF > cut) { cq[nc] = q; cF[nc] = dF; cOri[nc] = ori | 2; cG[nc] = dG; cE[nc] = dE; cC[nc] = dC; nc++; }
                    }
                }
            }
            if (nc == 0) continue;
            int ch = sampleHB(nc, 1.0 / T, simd);
            if (ch < 0) continue;
            int q = cq[ch], ori = cOri[ch];
            if (ori & 2) { ori &= 1; bool ok = true;
                if (q >= a + len) { for (int m2 = a + len; m2 <= q; m2++) if (sl[m2] < len) { ok = false; break; } }
                else { for (int m2 = q + 1; m2 < a; m2++) if (sr[m2] < len) { ok = false; break; } }
                if (!ok) continue; }
            acc++; lsA[len > 3]++;
            int i, k, s0;
            if (q >= a + len) { rotate(p + a, p + a + len, p + q + 1); i = a; k = q + 1; s0 = q + 1 - len;
                memmove(eS + a, eS + a + len, sizeof(float) * (q - a - len)); memmove(eR + a, eR + a + len, sizeof(float) * (q - a - len)); }
            else if (q <= a - 2) { rotate(p + q + 1, p + a, p + a + len); i = q + 1; k = a + len; s0 = q + 1;
                memmove(eS + q + 1 + len, eS + q + 1, sizeof(float) * (a - q - 2)); memmove(eR + q + 1 + len, eR + q + 1, sizeof(float) * (a - q - 2)); }
            else { i = a; k = a + len; s0 = a; }
            if (ori) reverse(p + s0, p + s0 + len);
            for (int x = i; x < k; x++) { int v = p[x]; pos[v] = x; sl[x] = x - lo[v]; sr[x] = hi[v] - x; PO[x + 1] = PO[x] + Ov[v]; PP[x + 1] = PP[x] + PIv[v]; }
            for (int x = s0 - 1; x < s0 + len; x++) { SR w = W[p[x] * ST + p[x + 1]]; eS[x] = w.s; eR[x] = w.r; }
            { SR w = W[p[i - 1] * ST + p[i]]; eS[i - 1] = w.s; eR[i - 1] = w.r; w = W[p[k - 1] * ST + p[k]]; eS[k - 1] = w.s; eR[k - 1] = w.r; }
            syncFast(i, k);
            curG += cG[ch]; curE += cE[ch]; curC += cC[ch];
            if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } }
            continue;
        }

        if (typ2 < pHB + pHS) {
            // ---- heat-bath swap ----
            int a = 1 + rnk(n);
            if (fast && (int)(r >> 16 & 127) < tourP) { int a2 = 1 + rnk(n); if (eV[a2 - 1] + eV[a2] < eV[a - 1] + eV[a]) a = a2;
                if (tourK > 2) { a2 = 1 + rnk(n); if (eV[a2 - 1] + eV[a2] < eV[a - 1] + eV[a]) a = a2; } }
            int x = p[a];
            int D = n; if (hbD > 0 && (int)rnk(100) >= hbFull) D = hbD;
            int succMin = n + 1, predMax = 0;
            for (int s : succ[x]) { int ps = pos[s]; if (ps < succMin) succMin = ps; }
            for (int s : pred[x]) { int ps = pos[s]; if (ps > predMax) predMax = ps; }
            int bhi = min(min(n, succMin - 1), a + min(sr[a], D)), blo = max(max(1, predMax + 1), a - min(sl[a], D));
            bool overNow = curC > Bw; double penCur = penOf(curC);
            int nc = 0; double cut = -14.0 * T;
            const SR *rA = W + p[a - 1] * ST, *rB = WT + p[a + 1] * ST, *rC = WT + x * ST, *rD = W + x * ST;
            ll ox = Ov[x], px = PIv[x];
            double eA = (double)eS[a - 1] + eS[a], eAr = (double)eR[a - 1] + eR[a];
            int ch;
            if (simd && fast && hard && swLin) {
                // linearised scan (as in the fast insertion); only the chosen swap is evaluated exactly
                const float *vA = V + pl[a - 1] * ST, *vB = VT + pl[a + 1] * ST, *vC = VT + lab[x] * ST, *vD = V + lab[x] * ST;
                double c0 = -((double)eV[a - 1] + eV[a]), lim = overNow ? 1e300 : (double)(Bw - curC) * invB, oxb = (double)ox * invB, pxb = (double)px * invB;
                int nR = scanSwR(a, a + 2, bhi, vA, vB, vC, vD, c0, oxb, pxb, invB, lim, cut, 0);
                nc = scanSwL(a, a - 2, blo, vA, vB, vC, vD, c0, oxb, pxb, invB, lim, cut, nR);
                if (hasPrec && nc) { int w = 0;
                    for (int c = 0; c < nR; c++) { int y = p[cq[c]]; bool ok = true; for (int s : pred[y]) if (pos[s] >= a) { ok = false; break; } if (ok) { cq[w] = cq[c]; cF[w] = cF[c]; w++; } }
                    for (int c = nR; c < nc; c++) { int y = p[cq[c]]; bool ok = true; for (int s : succ[y]) if (pos[s] <= a) { ok = false; break; } if (ok) { cq[w] = cq[c]; cF[w] = cF[c]; w++; } }
                    nc = w; }
                if (nc == 0) continue;
                ch = sampleHB(nc, 1.0 / T, simd);
                if (ch < 0) continue;
                int b = cq[ch], y = p[b];
                SR w1 = rA[y], w2 = rB[y], w3 = rC[p[b - 1]], w4 = rD[p[b + 1]];
                cG[ch] = (double)w1.s + w2.s + w3.s + w4.s - eA - eS[b - 1] - eS[b];
                cE[ch] = (double)w1.r + w2.r + w3.r + w4.r - eAr - eR[b - 1] - eR[b];
                ll dC;
                if (b > a) { ll mO = PO[b] - PO[a + 1], mP = PP[b] - PP[a + 1]; dC = mO * px - ox * mP + Ov[y] * px - ox * PIv[y] + Ov[y] * mP - mO * PIv[y]; }
                else { ll mO = PO[a] - PO[b + 1], mP = PP[a] - PP[b + 1]; dC = mO * PIv[y] - Ov[y] * mP + ox * PIv[y] - Ov[y] * px + ox * mP - mO * px; }
                if (!overNow && curC + dC > Bw) continue;
                cC[ch] = dC;
            } else {
            for (int b = a + 2; b <= bhi; b++) {
                int y = p[b]; int d = b - a; if (sl[b] < d) continue;
                SR w1 = rA[y], w2 = rB[y], w3 = rC[p[b - 1]], w4 = rD[p[b + 1]];
                double dG = (double)w1.s + w2.s + w3.s + w4.s - eA - eS[b - 1] - eS[b];
                double dE = (double)w1.r + w2.r + w3.r + w4.r - eAr - eR[b - 1] - eR[b];
                ll mO = PO[b] - PO[a + 1], mP = PP[b] - PP[a + 1];
                ll dC = mO * px - ox * mP + Ov[y] * px - ox * PIv[y] + Ov[y] * mP - mO * PIv[y];
                double dF = gm * (lg(dG * invQG) - 0.002 * dE) - (double)dC * invB; ll nC = curC + dC;
                if (hard) { if (nC > Bw && !overNow) continue; } else if (nC > B || overNow) dF -= penOf(nC) - penCur;
                if (dF > cut) { bool ok = true; for (int s : pred[y]) if (pos[s] >= a) { ok = false; break; }
                    if (ok) { cq[nc] = b; cF[nc] = dF; cG[nc] = dG; cE[nc] = dE; cC[nc] = dC; nc++; } }
            }
            for (int b = a - 2; b >= blo; b--) {
                int y = p[b]; int d = a - b; if (sr[b] < d) continue;
                SR w1 = rA[y], w2 = rB[y], w3 = rC[p[b - 1]], w4 = rD[p[b + 1]];
                double dG = (double)w1.s + w2.s + w3.s + w4.s - eA - eS[b - 1] - eS[b];
                double dE = (double)w1.r + w2.r + w3.r + w4.r - eAr - eR[b - 1] - eR[b];
                ll mO = PO[a] - PO[b + 1], mP = PP[a] - PP[b + 1];
                ll dC = mO * PIv[y] - Ov[y] * mP + ox * PIv[y] - Ov[y] * px + ox * mP - mO * px;
                double dF = gm * (lg(dG * invQG) - 0.002 * dE) - (double)dC * invB; ll nC = curC + dC;
                if (hard) { if (nC > Bw && !overNow) continue; } else if (nC > B || overNow) dF -= penOf(nC) - penCur;
                if (dF > cut) { bool ok = true; for (int s : succ[y]) if (pos[s] <= a) { ok = false; break; }
                    if (ok) { cq[nc] = b; cF[nc] = dF; cG[nc] = dG; cE[nc] = dE; cC[nc] = dC; nc++; } }
            }
            if (nc == 0) continue;
            ch = sampleHB(nc, 1.0 / T, simd);
            if (ch < 0) continue;
            }
            acc++;
            int b = cq[ch], y = p[b];
            p[a] = y; p[b] = x; pos[y] = a; pos[x] = b; pl[a] = lab[y]; pl[b] = lab[x];
            sl[a] = a - lo[y]; sr[a] = hi[y] - a; sl[b] = b - lo[x]; sr[b] = hi[x] - b;
            for (int t = 0; t < 2; t++) { int c0 = t ? b : a; for (int e = c0 - 1; e <= c0; e++) { SR w = W[p[e] * ST + p[e + 1]]; eS[e] = w.s; eR[e] = w.r; eV[e] = V[lab[p[e]] * ST + lab[p[e + 1]]]; } }
            { int l1 = min(a, b), l2 = max(a, b); ll dO = Ov[p[l1]] - Ov[p[l2]], dP = PIv[p[l1]] - PIv[p[l2]]; for (int t = l1 + 1; t <= l2; t++) { PO[t] += dO; PP[t] += dP; } for (int t = l1 + 1; t <= l2; t++) { POd[t] = (double)PO[t]; PPd[t] = (double)PP[t]; } }
            curG += cG[ch]; curE += cE[ch]; curC += cC[ch];
            if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } }
            continue;
        }
        int i, j, k; // block swap [i,j) [j,k)
        if (typ < pBlockEnd) {
            if (typ < pNb && KN > 0) {
                int x = rnk(n); int len = 1 + (int)(r & 3); if (len == 4) len = 1; r >>= 2;
                int a = pos[x];
                if (r & 1) { // want x -> y (y successor of x)
                    int y = nbS[x * KN + rnk(KN)]; if (y < 0) continue; int b = pos[y];
                    if (b == a + 1) continue;
                    if (b > a) { if (r & 2) { i = max(1, a - len + 1); j = a + 1; k = b; } else { i = a + 1; j = b; k = min(n + 1, b + len); } }
                    else { if (r & 2) { i = b; j = min(a, b + len); k = a + 1; } else { i = b; j = max(b + 1, a - len + 1); k = a + 1; } }
                } else { // want y -> x
                    int y = nbP[x * KN + rnk(KN)]; if (y < 0) continue; int b = pos[y];
                    if (b == a - 1) continue;
                    // mirror: y at b should directly precede x at a
                    if (b < a) { if (r & 2) { i = b + 1; j = a; k = min(n + 1, a + len); } else { i = max(1, b - len + 1); j = b + 1; k = a; } }
                    else { if (r & 2) { i = a; j = max(a + 1, b - len + 1); k = b + 1; } else { i = a; j = min(b, a + len); k = b + 1; } }
                }
                if (!(i < j && j < k)) continue;
            } else {
                int la = 1 + (int)(r & 3); if (la == 4) la = 1; r >>= 2;
                int lb; if (la >= n) continue;
                if ((int)rnk(100) < pLong) lb = 1 + rnk(n - la); else lb = 1 + rnk(Dshort);
                if (la + lb > n) continue;
                i = 1 + rnk(n - la - lb + 1);
                if (r & 1) { j = i + la; k = j + lb; } else { j = i + lb; k = j + la; }
            }
            int la = j - i, lb = k - j;
            // windows
            { bool ok = true; for (int x = i; x < j; x++) if (sr[x] < lb) { ok = false; break; } if (!ok) continue;
              for (int x = j; x < k; x++) if (sl[x] < la) { ok = false; break; } if (!ok) continue; }
            // precedence
            { bool ok = true;
              if (la <= lb) { for (int x = i; x < j && ok; x++) for (int s : succ[p[x]]) { int ps = pos[s]; if (ps >= j && ps < k) { ok = false; break; } } }
              else { for (int x = j; x < k && ok; x++) for (int s : pred[p[x]]) { int ps = pos[s]; if (ps >= i && ps < j) { ok = false; break; } } }
              if (!ok) continue; }
            SR w1 = W[p[i - 1] * ST + p[j]], w2 = W[p[k - 1] * ST + p[i]], w3 = W[p[j - 1] * ST + p[k]];
            double dG = (double)w1.s + w2.s + w3.s - eS[i - 1] - eS[j - 1] - eS[k - 1];
            double dE = (double)w1.r + w2.r + w3.r - eR[i - 1] - eR[j - 1] - eR[k - 1];
            ll dC = (PO[k] - PO[j]) * (PP[j] - PP[i]) - (PO[j] - PO[i]) * (PP[k] - PP[j]);
            double xg = dG * invQG;
            double dF = gm * (lg(xg) - 0.002 * dE) - (double)dC * invB;
            ll nC = curC + dC;
            if (hard) { if (nC > Bw && curC <= Bw) continue; } else if (nC > B || curC > B) dF -= penOf(nC) - penOf(curC);
            if (dF < thr) continue;
            // apply
            acc++;
            memcpy(tmpS, eS + i, sizeof(float) * (la - 1)); memcpy(tmpR, eR + i, sizeof(float) * (la - 1));
            memmove(eS + i, eS + j, sizeof(float) * (lb - 1)); memmove(eR + i, eR + j, sizeof(float) * (lb - 1));
            memcpy(eS + i + lb, tmpS, sizeof(float) * (la - 1)); memcpy(eR + i + lb, tmpR, sizeof(float) * (la - 1));
            eS[i - 1] = w1.s; eR[i - 1] = w1.r; eS[i + lb - 1] = w2.s; eR[i + lb - 1] = w2.r; eS[k - 1] = w3.s; eR[k - 1] = w3.r;
            rotate(p + i, p + j, p + k);
            for (int x = i; x < k; x++) { int a = p[x]; pos[a] = x; sl[x] = x - lo[a]; sr[x] = hi[a] - x; PO[x + 1] = PO[x] + Ov[a]; PP[x + 1] = PP[x] + PIv[a]; }
            syncFast(i, k);
            curG += dG; curE += dE; curC = nC;
            if (dF > 0 || curC <= B) { if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } } }
        } else if (typ < pBlockEnd + pCy) {
            int D1 = (int)rnk(100) < 2 * pLong ? n : Dshort;
            int a = 1 + rnk(n), b = a + 1 + rnk(D1), c = b + 1 + rnk(D1);
            if (c > n) continue;
            int x = p[a], y = p[b], z = p[c];
            int na, nb, nc2; if (r & 1) { na = y; nb = z; nc2 = x; } else { na = z; nb = x; nc2 = y; }
            if (a < lo[na] || a > hi[na] || b < lo[nb] || b > hi[nb] || c < lo[nc2] || c > hi[nc2]) continue;
            int px = (na == x ? a : nb == x ? b : c), py = (na == y ? a : nb == y ? b : c), pz = (na == z ? a : nb == z ? b : c);
            auto np = [&](int v) { return v == x ? px : v == y ? py : v == z ? pz : pos[v]; };
            { bool ok = true; int mv[3] = {x, y, z}, mp[3] = {px, py, pz};
              for (int t = 0; t < 3 && ok; t++) { for (int s : succ[mv[t]]) if (np(s) <= mp[t]) { ok = false; break; } if (!ok) break; for (int s : pred[mv[t]]) if (np(s) >= mp[t]) { ok = false; break; } }
              if (!ok) continue; }
            ll dOa = Ov[na] - Ov[x], dOb = Ov[nb] - Ov[y];
            ll Ta = L0 + PO[a], Tb = L0 + PO[b], Tc = L0 + PO[c];
            ll dC = PIv[na] * Ta + PIv[nb] * (Tb + dOa) + PIv[nc2] * (Tc + dOa + dOb) - PIv[x] * Ta - PIv[y] * Tb - PIv[z] * Tc
                  + dOa * (PP[b] - PP[a + 1]) + (dOa + dOb) * (PP[c] - PP[b + 1]);
            int slots[6] = {a - 1, a, b - 1, b, c - 1, c}; int ns = 0;
            for (int t = 0; t < 6; t++) if (ns == 0 || slots[ns - 1] != slots[t]) slots[ns++] = slots[t];
            double dG = 0, dE = 0; for (int t = 0; t < ns; t++) { dG -= eS[slots[t]]; dE -= eR[slots[t]]; }
            p[a] = na; p[b] = nb; p[c] = nc2;
            SR nw[6]; for (int t = 0; t < ns; t++) { nw[t] = W[p[slots[t]] * ST + p[slots[t] + 1]]; dG += nw[t].s; dE += nw[t].r; }
            double xg = dG * invQG;
            double dF = gm * (lg(xg) - 0.002 * dE) - (double)dC * invB;
            ll nC = curC + dC;
            bool rej = dF < thr; if (hard) { if (nC > Bw && curC <= Bw) rej = true; } else if (!rej && (nC > B || curC > B)) { dF -= penOf(nC) - penOf(curC); rej = dF < thr; }
            if (rej) { p[a] = x; p[b] = y; p[c] = z; continue; }
            acc++;
            for (int t = 0; t < ns; t++) { eS[slots[t]] = nw[t].s; eR[slots[t]] = nw[t].r; }
            int ps3[3] = {a, b, c}; for (int t = 0; t < 3; t++) { int q = ps3[t], v = p[q]; pos[v] = q; sl[q] = q - lo[v]; sr[q] = hi[v] - q; }
            for (int t = a + 1; t <= c; t++) { PO[t] = PO[t - 1] + Ov[p[t - 1]]; PP[t] = PP[t - 1] + PIv[p[t - 1]]; }
            syncFast(a, c + 1);
            curG += dG; curE += dE; curC = nC;
            if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } }
        } else if (typ < pBlockEnd + pCy + pSw) {
            int a = 1 + rnk(n), b;
            if ((int)rnk(100) < 2 * pLong) b = 1 + rnk(n); else { b = a + 2 + rnk(Dshort); }
            if (a > b) swap(a, b);
            if (b > n || b - a < 2) continue;
            int x = p[a], y = p[b]; int d = b - a;
            if (sr[a] < d || sl[b] < d) continue;
            { bool ok = true; for (int s : succ[x]) if (pos[s] <= b) { ok = false; break; } if (!ok) continue;
              for (int s : pred[y]) if (pos[s] >= a) { ok = false; break; } if (!ok) continue; }
            SR w1 = W[p[a - 1] * ST + y], w2 = W[y * ST + p[a + 1]], w3 = W[p[b - 1] * ST + x], w4 = W[x * ST + p[b + 1]];
            double dG = (double)w1.s + w2.s + w3.s + w4.s - eS[a - 1] - eS[a] - eS[b - 1] - eS[b];
            double dE = (double)w1.r + w2.r + w3.r + w4.r - eR[a - 1] - eR[a] - eR[b - 1] - eR[b];
            ll mO = PO[b] - PO[a + 1], mP = PP[b] - PP[a + 1];
            ll dC = mO * PIv[x] - Ov[x] * mP + Ov[y] * PIv[x] - Ov[x] * PIv[y] + Ov[y] * mP - mO * PIv[y];
            double xg = dG * invQG;
            double dF = gm * (lg(xg) - 0.002 * dE) - (double)dC * invB;
            ll nC = curC + dC;
            if (hard) { if (nC > Bw && curC <= Bw) continue; } else if (nC > B || curC > B) dF -= penOf(nC) - penOf(curC);
            if (dF < thr) continue;
            acc++;
            p[a] = y; p[b] = x; pos[y] = a; pos[x] = b;
            sl[a] = a - lo[y]; sr[a] = hi[y] - a; sl[b] = b - lo[x]; sr[b] = hi[x] - b;
            eS[a - 1] = w1.s; eR[a - 1] = w1.r; eS[a] = w2.s; eR[a] = w2.r; eS[b - 1] = w3.s; eR[b - 1] = w3.r; eS[b] = w4.s; eR[b] = w4.r;
            ll dO = Ov[y] - Ov[x], dP = PIv[y] - PIv[x];
            for (int t = a + 1; t <= b; t++) { PO[t] += dO; PP[t] += dP; }
            syncFast(a, b + 1);
            curG += dG; curE += dE; curC = nC;
            if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } }
        } else {
            int L = 3 + rnk(4); if (L > n) continue;
            int i = 1 + rnk(n - L + 1), k = i + L; // reverse [i,k)
            bool ok = true;
            for (int x = i; x < k; x++) { int nx = i + k - 1 - x; int a = p[x]; if (nx < lo[a] || nx > hi[a]) { ok = false; break; } }
            if (!ok) continue;
            for (int x = i; x < k && ok; x++) for (int s : succ[p[x]]) if (pos[s] < k) { ok = false; break; }
            if (!ok) continue;
            double dG = 0, dE = 0; ll dC = 0;
            for (int x = i; x < k; x++) { int a = p[x]; dC += Ov[a] * (PP[x] - PP[i]) - PIv[a] * (PO[x] - PO[i]); }
            for (int x = i; x < k - 1; x++) { SR w = W[p[x + 1] * ST + p[x]]; dG += w.s - eS[x]; dE += w.r - eR[x]; }
            SR w1 = W[p[i - 1] * ST + p[k - 1]], w2 = W[p[i] * ST + p[k]];
            dG += (double)w1.s + w2.s - eS[i - 1] - eS[k - 1]; dE += (double)w1.r + w2.r - eR[i - 1] - eR[k - 1];
            double xg = dG * invQG;
            double dF = gm * (lg(xg) - 0.002 * dE) - (double)dC * invB;
            ll nC = curC + dC;
            if (hard) { if (nC > Bw && curC <= Bw) continue; } else if (nC > B || curC > B) dF -= penOf(nC) - penOf(curC);
            if (dF < thr) continue;
            acc++;
            reverse(p + i, p + k);
            for (int x = i; x < k; x++) { int a = p[x]; pos[a] = x; sl[x] = x - lo[a]; sr[x] = hi[a] - x; PO[x + 1] = PO[x] + Ov[a]; PP[x + 1] = PP[x] + PIv[a]; }
            for (int x = i - 1; x < k; x++) { SR w = W[p[x] * ST + p[x + 1]]; eS[x] = w.s; eR[x] = w.r; }
            syncFast(i, k);
            curG += dG; curE += dE; curC = nC;
            if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } }
        }
    }
    if (verbose) { double g = curG, e = curE; ll c = curC; rebuildAll(); fprintf(stderr, "drift G %.4f E %.5f C %lld\n", g - curG, e - curE, c - curC); }
    if (verbose) { int bad = 0; for (int x = 0; x <= n + 1; x++) if (pl[x] != lab[p[x]]) bad++; for (int x = 0; x <= n; x++) if (eV[x] != V[pl[x] * ST + pl[x + 1]]) bad++; for (int x = -PADV; x < n + 2 + PADV; x++) if ((x < 0 || x > n + 1) && (p[x] != n || pl[x] != n)) bad++; fprintf(stderr, "layout mismatches=%d\n", bad); }
    if (verbose) fprintf(stderr, "rebuilds=%lld\n", nRebuild);
    if (verbose && !haveBest) fprintf(stderr, "phase0 FAILED minC/B=%.9f excess=%lld\n", (double)minC / (double)B, minC - B);
    if (verbose) fprintf(stderr, "iters=%lld acc=%lld best=%.6f pts=%.6f feasible=%d\n", iters, acc, bestF, haveBest ? 100 * exp(bestF) / (Qsum + 100.0 * (n - 1)) : 0.0, (int)haveBest);
    int *outP = haveBest ? bestP : minCP;
    string out; for (int x = 1; x <= n; x++) { out += to_string(outP[x] + 1); out += x == n ? '\n' : ' '; }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
