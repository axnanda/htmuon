// Exact optimality certificate with the budget handled exactly (N <= ~16).
// For G0 = G(sol): F(pi) <= ln(Q+G0) - G0/(Q+G0) + [ G/(Q+G0) - 0.002E - C/B ]  for every pi (concavity of ln).
// The bracket is maximised exactly over windows + precedence + C <= B by a label DP over (subset, last) with
// Pareto labels (C up, v = lam*G - 0.002E down); cost pruning with an exact lower bound for the remaining agents.
// If max bracket == bracket(sol) the solver's order is optimal. Otherwise G0 is updated (Dinkelbach) until fixed point.
// usage: dplabel INSTANCE SOLVER_OUTPUT
#include <bits/stdc++.h>
using namespace std; typedef long long ll; typedef long double ld;
int n; ll L0, B; vector<ll> O, pin, pout; vector<vector<double>> S, R; ld Q = 0; vector<int> lo, hi; vector<unsigned> predm;
struct Lab { ll c; double v, g, e; int prevLast; int prevIdx; };
ld evalF(const vector<int>& p, ll& c, ld& g, ld& e, bool& ok) {
    ok = true; c = 0; g = 0; e = 0; ll ctx = L0; unsigned used = 0;
    for (int k = 0; k < n; k++) { int a = p[k]; if (k + 1 < lo[a] || k + 1 > hi[a] || (predm[a] & ~used)) ok = false;
        used |= 1u << a; c += pin[a] * ctx + pout[a] * O[a]; ctx += O[a]; if (k) { g += S[p[k-1]][a]; e += R[p[k-1]][a]; } }
    if (c > B) ok = false; return logl(Q + g) - (ld)c / B - 0.002L * e;
}
vector<ll> osum; vector<ll> minRest;  // exact min cost of the agents NOT in s, placed after s, ignoring constraints (Smith)
int main(int argc, char** argv) {
    ifstream in(argv[1]); in >> n >> L0 >> B; O.resize(n); pin.resize(n); pout.resize(n);
    for (int i = 0; i < n; i++) { ld q; in >> q >> O[i] >> pin[i] >> pout[i]; Q += q; }
    S.assign(n, vector<double>(n)); R.assign(n, vector<double>(n));
    for (auto& r : S) for (auto& x : r) in >> x; for (auto& r : R) for (auto& x : r) in >> x;
    int m; in >> m; predm.assign(n, 0); for (int t = 0; t < m; t++) { int u, v; in >> u >> v; predm[v - 1] |= 1u << (u - 1); }
    lo.resize(n); hi.resize(n); for (int i = 0; i < n; i++) in >> lo[i] >> hi[i];
    vector<int> ps(n); { ifstream so(argv[2]); for (auto& x : ps) { so >> x; x--; } }
    size_t N = (size_t)1 << n; osum.assign(N, 0); for (size_t s = 1; s < N; s++) osum[s] = osum[s & (s - 1)] + O[__builtin_ctzll(s)];
    vector<int> smith(n); iota(smith.begin(), smith.end(), 0);
    sort(smith.begin(), smith.end(), [](int a, int b) { return (__int128)O[a] * pin[b] < (__int128)O[b] * pin[a]; });
    minRest.assign(N, 0);
    for (size_t s = 0; s < N; s++) { ll ctx = L0 + osum[s], c = 0; for (int a : smith) if (!(s >> a & 1)) { c += pin[a] * ctx + pout[a] * O[a]; ctx += O[a]; } minRest[s] = c; }
    ll cs; ld gs, es; bool oks; ld Fs = evalF(ps, cs, gs, es, oks);
    ld G0 = gs; ld bestF = oks ? Fs : -1e30L; vector<int> bestP = ps; ld UB = 1e30L; long long maxLabels = 0;
    for (int it = 0; it < 8; it++) {
        double lam = (double)(1.0L / (Q + G0)), iB = 1.0 / (double)B;
        vector<vector<Lab>> L(N * n);
        for (int j = 0; j < n; j++) if (!predm[j] && lo[j] <= 1) { ll c = pin[j] * L0 + pout[j] * O[j]; size_t s = (size_t)1 << j;
            if (c + minRest[s] <= B) L[s * n + j].push_back({c, 0, 0, 0, -1, -1}); }
        long long tot = 0;
        for (size_t s = 1; s < N; s++) { int k = __builtin_popcountll(s); if (k == n) continue; ll ctx = L0 + osum[s];
            for (int last = 0; last < n; last++) { auto& vec = L[s * n + last]; if (vec.empty()) continue;
                // Pareto filter: sort by cost asc, keep strictly increasing v
                vector<int> idx(vec.size()); iota(idx.begin(), idx.end(), 0);
                sort(idx.begin(), idx.end(), [&](int a, int b) { return vec[a].c != vec[b].c ? vec[a].c < vec[b].c : vec[a].v > vec[b].v; });
                vector<Lab> keep; double bv = -1e300; for (int t : idx) if (vec[t].v > bv + 1e-13) { keep.push_back(vec[t]); bv = vec[t].v; }
                vec.swap(keep); tot += vec.size();
                for (int j = 0; j < n; j++) { if (s >> j & 1) continue; if ((predm[j] & ~s) || k + 1 < lo[j] || k + 1 > hi[j]) continue;
                    size_t ns = s | ((size_t)1 << j); ll dc = pin[j] * ctx + pout[j] * O[j];
                    double dv = lam * S[last][j] - 0.002 * R[last][j];
                    auto& dst = L[ns * n + j];
                    for (int t = 0; t < (int)vec.size(); t++) { const Lab& a = vec[t]; ll c = a.c + dc; if (c + minRest[ns] > B) break;
                        dst.push_back({c, a.v + dv, a.g + S[last][j], a.e + R[last][j], last, t}); } } } }
        maxLabels = max(maxLabels, tot);
        // best final label for the bracket objective
        size_t full = N - 1; double best = -1e300; int bl = -1, bi = -1;
        for (int l = 0; l < n; l++) for (int t = 0; t < (int)L[full * n + l].size(); t++) { auto& a = L[full * n + l][t];
            double val = a.v - (double)a.c * iB; if (val > best) { best = val; bl = l; bi = t; } }
        if (bl < 0) { printf("nofeasible\n"); return 0; }
        // reconstruct (labels at intermediate states were Pareto-filtered in place; indices refer to filtered vectors)
        vector<int> ord; size_t s = full; int l = bl, t = bi;
        while (l >= 0) { ord.push_back(l); auto& a = L[s * n + l][t]; int pl = a.prevLast, pt = a.prevIdx; s &= ~((size_t)1 << l); l = pl; t = pt; }
        reverse(ord.begin(), ord.end());
        ld ub = logl(Q + G0) - G0 / (Q + G0) + (ld)best; UB = min(UB, ub);
        ll c; ld g, e; bool ok; ld F = evalF(ord, c, g, e, ok);
        if (ok && F > bestF + 1e-15L) { bestF = F; bestP = ord; }
        if (UB <= bestF + 1e-11L) break;
        if (fabsl(g - G0) < 1e-9L) break; G0 = g;
    }
    ld U = Q + 100.0L * (n - 1); auto pts = [&](ld F) { return F < -1e29 ? 0.0L : 100.0L * expl(F) / U; };
    printf("sol %.10Lf dpbest %.10Lf ub %.10Lf solvalid %d verdict %s labels %lld\n", pts(Fs), pts(bestF), pts(UB), (int)oks,
           (oks && bestF <= Fs + 1e-12L) ? (UB <= Fs + 1e-11L ? "OPTIMAL_CERT" : "NOCERT") : "SOL_SUBOPT", maxLabels);
}
