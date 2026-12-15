// Exact upper bound / optimality certificate for N <= ~20 (independent of the solver).
// F(pi) = ln(Q+G) - C/B - 0.002E.  For any G0 and mu >= 0, every budget-feasible pi satisfies
//   F(pi) <= ln(Q+G0) - G0/(Q+G0) + mu + max_{pi' in windows+precedence} [ G/(Q+G0) - 0.002E - (1+mu) C/B ]
// (concavity of ln; Lagrangian relaxation of C <= B).  The inner max is a Held-Karp DP over (subset, last).
// usage: dpbound INSTANCE SOLVER_OUTPUT  -> prints Fsol, best UB, best feasible order found by the DP, verdict
#include <bits/stdc++.h>
using namespace std; typedef long long ll; typedef long double ld;
int n; ll L0, B; vector<ld> O_, pin_, pout_; vector<ll> O, pin, pout; vector<vector<double>> S, R; ld Q = 0;
vector<int> lo, hi; vector<unsigned> predm;
ld evalF(const vector<int>& p, ll& c, ld& g, ld& e, bool& ok) {
    ok = true; c = 0; g = 0; e = 0; ll ctx = L0; unsigned used = 0;
    for (int k = 0; k < n; k++) { int a = p[k]; if (k + 1 < lo[a] || k + 1 > hi[a] || (predm[a] & ~used)) ok = false;
        used |= 1u << a; c += pin[a] * ctx + pout[a] * O[a]; ctx += O[a]; if (k) { g += S[p[k-1]][a]; e += R[p[k-1]][a]; } }
    if (c > B) ok = false;
    return logl(Q + g) - (ld)c / B - 0.002L * e;
}
vector<double> dp; vector<ll> osum;
// returns inner max value and the argmax order
double runDP(double lam, double cm, vector<int>& order) {
    size_t N = (size_t)1 << n; dp.assign(N * n, -1e300);
    for (int j = 0; j < n; j++) if (!predm[j] && lo[j] <= 1)
        dp[((size_t)1 << j) * n + j] = -cm * (double)(pin[j] * L0 + pout[j] * O[j]);
    for (size_t s = 1; s < N; s++) {
        int k = __builtin_popcountll(s); if (k == n) continue;
        double ctx = (double)(L0 + osum[s]);
        for (int last = 0; last < n; last++) { double v = dp[s * n + last]; if (v < -1e299) continue;
            for (int j = 0; j < n; j++) { if (s >> j & 1) continue; if ((predm[j] & ~s) || k + 1 < lo[j] || k + 1 > hi[j]) continue;
                double nv = v + lam * S[last][j] - 0.002 * R[last][j] - cm * ((double)pin[j] * ctx + (double)(pout[j] * O[j]));
                double& t = dp[(s | ((size_t)1 << j)) * n + j]; if (nv > t) t = nv; } } }
    size_t full = N - 1; int bl = -1; double bv = -1e300;
    for (int l = 0; l < n; l++) if (dp[full * n + l] > bv) { bv = dp[full * n + l]; bl = l; }
    order.clear(); if (bl < 0) return bv;
    size_t s = full; int last = bl; order.push_back(last);
    while (__builtin_popcountll(s) > 1) {
        size_t ps = s & ~((size_t)1 << last); int k = __builtin_popcountll(ps); double ctx = (double)(L0 + osum[ps]); int found = -1;
        for (int pr = 0; pr < n; pr++) { double v = dp[ps * n + pr]; if (v < -1e299) continue;
            double nv = v + lam * S[pr][last] - 0.002 * R[pr][last] - cm * ((double)pin[last] * ctx + (double)(pout[last] * O[last]));
            if (fabs(nv - dp[s * n + last]) <= 1e-12 * max(1.0, fabs(nv))) { found = pr; break; } }
        (void)k; if (found < 0) break; s = ps; last = found; order.push_back(last); }
    reverse(order.begin(), order.end()); return bv;
}
int main(int argc, char** argv) {
    ifstream in(argv[1]); in >> n >> L0 >> B; O.resize(n); pin.resize(n); pout.resize(n);
    for (int i = 0; i < n; i++) { ld q; in >> q >> O[i] >> pin[i] >> pout[i]; Q += q; }
    S.assign(n, vector<double>(n)); R.assign(n, vector<double>(n));
    for (auto& r : S) for (auto& x : r) in >> x; for (auto& r : R) for (auto& x : r) in >> x;
    int m; in >> m; predm.assign(n, 0); for (int t = 0; t < m; t++) { int u, v; in >> u >> v; predm[v - 1] |= 1u << (u - 1); }
    lo.resize(n); hi.resize(n); for (int i = 0; i < n; i++) in >> lo[i] >> hi[i];
    vector<int> ps(n); { ifstream so(argv[2]); for (auto& x : ps) { so >> x; x--; } }
    osum.assign((size_t)1 << n, 0); for (size_t s = 1; s < osum.size(); s++) { int j = __builtin_ctzll(s); osum[s] = osum[s & (s - 1)] + O[j]; }
    ll cs; ld gs, es; bool oks; ld Fs = evalF(ps, cs, gs, es, oks);
    ld bestUB = 1e30, bestFeasF = oks ? Fs : -1e30; vector<int> bestFeas = ps;
    ld G0 = oks ? gs : 50.0L * (n - 1);
    // Dinkelbach-style refinement of G0, small grid over mu (budget multiplier)
    for (int it = 0; it < 6; it++) {
        bool improved = false;
        for (double mu : {0.0, 0.05, 0.2, 0.5, 1.0, 2.0, 5.0, 20.0, 100.0}) {
            vector<int> ord; double lam = (double)(1.0L / (Q + G0)); double cm = (1.0 + mu) / (double)B;
            double inner = runDP(lam, cm, ord);
            if ((int)ord.size() != n) { continue; }
            ld ub = logl(Q + G0) - G0 / (Q + G0) + mu + inner;
            bestUB = min(bestUB, ub);
            ll c; ld g, e; bool ok; ld F = evalF(ord, c, g, e, ok);
            if (ok && F > bestFeasF + 1e-15L) { bestFeasF = F; bestFeas = ord; improved = true; }
            if (mu == 0.0 && c <= B) break;   // budget not binding: larger mu cannot help
        }
        if (bestUB <= bestFeasF + 1e-12L) break;
        ld ng = 0; for (int k = 1; k < n; k++) ng += S[bestFeas[k-1]][bestFeas[k]];
        if (!improved && fabsl(ng - G0) < 1e-9L) break;
        G0 = ng;
    }
    ld U = Q + 100.0L * (n - 1);
    auto pts = [&](ld F) { return F < -1e29 ? 0.0L : 100.0L * expl(F) / U; };
    printf("sol %.10Lf dpbest %.10Lf ub %.10Lf solvalid %d verdict %s\n", pts(Fs), pts(bestFeasF), pts(bestUB), (int)oks,
           (oks && bestFeasF <= Fs + 1e-12L) ? (bestUB <= Fs + 1e-11L ? "OPTIMAL_CERT" : "NOCERT") : "SOL_SUBOPT");
}
