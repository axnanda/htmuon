// Exact optimality check (N <= ~18): DP over (subset, last) with labels (C, G, E) of partial orders.
// Label a dominates b (same subset, same last) if C_a <= C_b, G_a >= G_b and -C_a/B-0.002E_a >= -C_b/B-0.002E_b:
// any completion x gives F(a+x) >= F(b+x) and a+x is budget-feasible whenever b+x is (future terms depend only on
// the subset and the last agent). A label is pruned when an optimistic completion cannot beat F(sol) (+1e-12):
// G_x <= sum_{j not in S} maxIn[j], E_x >= sum minInR[j], C_x >= exact unconstrained (Smith) minimum of the rest.
// Output: OPTIMAL_CERT (no order beats the solver's) or SOL_SUBOPT with the better value.
// usage: dpexact INSTANCE SOLVER_OUTPUT
#include <bits/stdc++.h>
using namespace std; typedef long long ll; typedef long double ld;
int n; ll L0, B; vector<ll> O, pin, pout; vector<vector<double>> S, R; ld Q = 0; vector<int> lo, hi; vector<unsigned> predm;
struct Lab { ll c; double g, e; unsigned __int128 p; };
int main(int argc, char** argv) {
    ifstream in(argv[1]); in >> n >> L0 >> B; O.resize(n); pin.resize(n); pout.resize(n);
    for (int i = 0; i < n; i++) { ld q; in >> q >> O[i] >> pin[i] >> pout[i]; Q += q; }
    S.assign(n, vector<double>(n)); R.assign(n, vector<double>(n));
    for (auto& r : S) for (auto& x : r) in >> x; for (auto& r : R) for (auto& x : r) in >> x;
    int m; in >> m; predm.assign(n, 0); for (int t = 0; t < m; t++) { int u, v; in >> u >> v; predm[v - 1] |= 1u << (u - 1); }
    lo.resize(n); hi.resize(n); for (int i = 0; i < n; i++) in >> lo[i] >> hi[i];
    vector<int> ps(n); { ifstream so(argv[2]); for (auto& x : ps) { so >> x; x--; } }
    // exact score of the solver's order
    ld Fs; bool oks = true; { ll c = 0, ctx = L0; ld g = 0, e = 0; unsigned used = 0;
        for (int k = 0; k < n; k++) { int a = ps[k]; if (a < 0 || a >= n || (used >> a & 1) || k + 1 < lo[a] || k + 1 > hi[a] || (predm[a] & ~used)) oks = false;
            if (a < 0 || a >= n) { a = 0; } used |= 1u << a; c += pin[a] * ctx + pout[a] * O[a]; ctx += O[a]; if (k) { g += S[ps[k-1]][a]; e += R[ps[k-1]][a]; } }
        if (c > B) oks = false; Fs = logl(Q + g) - (ld)c / B - 0.002L * e; }
    double target = oks ? (double)Fs + 1e-12 : -1e300;
    size_t N = (size_t)1 << n;
    vector<double> maxIn(n, 0), minInR(n, 1e9);
    for (int j = 0; j < n; j++) for (int i = 0; i < n; i++) if (i != j) { maxIn[j] = max(maxIn[j], S[i][j]); minInR[j] = min(minInR[j], R[i][j]); }
    vector<ll> osum(N, 0); vector<double> gx(N, 0), ex(N, 0); vector<ll> minRest(N, 0);
    for (size_t s = 1; s < N; s++) { int j = __builtin_ctzll(s); osum[s] = osum[s & (s - 1)] + O[j]; }
    vector<int> smith(n); iota(smith.begin(), smith.end(), 0);
    sort(smith.begin(), smith.end(), [](int a, int b) { return (__int128)O[a] * pin[b] < (__int128)O[b] * pin[a]; });
    for (size_t s = 0; s < N; s++) { ll ctx = L0 + osum[s], c = 0; double g = 0, e = 0;
        for (int a : smith) if (!(s >> a & 1)) { c += pin[a] * ctx + pout[a] * O[a]; ctx += O[a]; g += maxIn[a]; e += minInR[a]; }
        minRest[s] = c; gx[s] = g; ex[s] = e; }
    const double iB = 1.0 / (double)B;
    auto optimistic = [&](size_t s, const Lab& a) { return log((double)Q + a.g + gx[s]) - (double)(a.c + minRest[s]) * iB - 0.002 * (a.e + ex[s]); };
    vector<vector<Lab>> L(N * n); long long peak = 0, created = 0;
    for (int j = 0; j < n; j++) if (!predm[j] && lo[j] <= 1) { size_t s = (size_t)1 << j; Lab a{pin[j] * L0 + pout[j] * O[j], 0, 0, (unsigned __int128)j};
        if (a.c + minRest[s] <= B && optimistic(s, a) > target) L[s * n + j].push_back(a); }
    double bestF = -1e300; unsigned __int128 bestP = 0;
    for (size_t s = 1; s < N; s++) { int k = __builtin_popcountll(s); ll ctx = L0 + osum[s];
        for (int last = 0; last < n; last++) { auto& vec = L[s * n + last]; if (vec.empty()) continue;
            // dominance filter (O(k^2), labels are few after bound pruning)
            sort(vec.begin(), vec.end(), [](const Lab& a, const Lab& b) { return a.c != b.c ? a.c < b.c : a.g > b.g; });
            vector<Lab> keep;
            for (auto& b : vec) { bool dom = false; double hb = -(double)b.c * iB - 0.002 * b.e;
                for (auto& a : keep) if (a.c <= b.c && a.g >= b.g && -(double)a.c * iB - 0.002 * a.e >= hb) { dom = true; break; }
                if (!dom) keep.push_back(b); }
            vec.swap(keep); peak = max(peak, (long long)vec.size());
            if (k == n) { for (auto& a : vec) { double f = log((double)Q + a.g) - (double)a.c * iB - 0.002 * a.e; if (f > bestF) { bestF = f; bestP = a.p; } } vector<Lab>().swap(vec); continue; }
            for (int j = 0; j < n; j++) { if (s >> j & 1) continue; if ((predm[j] & ~s) || k + 1 < lo[j] || k + 1 > hi[j]) continue;
                size_t ns = s | ((size_t)1 << j); ll dc = pin[j] * ctx + pout[j] * O[j]; auto& dst = L[ns * n + j];
                for (auto& a : vec) { Lab b{a.c + dc, a.g + S[last][j], a.e + R[last][j], (a.p << 5) | (unsigned __int128)j};
                    if (b.c + minRest[ns] > B) continue; if (optimistic(ns, b) <= target) continue; dst.push_back(b); created++; } }
            vector<Lab>().swap(vec); } }
    ld U = Q + 100.0L * (n - 1); auto pts = [&](ld F) { return 100.0L * expl(F) / U; };
    if (!oks) printf("sol INVALID better %.10Lf verdict SOL_SUBOPT\n", bestF > -1e299 ? pts(bestF) : 0.0L);
    else if (bestF > -1e299) printf("sol %.10Lf better %.10Lf verdict SOL_SUBOPT labels %lld peak %lld\n", pts(Fs), pts(bestF), created, peak);
    else printf("sol %.10Lf verdict OPTIMAL_CERT labels %lld peak %lld\n", pts(Fs), created, peak);
    if (bestF > -1e299 && getenv("ORDOUT")) { FILE* f = fopen(getenv("ORDOUT"), "w"); vector<int> o; auto p = bestP; for (int k = 0; k < n; k++) { o.push_back((int)(p & 31)); p >>= 5; }
        for (int k = n - 1; k >= 0; k--) fprintf(f, "%d%c", o[k] + 1, k ? ' ' : '\n'); fclose(f); }
}
