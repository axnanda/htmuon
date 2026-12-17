// lkprobe.cpp: do improving linked segment-move chains exist in a given order?
// usage: lkprobe INSTANCE ORDER [Lmax=3] [tau=2.0 (in units of base)] [beamDepth=6] [beamW=64]
// Level 1: every feasible segment move (len 1..Lmax, any destination, plain orientation).
// Level 2 (exhaustive, linked): after each level-1 move with dF1 > -tau*base, every segment (len 1..Lmax) that starts or
//   ends at an endpoint of one of the three edges the first move created, to every feasible destination.
// Deeper: beam search (width beamW) over linked chains, continuing only while the partial sum stays above -tau*base.
// All gains are exact for cost/windows/precedence/budget; edges use the linearisation at the current Q+G (the final
// state of every improving chain is re-evaluated exactly).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static int n; static ll L0, B;
static vector<ll> Ov, PIv, POv; static vector<double> Qv;
static vector<float> S, R; static vector<int> lo, hi;
static vector<vector<int>> succ, pred;
static vector<int> p, pos; static vector<ll> PO, PP;
static vector<double> V; static double invQG, invB;
static inline double Vv(int a, int b) { return V[(size_t)a * (n + 1) + b]; }

static void rebuild() {
    PO.assign(n + 3, 0); PP.assign(n + 3, 0);
    for (int x = 1; x <= n; x++) { int a = p[x]; pos[a] = x; PO[x + 1] = PO[x] + Ov[a]; PP[x + 1] = PP[x] + PIv[a]; }
}
static void exact(const vector<int>& q, double& F, ll& C, double& G, double& E) {
    G = E = 0; C = 0; ll T = L0;
    for (int x = 1; x <= n; x++) { int a = q[x]; C += PIv[a] * T + POv[a] * Ov[a]; T += Ov[a];
        if (x > 1) { G += S[(size_t)q[x - 1] * n + a]; E += R[(size_t)q[x - 1] * n + a]; } }
    double Qs = 0; for (double v : Qv) Qs += v;
    F = log(Qs + G) - (double)C / (double)B - 0.002 * E;
}
static bool feasibleFull(const vector<int>& q) {
    vector<int> ps(n);
    for (int x = 1; x <= n; x++) { int a = q[x]; ps[a] = x; if (x < lo[a] || x > hi[a]) return false; }
    for (int u = 0; u < n; u++) for (int v : succ[u]) if (ps[u] > ps[v]) return false;
    return true;
}
static ll curC;
// evaluate moving segment [a,a+len) to after position q (q outside [a-1,a+len-1]); returns false if infeasible
static bool evalMove(int a, int len, int q, double& dF, ll& dC) {
    int e = a + len - 1;
    if (q >= a - 1 && q <= e) return false;
    if (q < 0 || q > n) return false;
    int f = p[a], l = p[e], pv = p[a - 1], nx = p[e + 1], x = p[q], y = p[q + 1];
    double dE = Vv(pv, nx) + Vv(x, f) + Vv(l, y) - Vv(pv, f) - Vv(l, nx) - Vv(x, y);
    ll Os = PO[e + 1] - PO[a], Ps = PP[e + 1] - PP[a];
    if (q > e) {
        ll Ob = PO[q + 1] - PO[e + 1], Pb = PP[q + 1] - PP[e + 1];
        dC = Ob * Ps - Os * Pb;
        int sh = q - e;
        for (int t = a; t <= e; t++) if (t + sh > hi[p[t]]) return false;
        for (int t = e + 1; t <= q; t++) if (t - len < lo[p[t]]) return false;
        for (int t = a; t <= e; t++) for (int s : succ[p[t]]) { int ps = pos[s]; if (ps > e && ps <= q) return false; }
    } else {
        ll Ob = PO[a] - PO[q + 1], Pb = PP[a] - PP[q + 1];
        dC = Os * Pb - Ob * Ps;
        int sh = a - (q + 1);
        for (int t = a; t <= e; t++) if (t - sh < lo[p[t]]) return false;
        for (int t = q + 1; t < a; t++) if (t + len > hi[p[t]]) return false;
        for (int t = a; t <= e; t++) for (int s : pred[p[t]]) { int ps = pos[s]; if (ps > q && ps < a) return false; }
    }
    if (curC + dC > B) return false;
    dF = dE - (double)dC * invB;
    return true;
}
struct Mv { int a, len, q; };
// apply; returns the inverse move
static Mv applyMove(int a, int len, int q, ll dC) {
    int e = a + len - 1; Mv inv;
    if (q > e) { rotate(p.begin() + a, p.begin() + e + 1, p.begin() + q + 1); inv = {q - len + 1, len, a - 1};
        for (int x = a; x <= q; x++) { int u = p[x]; pos[u] = x; PO[x + 1] = PO[x] + Ov[u]; PP[x + 1] = PP[x] + PIv[u]; } }
    else { rotate(p.begin() + q + 1, p.begin() + a, p.begin() + e + 1); inv = {q + 1, len, e};
        for (int x = q + 1; x <= e; x++) { int u = p[x]; pos[u] = x; PO[x + 1] = PO[x] + Ov[u]; PP[x + 1] = PP[x] + PIv[u]; } }
    curC += dC;
    return inv;
}
// positions (left index x of edge x->x+1) of the three edges created by the last move, given the move that was applied
static void createdEdges(const Mv& m, int out[3]) {
    int e = m.a + m.len - 1;
    if (m.q > e) { out[0] = m.a - 1; out[1] = m.q - m.len; out[2] = m.q; }
    else { out[0] = m.q; out[1] = m.q + m.len; out[2] = e; }
}
int main(int argc, char** argv) {
    FILE* fi = fopen(argv[1], "r");
    int Lmax = argc > 3 ? atoi(argv[3]) : 3; double tauK = argc > 4 ? atof(argv[4]) : 2.0;
    int beamD = argc > 5 ? atoi(argv[5]) : 6; int beamW = argc > 6 ? atoi(argv[6]) : 64;
    if (fscanf(fi, "%d %lld %lld", &n, &L0, &B) != 3) return 1;
    Ov.resize(n + 1); PIv.resize(n + 1); POv.resize(n + 1); Qv.resize(n);
    for (int i = 0; i < n; i++) { double q; ll o, a, b; if (fscanf(fi, "%lf %lld %lld %lld", &q, &o, &a, &b) != 4) return 1; Qv[i] = q; Ov[i] = o; PIv[i] = a; POv[i] = b; }
    Ov[n] = PIv[n] = POv[n] = 0;
    S.assign((size_t)n * n, 0); R.assign((size_t)n * n, 0);
    for (size_t i = 0; i < (size_t)n * n; i++) { double v; if (fscanf(fi, "%lf", &v) != 1) return 1; S[i] = (float)v; }
    for (size_t i = 0; i < (size_t)n * n; i++) { double v; if (fscanf(fi, "%lf", &v) != 1) return 1; R[i] = (float)v; }
    int m; if (fscanf(fi, "%d", &m) != 1) return 1;
    succ.assign(n + 1, {}); pred.assign(n + 1, {});
    for (int i = 0; i < m; i++) { int u, v; if (fscanf(fi, "%d %d", &u, &v) != 2) return 1; succ[u - 1].push_back(v - 1); pred[v - 1].push_back(u - 1); }
    lo.assign(n + 1, 0); hi.assign(n + 1, n + 1);
    for (int i = 0; i < n; i++) if (fscanf(fi, "%d %d", &lo[i], &hi[i]) != 2) return 1;
    lo[n] = 0; hi[n] = n + 1;
    fclose(fi);
    p.assign(n + 2, n); pos.assign(n + 1, 0);
    { FILE* fo = fopen(argv[2], "r"); for (int x = 1; x <= n; x++) { int v; if (fscanf(fo, "%d", &v) != 1) return 1; p[x] = v - 1; } fclose(fo); }
    rebuild();
    double F0, G0, E0; ll C0; exact(p, F0, C0, G0, E0); curC = C0;
    if (!feasibleFull(p) || C0 > B) { printf("input order infeasible\n"); return 1; }
    double Qs = 0; for (double v : Qv) Qs += v;
    invQG = 1.0 / (Qs + G0); invB = 1.0 / (double)B;
    V.assign((size_t)(n + 1) * (n + 1), 0);
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) V[(size_t)i * (n + 1) + j] = S[(size_t)i * n + j] * invQG - 0.002 * R[(size_t)i * n + j];
    // base (edge scale) as in the solver: mean abs deviation of S/(Q+G) plus 0.002 * that of R
    double mS = 0, mR = 0; for (size_t i = 0; i < (size_t)n * n; i++) { mS += S[i]; mR += R[i]; } mS /= (double)n * n; mR /= (double)n * n;
    double aS = 0, aR = 0; for (size_t i = 0; i < (size_t)n * n; i++) { aS += fabs(S[i] - mS); aR += fabs(R[i] - mR); } aS /= (double)n * n; aR /= (double)n * n;
    double base = aS * invQG + 0.002 * aR, tau = tauK * base;
    printf("n=%d F=%.6f C/B=%.5f base=%.3g tau=%.3g\n", n, F0, (double)C0 / B, base, tau);
    // ---- level 1: all moves
    struct L1 { int a, len, q; double dF; ll dC; };
    vector<L1> l1; ll nEval = 0; double best1 = -1e9;
    for (int len = 1; len <= Lmax; len++) for (int a = 1; a + len - 1 <= n; a++) for (int q = 0; q <= n; q++) {
        double dF; ll dC; nEval++;
        if (!evalMove(a, len, q, dF, dC)) continue;
        best1 = max(best1, dF);
        if (dF > -tau) l1.push_back({a, len, q, dF, dC});
    }
    printf("level1: %lld moves evaluated, best dF %.3g (%.4f%%), kept %zu with dF > -tau\n", nEval, best1, 100 * best1, l1.size());
    // ---- level 2: exhaustive linked
    ll n2 = 0, imp2 = 0; double best2 = -1e9; vector<pair<double, array<int, 7>>> top2;
    for (auto& m1 : l1) {
        Mv inv = applyMove(m1.a, m1.len, m1.q, m1.dC);
        Mv done{m1.a, m1.len, m1.q};
        int ed[3]; createdEdges(done, ed);
        set<pair<int, int>> segs;
        for (int k = 0; k < 3; k++) { int x = ed[k]; // edge between positions x and x+1
            for (int len = 1; len <= Lmax; len++) {
                if (x + 1 >= 1 && x + len <= n) segs.insert({x + 1, len});  // segment starting at x+1
                if (x - len + 1 >= 1 && x <= n) segs.insert({x - len + 1, len}); // segment ending at x
            } }
        int ns = (m1.q > m1.a + m1.len - 1) ? m1.q - m1.len + 1 : m1.q + 1; // new start of the first segment
        for (auto [a, len] : segs) { if (a <= ns + m1.len - 1 && a + len - 1 >= ns) continue;
          for (int q = 0; q <= n; q++) {
            double dF; ll dC; n2++;
            if (!evalMove(a, len, q, dF, dC)) continue;
            double tot = m1.dF + dF;
            if (tot > best2) best2 = tot;
            if (tot > 1e-12) imp2++;
            if (tot > -tau) { top2.push_back({tot, {m1.a, m1.len, m1.q, a, len, q, (int)(dC & 0x7fffffff)}}); }
        } }
        applyMove(inv.a, inv.len, inv.q, -m1.dC);
    }
    printf("level2 (linked, exhaustive): %lld evaluated, %lld improving pairs, best %.3g (%.4f%%)\n", n2, imp2, best2, 100 * best2);
    // ---- beam deeper: states = sequences of moves; expand from best partial sums
    sort(top2.begin(), top2.end(), [](auto& x, auto& y) { return x.first > y.first; });
    struct St { double g; vector<Mv> mv; vector<ll> dc; vector<int> ag; };
    vector<St> beam;
    for (size_t i = 0; i < top2.size() && (int)beam.size() < beamW; i++) {
        auto& t = top2[i].second; St s; s.g = top2[i].first;
        // recompute dCs by re-evaluation
        double d1; ll c1; evalMove(t[0], t[1], t[2], d1, c1); Mv i1 = applyMove(t[0], t[1], t[2], c1);
        double d2; ll c2; bool ok = evalMove(t[3], t[4], t[5], d2, c2);
        applyMove(i1.a, i1.len, i1.q, -c1);
        if (!ok) continue;
        s.mv = {{t[0], t[1], t[2]}, {t[3], t[4], t[5]}}; s.dc = {c1, c2};
        { Mv j1 = applyMove(t[0], t[1], t[2], c1); for (int u = t[3]; u < t[3] + t[4]; u++) s.ag.push_back(p[u]); applyMove(j1.a, j1.len, j1.q, -c1); }
        { for (int u = t[0]; u < t[0] + t[1]; u++) s.ag.push_back(p[u]); }
        beam.push_back(s);
    }
    double bestAll = max(best2, best1); int bestDepth = best2 > best1 ? 2 : 1;
    for (int d = 3; d <= beamD && !beam.empty(); d++) {
        vector<St> nb; ll nev = 0, imp = 0; double bd = -1e9;
        for (auto& s : beam) {
            vector<Mv> invs;
            for (size_t k = 0; k < s.mv.size(); k++) invs.push_back(applyMove(s.mv[k].a, s.mv[k].len, s.mv[k].q, s.dc[k]));
            int ed[3]; createdEdges(s.mv.back(), ed);
            set<pair<int, int>> segs;
            for (int k = 0; k < 3; k++) { int x = ed[k];
                for (int len = 1; len <= Lmax; len++) {
                    if (x + 1 >= 1 && x + len <= n) segs.insert({x + 1, len});
                    if (x - len + 1 >= 1 && x <= n) segs.insert({x - len + 1, len}); } }
            set<int> moved; for (size_t k = 0; k < s.mv.size(); k++) { /* agents moved: positions after the whole chain are unknown, so track by agent */ }
            for (auto& ag : s.ag) moved.insert(ag);
            for (auto [a, len] : segs) { bool tb = false; for (int t = a; t < a + len; t++) if (moved.count(p[t])) tb = true; if (tb) continue;
              for (int q = 0; q <= n; q++) {
                double dF; ll dC; nev++;
                if (!evalMove(a, len, q, dF, dC)) continue;
                double tot = s.g + dF; bd = max(bd, tot);
                if (tot > 1e-12) imp++;
                if (tot > -tau) { St t = s; t.g = tot; t.mv.push_back({a, len, q}); t.dc.push_back(dC); for (int u = a; u < a + len; u++) t.ag.push_back(p[u]); nb.push_back(t);
                    if (nb.size() > (size_t)beamW * 8) { nth_element(nb.begin(), nb.begin() + beamW, nb.end(), [](auto& x, auto& y) { return x.g > y.g; }); nb.resize(beamW); } }
            } }
            for (int k = (int)invs.size() - 1; k >= 0; k--) applyMove(invs[k].a, invs[k].len, invs[k].q, -s.dc[k]);
        }
        sort(nb.begin(), nb.end(), [](auto& x, auto& y) { return x.g > y.g; });
        if ((int)nb.size() > beamW) nb.resize(beamW);
        if (bd > bestAll) { bestAll = bd; bestDepth = d; }
        printf("depth %d (beam %d): %lld evaluated, %lld improving, best %.3g (%.4f%%)\n", d, (int)beam.size(), nev, imp, bd, 100 * bd);
        beam.swap(nb);
    }
    // sanity: exact re-evaluation of the best level-2 chain if improving
    if (!top2.empty() && top2[0].first > 0) {
        auto& t = top2[0].second; vector<int> q0 = p;
        double d1; ll c1; evalMove(t[0], t[1], t[2], d1, c1); applyMove(t[0], t[1], t[2], c1);
        double d2; ll c2; evalMove(t[3], t[4], t[5], d2, c2); applyMove(t[3], t[4], t[5], c2);
        double F1, G1, E1; ll C1; exact(p, F1, C1, G1, E1);
        printf("exact check of best depth-2 chain: dF %.4f%% (linear %.4f%%), feasible %d, C<=B %d\n", 100 * (F1 - F0), 100 * top2[0].first, (int)feasibleFull(p), (int)(C1 <= B));
        p = q0; rebuild(); curC = C0;
    }
    printf("summary: best chain gain %.4f%% at depth %d\n", 100 * bestAll, bestDepth);
}
