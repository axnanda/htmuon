// Parametric instance generator for CF 2291A ("families" agent).
//   * gen.cpp dispatches family ids >= 40 to genFamilyMain() (presets below, never renumber them);
//   * families/pgen.cpp exposes every parameter as key=value (used to build "digital twins" of judge tests).
// All constraints are derived from a hidden witness order, so every instance is feasible by construction
// (windows contain the witness position, precedence edges go forward in the witness order, B >= cost(witness)).
#ifndef CF2291A_GENFAM_H
#define CF2291A_GENFAM_H
#include <bits/stdc++.h>

namespace genfam {
typedef long long ll;

struct Params {
    std::string name = "custom";
    // ---- agents ----
    double qlo = 0, qhi = 100;            // capability Q ~ U(qlo,qhi)
    int oDist = 0;                         // output length O: 0 uniform[olo,ohi]; 1 log-uniform; 2 bimodal heavy/light; 3 power olo+(ohi-olo)*u^oPow
    double olo = 0, ohi = 50000, oPow = 4, oHeavy = 0.1;
    int pDist = 0;                         // pin: same codes
    double plo = 1, phi = 10000, pPow = 3, pHeavy = 0.1;
    double polo = 1, pohi = 10000;        // pout ~ U (order independent)
    double corOP = 0;                      // Gaussian-copula correlation between O and pin in [-1,1]
    double zeroO = 0;                      // fraction of agents with O = 0
    double l0lo = 1, l0hi = 200000;       // L0 ~ U
    // ---- gain matrix S ----
    int sMode = 0;                         // 0 iid U[slo,shi]; 1 roles; 2 low-rank latent; 3 sparse (few high); 4 power; 5 clusters same/diff
    double slo = 0, shi = 100, sNoise = 10, sSparse = 0.05, sLoHi = 5, sHiLo = 50, sPow = 3;
    int sRoles = 6; int sSym = 0;
    // ---- risk matrix R ----
    int rMode = 0;                         // 0 iid U[rlo,rhi]; 1 roles; 3 sparse (few SAFE, rest risky); 4 power
    double rlo = 0, rhi = 1, rNoise = 0.1, rSparse = 0.05, rLoHi = 0.1, rHiLo = 0.6, rPow = 0.5;
    int rSym = 0;
    double corSR = 0;                      // in [-1,1]: R = rlo+(rhi-rlo)*((1-|c|)*u + |c|*t), t = S/100 (c>0) or 1-S/100 (c<0)
    // ---- planted path along the witness order ----
    double plantP = 0, plantSlo = 90, plantShi = 100, plantRlo = 0, plantRhi = 0.05;
    // ---- witness order ----
    int hMode = 0;                         // 0 random; 1 exact Smith (min cost); 2 noisy Smith (key * exp(U(-hSigma,hSigma)))
    double hSigma = 0.7;
    // ---- precedence ----
    int pMode = 1;                         // 0 none; 1 random forward pairs; 2 complete between consecutive stages; 3 chains; 4 out-tree; 5 in-tree; 6 random pairs between consecutive stages
    double mPerN = 1, mPerNhi = -1; int mAbs = -1; // number of edges = mAbs, or U(mPerN,mPerNhi)*n (mPerNhi<0: exactly mPerN*n); capped at 5000
    double span = 1.0;                     // max forward distance of an edge as a fraction of n (modes 1,4,5)
    int stage = 10;                        // stage size (modes 2,6) / chain length (mode 3)
    // ---- position windows ----
    int wMode = 0;                         // 0 full; 1 +-U(0,w) both sides; 2 mixture (gen.cpp fam 0); 4 stage blocks; 5 role windows; 6 l~U[1,pos], r~U[pos,n]
    double wFrac = 0.2; int wAbs = -1;     // w = wAbs or wFrac*n  (mode 4: block size; mode 5: role fraction)
    double pinP = 0;                       // on top of wMode: fraction of agents pinned to the witness position
    double narrowP = 0; int narrowW = 2;   // on top: fraction with +-U(0,narrowW)
    // ---- budget ----
    int bMode = 0;                         // 0 B = cost(witness)*U(mlo,mhi); 1 B = 1e15; 3 B = cost(witness)+U(0,addMax)
    double mlo = 1.0, mhi = 1.4; double addMax = 0;
    int dec = 3;                           // decimals printed for reals
};

struct Rng {
    std::mt19937_64 g;
    explicit Rng(unsigned long long s) : g(s) {}
    double U(double a, double b) { return std::uniform_real_distribution<double>(a, b)(g); }
    ll UI(ll a, ll b) { return std::uniform_int_distribution<ll>(a, b)(g); }
    double N01() { return std::normal_distribution<double>(0, 1)(g); }
};

static inline double clampd(double x, double a, double b) { return x < a ? a : (x > b ? b : x); }
static inline double ncdf(double z) { return 0.5 * erfc(-z / sqrt(2.0)); }
static inline double drawDist(int dist, double u, double u2, double lo, double hi, double pw, double heavy) {
    switch (dist) {
        case 1: { double a = std::max(lo, 1.0); return a * pow(hi / a, u); }
        case 2: return u2 < heavy ? hi / 2 + (hi / 2) * u : lo + (hi / 25 - lo > 0 ? (hi / 25 - lo) * u : 0);
        case 3: return lo + (hi - lo) * pow(u, pw);
        default: return lo + (hi - lo) * u;
    }
}

static inline int generate(const Params &P, int n, unsigned long long seed, FILE *out) {
    Rng rng(seed);
    ll L0 = rng.UI((ll)P.l0lo, std::max((ll)P.l0lo, (ll)P.l0hi));
    std::vector<double> Q(n); std::vector<ll> O(n), pi(n), po(n);
    for (int i = 0; i < n; i++) {
        Q[i] = rng.U(P.qlo, P.qhi);
        double z1 = rng.N01(), z2 = P.corOP * z1 + sqrt(std::max(0.0, 1 - P.corOP * P.corOP)) * rng.N01();
        double u1 = ncdf(z1), u2 = ncdf(z2);
        O[i] = (ll)llround(drawDist(P.oDist, u1, rng.U(0, 1), P.olo, P.ohi, P.oPow, P.oHeavy));
        pi[i] = (ll)llround(drawDist(P.pDist, u2, rng.U(0, 1), P.plo, P.phi, P.pPow, P.pHeavy));
        if (rng.U(0, 1) < P.zeroO) O[i] = 0;
        O[i] = std::min(50000LL, std::max(0LL, O[i])); pi[i] = std::min(10000LL, std::max(1LL, pi[i]));
        po[i] = rng.UI((ll)P.polo, (ll)P.pohi);
    }
    // ---- matrices ----
    std::vector<std::vector<double>> S(n, std::vector<double>(n, 0)), R(n, std::vector<double>(n, 0));
    {
        int K = std::max(2, P.sRoles); std::vector<int> role(n), rrole(n); for (int i = 0; i < n; i++) { role[i] = (int)rng.UI(0, K - 1); rrole[i] = (int)rng.UI(0, K - 1); }
        std::vector<std::vector<double>> sb(K, std::vector<double>(K)), rb(K, std::vector<double>(K));
        for (auto &row : sb) for (auto &x : row) x = rng.U(P.slo, P.shi);
        for (auto &row : rb) for (auto &x : row) x = rng.U(P.rlo, P.rhi);
        const int D = 3; std::vector<std::array<double, 3>> lu(n), lv(n); for (int i = 0; i < n; i++) for (int d = 0; d < D; d++) { lu[i][d] = rng.N01(); lv[i][d] = rng.N01(); }
        int nc = std::max(2, n / 10); std::vector<int> cl(n); for (int i = 0; i < n; i++) cl[i] = (int)rng.UI(0, nc - 1);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) {
            double s;
            switch (P.sMode) {
                case 1: s = sb[role[i]][role[j]] + rng.U(-P.sNoise, P.sNoise); break;
                case 2: { double x = 0; for (int d = 0; d < D; d++) x += lu[i][d] * lv[j][d]; x /= sqrt((double)D); s = (P.slo + P.shi) / 2 + (P.shi - P.slo) / 4 * x + rng.U(-P.sNoise, P.sNoise); break; }
                case 3: s = rng.U(0, 1) < P.sSparse ? rng.U(P.sHiLo, P.shi) : rng.U(P.slo, P.sLoHi); break;
                case 4: s = P.slo + (P.shi - P.slo) * pow(rng.U(0, 1), P.sPow); break;
                case 5: s = cl[i] == cl[j] ? rng.U(60, 100) : rng.U(0, 50); break;
                default: s = rng.U(P.slo, P.shi);
            }
            S[i][j] = clampd(s, 0, 100);
        }
        if (P.sSym) for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) S[i][j] = S[j][i];
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) {
            double u;
            switch (P.rMode) {
                case 1: u = (rb[rrole[i]][rrole[j]] - P.rlo) / std::max(1e-12, P.rhi - P.rlo) + rng.U(-P.rNoise, P.rNoise); break;
                case 3: u = -1; break;
                case 4: u = pow(rng.U(0, 1), P.rPow); break;
                default: u = rng.U(0, 1);
            }
            double r;
            if (P.rMode == 3) r = rng.U(0, 1) < P.rSparse ? rng.U(P.rlo, P.rLoHi) : rng.U(P.rHiLo, P.rhi);
            else {
                double c = fabs(P.corSR); double t = P.corSR > 0 ? S[i][j] / 100 : 1 - S[i][j] / 100;
                r = P.rlo + (P.rhi - P.rlo) * ((1 - c) * u + c * t);
            }
            R[i][j] = clampd(r, 0, 1);
        }
        if (P.rSym) for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) R[i][j] = R[j][i];
    }
    // ---- witness order ----
    std::vector<int> hp(n); std::iota(hp.begin(), hp.end(), 0); std::shuffle(hp.begin(), hp.end(), rng.g);
    if (P.hMode == 1) std::stable_sort(hp.begin(), hp.end(), [&](int a, int b) { return O[a] * pi[b] < O[b] * pi[a]; });
    if (P.hMode == 2) { std::vector<double> key(n); for (int i = 0; i < n; i++) key[i] = (O[i] + 1.0) / pi[i] * exp(rng.U(-P.hSigma, P.hSigma)); std::sort(hp.begin(), hp.end(), [&](int a, int b) { return key[a] < key[b]; }); }
    std::vector<int> ps(n); for (int k = 0; k < n; k++) ps[hp[k]] = k;
    if (P.plantP > 0) for (int k = 0; k + 1 < n; k++) if (rng.U(0, 1) < P.plantP) { S[hp[k]][hp[k + 1]] = rng.U(P.plantSlo, P.plantShi); R[hp[k]][hp[k + 1]] = rng.U(P.plantRlo, P.plantRhi); }
    ll cost = 0, ctx = L0; for (int k = 0; k < n; k++) { int a = hp[k]; cost += pi[a] * ctx + po[a] * O[a]; ctx += O[a]; }
    // ---- budget ----
    ll B;
    if (P.bMode == 1) B = 1000000000000000LL;
    else if (P.bMode == 3) B = cost + rng.UI(0, (ll)P.addMax);
    else { double mult = rng.U(P.mlo, P.mhi); B = (ll)std::min(1e15, (double)cost * mult); }
    if (B < cost) B = cost; if (B > 1000000000000000LL) B = 1000000000000000LL; if (B < 1) B = 1;
    // ---- precedence ----
    std::set<std::pair<int, int>> E; const size_t MMAX = 5000;
    auto addE = [&](int a, int b) { if (a != b && E.size() < MMAX) { if (a > b) std::swap(a, b); E.insert({hp[a], hp[b]}); } }; // a,b are witness positions
    {
        ll want = P.mAbs >= 0 ? P.mAbs : (ll)llround((P.mPerNhi >= 0 ? rng.U(P.mPerN, P.mPerNhi) : P.mPerN) * n);
        want = std::min<ll>(want, (ll)MMAX); want = std::min<ll>(want, (ll)n * (n - 1) / 2);
        int sp = std::max(1, (int)llround(P.span * n)); int st = std::max(1, P.stage);
        switch (P.pMode) {
            case 1: if (n >= 2) for (ll t = 0; t < want * 20 && (ll)E.size() < want; t++) { int a = (int)rng.UI(0, n - 1), b = (int)rng.UI(0, n - 1); if (a == b) continue; if (abs(a - b) > sp) continue; addE(a, b); } break;
            case 2: { std::vector<std::pair<int, int>> all; for (int a = 0; a < n; a++) for (int b = (a / st + 1) * st; b < std::min(n, (a / st + 2) * st); b++) all.push_back({a, b});
                      std::shuffle(all.begin(), all.end(), rng.g); for (auto &e : all) addE(e.first, e.second); break; }
            case 3: { int K = std::max(1, n / st); std::vector<int> last(K, -1); for (int a = 0; a < n; a++) { int c = (int)rng.UI(0, K - 1); if (last[c] >= 0) addE(last[c], a); last[c] = a; } break; }
            case 4: for (int a = 1; a < n; a++) addE((int)rng.UI(std::max(0, a - sp), a - 1), a); break;
            case 5: for (int a = 0; a + 1 < n; a++) addE(a, (int)rng.UI(a + 1, std::min(n - 1, a + sp))); break;
            case 6: if (n > st) for (ll t = 0; t < want * 20 && (ll)E.size() < want; t++) { int a = (int)rng.UI(0, n - 1); int lo2 = (a / st + 1) * st, hi2 = std::min(n, (a / st + 2) * st) - 1; if (lo2 > hi2) continue; addE(a, (int)rng.UI(lo2, hi2)); } break;
            default: break;
        }
    }
    // ---- windows ----
    std::vector<int> l(n), r(n);
    {
        int w = P.wAbs >= 0 ? P.wAbs : std::max(0, (int)llround(P.wFrac * n));
        for (int i = 0; i < n; i++) {
            int q = ps[i] + 1, lo = 1, hi = n;
            switch (P.wMode) {
                case 1: lo = q - (int)rng.UI(0, w); hi = q + (int)rng.UI(0, w); break;
                case 2: { int mode = (int)rng.UI(0, 3); if (mode == 1) { lo = q - (int)rng.UI(0, n); hi = q + (int)rng.UI(0, n); } else if (mode >= 2) { int ww = std::max(3, n / 5); lo = q - (int)rng.UI(0, ww); hi = q + (int)rng.UI(0, ww); } break; }
                case 4: { int bs = std::max(1, w); lo = (q - 1) / bs * bs + 1; hi = lo + bs - 1; break; }
                case 5: { int k = std::max(1, w); if (q <= k) { lo = 1; hi = std::min(n, 2 * k); } else if (q > n - k) { lo = std::max(1, n - 2 * k + 1); hi = n; } break; }
                case 6: lo = (int)rng.UI(1, q); hi = (int)rng.UI(q, n); break;
                default: break;
            }
            double u = rng.U(0, 1);
            if (u < P.pinP) lo = hi = q;
            else if (u < P.pinP + P.narrowP) { lo = q - (int)rng.UI(0, P.narrowW); hi = q + (int)rng.UI(0, P.narrowW); }
            l[i] = std::max(1, lo); r[i] = std::min(n, hi);
        }
    }
    // ---- output ----
    fprintf(out, "%d %lld %lld\n", n, L0, B);
    for (int i = 0; i < n; i++) fprintf(out, "%.*f %lld %lld %lld\n", P.dec, Q[i], O[i], pi[i], po[i]);
    for (int i = 0; i < n; i++) { for (int j = 0; j < n; j++) fprintf(out, "%.*f ", P.dec, S[i][j]); fputc('\n', out); }
    for (int i = 0; i < n; i++) { for (int j = 0; j < n; j++) fprintf(out, "%.*f ", P.dec, R[i][j]); fputc('\n', out); }
    fprintf(out, "%d\n", (int)E.size()); for (auto &e : E) fprintf(out, "%d %d\n", e.first + 1, e.second + 1);
    for (int i = 0; i < n; i++) fprintf(out, "%d %d\n", l[i], r[i]);
    return 0;
}

// ------------------------------------------------------------------------------------------------------------------
// Presets (family ids). NEVER renumber or change an existing preset: instance sets must stay reproducible.
// Groups:  A 40-45 "setter-style uniform core"   B 46-49 controlled single-term families   C 50-53 tight budgets
//          D 54-59 structured S/R                E 60-65 agent cost structure               F 66-73 workflow constraints
//          G 74-79 combined "realistic setter" scenarios
// ------------------------------------------------------------------------------------------------------------------
static inline bool preset(int fam, Params &P) {
    switch (fam) {
        // ---- A: everything uniform over the statement ranges, witness = random order, B = cost(witness) * U ----
        case 40: P.name = "A_open";        P.pMode = 0; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;                       // no constraints at all
        case 41: P.name = "A_sparse";      P.pMode = 1; P.mPerN = 0; P.mPerNhi = 2; P.wMode = 2; P.mlo = 1.0; P.mhi = 1.5; break;
        case 42: P.name = "A_dense";       P.pMode = 1; P.mPerN = 10; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;        // M = min(5000,10N), any span
        case 43: P.name = "A_narrow";      P.pMode = 1; P.mPerN = 0.5; P.wMode = 1; P.wFrac = 0.05; P.mlo = 1.0; P.mhi = 1.5; break;
        case 44: P.name = "A_free";        P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.bMode = 1; break;                     // B = 1e15: cost irrelevant
        case 45: P.name = "A_loose3x";     P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 3.0; P.mhi = 3.0; break;        // weak cost term
        // ---- B: one order-dependent term dominates ----
        case 46: P.name = "B_gain";        P.rlo = 0; P.rhi = 0.05; P.olo = 20000; P.ohi = 30000; P.plo = 4000; P.phi = 6000; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 1.05; P.mhi = 1.3; break;
        case 47: P.name = "B_risk";        P.slo = 45; P.shi = 55; P.olo = 20000; P.ohi = 30000; P.plo = 4000; P.phi = 6000; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 1.05; P.mhi = 1.3; break;
        case 48: P.name = "B_riskhigh";    P.rlo = 0.6; P.rhi = 1.0; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;   // risk factor near e^-1 at N=500
        case 49: P.name = "B_cost";        P.slo = 45; P.shi = 55; P.rlo = 0; P.rhi = 0.05; P.oDist = 1; P.olo = 50; P.pDist = 1; P.plo = 10; P.hMode = 2; P.hSigma = 0.5; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.1; break;
        // ---- C: tight budgets (witness = Smith order => cost(witness) is the true minimum) ----
        case 50: P.name = "C_exact";       P.hMode = 1; P.mlo = P.mhi = 1.0; P.pMode = 1; P.mPerN = 1; P.wMode = 2; break;
        case 51: P.name = "C_tight1";      P.hMode = 1; P.mlo = 1.002; P.mhi = 1.02; P.pMode = 1; P.mPerN = 1; P.wMode = 2; break;
        case 52: P.name = "C_tight10";     P.hMode = 1; P.mlo = 1.05; P.mhi = 1.15; P.pMode = 1; P.mPerN = 1; P.wMode = 2; break;
        case 53: P.name = "C_ref";         P.hMode = 2; P.hSigma = 0.5; P.mlo = 1.0; P.mhi = 1.05; P.pMode = 1; P.mPerN = 1; P.wMode = 2; break;   // budget from a decent reference order
        // ---- D: structure in S / R ----
        case 54: P.name = "D_roles";       P.sMode = 1; P.rMode = 1; P.sRoles = 6; P.sNoise = 8; P.rNoise = 0.08; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;
        case 55: P.name = "D_lowrank";     P.sMode = 2; P.sNoise = 5; P.corSR = 0.5; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;
        case 56: P.name = "D_sparse";      P.sMode = 3; P.sSparse = 0.05; P.rMode = 3; P.rSparse = 0.1; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;
        case 57: P.name = "D_tradeoff";    P.corSR = 0.8; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;              // high gain <=> high risk
        case 58: P.name = "D_planted";     P.plantP = 1.0; P.pMode = 1; P.mPerN = 1; P.wMode = 2; P.mlo = 1.0; P.mhi = 1.1; break;               // witness path is (near) optimal
        case 59: P.name = "D_symmetric";   P.sSym = 1; P.rSym = 1; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;
        // ---- E: agent cost structure ----
        case 60: P.name = "E_heavytail";   P.oDist = 3; P.oPow = 4; P.pDist = 3; P.pPow = 3; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;
        case 61: P.name = "E_anticor";     P.corOP = -0.8; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;
        case 62: P.name = "E_poscor";      P.corOP = 0.9; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;
        case 63: P.name = "E_zeroO";       P.zeroO = 0.3; P.l0hi = 2000; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;
        case 64: P.name = "E_smallQ";      P.qlo = 0; P.qhi = 5; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;
        case 65: P.name = "E_bimodal";     P.oDist = 2; P.oHeavy = 0.1; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break; // 10 % heavy outputs
        // ---- F: workflow-like constraints ----
        case 66: P.name = "F_stages";      P.pMode = 2; P.stage = 10; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;                              // complete bipartite between consecutive stages
        case 67: P.name = "F_chains";      P.pMode = 3; P.stage = 8; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;
        case 68: P.name = "F_blocks";      P.pMode = 0; P.wMode = 4; P.wFrac = 0.1; P.mlo = 1.0; P.mhi = 1.5; break;                              // windows = 10 position blocks
        case 69: P.name = "F_pinhalf";     P.pMode = 1; P.mPerN = 1; P.wMode = 0; P.pinP = 0.5; P.mlo = 1.0; P.mhi = 1.5; break;
        case 70: P.name = "F_pm2";         P.pMode = 1; P.mPerN = 0.2; P.wMode = 1; P.wAbs = 2; P.mlo = 1.0; P.mhi = 1.5; break;
        case 71: P.name = "F_roleswin";    P.pMode = 1; P.mPerN = 0.5; P.wMode = 5; P.wFrac = 0.1; P.mlo = 1.0; P.mhi = 1.5; break;              // planners first, judges last
        case 72: P.name = "F_tree";        P.pMode = 4; P.span = 0.3; P.wMode = 0; P.mlo = 1.0; P.mhi = 1.5; break;
        case 73: P.name = "F_densetight";  P.pMode = 1; P.mPerN = 10; P.span = 0.35; P.wMode = 1; P.wFrac = 0.05; P.hMode = 1; P.mlo = 1.0; P.mhi = 1.0; break;
        // ---- G: combined scenarios a setter could plausibly ship ----
        case 74: P.name = "G_balanced";    P.pMode = 1; P.mPerN = 0; P.mPerNhi = 3; P.wMode = 6; P.mlo = 1.05; P.mhi = 1.25; break;               // l~U[1,pos], r~U[pos,N]
        case 75: P.name = "G_refbudget";   P.hMode = 2; P.hSigma = 1.0; P.pMode = 1; P.mPerN = 1; P.wMode = 1; P.wFrac = 0.3; P.mlo = 1.0; P.mhi = 1.2; break;
        case 76: P.name = "G_riskgain";    P.rMode = 4; P.rPow = 0.3; P.sMode = 4; P.sPow = 2; P.pMode = 1; P.mPerN = 1; P.wMode = 1; P.wFrac = 0.3; P.mlo = 1.0; P.mhi = 1.3; break; // R mostly high, S mostly low
        case 77: P.name = "G_pipeline";    P.pMode = 6; P.stage = 20; P.mPerN = 3; P.wMode = 1; P.wFrac = 0.15; P.sMode = 1; P.rMode = 1; P.mlo = 1.05; P.mhi = 1.3; break;
        case 78: P.name = "G_mixedwin";    P.pMode = 1; P.mPerN = 1; P.wMode = 1; P.wFrac = 0.25; P.pinP = 0.15; P.narrowP = 0.25; P.narrowW = 3; P.mlo = 1.0; P.mhi = 1.3; break;
        case 79: P.name = "G_freeplant";   P.plantP = 0.5; P.pMode = 1; P.mPerN = 0.5; P.wMode = 0; P.bMode = 1; break;                           // loose budget, half-planted path
        default: return false;
    }
    return true;
}

static inline bool setParam(Params &P, const std::string &k, const std::string &vs) {
    double v = atof(vs.c_str());
#define D(x) if (k == #x) { P.x = v; return true; }
#define I(x) if (k == #x) { P.x = (int)llround(v); return true; }
    D(qlo) D(qhi) I(oDist) D(olo) D(ohi) D(oPow) D(oHeavy) I(pDist) D(plo) D(phi) D(pPow) D(pHeavy) D(polo) D(pohi) D(corOP) D(zeroO) D(l0lo) D(l0hi)
    I(sMode) D(slo) D(shi) D(sNoise) D(sSparse) D(sLoHi) D(sHiLo) D(sPow) I(sRoles) I(sSym)
    I(rMode) D(rlo) D(rhi) D(rNoise) D(rSparse) D(rLoHi) D(rHiLo) D(rPow) I(rSym) D(corSR)
    D(plantP) D(plantSlo) D(plantShi) D(plantRlo) D(plantRhi) I(hMode) D(hSigma)
    I(pMode) D(mPerN) D(mPerNhi) I(mAbs) D(span) I(stage) I(wMode) D(wFrac) I(wAbs) D(pinP) D(narrowP) I(narrowW)
    I(bMode) D(mlo) D(mhi) D(addMax) I(dec)
#undef D
#undef I
    return false;
}

// entry point used by gen.cpp for family ids >= 40
static inline int genFamilyMain(int seed, int n, int fam) {
    Params P; if (!preset(fam, P)) { fprintf(stderr, "unknown family %d\n", fam); return 2; }
    return generate(P, n, (unsigned long long)seed * 1000003ULL + (unsigned long long)n * 131 + fam, stdout);
}
} // namespace genfam
#endif
