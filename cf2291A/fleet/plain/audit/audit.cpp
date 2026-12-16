// audit.cpp — local-optimality audit of a final order against a wide neighbourhood catalogue (exact objective).
// usage: audit INST ORDER [OUT_DESCENT_ORDER]     env: SELFTEST=1, DELTA=<2-step downhill budget, default 3e-4>,
//        NB=<list of neighbourhoods to run, default "0123456">, DB=<double-bridge samples, default 2000000>
// Objective F = ln(Q+G) - C/B - 0.002 E; feasibility: precedence, windows, C <= B. Every candidate whose O(1)/O(L)
// delta is > EPS is rebuilt and evaluated exactly (long double) before it counts.
// Neighbourhoods: 0 single relocation (merge's own move, sanity), 1 or-opt block L=2..12 (+reversed), 2 2-opt reversal,
// 3 block-block exchange L1,L2 in 1..4 (adjacent or not), 4 3-opt rotation [i,j)[j,k) with |j-i|,|k-j|<=40,
// 5 double-bridge samples (rotation and non-adjacent exchange, any lengths), 6 two simultaneous relocations
// (first downhill by <= DELTA, second agent shares a nonzero S edge with the first).
#include <bits/stdc++.h>
using namespace std;
typedef long double ld;
int N; double L0, Bv, QS; vector<double> O, P, PO_out; vector<double> S, R; vector<int> lw, rw; vector<pair<int, int>> Ed;
vector<vector<int>> partners;
static inline double Sf(int a, int b) { return (a < 0 || b < 0) ? 0.0 : S[(size_t)a * N + b]; }
static inline double Rf(int a, int b) { return (a < 0 || b < 0) ? 0.0 : R[(size_t)a * N + b]; }
const double EPS = 1e-10;

struct Ev { ld F; bool feas; ld G, E, C; };
Ev evalFull(const vector<int>& p) {
    static vector<int> pos; pos.assign(N, -1);
    Ev e; e.feas = true; e.G = 0; e.E = 0; e.C = 0; ld T = L0;
    for (int k = 0; k < N; k++) { int a = p[k]; if (a < 0 || a >= N || pos[a] >= 0) { e.feas = false; e.F = -1e30; return e; } pos[a] = k + 1; }
    for (int k = 0; k < N; k++) { int a = p[k]; e.C += (ld)P[a] * T + (ld)PO_out[a] * O[a]; T += O[a]; if (k + 1 < N) { e.G += S[(size_t)a * N + p[k + 1]]; e.E += R[(size_t)a * N + p[k + 1]]; } }
    for (int a = 0; a < N; a++) if (pos[a] < lw[a] || pos[a] > rw[a]) e.feas = false;
    for (auto& x : Ed) if (pos[x.first] > pos[x.second]) e.feas = false;
    if (e.C > (ld)Bv) e.feas = false;
    e.F = logl((ld)QS + e.G) - e.C / (ld)Bv - 0.002L * e.E;
    return e;
}

struct St {
    vector<int> p, pos; vector<double> PO, PP; double G, E, C; ld F;
    void build() {
        pos.assign(N, 0); PO.assign(N + 1, 0); PP.assign(N + 1, 0);
        for (int k = 0; k < N; k++) { pos[p[k]] = k; PO[k + 1] = PO[k] + O[p[k]]; PP[k + 1] = PP[k] + P[p[k]]; }
        Ev e = evalFull(p); G = (double)e.G; E = (double)e.E; C = (double)e.C; F = e.F;
    }
    int at(int k) const { return (k < 0 || k >= N) ? -1 : p[k]; }
    double dF(double dG, double dE, double dC) const { return log1p(dG / (QS + G)) - dC / Bv - 0.002 * dE; }
};

// ---- move descriptors: build the candidate permutation ----
// block swap: A=[i,j), M=[j,k) -> M then A; revA/revM reverse the respective block in its new place
vector<int> mkSwap(const vector<int>& p, int i, int j, int k, bool revA, bool revM) {
    vector<int> q(p.begin(), p.begin() + i);
    if (revM) for (int t = k - 1; t >= j; t--) q.push_back(p[t]); else for (int t = j; t < k; t++) q.push_back(p[t]);
    if (revA) for (int t = j - 1; t >= i; t--) q.push_back(p[t]); else for (int t = i; t < j; t++) q.push_back(p[t]);
    for (int t = k; t < N; t++) q.push_back(p[t]);
    return q;
}
vector<int> mkRev(const vector<int>& p, int i, int j) { vector<int> q(p); reverse(q.begin() + i, q.begin() + j + 1); return q; }
// exchange X=[a,a+L1) and Y=[b,b+L2), a+L1<=b
vector<int> mkExch(const vector<int>& p, int a, int L1, int b, int L2) {
    vector<int> q(p.begin(), p.begin() + a);
    for (int t = b; t < b + L2; t++) q.push_back(p[t]);
    for (int t = a + L1; t < b; t++) q.push_back(p[t]);
    for (int t = a; t < a + L1; t++) q.push_back(p[t]);
    for (int t = b + L2; t < N; t++) q.push_back(p[t]);
    return q;
}

// ---- O(1) deltas on state s ----
// block swap A=[i,j) M=[j,k) (A moves after M), optional reversal of A (internal sums supplied)
struct Delta { double dG, dE, dC; };
static inline Delta dSwap(const St& s, int i, int j, int k, bool revA, double inSf, double inSr, double inRf, double inRr, double revC) {
    int a0 = s.at(i - 1), ai = s.p[i], aj1 = s.p[j - 1], aj = s.p[j], ak1 = s.p[k - 1], ak = s.at(k);
    int first = revA ? aj1 : ai, last = revA ? ai : aj1;
    double dG = Sf(a0, aj) + Sf(ak1, first) + Sf(last, ak) - Sf(a0, ai) - Sf(aj1, aj) - Sf(ak1, ak);
    double dE = Rf(a0, aj) + Rf(ak1, first) + Rf(last, ak) - Rf(a0, ai) - Rf(aj1, aj) - Rf(ak1, ak);
    if (revA) { dG += inSr - inSf; dE += inRr - inRf; }
    double OA = s.PO[j] - s.PO[i], OM = s.PO[k] - s.PO[j], PA = s.PP[j] - s.PP[i], PM = s.PP[k] - s.PP[j];
    double dC = OM * PA - OA * PM + (revA ? revC : 0.0);
    return {dG, dE, dC};
}
// block swap where the moved block is M (moves before A): A=[i,j) M=[j,k); reversal of M
static inline Delta dSwapM(const St& s, int i, int j, int k, bool revM, double inSf, double inSr, double inRf, double inRr, double revC) {
    int a0 = s.at(i - 1), ai = s.p[i], aj1 = s.p[j - 1], aj = s.p[j], ak1 = s.p[k - 1], ak = s.at(k);
    int first = revM ? ak1 : aj, last = revM ? aj : ak1;
    double dG = Sf(a0, first) + Sf(last, ai) + Sf(aj1, ak) - Sf(a0, ai) - Sf(aj1, aj) - Sf(ak1, ak);
    double dE = Rf(a0, first) + Rf(last, ai) + Rf(aj1, ak) - Rf(a0, ai) - Rf(aj1, aj) - Rf(ak1, ak);
    if (revM) { dG += inSr - inSf; dE += inRr - inRf; }
    double OA = s.PO[j] - s.PO[i], OM = s.PO[k] - s.PO[j], PA = s.PP[j] - s.PP[i], PM = s.PP[k] - s.PP[j];
    double dC = OM * PA - OA * PM + (revM ? revC : 0.0);
    return {dG, dE, dC};
}
static inline Delta dExch(const St& s, int a, int L1, int b, int L2) {
    if (a + L1 == b) { // adjacent: block swap A=[a,b) M=[b,b+L2)
        return dSwap(s, a, b, b + L2, false, 0, 0, 0, 0, 0);
    }
    int pa = s.at(a - 1), x0 = s.p[a], xl = s.p[a + L1 - 1], m0 = s.p[a + L1], ml = s.p[b - 1], y0 = s.p[b], yl = s.p[b + L2 - 1], nb = s.at(b + L2);
    double dG = Sf(pa, y0) + Sf(yl, m0) + Sf(ml, x0) + Sf(xl, nb) - Sf(pa, x0) - Sf(xl, m0) - Sf(ml, y0) - Sf(yl, nb);
    double dE = Rf(pa, y0) + Rf(yl, m0) + Rf(ml, x0) + Rf(xl, nb) - Rf(pa, x0) - Rf(xl, m0) - Rf(ml, y0) - Rf(yl, nb);
    double OX = s.PO[a + L1] - s.PO[a], PX = s.PP[a + L1] - s.PP[a], OM = s.PO[b] - s.PO[a + L1], PM = s.PP[b] - s.PP[a + L1], OY = s.PO[b + L2] - s.PO[b], PY = s.PP[b + L2] - s.PP[b];
    double dC = (OM * PX - OX * PM) + (OY * PM - OM * PY) + (OY * PX - OX * PY);
    return {dG, dE, dC};
}

struct Best { ld gain = 0; vector<int> q; string what; long long nImp = 0; };
static inline void consider(const St& s, Best& b, double approx, const vector<int>& q, const char* what) {
    if (approx <= EPS) return;
    Ev e = evalFull(q);
    if (!e.feas) return;
    ld g = e.F - s.F;
    if (g > 1e-12) { b.nImp++; if (g > b.gain) { b.gain = g; b.q = q; b.what = what; } }
}

// ---- neighbourhood searches: return the best feasible improving move ----
void nb0(const St& s, Best& b) { // single relocation
    for (int i = 0; i < N; i++) for (int k = 0; k <= N; k++) {
        if (k > i + 1) { Delta d = dSwap(s, i, i + 1, k, false, 0, 0, 0, 0, 0); double f = s.dF(d.dG, d.dE, d.dC); if (f > EPS) consider(s, b, f, mkSwap(s.p, i, i + 1, k, false, false), "reloc"); }
        if (k < i) { Delta d = dSwapM(s, k, i, i + 1, false, 0, 0, 0, 0, 0); double f = s.dF(d.dG, d.dE, d.dC); if (f > EPS) consider(s, b, f, mkSwap(s.p, k, i, i + 1, false, false), "reloc"); }
    }
}
void nb1(const St& s, Best& b) { // or-opt blocks L=2..12, all destinations, +reversal
    for (int L = 2; L <= 12; L++) for (int i = 0; i + L <= N; i++) {
        int j = i + L; double inSf = 0, inSr = 0, inRf = 0, inRr = 0, revC = 0, Os = 0, Ps = 0;
        for (int t = i; t < j; t++) { int a = s.p[t]; revC += O[a] * Ps - P[a] * Os; Os += O[a]; Ps += P[a]; if (t + 1 < j) { int c = s.p[t + 1]; inSf += Sf(a, c); inSr += Sf(c, a); inRf += Rf(a, c); inRr += Rf(c, a); } }
        // revC above = sum over pairs a<b in block of (O_b P_a - O_a P_b): built incrementally (b = current)
        for (int rv = 0; rv < 2; rv++) {
            for (int k = j + 1; k <= N; k++) { Delta d = dSwap(s, i, j, k, rv, inSf, inSr, inRf, inRr, revC); double f = s.dF(d.dG, d.dE, d.dC); if (f > EPS) consider(s, b, f, mkSwap(s.p, i, j, k, rv, false), rv ? "oropt-rev" : "oropt"); }
            for (int k = 0; k < i; k++) { Delta d = dSwapM(s, k, i, j, rv, inSf, inSr, inRf, inRr, revC); double f = s.dF(d.dG, d.dE, d.dC); if (f > EPS) consider(s, b, f, mkSwap(s.p, k, i, j, false, rv), rv ? "oropt-rev" : "oropt"); }
        }
    }
}
void nb2(const St& s, Best& b) { // 2-opt reversal [i..j]
    for (int i = 0; i < N; i++) {
        double inSf = 0, inSr = 0, inRf = 0, inRr = 0, revC = 0, Os = O[s.p[i]], Ps = P[s.p[i]];
        for (int j = i + 1; j < N; j++) {
            int a = s.p[j - 1], c = s.p[j];
            inSf += Sf(a, c); inSr += Sf(c, a); inRf += Rf(a, c); inRr += Rf(c, a);
            revC += O[c] * Ps - P[c] * Os; Os += O[c]; Ps += P[c];
            int pi = s.at(i - 1), nj = s.at(j + 1), xi = s.p[i], xj = s.p[j];
            double dG = Sf(pi, xj) + Sf(xi, nj) - Sf(pi, xi) - Sf(xj, nj) + inSr - inSf;
            double dE = Rf(pi, xj) + Rf(xi, nj) - Rf(pi, xi) - Rf(xj, nj) + inRr - inRf;
            double f = s.dF(dG, dE, revC);
            if (f > EPS) consider(s, b, f, mkRev(s.p, i, j), "2opt");
        }
    }
}
void nb3(const St& s, Best& b) { // block-block exchange, lengths 1..4
    for (int L1 = 1; L1 <= 4; L1++) for (int L2 = 1; L2 <= 4; L2++) for (int a = 0; a + L1 <= N; a++) for (int bb = a + L1; bb + L2 <= N; bb++) {
        Delta d = dExch(s, a, L1, bb, L2); double f = s.dF(d.dG, d.dE, d.dC);
        if (f > EPS) consider(s, b, f, mkExch(s.p, a, L1, bb, L2), "exch");
    }
}
void nb4(const St& s, Best& b) { // 3-opt rotation, |j-i|,|k-j| <= 40
    for (int i = 0; i < N; i++) for (int j = i + 1; j <= min(N - 1, i + 40); j++) for (int k = j + 1; k <= min(N, j + 40); k++) {
        Delta d = dSwap(s, i, j, k, false, 0, 0, 0, 0, 0); double f = s.dF(d.dG, d.dE, d.dC);
        if (f > EPS) consider(s, b, f, mkSwap(s.p, i, j, k, false, false), "rot40");
    }
}
unsigned long long rs = 0x9E3779B97F4A7C15ULL; static inline unsigned long long rnd() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
void nb5(const St& s, Best& b, long long samples) { // double-bridge samples
    for (long long it = 0; it < samples; it++) {
        int x = rnd() % (N + 1), y = rnd() % (N + 1), z = rnd() % (N + 1);
        int c[3] = {x, y, z}; sort(c, c + 3); int i = c[0], j = c[1], k = c[2];
        if (i == j || j == k) continue;
        if (it & 1) { Delta d = dSwap(s, i, j, k, false, 0, 0, 0, 0, 0); double f = s.dF(d.dG, d.dE, d.dC); if (f > EPS) consider(s, b, f, mkSwap(s.p, i, j, k, false, false), "dbridge-rot"); }
        else { // non-adjacent exchange X=[i, i+L1) Y=[j', k): pick L1 in [1, j-i]
            int w = rnd() % (unsigned)(N + 1); int L1 = 1 + (int)(rnd() % (unsigned)(j - i)); int L2 = k - j; (void)w;
            if (i + L1 > j) continue;
            Delta d = dExch(s, i, L1, j, L2); double f = s.dF(d.dG, d.dE, d.dC);
            if (f > EPS) consider(s, b, f, mkExch(s.p, i, L1, j, L2), "dbridge-exch");
        }
    }
}
void nb6(const St& s0, Best& b, double DELTA, long long& nFirst) { // two simultaneous relocations
    // collect first moves: single relocations with -DELTA <= dF < 0 (approximate dF, not required feasible)
    struct FM { int i, k; bool fwd; double f; };
    vector<FM> fm;
    for (int i = 0; i < N; i++) for (int k = 0; k <= N; k++) {
        if (k > i + 1) { Delta d = dSwap(s0, i, i + 1, k, false, 0, 0, 0, 0, 0); double f = s0.dF(d.dG, d.dE, d.dC); if (f >= -DELTA && f <= EPS) fm.push_back({i, k, true, f}); }
        if (k < i) { Delta d = dSwapM(s0, k, i, i + 1, false, 0, 0, 0, 0, 0); double f = s0.dF(d.dG, d.dE, d.dC); if (f >= -DELTA && f <= EPS) fm.push_back({i, k, false, f}); }
    }
    sort(fm.begin(), fm.end(), [](const FM& a, const FM& c) { return a.f > c.f; });
    if (fm.size() > 4000) fm.resize(4000);
    nFirst = fm.size();
    St s;
    for (auto& m : fm) {
        int a = s0.p[m.i];
        s.p = m.fwd ? mkSwap(s0.p, m.i, m.i + 1, m.k, false, false) : mkSwap(s0.p, m.k, m.i, m.i + 1, false, false);
        // light rebuild (no exact eval needed for intermediate)
        s.pos.assign(N, 0); s.PO.assign(N + 1, 0); s.PP.assign(N + 1, 0);
        double G = 0, E = 0; for (int k = 0; k < N; k++) { s.pos[s.p[k]] = k; s.PO[k + 1] = s.PO[k] + O[s.p[k]]; s.PP[k + 1] = s.PP[k] + P[s.p[k]]; if (k + 1 < N) { G += Sf(s.p[k], s.p[k + 1]); E += Rf(s.p[k], s.p[k + 1]); } }
        s.G = G; s.E = E;
        double base = m.f;  // dF of the first move relative to s0 (approx)
        for (int bAgent : partners[a]) {
            int i = s.pos[bAgent];
            for (int k = 0; k <= N; k++) {
                double f;
                if (k > i + 1) { Delta d = dSwap(s, i, i + 1, k, false, 0, 0, 0, 0, 0); f = s.dF(d.dG, d.dE, d.dC); if (base + f > EPS) consider(s0, b, base + f, mkSwap(s.p, i, i + 1, k, false, false), "pair2"); }
                else if (k < i) { Delta d = dSwapM(s, k, i, i + 1, false, 0, 0, 0, 0, 0); f = s.dF(d.dG, d.dE, d.dC); if (base + f > EPS) consider(s0, b, base + f, mkSwap(s.p, k, i, i + 1, false, false), "pair2"); }
            }
        }
    }
}

int main(int argc, char** argv) {
    FILE* f = fopen(argv[1], "r"); long long n0, l0, bb; fscanf(f, "%lld %lld %lld", &n0, &l0, &bb); N = n0; L0 = l0; Bv = bb;
    O.resize(N); P.resize(N); PO_out.resize(N); QS = 0;
    for (int i = 0; i < N; i++) { double q; fscanf(f, "%lf %lf %lf %lf", &q, &O[i], &P[i], &PO_out[i]); QS += q; }
    S.resize((size_t)N * N); R.resize((size_t)N * N);
    for (size_t i = 0; i < (size_t)N * N; i++) fscanf(f, "%lf", &S[i]);
    for (size_t i = 0; i < (size_t)N * N; i++) fscanf(f, "%lf", &R[i]);
    for (int i = 0; i < N; i++) { S[(size_t)i * N + i] = 0; R[(size_t)i * N + i] = 0; }
    int M; fscanf(f, "%d", &M); Ed.resize(M); for (auto& e : Ed) { fscanf(f, "%d %d", &e.first, &e.second); e.first--; e.second--; }
    lw.resize(N); rw.resize(N); for (int i = 0; i < N; i++) fscanf(f, "%d %d", &lw[i], &rw[i]); fclose(f);
    partners.assign(N, {}); for (int a = 0; a < N; a++) for (int c = 0; c < N; c++) if (c != a && (S[(size_t)a * N + c] > 0 || S[(size_t)c * N + a] > 0)) partners[a].push_back(c);
    St s; s.p.resize(N); FILE* g = fopen(argv[2], "r"); for (int k = 0; k < N; k++) { int a; fscanf(g, "%d", &a); s.p[k] = a - 1; } fclose(g);
    s.build();
    Ev e0 = evalFull(s.p);
    double U = QS + 100.0 * (N - 1);
    auto pts = [&](ld F) { return 100.0 * exp((double)F) / U; };
    if (getenv("SELFTEST")) { // compare O(1) deltas with exact evaluation on random moves
        double maxerr = 0; int cnt = 0;
        for (int it = 0; it < 20000; it++) {
            int x = rnd() % (N + 1), y = rnd() % (N + 1), z = rnd() % (N + 1); int c[3] = {x, y, z}; sort(c, c + 3); int i = c[0], j = c[1], k = c[2]; if (i == j || j == k) continue;
            int t = it % 4; Delta d; vector<int> q;
            if (t == 0) { d = dSwap(s, i, j, k, false, 0, 0, 0, 0, 0); q = mkSwap(s.p, i, j, k, false, false); }
            else if (t == 1) { int L1 = 1 + rnd() % (j - i); d = dExch(s, i, L1, j, k - j); q = mkExch(s.p, i, L1, j, k - j); }
            else if (t == 2 && j - i <= 12) { double inSf = 0, inSr = 0, inRf = 0, inRr = 0, revC = 0, Os = 0, Ps = 0; for (int u = i; u < j; u++) { int a = s.p[u]; revC += O[a] * Ps - P[a] * Os; Os += O[a]; Ps += P[a]; if (u + 1 < j) { int cc = s.p[u + 1]; inSf += Sf(a, cc); inSr += Sf(cc, a); inRf += Rf(a, cc); inRr += Rf(cc, a); } } d = dSwap(s, i, j, k, true, inSf, inSr, inRf, inRr, revC); q = mkSwap(s.p, i, j, k, true, false); }
            else if (t == 3 && k - j <= 12) { double inSf = 0, inSr = 0, inRf = 0, inRr = 0, revC = 0, Os = 0, Ps = 0; for (int u = j; u < k; u++) { int a = s.p[u]; revC += O[a] * Ps - P[a] * Os; Os += O[a]; Ps += P[a]; if (u + 1 < k) { int cc = s.p[u + 1]; inSf += Sf(a, cc); inSr += Sf(cc, a); inRf += Rf(a, cc); inRr += Rf(cc, a); } } d = dSwapM(s, i, j, k, true, inSf, inSr, inRf, inRr, revC); q = mkSwap(s.p, i, j, k, false, true); }
            else continue;
            Ev e = evalFull(q);
            double fa = s.dF(d.dG, d.dE, d.dC);
            double fx = (double)(logl((ld)QS + e.G) - e.C / (ld)Bv - 0.002L * e.E - s.F);
            maxerr = max(maxerr, fabs(fa - fx)); cnt++;
        }
        // 2-opt check
        for (int it = 0; it < 2000; it++) { int i = rnd() % N, j = rnd() % N; if (i > j) swap(i, j); if (i == j) continue; vector<int> q = mkRev(s.p, i, j); Ev e = evalFull(q);
            double inSf = 0, inSr = 0, inRf = 0, inRr = 0, revC = 0, Os = O[s.p[i]], Ps = P[s.p[i]];
            for (int jj = i + 1; jj <= j; jj++) { int a = s.p[jj - 1], c = s.p[jj]; inSf += Sf(a, c); inSr += Sf(c, a); inRf += Rf(a, c); inRr += Rf(c, a); revC += O[c] * Ps - P[c] * Os; Os += O[c]; Ps += P[c]; }
            int pi = s.at(i - 1), nj = s.at(j + 1), xi = s.p[i], xj = s.p[j];
            double dG = Sf(pi, xj) + Sf(xi, nj) - Sf(pi, xi) - Sf(xj, nj) + inSr - inSf, dE = Rf(pi, xj) + Rf(xi, nj) - Rf(pi, xi) - Rf(xj, nj) + inRr - inRf;
            double fa = s.dF(dG, dE, revC); double fx = (double)(logl((ld)QS + e.G) - e.C / (ld)Bv - 0.002L * e.E - s.F); maxerr = max(maxerr, fabs(fa - fx)); cnt++; }
        fprintf(stderr, "SELFTEST moves=%d max |approx-exact| dF = %.3e\n", cnt, maxerr);
        return 0;
    }
    string NB = getenv("NB") ? getenv("NB") : "0123456";
    double DELTA = getenv("DELTA") ? atof(getenv("DELTA")) : 3e-4;
    long long DB = getenv("DB") ? atoll(getenv("DB")) : 2000000;
    printf("input pts=%.6f feas=%d\n", pts(e0.F), (int)e0.feas);
    // per-neighbourhood: local optimality + own descent gain
    const char* names[7] = {"reloc", "oropt2-12", "2opt", "exch1-4", "rot40", "dbridge", "pair2"};
    St base = s;
    for (char c : NB) {
        int nbi = c - '0'; St cur = base; ld total = 0; int steps = 0; long long firstImp = -1; long long nf = 0;
        auto t0 = chrono::steady_clock::now();
        while (true) {
            Best b;
            if (nbi == 0) nb0(cur, b); else if (nbi == 1) nb1(cur, b); else if (nbi == 2) nb2(cur, b); else if (nbi == 3) nb3(cur, b);
            else if (nbi == 4) nb4(cur, b); else if (nbi == 5) nb5(cur, b, DB); else nb6(cur, b, DELTA, nf);
            if (firstImp < 0) firstImp = b.nImp;
            if (b.gain <= 0) break;
            total += b.gain; steps++; cur.p = b.q; cur.build();
            if (steps >= 200) break;
            double el = chrono::duration<double>(chrono::steady_clock::now() - t0).count(); if (el > 120) break;
        }
        double el = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        printf("NB %d %-10s improving_moves_at_input=%lld localopt=%d descent_steps=%d gain=%.4f%% (%.2fs)%s\n", nbi, names[nbi], firstImp, firstImp == 0 ? 1 : 0, steps, (double)(100.0L * (expl(total) - 1)), el,
               nbi == 6 ? (" first_moves=" + to_string(nf)).c_str() : "");
        fflush(stdout);
    }
    // union descent over 1..5 (+0)
    {
        St cur = base; ld total = 0; int steps = 0; auto t0 = chrono::steady_clock::now(); map<string, int> used;
        while (true) {
            Best b;
            nb0(cur, b); nb1(cur, b); nb2(cur, b); nb3(cur, b); nb4(cur, b); nb5(cur, b, DB / 4);
            if (b.gain <= 0) break;
            total += b.gain; steps++; used[b.what]++; cur.p = b.q; cur.build();
            double el = chrono::duration<double>(chrono::steady_clock::now() - t0).count(); if (el > 300 || steps >= 500) break;
        }
        string u; for (auto& kv : used) u += kv.first + ":" + to_string(kv.second) + " ";
        printf("UNION(0-5) descent_steps=%d gain=%.4f%% final pts=%.6f used=%s\n", steps, (double)(100.0L * (expl(total) - 1)), pts(cur.F), u.c_str());
        if (argc > 3) { FILE* fo = fopen(argv[3], "w"); for (int k = 0; k < N; k++) fprintf(fo, "%d%c", cur.p[k] + 1, k + 1 < N ? ' ' : '\n'); fclose(fo); }
    }
    return 0;
}
