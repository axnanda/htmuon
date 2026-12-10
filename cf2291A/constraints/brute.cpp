// Brute-force reference for tiny instances (N <= ~11): enumerates every order that satisfies windows + precedence,
// reports the exact optimum (official scoring formula), feasibility counts and the minimum cost.
// usage: brute INSTANCE [SOLVER_OUTPUT]
// prints one line:  n=.. best=<pts> sol=<pts|-1 if invalid|-2 if no output given> nwp=<#orders valid for windows+prec>
//                   nbud=<#orders also within budget> mincost=<min cost over nwp orders> B=<budget>  then "order: ..." (best)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef long double ld;
static int n; static ll L0, B; static vector<ld> Q; static vector<ll> O, PI, PO_;
static vector<vector<ld>> S, R; static vector<int> lo, hi; static vector<unsigned> predMask;
static ld Qsum, bestPts = -1; static vector<int> cur, bestOrd; static ll nwp = 0, nbud = 0, minCost = LLONG_MAX;
static void dfs(int k, unsigned used, ll ctx, ll cost, ld G, ld E) {
    if (k > n) {
        nwp++; if (cost < minCost) minCost = cost;
        if (cost <= B) { nbud++; ld U = Qsum + 100.0L * (n - 1); ld q = U == 0 ? 1 : (Qsum + G) / U;
            ld pts = 100.0L * q * expl(-(ld)cost / B) * expl(-0.002L * E); if (pts > bestPts) { bestPts = pts; bestOrd = cur; } }
        return;
    }
    for (int a = 0; a < n; a++) if (!(used >> a & 1) && hi[a] < k) return; // someone missed the deadline
    for (int a = 0; a < n; a++) if (!(used >> a & 1) && lo[a] <= k && k <= hi[a] && (predMask[a] & ~used) == 0) {
        cur[k - 1] = a; ld g = G, e = E; if (k > 1) { g += S[cur[k - 2]][a]; e += R[cur[k - 2]][a]; }
        dfs(k + 1, used | 1u << a, ctx + O[a], cost + PI[a] * ctx + PO_[a] * O[a], g, e);
    }
}
int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: brute INSTANCE [OUTPUT]\n"); return 2; }
    ifstream in(argv[1]); in >> n >> L0 >> B; if (n > 12) { fprintf(stderr, "n too large\n"); return 2; }
    Q.resize(n); O.resize(n); PI.resize(n); PO_.resize(n); Qsum = 0;
    for (int i = 0; i < n; i++) { in >> Q[i] >> O[i] >> PI[i] >> PO_[i]; Qsum += Q[i]; }
    S.assign(n, vector<ld>(n)); R.assign(n, vector<ld>(n));
    for (auto &r : S) for (auto &x : r) in >> x; for (auto &r : R) for (auto &x : r) in >> x;
    int m; in >> m; predMask.assign(n, 0); vector<pair<int,int>> ed(m);
    for (auto &e : ed) { in >> e.first >> e.second; e.first--; e.second--; predMask[e.second] |= 1u << e.first; }
    lo.resize(n); hi.resize(n); for (int i = 0; i < n; i++) in >> lo[i] >> hi[i];
    cur.assign(n, 0); dfs(1, 0, L0, 0, 0, 0);
    ld solPts = -2;
    if (argc >= 3) {
        ifstream out(argv[2]); vector<int> p(n), ps(n, -1); bool ok = true; 
        for (int k = 0; k < n && ok; k++) { ll v; if (!(out >> v) || v < 1 || v > n || ps[v - 1] >= 0) { ok = false; break; } p[k] = (int)v - 1; ps[v - 1] = k; if (k + 1 < lo[v - 1] || k + 1 > hi[v - 1]) ok = false; }
        string extra; if (ok && (out >> extra)) ok = false;
        if (ok) for (auto &e : ed) if (ps[e.first] >= ps[e.second]) ok = false;
        if (ok) { ll ctx = L0, cost = 0; ld G = 0, E = 0; for (int k = 0; k < n; k++) { int a = p[k]; cost += PI[a] * ctx + PO_[a] * O[a]; ctx += O[a]; if (k) { G += S[p[k - 1]][a]; E += R[p[k - 1]][a]; } }
            if (cost > B) ok = false; else { ld U = Qsum + 100.0L * (n - 1); ld q = U == 0 ? 1 : (Qsum + G) / U; solPts = 100.0L * q * expl(-(ld)cost / B) * expl(-0.002L * E); } }
        if (!ok) solPts = -1;
    }
    printf("n=%d best=%.10Lf sol=%.10Lf nwp=%lld nbud=%lld mincost=%lld B=%lld\n", n, bestPts, solPts, nwp, nbud, minCost == LLONG_MAX ? -1 : minCost, B);
    printf("order:"); for (int a : bestOrd) printf(" %d", a + 1); printf("\n");
    return 0;
}
