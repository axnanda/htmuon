#!/usr/bin/env python3
"""Generate the instrumented solver forensics/fsol.cpp from ../sol.cpp.

The instrumentation never touches the RNG and never changes a decision, so with the forensic knobs unset
(or with only SNAP/MSTAT set) the search trajectory is bit-identical to the baseline (verify with MAXIT).

Forensic env knobs of fsol:
  MSTAT=<file>   per-bucket energy trace + per-move-class statistics (text)
  SNAP=<file>    snapshots of the current and best order at every bucket boundary (text)
  KBUCK=<k>      number of schedule buckets (default 50, max 256)
  FXTIME=1       attribute rdtsc cycles to move classes
  INIT=<file>    start from this order (N 1-based ids) instead of EDF (falls back to EDF if infeasible)
  T0ABS,T1ABS    absolute start / end temperature (override base*0.5*T0M / base*0.016*T1M)
  WARP=x1:y1,x2:y2,...  piecewise-linear map el -> schedule fraction (knots, (0,0) and (1,1) implied)
  FINALCUR=<file> write the final *current* order (not the best) as 1-based ids
"""
import sys, re, os
here = os.path.dirname(os.path.abspath(__file__))
src = open(os.path.join(here, '..', 'sol.cpp')).read() if len(sys.argv) < 2 else open(sys.argv[1]).read()

def rep(old, new, count=1):
    global src
    c = src.count(old)
    assert c == count, f"anchor count {c} != {count}: {old[:70]!r}"
    src = src.replace(old, new)

FX = r'''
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
'''

# 1. namespace before main
rep("int main(int argc, char **argv) {\n    double T_START = now();",
    FX + "\nint main(int argc, char **argv) {\n    double T_START = now();")

# 2. knob parsing (after verbose line)
rep("    {\n        size_t cap = 1 << 22; ibuf = (char *)malloc(cap); ilen = 0;",
    r'''    if (getenv("KBUCK")) { fx::K = atoi(getenv("KBUCK")); if (fx::K < 1) fx::K = 1; if (fx::K > fx::NBK) fx::K = fx::NBK; }
    if (getenv("MSTAT")) { fx::statPath = getenv("MSTAT"); fx::on = true; }
    if (getenv("SNAP")) { fx::snapF = fopen(getenv("SNAP"), "w"); fx::on = true; }
    if (getenv("FXTIME")) { fx::timing = true; fx::on = true; }
    if (getenv("WARP")) { const char *s = getenv("WARP"); while (*s) { char *e; double x = strtod(s, &e); if (*e != ':') break; double y = strtod(e + 1, &e); fx::knots.push_back({x, y}); if (*e != ',') break; s = e + 1; } }
    {
        size_t cap = 1 << 22; ibuf = (char *)malloc(cap); ilen = 0;''')

# 3. INIT order (after EDF block, before the dummy-row init)
rep("    for (int j = 0; j <= n; j++) { W[n * ST + j].s = W[n * ST + j].r = 0; W[j * ST + n].s = W[j * ST + n].r = 0; }",
    r'''    fx::nn = n;
    if (getenv("INIT")) {
        FILE *fi = fopen(getenv("INIT"), "r"); std::vector<int> q(n + 1, -1), ps(n, -1); bool ok = fi != nullptr;
        for (int k = 1; k <= n && ok; k++) { int v; if (fscanf(fi, "%d", &v) != 1 || v < 1 || v > n || ps[v - 1] >= 0) { ok = false; break; } q[k] = v - 1; ps[v - 1] = k; }
        if (fi) fclose(fi);
        for (int i = 0; i < n && ok; i++) { if (ps[i] < lo[i] || ps[i] > hi[i]) ok = false; for (int v : succ[i]) if (ps[v] <= ps[i]) ok = false; }
        if (ok) { for (int k = 1; k <= n; k++) p[k] = q[k]; } else fprintf(stderr, "INIT order rejected (infeasible or unreadable); using EDF\n");
    }
    for (int j = 0; j <= n; j++) { W[n * ST + j].s = W[n * ST + j].r = 0; W[j * ST + n].s = W[j * ST + n].r = 0; }''')

# 4. absolute temperatures
rep("    double T0 = base * 0.5 * T0m, T1 = base * 0.016 * T1m;",
    "    double T0 = base * 0.5 * T0m, T1 = base * 0.016 * T1m;\n"
    "    if (getenv(\"T0ABS\")) T0 = atof(getenv(\"T0ABS\")); if (getenv(\"T1ABS\")) T1 = atof(getenv(\"T1ABS\"));")

# 5. schedule warp + tick
rep("            T = T0 * pow(T1 / T0, el);",
    "            T = T0 * pow(T1 / T0, fx::warp(el));\n"
    "            if (fx::on) fx::tick(el, T, iters, acc, scoreOf(curG, curE, curC), bestF, curG, curE, curC, p, bestP, n);")

# 6. timing hook at loop body start
rep("        body:;\n        ull r = rnd();",
    "        body:;\n"
    "        if (fx::timing) { unsigned long long t_ = __rdtsc(); if (fx::lastCls >= 0) fx::st[fx::kb][fx::lastCls].cyc += t_ - fx::lastT; fx::lastT = t_; fx::lastCls = -1; }\n"
    "        ull r = rnd();")

# 7. proposals
rep("            int a = 1 + rnk(n); int x = p[a];\n            int succMin = n + 1, predMax = 0;\n            for (int s : succ[x]) { int ps = pos[s]; if (ps < succMin) succMin = ps; }\n            for (int s : pred[x]) { int ps = pos[s]; if (ps > predMax) predMax = ps; }\n            double ox",
    "            int a = 1 + rnk(n); int x = p[a]; FXPROP(0);\n            int succMin = n + 1, predMax = 0;\n            for (int s : succ[x]) { int ps = pos[s]; if (ps < succMin) succMin = ps; }\n            for (int s : pred[x]) { int ps = pos[s]; if (ps > predMax) predMax = ps; }\n            double ox")
rep("            int len = lenSel;\n            int a = 1 + rnk(n - len + 1);",
    "            int len = lenSel; FXPROP(len > 3 ? 3 : len);\n            int a = 1 + rnk(n - len + 1);", 2)
rep("            // ---- heat-bath swap ----\n            int a = 1 + rnk(n); int x = p[a];",
    "            // ---- heat-bath swap ----\n            int a = 1 + rnk(n); int x = p[a]; FXPROP(6);")
rep("        if (typ < pBlockEnd) {\n            if (typ < pNb && KN > 0) {",
    "        if (typ < pBlockEnd) {\n            FXPROP(typ < pNb && KN > 0 ? 7 : 8);\n            if (typ < pNb && KN > 0) {")
rep("            int D1 = (int)rnk(100) < 2 * pLong ? n : Dshort;",
    "            FXPROP(9); int D1 = (int)rnk(100) < 2 * pLong ? n : Dshort;")
rep("            int a = 1 + rnk(n), b;\n            if ((int)rnk(100) < 2 * pLong) b = 1 + rnk(n);",
    "            FXPROP(10); int a = 1 + rnk(n), b;\n            if ((int)rnk(100) < 2 * pLong) b = 1 + rnk(n);")
rep("            int L = 3 + rnk(4); if (L > n) continue;",
    "            FXPROP(11); int L = 3 + rnk(4); if (L > n) continue;")

# 8. accepted moves (the 8 acc++ sites, in file order)
parts = src.split("            acc++;\n")
assert len(parts) == 9, len(parts)
recs = [
    "FXREC(0, 1, abs(h - a), a);",                                                                                    # hop
    "FXREC((ori ? 2 : 0) + (len > 3 ? 3 : len), len, q >= a + len ? q - (a + len - 1) : q <= a - 2 ? a - 1 - q : 0, a);",  # fast HB
    "FXREC((ori ? 2 : 0) + (len > 3 ? 3 : len), len, q >= a + len ? q - (a + len - 1) : q <= a - 2 ? a - 1 - q : 0, a);",  # exact HB
    "FXREC(6, 1, abs(cq[ch] - a), a);",                                                                               # HB swap
    "FXREC(typ < pNb && KN > 0 ? 7 : 8, la < lb ? la : lb, la < lb ? lb : la, i);",                                   # block swap
    "FXREC(9, 1, c - a, a);",                                                                                         # 3-cycle
    "FXREC(10, 1, b - a, a);",                                                                                        # pair swap
    "FXREC(11, L, L, i);",                                                                                            # reversal
]
src = parts[0]
for r_, rest in zip(recs, parts[1:]):
    src += "            acc++; " + r_ + "\n" + rest

# 9. new-best events
rep("if (f > bestF) { bestF = f; haveBest = true;", "if (f > bestF) { FXBEST(f - bestF); bestF = f; haveBest = true;", 9)

# 10. finish
rep("    int *outP = haveBest ? bestP : minCP;",
    "    if (fx::on) fx::finish(base, T0, T1, iters, acc, scoreOf(curG, curE, curC), bestF, curG, curE, curC, p, bestP, n, now() - T_START);\n"
    "    if (getenv(\"FINALCUR\")) { FILE *fc = fopen(getenv(\"FINALCUR\"), \"w\"); if (fc) { for (int x = 1; x <= n; x++) fprintf(fc, \"%d%c\", p[x] + 1, x == n ? '\\n' : ' '); fclose(fc); } }\n"
    "    int *outP = haveBest ? bestP : minCP;")

out = os.path.join(here, 'fsol.cpp') if len(sys.argv) < 3 else sys.argv[2]
open(out, 'w').write(src)
print("wrote", out)
