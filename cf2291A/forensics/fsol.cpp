// CF 2291A - Multi-Agent Collaboration Routing: simulated annealing over permutations.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static const int MAXN = 502, ST = 512;

static int n; static ll L0, B;
static ll Ov[MAXN], PIv[MAXN], POUTv[MAXN];
static double Qsum;
struct SR { float s, r; };
static SR W[MAXN * ST], WT[MAXN * ST];
static int cq[4 * MAXN]; static char cOri[4 * MAXN]; static double cF[4 * MAXN], cG[4 * MAXN], cE[4 * MAXN]; static ll cC[4 * MAXN];
static int lo[MAXN], hi[MAXN];
static vector<int> succ[MAXN], pred[MAXN];
static bitset<MAXN> reach[MAXN], anc[MAXN];

// state
static int p[MAXN + 2], pos[MAXN];
static int sl[MAXN + 2], sr[MAXN + 2];
static ll PO[MAXN + 3], PP[MAXN + 3];
static float eS[MAXN + 2], eR[MAXN + 2];
static double curG, curE; static ll curC;

static ull rs = 0x9E3779B97F4A7C15ULL;
static inline ull rnd() { rs ^= rs << 7; rs ^= rs >> 9; return rs; }
static inline unsigned rnk(unsigned m) { return (unsigned)(((rnd() & 0xffffffffULL) * m) >> 32); }
static float logtab[65536];
static float exptab[2048];
static float V[MAXN * ST], VT[MAXN * ST], eV[MAXN + 2];
static double POd[MAXN + 3], PPd[MAXN + 3];

static double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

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


// ===================== forensics instrumentation (never touches the RNG) =====================
#include <x86intrin.h>
namespace fx {
enum { NCLS = 12, NBK = 256, ND = 9 };
static const char *clsName[NCLS] = {"hop1", "ins1", "ins2", "ins3", "rev2", "rev3", "hbswap", "nbblock", "rndblock", "cyc3", "swap", "rev"};
struct St { long long prop, acc, up, dn, nbest; double sUp, sDn, sBest, sDist; long long dh[ND]; unsigned long long cyc; };
static St st[NBK][NCLS];
static long long posAcc[NBK][10]; static double posUp[NBK][10], posBest[NBK][10], posNet[NBK][10];
static int K = 50, kb = 0; static bool on = false, timing = false;
static int pc = -1, pl = 0, pd = 0, pp = 0; static double pF = 0;
static double eSum[NBK], eSq[NBK], eMin[NBK], eMax[NBK], tSum[NBK], bestAt[NBK], gSum[NBK], rSum[NBK], cSum[NBK], elAt[NBK];
static long long eCnt[NBK], itAt[NBK], accAt[NBK];
static FILE *snapF = nullptr; static const char *statPath = nullptr;
static int lastCls = -1; static unsigned long long lastT = 0;
static std::vector<std::pair<double, double>> knots;
static inline double warp(double el) {
    if (knots.empty()) return el;
    double x0 = 0, y0 = 0;
    for (auto &k : knots) { if (el <= k.first) return y0 + (k.second - y0) * (k.first > x0 ? (el - x0) / (k.first - x0) : 1.0); x0 = k.first; y0 = k.second; }
    return y0 + (1.0 - y0) * (1.0 > x0 ? (el - x0) / (1.0 - x0) : 1.0);
}
static inline int dbk(int d) { int b = 0; while (b < ND - 1 && d > (1 << b)) b++; return b; } // 0:<=1 1:2 2:3-4 3:5-8 4:9-16 5:17-32 6:33-64 7:65-128 8:>128
static int nn = 1;
static inline void flush(double Fnow) {
    double d = Fnow - pF; St &s = st[kb][pc]; s.acc++; s.sDist += pd; s.dh[dbk(pd)]++;
    int dec = (int)((long long)(pp - 1) * 10 / nn); if (dec < 0) dec = 0; if (dec > 9) dec = 9;
    posAcc[kb][dec]++; posNet[kb][dec] += d;
    if (d > 0) { s.up++; s.sUp += d; posUp[kb][dec] += d; } else if (d < 0) { s.dn++; s.sDn += d; }
    pc = -1;
}
static inline void rec(int cls, int len, int dist, int posn, double Fnow) { if (pc >= 0) flush(Fnow); pc = cls; pl = len; pd = dist; pp = posn; pF = Fnow; }
static inline void best(double gain) { if (pc >= 0) { st[kb][pc].nbest++; st[kb][pc].sBest += gain; int dec = (int)((long long)(pp - 1) * 10 / nn); if (dec < 0) dec = 0; if (dec > 9) dec = 9; posBest[kb][dec] += gain; } }
static void snapshot(int k, double el, double T, long long iters, long long acc, double F, double bestF, double G, double E, long long C, const int *p, const int *bp, int n) {
    if (!snapF) return;
    fprintf(snapF, "S %d %.6f %.6e %lld %lld %.9f %.9f %.4f %.5f %lld\n", k, el, T, iters, acc, F, bestF, G, E, C);
    for (int x = 1; x <= n; x++) fprintf(snapF, "%d%c", p[x], x == n ? '\n' : ' ');
    for (int x = 1; x <= n; x++) fprintf(snapF, "%d%c", bp[x], x == n ? '\n' : ' ');
}
static inline void tick(double el, double T, long long iters, long long acc, double F, double bestF, double G, double E, long long C, const int *p, const int *bp, int n) {
    if (pc >= 0) flush(F);
    int nk = (int)(el * K); if (nk >= K) nk = K - 1; if (nk < 0) nk = 0;
    if (nk != kb) { snapshot(kb, el, T, iters, acc, F, bestF, G, E, C, p, bp, n); itAt[kb] = iters; accAt[kb] = acc; bestAt[kb] = bestF; elAt[kb] = el; kb = nk; }
    if (eCnt[kb] == 0) { eMin[kb] = eMax[kb] = F; }
    eCnt[kb]++; eSum[kb] += F; eSq[kb] += F * F; if (F < eMin[kb]) eMin[kb] = F; if (F > eMax[kb]) eMax[kb] = F;
    tSum[kb] += T; gSum[kb] += G; rSum[kb] += E; cSum[kb] += (double)C;
}
static void finish(double base, double T0, double T1, long long iters, long long acc, double F, double bestF, double G, double E, long long C, const int *p, const int *bp, int n, double secs) {
    if (pc >= 0) flush(F);
    snapshot(kb, 1.0, T1, iters, acc, F, bestF, G, E, C, p, bp, n); itAt[kb] = iters; accAt[kb] = acc; bestAt[kb] = bestF; elAt[kb] = 1.0;
    if (snapF) fclose(snapF);
    if (!statPath) return;
    FILE *f = fopen(statPath, "w"); if (!f) return;
    fprintf(f, "H n %d K %d base %.9e T0 %.9e T1 %.9e iters %lld acc %lld bestF %.9f secs %.4f\n", n, K, base, T0, T1, iters, acc, bestF, secs);
    for (int k = 0; k < K; k++) { if (!eCnt[k]) continue; double m = eSum[k] / eCnt[k], v = eSq[k] / eCnt[k] - m * m;
        fprintf(f, "E %d T %.6e Fmean %.9f Fsd %.6e Fmin %.9f Fmax %.9f best %.9f G %.3f R %.4f CB %.9f iters %lld acc %lld\n", k, tSum[k] / eCnt[k], m, sqrt(v > 0 ? v : 0), eMin[k], eMax[k], bestAt[k], gSum[k] / eCnt[k], rSum[k] / eCnt[k], cSum[k] / eCnt[k] / (double)B, itAt[k], accAt[k]); }
    for (int k = 0; k < K; k++) for (int c = 0; c < NCLS; c++) { St &s = st[k][c]; if (!s.prop && !s.acc) continue;
        fprintf(f, "M %d %s prop %lld acc %lld up %lld dn %lld sUp %.6e sDn %.6e nbest %lld sBest %.6e sDist %.1f cyc %llu dh", k, clsName[c], s.prop, s.acc, s.up, s.dn, s.sUp, s.sDn, s.nbest, s.sBest, s.sDist, s.cyc);
        for (int d = 0; d < ND; d++) fprintf(f, " %lld", s.dh[d]); fprintf(f, "\n"); }
    for (int k = 0; k < K; k++) { fprintf(f, "P %d acc", k); for (int d = 0; d < 10; d++) fprintf(f, " %lld", posAcc[k][d]); fprintf(f, " up"); for (int d = 0; d < 10; d++) fprintf(f, " %.4e", posUp[k][d]);
        fprintf(f, " net"); for (int d = 0; d < 10; d++) fprintf(f, " %.4e", posNet[k][d]); fprintf(f, " best"); for (int d = 0; d < 10; d++) fprintf(f, " %.4e", posBest[k][d]); fprintf(f, "\n"); }
    fclose(f);
}
}
#define FXPROP(c) do { if (fx::on) { fx::st[fx::kb][c].prop++; fx::lastCls = (c); } } while (0)
#define FXREC(c, len, dist, posn) do { if (fx::on && !phase0) fx::rec((c), (len), (dist), (posn), scoreOf(curG, curE, curC)); } while (0)
#define FXBEST(g) do { if (fx::on && bestF > -1e200) fx::best(g); } while (0)
// ==============================================================================================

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
    int lenMax = 3; if (getenv("LENMAX")) lenMax = atoi(getenv("LENMAX"));
    int pNH = 0; if (getenv("PNH")) pNH = atoi(getenv("PNH"));
    int nearD = 6; if (getenv("NEARD")) nearD = atoi(getenv("NEARD"));
    int hbD = 0; if (getenv("HBD")) hbD = atoi(getenv("HBD"));
    int hbFull = 100; if (getenv("HBFULL")) hbFull = atoi(getenv("HBFULL"));
    bool verbose = getenv("VERB") != nullptr; if (getenv("SEED")) { rs ^= (ull)atoll(getenv("SEED")) * 0x2545F4914F6CDD1DULL; for (int i = 0; i < 10; i++) rnd(); }
    if (getenv("KBUCK")) { fx::K = atoi(getenv("KBUCK")); if (fx::K < 1) fx::K = 1; if (fx::K > fx::NBK) fx::K = fx::NBK; }
    if (getenv("MSTAT")) { fx::statPath = getenv("MSTAT"); fx::on = true; }
    if (getenv("SNAP")) { fx::snapF = fopen(getenv("SNAP"), "w"); fx::on = true; }
    if (getenv("FXTIME")) { fx::timing = true; fx::on = true; }
    if (getenv("WARP")) { const char *s = getenv("WARP"); while (*s) { char *e; double x = strtod(s, &e); if (*e != ':') break; double y = strtod(e + 1, &e); fx::knots.push_back({x, y}); if (*e != ',') break; s = e + 1; } }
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
    fx::nn = n;
    if (getenv("INIT")) {
        FILE *fi = fopen(getenv("INIT"), "r"); std::vector<int> q(n + 1, -1), ps(n, -1); bool ok = fi != nullptr;
        for (int k = 1; k <= n && ok; k++) { int v; if (fscanf(fi, "%d", &v) != 1 || v < 1 || v > n || ps[v - 1] >= 0) { ok = false; break; } q[k] = v - 1; ps[v - 1] = k; }
        if (fi) fclose(fi);
        for (int i = 0; i < n && ok; i++) { if (ps[i] < lo[i] || ps[i] > hi[i]) ok = false; for (int v : succ[i]) if (ps[v] <= ps[i]) ok = false; }
        if (ok) { for (int k = 1; k <= n; k++) p[k] = q[k]; } else fprintf(stderr, "INIT order rejected (infeasible or unreadable); using EDF\n");
    }
    for (int j = 0; j <= n; j++) { W[n * ST + j].s = W[n * ST + j].r = 0; W[j * ST + n].s = W[j * ST + n].r = 0; }
    for (int i = 0; i <= n; i++) for (int j = 0; j <= n; j++) WT[j * ST + i] = W[i * ST + j];
    Ov[n] = 0; PIv[n] = 0; lo[n] = 0; hi[n] = n + 1;
    rebuildAll();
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
        if (f > bestF) { FXBEST(f - bestF); bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); }
    };
    consider();
    static int fallbackP[MAXN + 2]; memcpy(fallbackP, p, sizeof(int) * (n + 2));

    // temperature calibration: typical edge delta in log units
    double invB = 1.0 / (double)B;
    double base = 0;
    { double sS = 0, sR = 0; int cnt = 0; for (int t = 0; t < 2000; t++) { int a = rnk(n), b = rnk(n); if (a == b) continue; sS += W[a * ST + b].s; sR += W[a * ST + b].r; cnt++; }
      double mS = sS / max(cnt, 1), mR = sR / max(cnt, 1); double vS = 0, vR = 0;
      for (int t = 0; t < 2000; t++) { int a = rnk(n), b = rnk(n); if (a == b) continue; vS += fabs(W[a * ST + b].s - mS); vR += fabs(W[a * ST + b].r - mR); }
      vS /= max(cnt, 1); vR /= max(cnt, 1);
      base = vS / (Qsum + curG + 1e-9) + 0.002 * vR; }
    if (base < 1e-7) base = 1e-7;
    double T0 = base * 0.5 * T0m, T1 = base * 0.016 * T1m;
    if (getenv("T0ABS")) T0 = atof(getenv("T0ABS")); if (getenv("T1ABS")) T1 = atof(getenv("T1ABS"));
    if (verbose) fprintf(stderr, "n=%d base=%.3e initC/B=%.4f\n", n, base, (double)curC / B);

    double T = T0; double invQG = 1.0 / (Qsum + curG + 1e-6);
    int fastN = 100; if (getenv("FASTN")) fastN = atoi(getenv("FASTN"));
    bool fast = n >= fastN && Qsum + curG > 8000.0; double invV = 0;
    bool hard = true; if (getenv("HARD")) hard = atoi(getenv("HARD")) != 0;
    bool phase0 = hard && curC > B; double gm = phase0 ? 0.0 : 1.0;
    double P0_START = now(); ll minC = curC; static int minCP[MAXN + 2]; memcpy(minCP, p, sizeof(int) * (n + 2));
    double Tc0 = 0.5 / ((double)n * n), cyc = n >= 200 ? 0.25 : 0.08; if (getenv("TC0")) Tc0 *= atof(getenv("TC0"));
    auto rebuildV = [&]() {
        invV = invQG;
        float iv = (float)invV, rm = 0.002f; if (phase0) { iv = 0; rm = 0; }
        for (int i = 0; i <= n; i++) { const SR *w = W + i * ST, *wt = WT + i * ST; float *v = V + i * ST, *vt = VT + i * ST; for (int j = 0; j <= n; j++) { v[j] = w[j].s * iv - rm * w[j].r; vt[j] = wt[j].s * iv - rm * wt[j].r; } }
        for (int x = 0; x <= n; x++) eV[x] = V[p[x] * ST + p[x + 1]];
    };
    { rebuildV(); for (int x = 0; x <= n + 1; x++) { POd[x] = (double)PO[x]; PPd[x] = (double)PP[x]; } }
    int lastReb = 0;
    double rebTh = 0.02; if (getenv("REBTH")) rebTh = atof(getenv("REBTH"));
    int runsLeft = n <= 40 ? 8 : n <= 70 ? 5 : n <= 110 ? 3 : n <= 160 ? 2 : 1; if (getenv("RUNS")) runsLeft = atoi(getenv("RUNS"));
    static int startP[MAXN + 2]; bool haveStart = false;
    if (curC <= B) { memcpy(startP, p, sizeof(int) * (n + 2)); haveStart = true; }
    auto syncFast = [&](int i, int k) { for (int x = i - 1; x < k; x++) eV[x] = V[p[x] * ST + p[x + 1]]; for (int x = i; x < k; x++) { POd[x + 1] = (double)PO[x + 1]; PPd[x + 1] = (double)PP[x + 1]; } };
    bool useSkip = true; if (getenv("SKIP")) useSkip = atoi(getenv("SKIP")) != 0;
    int skipRate = 26; { int tight = 0; for (int i = 0; i < n; i++) if (hi[i] - lo[i] <= 3) tight++; if (tight * 50 >= n) skipRate = 128; }
    if (getenv("SKIPRATE")) skipRate = atoi(getenv("SKIPRATE"));
    static int naR[MAXN + 2], naL[MAXN + 2], tmpP[MAXN + 2];
    ll nRebuild = 0; ll maxIt = 0; if (getenv("MAXIT")) maxIt = atoll(getenv("MAXIT"));
    ll iters = 0, acc = 0;
    double SA_START = now(); double SA_DUR = TL - (SA_START - T_START); if (SA_DUR < 0.05) SA_DUR = 0.05;
    SA_DUR /= runsLeft;
    static float tmpS[MAXN + 2], tmpR[MAXN + 2];
    int pCy = 20; if (getenv("PCY")) pCy = atoi(getenv("PCY"));
    const int pBlockEnd = 100 - pSw - pRv - pCy; // [0,pNb) nb-guided, [pNb,pBlockEnd) random block, then swap, then reverse
    while (true) {
        if (phase0) {
            if (curC < minC) { minC = curC; if (curC <= B || (iters & 63) == 0) memcpy(minCP, p, sizeof(int) * (n + 2)); }
            if (curC <= B) {
                phase0 = false; gm = 1.0; SA_START = now(); SA_DUR = TL - (SA_START - T_START); if (SA_DUR < 0.02) SA_DUR = 0.02;
                invQG = 1.0 / (Qsum + curG + 1e-6); rebuildV(); consider(); T = T0;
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
                SA_START = tnow; SA_DUR = (TL - (SA_START - T_START)) / runsLeft; if (SA_DUR < 0.01) break; el = 0; lastReb = 0;
            }
            T = T0 * pow(T1 / T0, fx::warp(el));
            if (fx::on) fx::tick(el, T, iters, acc, scoreOf(curG, curE, curC), bestF, curG, curE, curC, p, bestP, n);
            invQG = 1.0 / (Qsum + curG + 1e-6);
            { bool nf = n >= fastN && Qsum + curG > (fast ? 6000.0 : 8000.0);
              if (nf && !fast) { fast = true; rebuildV(); for (int x = 0; x <= n + 1; x++) { POd[x] = (double)PO[x]; PPd[x] = (double)PP[x]; } }
              else if (!nf) fast = false; }
            if ((fabs(invQG / invV - 1.0) > rebTh || (int)(el * 20) != lastReb)) { lastReb = (int)(el * 20); rebuildV(); nRebuild++; }
        }
        iters++;
        body:;
        if (fx::timing) { unsigned long long t_ = __rdtsc(); if (fx::lastCls >= 0) fx::st[fx::kb][fx::lastCls].cyc += t_ - fx::lastT; fx::lastT = t_; fx::lastCls = -1; }
        ull r = rnd();
        int typ = (int)((r & 0xffff) * 100 >> 16); r >>= 16;
        double thr = T * logtab[r & 0xffff]; r >>= 16;

        int typ2 = (int)rnk(100);
        int lenSel = 1 + (int)(r & 3); if (lenSel == 4) lenSel = 1; if (lenMax > 3 && (r >> 2 & 3) == 0) lenSel = 1 + rnk(lenMax); if (lenSel > n - 1) lenSel = 1;
        if (typ2 < pHB && lenSel == 1 && useSkip && (int)(r >> 8 & 127) < skipRate) {
            // ---- heat-bath single-element insertion that hops over elements unable to shift ----
            int a = 1 + rnk(n); int x = p[a]; FXPROP(0);
            int succMin = n + 1, predMax = 0;
            for (int s : succ[x]) { int ps = pos[s]; if (ps < succMin) succMin = ps; }
            for (int s : pred[x]) { int ps = pos[s]; if (ps > predMax) predMax = ps; }
            double ox = (double)Ov[x] * invB, px = (double)PIv[x] * invB;
            bool overNow = curC > B; double slackB = (double)(B - curC) * invB;
            const float *rowT = VT + x * ST, *row = V + x * ST;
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
                    if (!nsk) { Ls += (prevH == p[q - 1]) ? (double)eV[q - 1] : (double)V[prevH * ST + m]; prevH = m; }
                    else { Ls += (double)V[prevH * ST + m] + V[m * ST + p[h + 1]] + skE; prevH = p[q - 1]; jump += ((double)Ov[m] * skP - skO * (double)PIv[m]) * invB; nsk = 0; skO = skP = skE = 0; }
                    naR[h] = m; h = q;
                    double ct = (POd[h + 1] - bo) * px - ox * (PPd[h + 1] - bp) + jump;
                    if (ct > slackB && !overNow) continue;
                    double dF = Ls + rowT[prevH] + row[p[h + 1]] - Eq - ct;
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
                    if (!nsk) { Rs += (nextH == p[q + 1]) ? (double)eV[q] : (double)V[m * ST + nextH]; nextH = m; }
                    else { Rs += (double)V[m * ST + nextH] + V[p[h - 1] * ST + m] + skE; nextH = p[q + 1]; jump += (skO * (double)PIv[m] - (double)Ov[m] * skP) * invB; nsk = 0; skO = skP = skE = 0; }
                    naL[h] = m; h = q;
                    double ct = ox * (bp - PPd[h]) - px * (bo - POd[h]) + jump;
                    if (ct > slackB && !overNow) continue;
                    double dF = Rs + row[nextH] + rowT[p[h - 1]] - Eq - ct;
                    if (dF > cut) { cq[nc] = h; cF[nc] = dF; nc++; }
                }
            }
            if (nc == 0) continue;
            double mx = 0; for (int c = 0; c < nc; c++) if (cF[c] > mx) mx = cF[c];
            double invT = 1.0 / T; double tot = mx * invT >= 15.9 ? 0.0 : (double)exptab[(int)(mx * invT * 128.0)];
            for (int c = 0; c < nc; c++) { double z = (mx - cF[c]) * invT; cF[c] = z >= 15.9 ? 0.0 : (double)exptab[(int)(z * 128.0)]; tot += cF[c]; }
            double u = (double)(rnd() >> 11) * (1.0 / 9007199254740992.0) * tot;
            int ch = -1; for (int c = 0; c < nc; c++) { u -= cF[c]; if (u < 0) { ch = c; break; } }
            if (ch < 0) continue;
            int h = cq[ch]; int i, k; // affected positions [i,k)
            if (h > a) { i = a; k = h + 1; for (int t = a; t < h; t++) tmpP[t] = naR[t]; tmpP[h] = x; }
            else { i = h; k = a + 1; for (int t = h + 1; t <= a; t++) tmpP[t] = naL[t]; tmpP[h] = x; }
            ll oldCs = 0, newCs = 0, run = PO[i];
            for (int t = i; t < k; t++) { oldCs += PIv[p[t]] * PO[t]; newCs += PIv[tmpP[t]] * run; run += Ov[tmpP[t]]; }
            ll dC = newCs - oldCs;
            if (hard && !overNow && curC + dC > B) continue;
            acc++; FXREC(0, 1, abs(h - a), a);
            double oldG = 0, oldE = 0, newG = 0, newE = 0;
            for (int t = i - 1; t < k; t++) { oldG += eS[t]; oldE += eR[t]; }
            for (int t = i; t < k; t++) { int v = tmpP[t]; p[t] = v; pos[v] = t; sl[t] = t - lo[v]; sr[t] = hi[v] - t; PO[t + 1] = PO[t] + Ov[v]; PP[t + 1] = PP[t] + PIv[v]; POd[t + 1] = (double)PO[t + 1]; PPd[t + 1] = (double)PP[t + 1]; }
            for (int t = i - 1; t < k; t++) { int u1 = p[t], u2 = p[t + 1]; SR w = W[u1 * ST + u2]; eS[t] = w.s; eR[t] = w.r; eV[t] = V[u1 * ST + u2]; newG += w.s; newE += w.r; }
            curG += newG - oldG; curE += newE - oldE; curC += dC;
            if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { FXBEST(f - bestF); bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } }
            continue;
        }
        if (fast && typ2 < pHB) {
            // ---- heat-bath segment insertion, linearized fast scan ----
            int len = lenSel; FXPROP(len > 3 ? 3 : len);
            int a = 1 + rnk(n - len + 1);
            int fN = p[a], lN = p[a + len - 1], prevN = p[a - 1], nextN = p[a + len];
            int mSr = 1 << 30, mSl = 1 << 30, succMin = n + 1, predMax = 0, mSrR = 1 << 30, mSlR = 1 << 30;
            for (int t = 0; t < len; t++) { int x = a + t; int u = p[x];
                mSr = min(mSr, sr[x]); mSl = min(mSl, sl[x]);
                int nx = a + len - 1 - t; mSrR = min(mSrR, hi[u] - nx); mSlR = min(mSlR, nx - lo[u]);
                for (int s : succ[u]) { int ps = pos[s]; if (ps >= a + len && ps < succMin) succMin = ps; }
                for (int s : pred[u]) { int ps = pos[s]; if (ps < a && ps > predMax) predMax = ps; } }
            double POS = POd[a + len] - POd[a], PPS = PPd[a + len] - PPd[a];
            double aP = PPS * invB, bO = POS * invB;
            double baseV = (double)V[prevN * ST + nextN] - eV[a - 1] - eV[a + len - 1];
            bool overNow = curC > B; double penCur = penOf(curC);
            double slackB = (double)(B - curC) * invB;
            int nc = 0; double cut = -14.0 * T;
            for (int ori = 0; ori < 2; ori++) {
                int f2 = fN, l2 = lN; double iV = 0, iCt = 0; int rSr = mSr, rSl = mSl;
                if (ori == 1) {
                    if (len == 1) break;
                    bool ok = true;
                    for (int t = 0; t < len && ok; t++) for (int t2 = t + 1; t2 < len; t2++) if (reach[p[a + t]][p[a + t2]]) { ok = false; break; }
                    if (!ok) break;
                    f2 = lN; l2 = fN; rSr = mSrR; rSl = mSlR;
                    ll iC = 0;
                    for (int x = a; x < a + len; x++) { int u = p[x]; iC += Ov[u] * (PP[x] - PP[a]) - PIv[u] * (PO[x] - PO[a]); }
                    iCt = (double)iC * invB;
                    for (int x = a; x < a + len - 1; x++) iV += (double)V[p[x + 1] * ST + p[x]] - eV[x];
                    if (rSr >= 0 && rSl >= 0) {
                        double dF = iV + V[prevN * ST + f2] + V[l2 * ST + nextN] - eV[a - 1] - eV[a + len - 1] - iCt;
                        if (hard) { if (iCt > slackB && !overNow) dF = -1e300; } else if (iCt > slackB || overNow) dF -= (iCt > slackB ? PEN * (iCt - slackB) + 1e-3 : 0.0) - penCur;
                        if (dF > cut) { cq[nc] = a - 1; cF[nc] = dF; cOri[nc] = 1; nc++; }
                    }
                }
                const float *rowT = VT + f2 * ST, *row = V + l2 * ST;
                double bV = baseV + iV - iCt;
                { int qmax = min(min(n, succMin - 1), a + len - 1 + rSr);
                  double bo = POd[a + len], bp = PPd[a + len];
                  int qstart = a + len; if (rSl < 0) qstart = max(qstart, a + len - 1 - rSl);
                  // blocking check for skipped prefix
                  bool blocked = false; for (int q = a + len; q < qstart && q <= qmax; q++) if (sl[q] < len) { blocked = true; break; }
                  if (!blocked) for (int q = qstart; q <= qmax; q++) {
                    if (sl[q] < len) break;
                    double ct = (POd[q + 1] - bo) * aP - (PPd[q + 1] - bp) * bO;
                    double dF = bV + ((double)rowT[p[q]] + row[p[q + 1]] - eV[q]) - ct;
                    if (hard) { if (ct + iCt > slackB && !overNow) continue; } else if (ct + iCt > slackB || overNow) dF -= (ct + iCt > slackB ? PEN * (ct + iCt - slackB) + 1e-3 : 0.0) - penCur;
                    if (dF > cut) { cq[nc] = q; cF[nc] = dF; cOri[nc] = ori; nc++; }
                  } }
                { int qmin = max(predMax, a - 1 - rSl);
                  double bo = POd[a], bp = PPd[a];
                  int qstart = a - 2; if (rSr < 0) qstart = min(qstart, a - 1 + rSr);
                  bool blocked = false; for (int q = a - 2; q > qstart && q >= qmin; q--) if (sr[q + 1] < len) { blocked = true; break; }
                  if (!blocked) for (int q = qstart; q >= qmin; q--) {
                    if (sr[q + 1] < len) break;
                    double ct = (bp - PPd[q + 1]) * bO - (bo - POd[q + 1]) * aP;
                    double dF = bV + ((double)rowT[p[q]] + row[p[q + 1]] - eV[q]) - ct;
                    if (hard) { if (ct + iCt > slackB && !overNow) continue; } else if (ct + iCt > slackB || overNow) dF -= (ct + iCt > slackB ? PEN * (ct + iCt - slackB) + 1e-3 : 0.0) - penCur;
                    if (dF > cut) { cq[nc] = q; cF[nc] = dF; cOri[nc] = ori; nc++; }
                  } }
            }
            if (nc == 0) continue;
            double mx = 0; for (int c = 0; c < nc; c++) if (cF[c] > mx) mx = cF[c];
            double invT = 1.0 / T; double tot = mx * invT >= 15.9 ? 0.0 : (double)exptab[(int)(mx * invT * 128.0)];
            for (int c = 0; c < nc; c++) { double z = (mx - cF[c]) * invT; cF[c] = z >= 15.9 ? 0.0 : (double)exptab[(int)(z * 128.0)]; tot += cF[c]; }
            double u = (double)(rnd() >> 11) * (1.0 / 9007199254740992.0) * tot;
            int ch = -1; for (int c = 0; c < nc; c++) { u -= cF[c]; if (u < 0) { ch = c; break; } }
            if (ch < 0) continue;
            int q = cq[ch], ori = cOri[ch];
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
            if (hard && !overNow && curC + dC > B) continue;
            acc++; FXREC((ori ? 2 : 0) + (len > 3 ? 3 : len), len, q >= a + len ? q - (a + len - 1) : q <= a - 2 ? a - 1 - q : 0, a);
            if (q >= a + len) { rotate(p + a, p + a + len, p + q + 1); int cnt = q - a - len;
                memmove(eS + a, eS + a + len, sizeof(float) * cnt); memmove(eR + a, eR + a + len, sizeof(float) * cnt); memmove(eV + a, eV + a + len, sizeof(float) * cnt); }
            else if (q <= a - 2) { rotate(p + q + 1, p + a, p + a + len); int cnt = a - q - 2;
                memmove(eS + q + 1 + len, eS + q + 1, sizeof(float) * cnt); memmove(eR + q + 1 + len, eR + q + 1, sizeof(float) * cnt); memmove(eV + q + 1 + len, eV + q + 1, sizeof(float) * cnt); }
            if (ori) reverse(p + s0, p + s0 + len);
            for (int x = i; x < k; x++) { int v = p[x]; pos[v] = x; sl[x] = x - lo[v]; sr[x] = hi[v] - x; PO[x + 1] = PO[x] + Ov[v]; PP[x + 1] = PP[x] + PIv[v]; POd[x + 1] = (double)PO[x + 1]; PPd[x + 1] = (double)PP[x + 1]; }
            double newG = 0, newE = 0;
            auto setE = [&](int x) { int u1 = p[x], u2 = p[x + 1]; SR w = W[u1 * ST + u2]; eS[x] = w.s; eR[x] = w.r; eV[x] = V[u1 * ST + u2]; newG += w.s; newE += w.r; };
            for (int x = s0 - 1; x < s0 + len; x++) setE(x);
            if (i - 1 != s0 - 1) setE(i - 1);
            if (k - 1 != s0 + len - 1) setE(k - 1);
            curG += newG - oldG; curE += newE - oldE; curC += dC;
            if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { FXBEST(f - bestF); bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } }
            continue;
        }
        if (typ2 < pHB) {
            // ---- heat-bath segment insertion ----
            int len = lenSel; FXPROP(len > 3 ? 3 : len);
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
            bool overNow = curC > B;
            double penCur = penOf(curC);
            int nc = 0; double cut = -14.0 * T;
            for (int ori = 0; ori < 2; ori++) {
                int f2 = fN, l2 = lN; double iG = 0, iE = 0; ll iC = 0; int rSr = mSr, rSl = mSl;
                if (ori == 1) {
                    if (len == 1) break;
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
                        if (hard) { if (nC > B && !overNow) dF = -1e300; } else if (nC > B || overNow) dF -= penOf(nC) - penCur;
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
                    if (hard) { if (nC > B && !overNow) continue; } else if (nC > B || overNow) dF -= penOf(nC) - penCur;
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
                    if (hard) { if (nC > B && !overNow) continue; } else if (nC > B || overNow) dF -= penOf(nC) - penCur;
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
            double mx = 0; for (int c = 0; c < nc; c++) if (cF[c] > mx) mx = cF[c];
            double invT = 1.0 / T; double tot = mx * invT >= 15.9 ? 0.0 : (double)exptab[(int)(mx * invT * 128.0)]; // stay option
            for (int c = 0; c < nc; c++) { double z = (mx - cF[c]) * invT; cF[c] = z >= 15.9 ? 0.0 : (double)exptab[(int)(z * 128.0)]; tot += cF[c]; }
            double u = (double)(rnd() >> 11) * (1.0 / 9007199254740992.0) * tot;
            int ch = -1; for (int c = 0; c < nc; c++) { u -= cF[c]; if (u < 0) { ch = c; break; } }
            if (ch < 0) continue;
            int q = cq[ch], ori = cOri[ch];
            if (ori & 2) { ori &= 1; bool ok = true;
                if (q >= a + len) { for (int m2 = a + len; m2 <= q; m2++) if (sl[m2] < len) { ok = false; break; } }
                else { for (int m2 = q + 1; m2 < a; m2++) if (sr[m2] < len) { ok = false; break; } }
                if (!ok) continue; }
            acc++; FXREC((ori ? 2 : 0) + (len > 3 ? 3 : len), len, q >= a + len ? q - (a + len - 1) : q <= a - 2 ? a - 1 - q : 0, a);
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
            if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { FXBEST(f - bestF); bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } }
            continue;
        }

        if (typ2 < pHB + pHS) {
            // ---- heat-bath swap ----
            int a = 1 + rnk(n); int x = p[a]; FXPROP(6);
            int D = n; if (hbD > 0 && (int)rnk(100) >= hbFull) D = hbD;
            int succMin = n + 1, predMax = 0;
            for (int s : succ[x]) { int ps = pos[s]; if (ps < succMin) succMin = ps; }
            for (int s : pred[x]) { int ps = pos[s]; if (ps > predMax) predMax = ps; }
            int bhi = min(min(n, succMin - 1), a + min(sr[a], D)), blo = max(max(1, predMax + 1), a - min(sl[a], D));
            bool overNow = curC > B; double penCur = penOf(curC);
            int nc = 0; double cut = -14.0 * T;
            const SR *rA = W + p[a - 1] * ST, *rB = WT + p[a + 1] * ST, *rC = WT + x * ST, *rD = W + x * ST;
            ll ox = Ov[x], px = PIv[x];
            double eA = (double)eS[a - 1] + eS[a], eAr = (double)eR[a - 1] + eR[a];
            for (int b = a + 2; b <= bhi; b++) {
                int y = p[b]; int d = b - a; if (sl[b] < d) continue;
                SR w1 = rA[y], w2 = rB[y], w3 = rC[p[b - 1]], w4 = rD[p[b + 1]];
                double dG = (double)w1.s + w2.s + w3.s + w4.s - eA - eS[b - 1] - eS[b];
                double dE = (double)w1.r + w2.r + w3.r + w4.r - eAr - eR[b - 1] - eR[b];
                ll mO = PO[b] - PO[a + 1], mP = PP[b] - PP[a + 1];
                ll dC = mO * px - ox * mP + Ov[y] * px - ox * PIv[y] + Ov[y] * mP - mO * PIv[y];
                double dF = gm * (lg(dG * invQG) - 0.002 * dE) - (double)dC * invB; ll nC = curC + dC;
                if (hard) { if (nC > B && !overNow) continue; } else if (nC > B || overNow) dF -= penOf(nC) - penCur;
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
                if (hard) { if (nC > B && !overNow) continue; } else if (nC > B || overNow) dF -= penOf(nC) - penCur;
                if (dF > cut) { bool ok = true; for (int s : succ[y]) if (pos[s] <= a) { ok = false; break; }
                    if (ok) { cq[nc] = b; cF[nc] = dF; cG[nc] = dG; cE[nc] = dE; cC[nc] = dC; nc++; } }
            }
            if (nc == 0) continue;
            double mx = 0; for (int c = 0; c < nc; c++) if (cF[c] > mx) mx = cF[c];
            double invT = 1.0 / T; double tot = mx * invT >= 15.9 ? 0.0 : (double)exptab[(int)(mx * invT * 128.0)];
            for (int c = 0; c < nc; c++) { double z = (mx - cF[c]) * invT; cF[c] = z >= 15.9 ? 0.0 : (double)exptab[(int)(z * 128.0)]; tot += cF[c]; }
            double u = (double)(rnd() >> 11) * (1.0 / 9007199254740992.0) * tot;
            int ch = -1; for (int c = 0; c < nc; c++) { u -= cF[c]; if (u < 0) { ch = c; break; } }
            if (ch < 0) continue;
            acc++; FXREC(6, 1, abs(cq[ch] - a), a);
            int b = cq[ch], y = p[b];
            p[a] = y; p[b] = x; pos[y] = a; pos[x] = b;
            sl[a] = a - lo[y]; sr[a] = hi[y] - a; sl[b] = b - lo[x]; sr[b] = hi[x] - b;
            for (int t = 0; t < 2; t++) { int c0 = t ? b : a; for (int e = c0 - 1; e <= c0; e++) { SR w = W[p[e] * ST + p[e + 1]]; eS[e] = w.s; eR[e] = w.r; eV[e] = V[p[e] * ST + p[e + 1]]; } }
            { int l1 = min(a, b), l2 = max(a, b); ll dO = Ov[p[l1]] - Ov[p[l2]], dP = PIv[p[l1]] - PIv[p[l2]]; for (int t = l1 + 1; t <= l2; t++) { PO[t] += dO; PP[t] += dP; } for (int t = l1 + 1; t <= l2; t++) { POd[t] = (double)PO[t]; PPd[t] = (double)PP[t]; } }
            curG += cG[ch]; curE += cE[ch]; curC += cC[ch];
            if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { FXBEST(f - bestF); bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } }
            continue;
        }
        int i, j, k; // block swap [i,j) [j,k)
        if (typ < pBlockEnd) {
            FXPROP(typ < pNb && KN > 0 ? 7 : 8);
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
            if (hard) { if (nC > B && curC <= B) continue; } else if (nC > B || curC > B) dF -= penOf(nC) - penOf(curC);
            if (dF < thr) continue;
            // apply
            acc++; FXREC(typ < pNb && KN > 0 ? 7 : 8, la < lb ? la : lb, la < lb ? lb : la, i);
            memcpy(tmpS, eS + i, sizeof(float) * (la - 1)); memcpy(tmpR, eR + i, sizeof(float) * (la - 1));
            memmove(eS + i, eS + j, sizeof(float) * (lb - 1)); memmove(eR + i, eR + j, sizeof(float) * (lb - 1));
            memcpy(eS + i + lb, tmpS, sizeof(float) * (la - 1)); memcpy(eR + i + lb, tmpR, sizeof(float) * (la - 1));
            eS[i - 1] = w1.s; eR[i - 1] = w1.r; eS[i + lb - 1] = w2.s; eR[i + lb - 1] = w2.r; eS[k - 1] = w3.s; eR[k - 1] = w3.r;
            rotate(p + i, p + j, p + k);
            for (int x = i; x < k; x++) { int a = p[x]; pos[a] = x; sl[x] = x - lo[a]; sr[x] = hi[a] - x; PO[x + 1] = PO[x] + Ov[a]; PP[x + 1] = PP[x] + PIv[a]; }
            syncFast(i, k);
            curG += dG; curE += dE; curC = nC;
            if (dF > 0 || curC <= B) { if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { FXBEST(f - bestF); bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } } }
        } else if (typ < pBlockEnd + pCy) {
            FXPROP(9); int D1 = (int)rnk(100) < 2 * pLong ? n : Dshort;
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
            bool rej = dF < thr; if (hard) { if (nC > B && curC <= B) rej = true; } else if (!rej && (nC > B || curC > B)) { dF -= penOf(nC) - penOf(curC); rej = dF < thr; }
            if (rej) { p[a] = x; p[b] = y; p[c] = z; continue; }
            acc++; FXREC(9, 1, c - a, a);
            for (int t = 0; t < ns; t++) { eS[slots[t]] = nw[t].s; eR[slots[t]] = nw[t].r; }
            int ps3[3] = {a, b, c}; for (int t = 0; t < 3; t++) { int q = ps3[t], v = p[q]; pos[v] = q; sl[q] = q - lo[v]; sr[q] = hi[v] - q; }
            for (int t = a + 1; t <= c; t++) { PO[t] = PO[t - 1] + Ov[p[t - 1]]; PP[t] = PP[t - 1] + PIv[p[t - 1]]; }
            syncFast(a, c + 1);
            curG += dG; curE += dE; curC = nC;
            if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { FXBEST(f - bestF); bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } }
        } else if (typ < pBlockEnd + pCy + pSw) {
            FXPROP(10); int a = 1 + rnk(n), b;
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
            if (hard) { if (nC > B && curC <= B) continue; } else if (nC > B || curC > B) dF -= penOf(nC) - penOf(curC);
            if (dF < thr) continue;
            acc++; FXREC(10, 1, b - a, a);
            p[a] = y; p[b] = x; pos[y] = a; pos[x] = b;
            sl[a] = a - lo[y]; sr[a] = hi[y] - a; sl[b] = b - lo[x]; sr[b] = hi[x] - b;
            eS[a - 1] = w1.s; eR[a - 1] = w1.r; eS[a] = w2.s; eR[a] = w2.r; eS[b - 1] = w3.s; eR[b - 1] = w3.r; eS[b] = w4.s; eR[b] = w4.r;
            ll dO = Ov[y] - Ov[x], dP = PIv[y] - PIv[x];
            for (int t = a + 1; t <= b; t++) { PO[t] += dO; PP[t] += dP; }
            syncFast(a, b + 1);
            curG += dG; curE += dE; curC = nC;
            if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { FXBEST(f - bestF); bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } }
        } else {
            FXPROP(11); int L = 3 + rnk(4); if (L > n) continue;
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
            if (hard) { if (nC > B && curC <= B) continue; } else if (nC > B || curC > B) dF -= penOf(nC) - penOf(curC);
            if (dF < thr) continue;
            acc++; FXREC(11, L, L, i);
            reverse(p + i, p + k);
            for (int x = i; x < k; x++) { int a = p[x]; pos[a] = x; sl[x] = x - lo[a]; sr[x] = hi[a] - x; PO[x + 1] = PO[x] + Ov[a]; PP[x + 1] = PP[x] + PIv[a]; }
            for (int x = i - 1; x < k; x++) { SR w = W[p[x] * ST + p[x + 1]]; eS[x] = w.s; eR[x] = w.r; }
            syncFast(i, k);
            curG += dG; curE += dE; curC = nC;
            if (curC <= B) { double f = scoreOf(curG, curE, curC); if (f > bestF) { FXBEST(f - bestF); bestF = f; haveBest = true; memcpy(bestP, p, sizeof(int) * (n + 2)); } }
        }
    }
    if (verbose) { double g = curG, e = curE; ll c = curC; rebuildAll(); fprintf(stderr, "drift G %.4f E %.5f C %lld\n", g - curG, e - curE, c - curC); }
    if (verbose) fprintf(stderr, "rebuilds=%lld\n", nRebuild);
    if (verbose) fprintf(stderr, "iters=%lld acc=%lld best=%.6f pts=%.6f feasible=%d\n", iters, acc, bestF, haveBest ? 100 * exp(bestF) / (Qsum + 100.0 * (n - 1)) : 0.0, (int)haveBest);
    if (fx::on) fx::finish(base, T0, T1, iters, acc, scoreOf(curG, curE, curC), bestF, curG, curE, curC, p, bestP, n, now() - T_START);
    if (getenv("FINALCUR")) { FILE *fc = fopen(getenv("FINALCUR"), "w"); if (fc) { for (int x = 1; x <= n; x++) fprintf(fc, "%d%c", p[x] + 1, x == n ? '\n' : ' '); fclose(fc); } }
    int *outP = haveBest ? bestP : minCP;
    string out; for (int x = 1; x <= n; x++) { out += to_string(outP[x] + 1); out += x == n ? '\n' : ' '; }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
