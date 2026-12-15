// Exhaustive optimum for small N (independent of the solver): DFS over all permutations that satisfy the
// ORIGINAL windows and precedence; budget checked exactly (Cost <= B); score computed like local_scorer.cpp.
// usage: brute INSTANCE  -> prints "opt <points> feasible <count> nopt <count within 1e-12> order <perm>"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef long double ld;
int n; ll L0, B; vector<ld> q; vector<ll> O, pin, pout; vector<vector<ld>> S, R;
vector<int> lft, rgt; vector<vector<int>> preds; ld qsum = 0;
int perm[32]; bool used[32]; ld bestPts = -1; vector<int> bestPerm; ll feas = 0, nopt = 0;
vector<ld> allPts;
void dfs(int k, ll cost, ll ctx, ld g, ld e) {
    if (k == n) {
        if (cost > B) return;
        feas++;
        ld upper = qsum + 100.0L * (n - 1);
        ld quality = upper == 0 ? 1 : (qsum + g) / upper;
        ld pts = 100.0L * quality * expl(-(ld)cost / B) * expl(-0.002L * e);
        if (pts > bestPts * (1 + 1e-12L)) { bestPts = pts; bestPerm.assign(perm, perm + n); nopt = 1; }
        else if (pts >= bestPts * (1 - 1e-12L)) nopt++;
        return;
    }
    for (int j = 0; j < n; j++) if (!used[j]) {
        int pos = k + 1;
        if (pos < lft[j] || pos > rgt[j]) continue;
        bool ok = true; for (int u : preds[j]) if (!used[u]) { ok = false; break; }
        if (!ok) continue;
        ll c2 = cost + pin[j] * ctx + pout[j] * O[j];
        if (c2 > B) continue;  // costs only grow
        ld g2 = g, e2 = e; if (k > 0) { g2 += S[perm[k - 1]][j]; e2 += R[perm[k - 1]][j]; }
        used[j] = true; perm[k] = j;
        dfs(k + 1, c2, ctx + O[j], g2, e2);
        used[j] = false;
    }
}
int main(int argc, char** argv) {
    ifstream in(argv[1]);
    in >> n >> L0 >> B; q.resize(n); O.resize(n); pin.resize(n); pout.resize(n);
    for (int i = 0; i < n; i++) { in >> q[i] >> O[i] >> pin[i] >> pout[i]; qsum += q[i]; }
    S.assign(n, vector<ld>(n)); R.assign(n, vector<ld>(n));
    for (auto& r : S) for (auto& x : r) in >> x;
    for (auto& r : R) for (auto& x : r) in >> x;
    int m; in >> m; preds.assign(n, {});
    for (int t = 0; t < m; t++) { int u, v; in >> u >> v; preds[v - 1].push_back(u - 1); }
    lft.resize(n); rgt.resize(n); for (int i = 0; i < n; i++) in >> lft[i] >> rgt[i];
    dfs(0, 0, L0, 0, 0);
    printf("opt %.10Lf feasible %lld nopt %lld order", bestPts, feas, nopt);
    for (int x : bestPerm) printf(" %d", x + 1);
    printf("\n");
}
