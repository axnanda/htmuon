// fastsa: lean Metropolis simulated annealing over the permutation (CF 2291A).
// State: perm/pos, prefix sums of O and pin over positions (order-dependent cost in O(1)),
// cached removal gains, position bitsets for windows, cached first-successor / last-predecessor
// for precedence. Proposals: insertion / swap / block move / block exchange, biased to
// positions next to an agent's best partners. Exact integer bookkeeping of G, E, Cost.
#include <bits/stdc++.h>
#ifdef _WIN32
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess(void);
extern "C" __declspec(dllimport) int __stdcall GetProcessTimes(void*, unsigned long long*, unsigned long long*, unsigned long long*, unsigned long long*);
#else
#include <time.h>
#endif
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

// ---------------- timing ----------------
static double cpuNow() {
#ifdef _WIN32
  unsigned long long c, e, k, u;
  GetProcessTimes(GetCurrentProcess(), &c, &e, &k, &u);
  return (double)(k + u) * 1e-7;
#else
  timespec ts; clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &ts);
  return ts.tv_sec + ts.tv_nsec * 1e-9;
#endif
}
static const auto W0 = chrono::steady_clock::now();
static double wallNow() { return chrono::duration<double>(chrono::steady_clock::now() - W0).count(); }
static double TL = 4.75, WCAP = 8.5;
static double nowT() { return max(cpuNow(), wallNow() - (WCAP - TL)); }

static double envd(const char* k, double d) { const char* s = getenv(k); return s ? atof(s) : d; }

// ---------------- input ----------------
static char* ib; static size_t il, ip;
static inline void skw() { while (ip < il && (unsigned char)ib[ip] <= ' ') ip++; }
static inline ll rdI() { skw(); ll v = 0; while (ip < il && ib[ip] >= '0' && ib[ip] <= '9') v = v * 10 + (ib[ip++] - '0'); return v; }
static inline int rdM() {  // real with <=3 decimals -> thousandths
  skw(); int a = 0; while (ip < il && ib[ip] >= '0' && ib[ip] <= '9') a = a * 10 + (ib[ip++] - '0');
  int f = 0, nd = 0;
  if (ip < il && ib[ip] == '.') { ip++; while (ip < il && ib[ip] >= '0' && ib[ip] <= '9') { if (nd < 3) { f = f * 10 + (ib[ip] - '0'); nd++; } ip++; } }
  while (nd < 3) { f *= 10; nd++; }
  return a * 1000 + f;
}

// ---------------- problem data ----------------
static const int MX = 512;
static int N, NS;            // NS = N+1 (stride; index N = boundary sentinel)
static ll L0, Bud;
static ll Qs;                // sum Q in thousandths
static int O[MX + 2], Pin[MX + 2], Pout[MX + 2];
static vector<int> S1;       // S in thousandths, (N+1)^2, sentinel row/col 0
static vector<short> R1;     // R in thousandths
static vector<float> Wf;     // linearised edge value
static int lo[MX + 2], hi[MX + 2];
static vector<int> succR[MX], predR[MX];
static ull desc_[MX][8];     // transitive closure (descendants)

static inline float Wm(int a, int b) { return Wf[a * NS + b]; }

// ---------------- SA state ----------------
static int permB[MX + 4]; static int* perm = permB + 1;   // perm[-1] = perm[N] = N
static int pos[MX + 4];      // pos[N] = N (no-successor sentinel), pos[N+1] = -1 (no-predecessor sentinel)
static int PO[MX + 2], PP[MX + 2];
static float gR[MX + 2];
static int fs[MX + 2], lp[MX + 2];
static short sl[MX + 2], sr[MX + 2];
static ull atL[8], atR[8];
static ll G1, E1, Cst;       // exact: sum S (milli), sum R (milli), cost
static ll Bw;                // working wall (>= budget during the anneal)
static bool hasWin = true;
static double invB, aS;

static inline bool anyBit(const ull* bs, int s, int e) {  // s<=e
  int ws = s >> 6, we = e >> 6;
  ull ms = ~0ULL << (s & 63), me = ~0ULL >> (63 - (e & 63));
  if (ws == we) return bs[ws] & ms & me;
  if (bs[ws] & ms) return true;
  for (int w = ws + 1; w < we; w++) if (bs[w]) return true;
  return bs[we] & me;
}
static inline void setBit(ull* bs, int t, bool v) { if (v) bs[t >> 6] |= 1ULL << (t & 63); else bs[t >> 6] &= ~(1ULL << (t & 63)); }

static inline void updG(int z) {
  if (z >= N) return;
  int p = pos[z]; int a = perm[p - 1], b = perm[p + 1];
  gR[z] = Wm(a, z) + Wm(z, b) - Wm(a, b);
}
static inline void recFs(int u) {
  int best = N, bp = N;
  for (int s : succR[u]) if (pos[s] < bp) { bp = pos[s]; best = s; }
  fs[u] = best;
}
static inline void recLp(int v) {
  int best = N + 1, bp = -1;
  for (int u : predR[v]) if (pos[u] > bp) { bp = pos[u]; best = u; }
  lp[v] = best;
}
static inline void fixRange(int s, int e) {  // perm[s..e] changed
  for (int t = s; t <= e; t++) {
    int z = perm[t]; pos[z] = t;
    PO[t + 1] = PO[t] + O[z]; PP[t + 1] = PP[t] + Pin[z];
    sl[t] = (short)(t - lo[z]); sr[t] = (short)(hi[z] - t);
    setBit(atL, t, t == lo[z]); setBit(atR, t, t == hi[z]);
  }
}
static void fullRebuild() {
  perm[-1] = N; perm[N] = N; pos[N] = N; pos[N + 1] = -1;
  PO[0] = 0; PP[0] = 0; memset(atL, 0, sizeof atL); memset(atR, 0, sizeof atR);
  fixRange(0, N - 1);
  for (int z = 0; z < N; z++) { updG(z); recFs(z); recLp(z); }
  G1 = 0; E1 = 0;
  for (int t = 0; t + 1 < N; t++) { G1 += S1[perm[t] * NS + perm[t + 1]]; E1 += R1[perm[t] * NS + perm[t + 1]]; }
  Cst = 0;
  for (int t = 0; t < N; t++) { int z = perm[t]; Cst += (ll)Pin[z] * (L0 + PO[t]) + (ll)Pout[z] * O[z]; }
}
static void buildW() {
  aS = 1.0 / (double)(Qs + G1 > 0 ? Qs + G1 : 1);
  float a = (float)aS, c = 2e-6f;
  for (int i = 0; i < NS; i++) for (int j = 0; j < NS; j++) Wf[i * NS + j] = a * S1[i * NS + j] - c * R1[i * NS + j];
  for (int z = 0; z < N; z++) updG(z);
}
static inline double Fexact(ll g, ll e, ll c) { return log((double)(Qs + g) > 0 ? (double)(Qs + g) : 1.0) - (double)c * invB - 2e-6 * (double)e; }
static double scoreOf(const int* pm) {  // exact points (for logging)
  ll g = 0, e = 0, c = 0, T = L0;
  for (int t = 0; t < N; t++) { int z = pm[t]; c += (ll)Pin[z] * T + (ll)Pout[z] * O[z]; T += O[z]; if (t + 1 < N) { g += S1[z * NS + pm[t + 1]]; e += R1[z * NS + pm[t + 1]]; } }
  double U = Qs / 1000.0 + 100.0 * (N - 1);
  double qf = U == 0 ? 1.0 : ((Qs + g) / 1000.0) / U;
  return 100.0 * qf * exp(-(double)c / (double)Bud) * exp(-0.002 * e / 1000.0);
}

// ---------------- RNG ----------------
static ull rs = 0x9E3779B97F4A7C15ULL;
static inline ull rnd() { rs ^= rs << 7; rs ^= rs >> 9; return rs; }
static inline int rndN(int n) { return (int)(((rnd() & 0xFFFFFFFFULL) * (ull)n) >> 32); }
static float expTab[4096];

// ---------------- stats ----------------
enum { MV_IN, MV_IP, MV_SN, MV_SP, MV_BN, MV_BP, MV_X, MV_IB, MV_IH, NMV };
static const char* mvName[NMV] = {"insNear", "insPart", "swpNear", "swpPart", "blkNear", "blkPart", "blkXchg", "insBestK", "insMH"};
static ll stProp[NMV], stFeas[NMV], stAcc[NMV], stLegal[NMV]; static int curMv;

// exact acceptance check + bookkeeping helpers
static double Fcur;
static double bestF = -1e300; static int bestPerm[MX + 2]; static bool trackBest = false;
static inline void noteBest() { if (trackBest && Fcur > bestF && Cst <= Bud) { bestF = Fcur; memcpy(bestPerm, perm, sizeof(int) * N); } }

// edge list sums for exact delta
static inline void edgeSum(const int* ea, const int* eb, int n, ll& g, ll& e) {
  for (int k = 0; k < n; k++) { int id = ea[k] * NS + eb[k]; g += S1[id]; e += R1[id]; }
}

static bool EXACTCHK = true;

// try exact acceptance; returns true if accepted (state counters updated)
static inline bool exactAccept(const int* ra, const int* rb, int nr, const int* aa, const int* ab, int na, ll dC, float thr) {
  ll dg = 0, de = 0, rg = 0, re = 0;
  edgeSum(aa, ab, na, dg, de); edgeSum(ra, rb, nr, rg, re);
  dg -= rg; de -= re;
  double Fn = Fexact(G1 + dg, E1 + de, Cst + dC);
  if (EXACTCHK && Fn - Fcur < thr) return false;
  G1 += dg; E1 += de; Cst += dC; Fcur = Fn;
  return true;
}


// ---------------- debug: full consistency check ----------------
static ll nChk = 0;
static void checkAll(const char* where) {
  nChk++;
  vector<char> seen(N, 0);
  for (int t = 0; t < N; t++) { int z = perm[t]; if (z < 0 || z >= N || seen[z] || pos[z] != t) { fprintf(stderr, "CHK %s: perm/pos broken at %d\n", where, t); exit(1); } seen[z] = 1; }
  if (perm[-1] != N || perm[N] != N) { fprintf(stderr, "CHK %s: sentinel\n", where); exit(1); }
  ll g = 0, e = 0, c = 0;
  for (int t = 0; t < N; t++) {
    int z = perm[t];
    if (PO[t + 1] != PO[t] + O[z] || PP[t + 1] != PP[t] + Pin[z]) { fprintf(stderr, "CHK %s: prefix at %d\n", where, t); exit(1); }
    if (t < lo[z] || t > hi[z]) { fprintf(stderr, "CHK %s: window violated agent %d pos %d [%d,%d]\n", where, z, t, lo[z], hi[z]); exit(1); }
    if (sl[t] != t - lo[z] || sr[t] != hi[z] - t) { fprintf(stderr, "CHK %s: slack at %d\n", where, t); exit(1); }
    if (((atL[t >> 6] >> (t & 63)) & 1) != (t == lo[z]) || ((atR[t >> 6] >> (t & 63)) & 1) != (t == hi[z])) { fprintf(stderr, "CHK %s: bits at %d\n", where, t); exit(1); }
    c += (ll)Pin[z] * (L0 + PO[t]) + (ll)Pout[z] * O[z];
    if (t + 1 < N) { g += S1[z * NS + perm[t + 1]]; e += R1[z * NS + perm[t + 1]]; }
    int a = perm[t - 1], b = perm[t + 1];
    float gg = Wm(a, z) + Wm(z, b) - Wm(a, b);
    if (fabs(gg - gR[z]) > 1e-7) { fprintf(stderr, "CHK %s: gR agent %d %g vs %g\n", where, z, gR[z], gg); exit(1); }
    for (int s : succR[z]) if (pos[s] <= t) { fprintf(stderr, "CHK %s: precedence %d->%d\n", where, z, s); exit(1); }
    int bf = N, bp = N; for (int s : succR[z]) if (pos[s] < bp) { bp = pos[s]; bf = s; }
    if (fs[z] != bf) { fprintf(stderr, "CHK %s: fs[%d]=%d want %d\n", where, z, fs[z], bf); exit(1); }
    int bl = N + 1, bq = -1; for (int u : predR[z]) if (pos[u] > bq) { bq = pos[u]; bl = u; }
    if (lp[z] != bl) { fprintf(stderr, "CHK %s: lp[%d]=%d want %d\n", where, z, lp[z], bl); exit(1); }
  }
  if (g != G1 || e != E1 || c != Cst) { fprintf(stderr, "CHK %s: totals G %lld/%lld E %lld/%lld C %lld/%lld\n", where, g, G1, e, E1, c, Cst); exit(1); }
  if (Cst > Bud) { fprintf(stderr, "CHK %s: over budget\n", where); exit(1); }
}

// ---------------- moves ----------------
// insertion: agent x to final position q.  evalIns returns the linearised delta (or -1e30 if illegal)
static const float NEG = -1e30f;
static inline float evalIns(int x, int q, ll& dCo) {
  int p = pos[x];
  if (q == p || q < lo[x] || q > hi[x]) return NEG;
  int a, b; ll dC;
  if (q > p) {
    if (pos[fs[x]] <= q) return NEG;
    if (hasWin && anyBit(atL, p + 1, q)) return NEG;
    a = perm[q]; b = perm[q + 1];
    ll dO = PO[q + 1] - PO[p + 1], dP = PP[q + 1] - PP[p + 1];
    dC = (ll)Pin[x] * dO - (ll)O[x] * dP;
  } else {
    if (pos[lp[x]] >= q) return NEG;
    if (hasWin && anyBit(atR, q, p - 1)) return NEG;
    a = perm[q - 1]; b = perm[q];
    ll dO = PO[p] - PO[q], dP = PP[p] - PP[q];
    dC = (ll)O[x] * dP - (ll)Pin[x] * dO;
  }
  if (dC > 0 && Cst + dC > Bw) return NEG;
  dCo = dC;
  return Wm(a, x) + Wm(x, b) - Wm(a, b) - gR[x] - (float)((double)dC * invB);
}
static inline bool doIns(int x, int q, ll dC, float thr) {
  int p = pos[x];
  int a, b;
  if (q > p) { a = perm[q]; b = perm[q + 1]; } else { a = perm[q - 1]; b = perm[q]; }
  int px = perm[p - 1], nx = perm[p + 1];
  int ra[3] = {px, x, a}, rb[3] = {x, nx, b}, aa[3] = {px, a, x}, ab[3] = {nx, x, b};
  if (!exactAccept(ra, rb, 3, aa, ab, 3, dC, thr)) return false;
  if (q > p) { memmove(perm + p, perm + p + 1, sizeof(int) * (q - p)); perm[q] = x; fixRange(p, q); }
  else { memmove(perm + q + 1, perm + q, sizeof(int) * (p - q)); perm[q] = x; fixRange(q, p); }
  updG(px); updG(nx); updG(a); updG(b); updG(x);
  if (q < p) {
    for (int u : predR[x]) if (pos[x] < pos[fs[u]]) fs[u] = x;
    for (int v : succR[x]) if (lp[v] == x) recLp(v);
  } else {
    for (int u : predR[x]) if (fs[u] == x) recFs(u);
    for (int v : succR[x]) if (pos[x] > pos[lp[v]]) lp[v] = x;
  }
  return true;
}
static inline bool tryIns(int x, int q, float thr) {
  ll dC = 0;
  float d = evalIns(x, q, dC);
  if (d == NEG) return false;
  stLegal[curMv]++;
  if (d < thr) return false;
  return doIns(x, q, dC, thr);
}

// swap agents x and y
static inline bool trySwap(int x, int y, float thr) {
  if (x == y || y >= N) return false;
  int p = pos[x], q = pos[y];
  if (p > q) { swap(x, y); swap(p, q); }
  if (q < lo[x] || q > hi[x] || p < lo[y] || p > hi[y]) return false;
  if (pos[fs[x]] <= q || pos[lp[y]] >= p) return false;
  ll OM = PO[q] - PO[p + 1], PM = PP[q] - PP[p + 1];
  ll dC = (ll)Pin[x] * OM - (ll)O[x] * PM + (ll)O[y] * PM - (ll)Pin[y] * OM + (ll)O[y] * Pin[x] - (ll)O[x] * Pin[y];
  if (dC > 0 && Cst + dC > Bw) return false;
  stLegal[curMv]++;
  int a = perm[p - 1], b = perm[q + 1];
  float dW; int ra[4], rb[4], aa[4], ab[4], ne;
  if (q == p + 1) {
    dW = Wm(a, y) + Wm(y, x) + Wm(x, b) - Wm(a, x) - Wm(x, y) - Wm(y, b);
    ra[0] = a; rb[0] = x; ra[1] = x; rb[1] = y; ra[2] = y; rb[2] = b;
    aa[0] = a; ab[0] = y; aa[1] = y; ab[1] = x; aa[2] = x; ab[2] = b; ne = 3;
  } else {
    int c = perm[p + 1], d = perm[q - 1];
    dW = Wm(a, y) + Wm(y, c) + Wm(d, x) + Wm(x, b) - Wm(a, x) - Wm(x, c) - Wm(d, y) - Wm(y, b);
    ra[0] = a; rb[0] = x; ra[1] = x; rb[1] = c; ra[2] = d; rb[2] = y; ra[3] = y; rb[3] = b;
    aa[0] = a; ab[0] = y; aa[1] = y; ab[1] = c; aa[2] = d; ab[2] = x; aa[3] = x; ab[3] = b; ne = 4;
  }
  float dd = dW - (float)((double)dC * invB);
  if (dd < thr) return false;
  if (!exactAccept(ra, rb, ne, aa, ab, ne, dC, thr)) return false;
  perm[p] = y; perm[q] = x;
  fixRange(p, q);
  updG(x); updG(y); updG(perm[p - 1]); updG(perm[p + 1]); updG(perm[q - 1]); updG(perm[q + 1]);
  for (int u : predR[x]) recFs(u);
  for (int u : predR[y]) recFs(u);
  for (int v : succR[x]) recLp(v);
  for (int v : succR[y]) recLp(v);
  return true;
}

// block exchange: B = [i..j], C = [j+1..k]  ->  C B
static inline bool trySeg(int i, int j, int k, float thr) {
  if (i < 0 || k > N - 1 || i > j || j >= k) return false;
  int lb = j - i + 1, lc = k - j;
  if (hasWin) {
    if (lc == 1) { if (anyBit(atR, i, j)) return false; }
    else for (int t = i; t <= j; t++) if (sr[t] < lc) return false;
    if (lb == 1) { if (anyBit(atL, j + 1, k)) return false; }
    else for (int t = j + 1; t <= k; t++) if (sl[t] < lb) return false;
  }
  if (lb <= lc) {
    for (int t = i; t <= j; t++) {
      int z = perm[t], f = pos[fs[z]];
      if (f > k) continue;
      if (f > j) return false;
      for (int s : succR[z]) if (pos[s] > j && pos[s] <= k) return false;
    }
  } else {
    for (int t = j + 1; t <= k; t++) {
      int z = perm[t], l = pos[lp[z]];
      if (l < i) continue;
      if (l <= j) return false;
      for (int u : predR[z]) if (pos[u] >= i && pos[u] <= j) return false;
    }
  }
  ll OB = PO[j + 1] - PO[i], PB = PP[j + 1] - PP[i], OC = PO[k + 1] - PO[j + 1], PC = PP[k + 1] - PP[j + 1];
  ll dC = OC * PB - OB * PC;
  if (dC > 0 && Cst + dC > Bw) return false;
  stLegal[curMv]++;
  int a = perm[i - 1], b1 = perm[i], b2 = perm[j], c1 = perm[j + 1], c2 = perm[k], d = perm[k + 1];
  float dW = Wm(a, c1) + Wm(c2, b1) + Wm(b2, d) - Wm(a, b1) - Wm(b2, c1) - Wm(c2, d);
  float dd = dW - (float)((double)dC * invB);
  if (dd < thr) return false;
  int ra[3] = {a, b2, c2}, rb[3] = {b1, c1, d}, aa[3] = {a, c2, b2}, ab[3] = {c1, b1, d};
  if (!exactAccept(ra, rb, 3, aa, ab, 3, dC, thr)) return false;
  rotate(perm + i, perm + j + 1, perm + k + 1);
  fixRange(i, k);
  updG(a); updG(b1); updG(b2); updG(c1); updG(c2); updG(d);
  if (lb <= lc) {
    // B agents now at positions i+lc .. k
    for (int t = i + lc; t <= k; t++) { int z = perm[t]; for (int u : predR[z]) recFs(u); for (int v : succR[z]) recLp(v); }
  } else {
    for (int t = i; t < i + lc; t++) { int z = perm[t]; for (int u : predR[z]) recFs(u); for (int v : succR[z]) recLp(v); }
  }
  return true;
}

// ---------------- partner lists ----------------
static int K = 8, PD = 40; static bool PLKEEP = true;
static vector<int> PLs, SLs;   // PL: y with high W[y][x] (x after y); SL: y with high W[x][y] (x before y)
static void buildPartners() {
  vector<pair<float, int>> ca, cb;
  for (int x = 0; x < N; x++) {
    ca.clear(); cb.clear();
    int p = pos[x];
    int qa = max(lo[x], pos[lp[x]] + 1), qb = min(hi[x], pos[fs[x]] - 1);
    int s = max(max(0, qa - 1), p - PD), e = min(min(N - 1, qb + 1), p + PD);
    for (int t = s; t <= e; t++) {
      if (t == p) continue;
      int y = perm[t];
      // x after y: final q = t+1 (t<p) or t (t>p); x before y: q = t (t<p) or t-1 (t>p)
      int qa1 = t < p ? t + 1 : t, qb1 = t < p ? t : t - 1;
      if ((PLKEEP || qa1 != p) && qa1 >= qa && qa1 <= qb) ca.push_back({-Wm(y, x), y});
      if ((PLKEEP || qb1 != p) && qb1 >= qa && qb1 <= qb) cb.push_back({-Wm(x, y), y});
    }
    int ka = min((int)ca.size(), K), kb = min((int)cb.size(), K);
    partial_sort(ca.begin(), ca.begin() + ka, ca.end());
    partial_sort(cb.begin(), cb.begin() + kb, cb.end());
    for (int k = 0; k < K; k++) {
      PLs[x * K + k] = ka ? ca[k % ka].second : x;
      SLs[x * K + k] = kb ? cb[k % kb].second : x;
    }
  }
}

// ---------------- diagnostics: Boltzmann mass of insertion targets ----------------
static void diagIns(double T, const char* tag) {
  // capped mass sum min(1, exp(d/T)) = expected Metropolis acceptances if each legal target were proposed once
  const int NB = 8; const int bnd[NB] = {1, 2, 3, 6, 10, 20, 40, 100000};
  double cm = 0, cmPart = 0, cmBoth = 0, cmHist[NB] = {0}, nPos = 0, nPart = 0, nImp = 0, impPart = 0, impNear = 0, rate = 0;
  double cmRank[16] = {0};
  int S = 4000;
  vector<signed char> rPL(N + 1, -1), rSL(N + 1, -1);
  for (int s = 0; s < S; s++) {
    int x = rndN(N), p = pos[x];
    for (int k = K - 1; k >= 0; k--) { rPL[PLs[x * K + k]] = (signed char)k; rSL[SLs[x * K + k]] = (signed char)k; }
    int qa = max(lo[x], pos[lp[x]] + 1), qb = min(hi[x], pos[fs[x]] - 1);
    double Z = 1; bool imp = false; bool ip = false, in = false;
    for (int q = qa; q <= qb; q++) {
      if (q == p) continue;
      int a, b; ll dC;
      if (q > p) { if (hasWin && anyBit(atL, p + 1, q)) continue; a = perm[q]; b = perm[q + 1]; dC = (ll)Pin[x] * (PO[q + 1] - PO[p + 1]) - (ll)O[x] * (PP[q + 1] - PP[p + 1]); }
      else { if (hasWin && anyBit(atR, q, p - 1)) continue; a = perm[q - 1]; b = perm[q]; dC = (ll)O[x] * (PP[p] - PP[q]) - (ll)Pin[x] * (PO[p] - PO[q]); }
      if (Cst + dC > Bud) continue;
      double d = Wm(a, x) + Wm(x, b) - Wm(a, b) - gR[x] - (double)dC * invB;
      double w = exp(min(50.0, d / T)); Z += w; nPos++;
      double c = min(1.0, w); cm += c;
      bool pa = rPL[a] >= 0, sb = rSL[b] >= 0;
      if (pa || sb) { cmPart += c; nPart++; int rk = min(pa ? rPL[a] : 99, sb ? rSL[b] : 99); if (rk < 16) cmRank[rk] += c; }
      if (pa && sb) cmBoth += c;
      int dist = abs(q - p), h = 0; while (dist > bnd[h]) h++;
      cmHist[h] += c;
      if (d > 0) { imp = true; if (pa || sb) ip = true; if (dist <= 12) in = true; }
    }
    rate += 1.0 - 1.0 / Z;
    if (imp) { nImp++; if (ip) impPart++; if (in) impNear++; }
    for (int k = 0; k < K; k++) { rPL[PLs[x * K + k]] = -1; rSL[SLs[x * K + k]] = -1; }
  }
  fprintf(stderr, "[diag %s] T=%.3g heatbathMoveRate=%.4f%% legalPos=%.1f partnerPos=%.1f capMass/agent=%.4g part=%.3f both=%.3f improvable=%.2f%% (part %.2f%%, near %.2f%%)\n", tag, T, 100 * rate / S, nPos / S, nPart / S, cm / S, cmPart / cm, cmBoth / cm, 100 * nImp / S, 100 * impPart / S, 100 * impNear / S);
  fprintf(stderr, "   dist:"); for (int h = 0; h < NB; h++) fprintf(stderr, " <=%d:%.3f", bnd[h], cmHist[h] / cm);
  fprintf(stderr, "\n   rank:"); for (int k = 0; k < K && k < 16; k++) fprintf(stderr, " %d:%.3f", k, cmRank[k] / cm); fprintf(stderr, "\n");
}

// ---------------- preprocessing / initial order ----------------
static vector<int> topo;
static double skey[MX];
static bool edfFeasible(int k0, const vector<int>& indeg0, const vector<char>& placed) {
  // can the unplaced agents fill positions k0..N-1 ?
  static vector<int> indeg; indeg = indeg0;
  priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> rel, av;  // rel by lo, av by hi
  for (int z = 0; z < N; z++) if (!placed[z] && indeg[z] == 0) rel.push({lo[z], z});
  for (int t = k0; t < N; t++) {
    while (!rel.empty() && rel.top().first <= t) { int z = rel.top().second; rel.pop(); av.push({hi[z], z}); }
    if (av.empty()) return false;
    auto [h, z] = av.top(); av.pop();
    if (h < t) return false;
    for (int v : succR[z]) if (--indeg[v] == 0) rel.push({max(lo[v], t + 1), v});
  }
  return true;
}
static bool buildInit(vector<int>& out) {
  vector<int> indeg(N, 0); vector<char> placed(N, 0);
  for (int z = 0; z < N; z++) for (int v : succR[z]) indeg[v]++;
  out.clear();
  for (int k = 0; k < N; k++) {
    vector<int> cand;
    for (int z = 0; z < N; z++) if (!placed[z] && indeg[z] == 0 && lo[z] <= k) cand.push_back(z);
    if (cand.empty()) return false;
    sort(cand.begin(), cand.end(), [&](int a, int b) { return skey[a] != skey[b] ? skey[a] < skey[b] : a < b; });
    int pick = -1;
    int tries = 0;
    for (int c : cand) {
      if (hi[c] < k) return false;
      if (tries++ >= 6) break;
      placed[c] = 1; for (int v : succR[c]) indeg[v]--;
      bool ok = edfFeasible(k + 1, indeg, placed);
      placed[c] = 0; for (int v : succR[c]) indeg[v]++;
      if (ok) { pick = c; break; }
    }
    if (pick < 0) {  // EDF choice
      int bh = INT_MAX;
      for (int c : cand) if (hi[c] < bh || (hi[c] == bh && skey[c] < skey[pick])) { bh = hi[c]; pick = c; }
    }
    placed[pick] = 1; for (int v : succR[pick]) indeg[v]--;
    out.push_back(pick);
  }
  return true;
}

// band-limited greedy: among the first L available agents in Smith order pick the best edge from the last placed agent
static bool buildInitGreedy(vector<int>& out, int L, const vector<float>& Wl) {
  vector<int> indeg(N, 0); vector<char> placed(N, 0);
  for (int z = 0; z < N; z++) for (int v : succR[z]) indeg[v]++;
  out.clear(); int last = N;
  for (int k = 0; k < N; k++) {
    vector<int> cand;
    for (int z = 0; z < N; z++) if (!placed[z] && indeg[z] == 0 && lo[z] <= k) cand.push_back(z);
    if (cand.empty()) return false;
    sort(cand.begin(), cand.end(), [&](int a, int b) { return skey[a] != skey[b] ? skey[a] < skey[b] : a < b; });
    int pick = -1;
    for (int c : cand) if (hi[c] == k) { pick = c; break; }
    if (pick < 0) {
      int m = min((int)cand.size(), L);
      vector<int> top(cand.begin(), cand.begin() + m);
      if (last < N) stable_sort(top.begin(), top.end(), [&](int a, int b) { return Wl[last * NS + a] > Wl[last * NS + b]; });
      int tries = 0;
      for (int c : top) {
        if (tries++ >= 4) break;
        placed[c] = 1; for (int v : succR[c]) indeg[v]--;
        bool ok = edfFeasible(k + 1, indeg, placed);
        placed[c] = 0; for (int v : succR[c]) indeg[v]++;
        if (ok) { pick = c; break; }
      }
    }
    if (pick < 0) {
      int bh = INT_MAX;
      for (int c : cand) if (hi[c] < bh || (hi[c] == bh && pick >= 0 && skey[c] < skey[pick])) { bh = hi[c]; pick = c; }
    }
    placed[pick] = 1; for (int v : succR[pick]) indeg[v]--;
    out.push_back(pick); last = pick;
  }
  return true;
}

// cost-only descent (used when the initial order is over budget)
static void costRepair(double tLimit) {
  // simple: repeated passes of best cost-improving insertion within legal range
  for (int pass = 0; pass < 1000 && Cst > Bud && nowT() < tLimit; pass++) {
    bool imp = false;
    for (int x = 0; x < N && Cst > Bud; x++) {
      int p = pos[x];
      int qmin = max(lo[x], pos[lp[x]] + 1), qmax = min(hi[x], pos[fs[x]] - 1);
      ll bestd = 0; int bq = -1;
      for (int q = qmin; q <= qmax; q++) {
        if (q == p) continue;
        ll dC;
        if (q > p) { if (hasWin && anyBit(atL, p + 1, q)) continue; dC = (ll)Pin[x] * (PO[q + 1] - PO[p + 1]) - (ll)O[x] * (PP[q + 1] - PP[p + 1]); }
        else { if (hasWin && anyBit(atR, q, p - 1)) continue; dC = (ll)O[x] * (PP[p] - PP[q]) - (ll)Pin[x] * (PO[p] - PO[q]); }
        if (dC < bestd) { bestd = dC; bq = q; }
      }
      if (bq >= 0) {
        int q = bq;
        if (q > p) { memmove(perm + p, perm + p + 1, sizeof(int) * (q - p)); perm[q] = x; fixRange(p, q); }
        else { memmove(perm + q + 1, perm + q, sizeof(int) * (p - q)); perm[q] = x; fixRange(q, p); }
        for (int z = 0; z < N; z++) { recFs(z); recLp(z); }
        Cst += bestd; imp = true;
      }
    }
    if (!imp) break;
  }
  fullRebuild();
}

int main() {
  // read input
  {
    size_t cap = 1 << 24; ib = (char*)malloc(cap); il = 0;
    while (true) { if (il == cap) { cap *= 2; ib = (char*)realloc(ib, cap); } size_t r = fread(ib + il, 1, cap - il, stdin); if (r == 0) break; il += r; }
  }
  TL = envd("FSA_TL", 4.75); WCAP = envd("FSA_WCAP", 8.5);
  int LOG = (int)envd("FSA_LOG", 0); int DIAG = (int)envd("FSA_DIAG", 0); int CHK = (int)envd("FSA_CHK", 0);
  N = (int)rdI(); L0 = rdI(); Bud = rdI();
  NS = N + 1;
  Qs = 0;
  for (int i = 0; i < N; i++) { Qs += rdM(); O[i] = (int)rdI(); Pin[i] = (int)rdI(); Pout[i] = (int)rdI(); }
  S1.assign(NS * NS, 0); R1.assign(NS * NS, 0); Wf.assign(NS * NS, 0.f);
  for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) S1[i * NS + j] = rdM();
  for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) R1[i * NS + j] = (short)rdM();
  for (int i = 0; i < N; i++) { S1[i * NS + i] = 0; R1[i * NS + i] = 0; }
  int M = (int)rdI();
  vector<vector<int>> succ(N), pred(N);
  for (int e = 0; e < M; e++) { int u = (int)rdI() - 1, v = (int)rdI() - 1; if (u >= 0 && v >= 0 && u < N && v < N && u != v) { succ[u].push_back(v); pred[v].push_back(u); } }
  for (int i = 0; i < N; i++) { lo[i] = (int)rdI() - 1; hi[i] = (int)rdI() - 1; lo[i] = max(lo[i], 0); hi[i] = min(hi[i], N - 1); }
  if (N == 1) { printf("1\n"); return 0; }
  // topological order
  {
    vector<int> indeg(N, 0); for (int u = 0; u < N; u++) for (int v : succ[u]) indeg[v]++;
    vector<int> st; for (int z = 0; z < N; z++) if (!indeg[z]) st.push_back(z);
    while (!st.empty()) { int z = st.back(); st.pop_back(); topo.push_back(z); for (int v : succ[z]) if (--indeg[v] == 0) st.push_back(v); }
  }
  // transitive closure + reduction
  for (int t = N - 1; t >= 0; t--) {
    int u = topo[t]; memset(desc_[u], 0, sizeof desc_[u]);
    for (int v : succ[u]) { desc_[u][v >> 6] |= 1ULL << (v & 63); for (int w = 0; w < 8; w++) desc_[u][w] |= desc_[v][w]; }
  }
  for (int u = 0; u < N; u++) {
    ull reach[8] = {0};
    for (int v : succ[u]) for (int w = 0; w < 8; w++) reach[w] |= desc_[v][w];
    sort(succ[u].begin(), succ[u].end()); succ[u].erase(unique(succ[u].begin(), succ[u].end()), succ[u].end());
    for (int v : succ[u]) if (!((reach[v >> 6] >> (v & 63)) & 1)) { succR[u].push_back(v); predR[v].push_back(u); }
  }
  // window tightening
  {
    vector<int> nanc(N, 0);
    for (int u = 0; u < N; u++) for (int v = 0; v < N; v++) if ((desc_[u][v >> 6] >> (v & 63)) & 1) nanc[v]++;
    for (int u = 0; u < N; u++) { int nd = 0; for (int w = 0; w < 8; w++) nd += __builtin_popcountll(desc_[u][w]); hi[u] = min(hi[u], N - 1 - nd); lo[u] = max(lo[u], nanc[u]); }
    for (int it = 0; it < 2; it++) {
      for (int u : topo) for (int v : succR[u]) lo[v] = max(lo[v], lo[u] + 1);
      for (int t = N - 1; t >= 0; t--) { int u = topo[t]; for (int v : succR[u]) hi[u] = min(hi[u], hi[v] - 1); }
    }
    hasWin = false;
    for (int z = 0; z < N; z++) if (lo[z] > 0 || hi[z] < N - 1) hasWin = true;
  }
  if (getenv("FSA_CHECKPERM")) {
    FILE* f = fopen(getenv("FSA_CHECKPERM"), "r"); int bad = 0;
    for (int t = 0; t < N; t++) { int z; if (fscanf(f, "%d", &z) != 1) break; z--; if (t < lo[z] || t > hi[z]) { bad++; if (bad < 10) fprintf(stderr, "agent %d at %d outside tightened [%d,%d]\n", z, t, lo[z], hi[z]); } }
    fprintf(stderr, "checkperm: %d window violations\n", bad); return 0;
  }
  for (int z = 0; z < N; z++) skey[z] = Pin[z] > 0 ? (double)O[z] / Pin[z] : 1e18;
  invB = 1.0 / (double)Bud; Bw = Bud;
  // initial order
  vector<int> init;
  if (!buildInit(init)) {  // fallback: plain topological by lo (should not happen)
    init = topo;
  }
  {
    int GL = (int)envd("FSA_GREEDY", 0);
    if (GL > 1) {
      // linearised edge values at a typical final G (0.9 of the per-row maxima) for the greedy choice
      double ub = 0; for (int i = 0; i < N; i++) { int mx = 0; for (int j = 0; j < N; j++) mx = max(mx, S1[i * NS + j]); ub += mx; }
      double a = 1.0 / max(1.0, (double)Qs + 0.9 * ub);
      vector<float> Wl((size_t)NS * NS, 0.f);
      for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) Wl[i * NS + j] = (float)(a * S1[i * NS + j] - 2e-6 * R1[i * NS + j]);
      vector<int> g;
      if (buildInitGreedy(g, GL, Wl)) {
        // keep the greedy order if it is within budget and better than the Smith/EDF order
        for (int t = 0; t < N; t++) perm[t] = init[t];
        fullRebuild(); double f0 = Cst <= Bud ? Fexact(G1, E1, Cst) : -1e300;
        for (int t = 0; t < N; t++) perm[t] = g[t];
        fullRebuild(); double f1 = Cst <= Bud ? Fexact(G1, E1, Cst) : -1e300;
        if (f1 > f0) init = g;
        if (LOG) fprintf(stderr, "greedy L=%d: F smith %.5f greedy %.5f -> %s\n", GL, f0, f1, f1 > f0 ? "greedy" : "smith");
      }
    }
  }
  if (getenv("FSA_INIT")) { FILE* f = fopen(getenv("FSA_INIT"), "r"); for (int t = 0; t < N; t++) { int z; if (fscanf(f, "%d", &z) == 1) init[t] = z - 1; } fclose(f); }
  for (int t = 0; t < N; t++) perm[t] = init[t];
  fullRebuild();
  if (Cst > Bud) costRepair(TL * 0.5);
  buildW();
  Fcur = Fexact(G1, E1, Cst);
  double t0 = nowT();
  if (LOG) fprintf(stderr, "init t=%.3f cost/B=%.4f G=%.1f E=%.2f pts=%.4f hasWin=%d\n", t0, (double)Cst / Bud, G1 / 1000.0, E1 / 1000.0, scoreOf(perm), (int)hasWin);
  bool feasible0 = Cst <= Bud;

  // ---------------- annealing ----------------
  for (int i = 0; i < 4096; i++) expTab[i] = (float)(-log((i + 0.5) / 4096.0));
  rs ^= (ull)(envd("FSA_SEED", 1)) * 0x9E3779B97F4A7C15ULL; if (!rs) rs = 1;
  for (int i = 0; i < 10; i++) rnd();
  K = (int)envd("FSA_K", 8); PD = (int)envd("FSA_PD", 40); PLKEEP = envd("FSA_PLKEEP", 1) != 0;
  PLs.assign(N * K, 0); SLs.assign(N * K, 0);
  buildPartners();
  // temperature scale: mean absolute deviation of S/(Q+G) and 0.002 R, with the denominator floored at half the G upper bound
  double sig;
  {
    double sS = 0, sR = 0, qS = 0, qR = 0; ll cnt = 0;
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) if (i != j) { sS += S1[i * NS + j]; sR += R1[i * NS + j]; cnt++; }
    double mS = sS / max(1LL, cnt), mR = sR / max(1LL, cnt), aS_ = 0, aR_ = 0;
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) if (i != j) { double u = S1[i * NS + j] - mS, v = R1[i * NS + j] - mR; aS_ += fabs(u); aR_ += fabs(v); qS += u * u; qR += v * v; }
    aS_ /= max(1LL, cnt); aR_ /= max(1LL, cnt); qS = 0.75 * sqrt(qS / max(1LL, cnt)); qR = 0.75 * sqrt(qR / max(1LL, cnt));
    aS_ = max(aS_, qS); aR_ = max(aR_, qR);
    double ub = 0; for (int i = 0; i < N; i++) { int mx = 0; for (int j = 0; j < N; j++) mx = max(mx, S1[i * NS + j]); ub += mx; }
    double den = max((double)(Qs + G1), 0.5 * ((double)Qs + ub));
    sig = aS_ / max(den, 1.0) + 2e-6 * aR_;
    if (sig < 1e-9) sig = 1e-9;
  }
  double T0 = envd("FSA_T0", 0.32) * sig, T1 = envd("FSA_T1", 0.04) * sig;
  if (getenv("FSA_TABS")) T0 = T1 = atof(getenv("FSA_TABS"));
  double sumF = 0; ll nF = 0; const bool AVG = getenv("FSA_AVG") != nullptr;
  int D1 = (int)envd("FSA_D1", 30), D2 = (int)envd("FSA_D2", 6), D3 = (int)envd("FSA_D3", 16), LB = (int)envd("FSA_LB", 16), LX = (int)envd("FSA_LX", 16);
  // move mix (weights out of 256)
  double wt[NMV] = {envd("FSA_PIN", 30), envd("FSA_PIP", 30), envd("FSA_PSN", 8), envd("FSA_PSP", 12), envd("FSA_PBN", 8), envd("FSA_PBP", 8), envd("FSA_PX", 4), envd("FSA_PIB", 0), envd("FSA_PIH", 0)};
  double aNear = envd("FSA_ANEAR", 0.3);
  int TOURK = (int)envd("FSA_TOURK", 2), TOURP = (int)envd("FSA_TOURP", 16);
  int KB = (int)envd("FSA_KB", 4); int IBF = (int)envd("FSA_IBF", 0); double IBC = envd("FSA_IBC", 14);
  unsigned char mvTab[256], mvTab2[256];
  auto mkTab = [&](const double* w, unsigned char* tab) {
    double tot = 0; for (int k = 0; k < NMV; k++) tot += w[k];
    double acc = 0; int c = 0;
    for (int k = 0; k < NMV; k++) { acc += w[k] / tot * 256.0; while (c < 256 && c < (int)(acc + 0.5)) tab[c++] = (unsigned char)k; }
    while (c < 256) tab[c++] = NMV - 1;
  };
  mkTab(wt, mvTab);
  // late-phase mix (after FSA_SWITCH): MH insertion + symmetric moves only
  double SWITCH = envd("FSA_SWITCH", 0.5);
  double wt2[NMV] = {0, 0, envd("FSA_PSN2", 10), 0, envd("FSA_PBN2", 10), 0, envd("FSA_PX2", 5), 0, envd("FSA_PIH2", 75)};
  mkTab(wt2, mvTab2);
  bool switched = false;
  const double tEnd = TL - envd("FSA_MARGIN", 0.04);
  double T = T0, frac = 0;
  double WALLK = envd("FSA_WALL", 0), WALLEND = envd("FSA_WALLEND", 0.1);
  int SCHED = (int)envd("FSA_SCHED", 0); double QF = envd("FSA_QF", 0.05), QM = envd("FSA_QM", 0.1); bool quenched = false;
  ll it = 0;
  const int NPH = 20; int phase = 0;
  ll phProp[NPH + 1] = {0}, phAcc[NPH + 1] = {0}; double phF[NPH + 1], phBest[NPH + 1], phT[NPH + 1];
  ll accTot = 0;
  double tStart = nowT();
  double lastPartner = tStart, partnerEvery = envd("FSA_PREF", 0.05) * (tEnd - tStart);
  double bestOn = envd("FSA_BESTON", 0.5);
  if (!feasible0) { bestOn = 2; }
  memcpy(bestPerm, perm, sizeof(int) * N); bestF = feasible0 ? Fcur : -1e300;
  ll lastG = G1;
  for (;;) {
    if ((it & 4095) == 0) {
      double t = nowT();
      if (t >= tEnd) break;
      frac = (t - tStart) / (tEnd - tStart);
      if (SCHED == 0) T = T0 * pow(T1 / T0, frac);
      else {
        double qs = 1.0 - QF;
        if (frac < qs) T = T0 * pow(T1 / T0, frac / qs);
        else {
          if (!quenched) {
            quenched = true;
            if (bestF > Fcur && bestF > -1e299) { memcpy(perm, bestPerm, sizeof(int) * N); fullRebuild(); buildW(); lastG = G1; Fcur = Fexact(G1, E1, Cst); buildPartners(); }
          }
          T = T1 * pow(QM, (frac - qs) / QF);
        }
      }
      if (WALLK > 0) { double ex = min(0.05, WALLK * T); if (frac > 1.0 - WALLEND) ex = 0; Bw = Bud + (ll)(ex * (double)Bud); }
      if (!trackBest && frac >= bestOn) { trackBest = true; noteBest(); }
      if (!switched && frac >= SWITCH) { switched = true; memcpy(mvTab, mvTab2, 256); }
      if (DIAG) { static int dn = 0; if (dn < 4 && frac >= 0.2 + 0.25 * dn) { char tg[16]; snprintf(tg, 16, "f%.2f", frac); diagIns(T, tg); dn++; } }
      int ph = min(NPH - 1, (int)(frac * NPH));
      while (phase < ph) { phF[phase] = Fcur; phBest[phase] = bestF; phT[phase] = T; phase++; }
      if (fabs((double)(G1 - lastG)) > 0.002 * (double)(Qs + lastG)) { buildW(); lastG = G1; }
      if (t - lastPartner > partnerEvery) { buildPartners(); lastPartner = t; }
    }
    it++;
    phProp[phase]++;
    ull r = rnd();
    float thr = -(float)T * expTab[r & 4095];
    int mv = mvTab[(r >> 12) & 255];
    int x = (int)((((r >> 20) & 0xFFFF) * (ull)N) >> 16);
    if (TOURK > 1 && (int)((r >> 60) & 15) < TOURP) { for (int t = 1; t < TOURK; t++) { int y = rndN(N); if (gR[y] < gR[x]) x = y; } }
    unsigned r2 = (unsigned)(r >> 36);
    stProp[mv]++; curMv = mv;
    bool ok = false;
    int p = pos[x];
    switch (mv) {
      case MV_IN: {
        int qa = max(max(lo[x], pos[lp[x]] + 1), p - D1), qb = min(min(hi[x], pos[fs[x]] - 1), p + D1);
        if (qb <= qa) break;
        int q = qa + (int)(((ull)(r2 & 0xFFFF) * (ull)(qb - qa)) >> 16);
        if (q >= p) q++;
        stFeas[mv]++;
        ok = tryIns(x, q, thr);
        break;
      }
      case MV_IP: {
        int k = (r2 >> 1) % K;
        int q;
        if (r2 & 1) { int y = PLs[x * K + k]; int py = pos[y]; q = py < p ? py + 1 : py; }   // x after y
        else { int y = SLs[x * K + k]; int py = pos[y]; q = py > p ? py - 1 : py; }         // x before y
        if (q == p) break;
        stFeas[mv]++;
        ok = tryIns(x, q, thr);
        break;
      }
      case MV_SN: {
        int d = 1 + (int)((r2 >> 1) % (unsigned)D2);
        int q = (r2 & 1) ? p + d : p - d;
        if (q < 0 || q >= N) break;
        stFeas[mv]++;
        ok = trySwap(x, perm[q], thr);
        break;
      }
      case MV_SP: {
        int k = (r2 >> 1) % K, z;
        if (r2 & 1) { int y = PLs[x * K + k]; z = perm[pos[y] + 1]; }
        else { int y = SLs[x * K + k]; z = perm[pos[y] - 1]; }
        if (z >= N || z == x) break;
        stFeas[mv]++;
        ok = trySwap(x, z, thr);
        break;
      }
      case MV_BN: {  // block [p..p+L-1] moved by offset d
        int L = 2 + (int)((r2 >> 1) % (unsigned)(LB - 1));
        int d = 1 + (int)((r2 >> 8) % (unsigned)D3);
        int e = p + L - 1; if (e >= N) break;
        stFeas[mv]++;
        if (r2 & 1) ok = trySeg(p, e, e + d, thr);
        else ok = trySeg(p - d, p - 1, e, thr);
        break;
      }
      case MV_BP: {  // block starting at x placed after a partner of x, or block ending at x placed before a partner
        int L = 2 + (int)((r2 >> 1) % (unsigned)(LB - 1));
        int k = (r2 >> 8) % K;
        if (r2 & 1) {
          int s = p, e = p + L - 1; if (e >= N) break;
          int y = PLs[x * K + k], py = pos[y];
          stFeas[mv]++;
          if (py < s - 1) ok = trySeg(py + 1, s - 1, e, thr);
          else if (py > e) ok = trySeg(s, e, py, thr);
        } else {
          int e = p, s = p - L + 1; if (s < 0) break;
          int y = SLs[x * K + k], py = pos[y];
          stFeas[mv]++;
          if (py < s) ok = trySeg(py, s - 1, e, thr);
          else if (py > e + 1) ok = trySeg(s, e, py - 1, thr);
        }
        break;
      }
      case MV_IB: {  // best of KB targeted insertion candidates, then Metropolis on the best
        int qa = max(max(lo[x], pos[lp[x]] + 1), p - D1), qb = min(min(hi[x], pos[fs[x]] - 1), p + D1);
        float bd = NEG; int bq = -1; ll bdC = 0;
        unsigned rr = r2;
        for (int c = 0; c < KB; c++) {
          if (c && !(c & 3)) rr = (unsigned)rnd();
          unsigned u = rr & 255; rr >>= 8;
          int q;
          if (u & 1) {
            int k = (u >> 2) % K;
            if (u & 2) { int y = PLs[x * K + k]; int py = pos[y]; q = py < p ? py + 1 : py; }
            else { int y = SLs[x * K + k]; int py = pos[y]; q = py > p ? py - 1 : py; }
          } else {
            if (qb <= qa) continue;
            q = qa + (int)(((u >> 1) * (unsigned)(qb - qa)) >> 7); if (q >= p) q++;
          }
          ll dC = 0; float d = evalIns(x, q, dC);
          if (d > bd) { bd = d; bq = q; bdC = dC; }
        }
        stFeas[mv]++;
        if (bq < 0) break;
        stLegal[mv]++;
        if (IBF) { float th = -(float)(IBC * T); if (bd < th) break; ok = doIns(x, bq, bdC, th); }
        else { if (bd < thr) break; ok = doIns(x, bq, bdC, thr); }
        break;
      }
      case MV_IH: {  // Metropolis-Hastings insertion: mixture of near (uniform in +-D1 legal window) and partner targets
        int qa = max(lo[x], pos[lp[x]] + 1), qb = min(hi[x], pos[fs[x]] - 1);
        int na = max(qa, p - D1), nb = min(qb, p + D1), nN = nb - na;
        int q;
        float uu = (float)(r2 & 0xFFFF) * (1.0f / 65536.0f);
        unsigned r3 = r2 >> 16;
        if (uu < aNear) {
          if (nN <= 0) break;
          q = na + (int)(((ull)(r3 & 0xFFFF) * (ull)nN) >> 16); if (q >= p) q++;
        } else {
          int k = (r3 >> 1) % K;
          if (r3 & 1) { int y = PLs[x * K + k]; int py = pos[y]; q = py < p ? py + 1 : py; }
          else { int y = SLs[x * K + k]; int py = pos[y]; q = py > p ? py - 1 : py; }
          if (q == p) break;
        }
        stFeas[mv]++;
        ll dC = 0; float d = evalIns(x, q, dC);
        if (d == NEG) break;
        stLegal[mv]++;
        int A, Bn; if (q > p) { A = perm[q]; Bn = perm[q + 1]; } else { A = perm[q - 1]; Bn = perm[q]; }
        int px = perm[p - 1], nx = perm[p + 1];
        const int* pl = &PLs[x * K]; const int* sl2 = &SLs[x * K];
        int cf = 0, cr = 0;
        for (int k = 0; k < K; k++) { cf += (pl[k] == A) + (sl2[k] == Bn); cr += (pl[k] == px) + (sl2[k] == nx); }
        int na2 = max(qa, q - D1), nb2 = min(qb, q + D1), nN2 = nb2 - na2;
        float fwd = aNear * ((q >= na && q <= nb && nN > 0) ? 1.0f / nN : 0.0f) + (1.0f - aNear) * cf * (0.5f / K);
        float rev = aNear * ((p >= na2 && p <= nb2 && nN2 > 0) ? 1.0f / nN2 : 0.0f) + (1.0f - aNear) * cr * (0.5f / K);
        if (rev <= 0) break;
        float th = thr - (float)T * logf(rev / fwd);
        if (d < th) break;
        ok = doIns(x, q, dC, th);
        break;
      }
      case MV_X: {  // exchange two adjacent blocks of random lengths
        int lb = 1 + (int)((r2 >> 1) % (unsigned)LX), lc = 1 + (int)((r2 >> 8) % (unsigned)LX);
        if (p + lb + lc - 1 >= N) break;
        stFeas[mv]++;
        ok = trySeg(p, p + lb - 1, p + lb + lc - 1, thr);
        break;
      }
    }
    if (AVG) { sumF += Fcur; nF++; }
    if (ok) { stAcc[mv]++; accTot++; phAcc[phase]++; if (trackBest) noteBest(); if (CHK) checkAll(mvName[mv]); }
  }
  while (phase < NPH) { phF[phase] = Fcur; phBest[phase] = bestF; phT[phase] = T; phase++; }
  // final: compare current with best
  if (Cst <= Bud && (Fcur > bestF || bestF < -1e299)) { bestF = Fcur; memcpy(bestPerm, perm, sizeof(int) * N); }
  if (bestF < -1e299) memcpy(bestPerm, perm, sizeof(int) * N);
  // output
  {
    string s; s.reserve(N * 4);
    for (int t = 0; t < N; t++) { s += to_string(bestPerm[t] + 1); s += (t + 1 < N ? ' ' : '\n'); }
    fwrite(s.data(), 1, s.size(), stdout);
  }
  if (AVG) fprintf(stderr, "avgF %.9f over %lld samples\n", sumF / max(1LL, nF) - log(1000.0), nF);
  if (CHK) { checkAll("final"); fprintf(stderr, "checks passed: %lld\n", nChk); }
  if (LOG) {
    double tt = nowT();
    fprintf(stderr, "N=%d props=%lld (%.1fM/s) acc=%lld (%.3f%%) time=%.3f pts=%.5f (best %.5f) T0=%.3g T1=%.3g sig=%.3g\n", N, it, it / max(1e-9, (tEnd - tStart)) / 1e6, accTot, 100.0 * accTot / max(1LL, it), tt,
            scoreOf(perm), scoreOf(bestPerm), T0, T1, sig);
    for (int k = 0; k < NMV; k++) fprintf(stderr, "  %-8s prop=%11lld gen=%6.2f%% legal=%6.2f%% acc=%7.4f%% acc/legal=%7.4f%%\n", mvName[k], stProp[k], 100.0 * stFeas[k] / max(1LL, stProp[k]), 100.0 * stLegal[k] / max(1LL, stProp[k]), 100.0 * stAcc[k] / max(1LL, stProp[k]), 100.0 * stAcc[k] / max(1LL, stLegal[k]));
    if (LOG > 1) {
      double U = Qs / 1000.0 + 100.0 * (N - 1); ll cum = 0;
      auto pts = [&](double F) { return F < -1e299 ? 0.0 : 100.0 * exp(F - log(1000.0)) / (U > 0 ? U : 1.0); };
      for (int ph = 0; ph < NPH; ph++) { cum += phProp[ph]; fprintf(stderr, "  ph%02d T/base=%.3f props=%lld cumM=%.1f acc=%.3f%% pts=%.4f best=%.4f\n", ph, phT[ph] / sig, phProp[ph], cum / 1e6, 100.0 * phAcc[ph] / max(1LL, phProp[ph]), pts(phF[ph]), pts(phBest[ph])); }
    }
  }
  return 0;
}
