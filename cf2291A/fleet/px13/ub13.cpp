// ub13: upper bound on the points of an instance (and evaluation of given outputs).
// usage: ub13 INSTANCE [OUTPUT...]
// Objective: F = ln(Q+G) - 0.002E - C/B, points = 100/U exp(F).
//  * ln(Q+G) <= ln(Q+G*) + (G-G*)/(Q+G*) for any G* (concavity), minimised over a grid of G*.
//  * C(pi) - C(Smith) = sum over pairs ordered against the Smith ratio of D_ij = |O_i pin_j - O_j pin_i| (exact).
//    Each adjacency i->j of pi forces inversions; we charge every edge a share that can never exceed the true total:
//      - i,j themselves inverted (key_i > key_j): pair {i,j}, weight wa
//      - key_i < key_j: every k with key strictly between is before i or after j, so pair {k,i} or {j,k} is inverted:
//        min(D_ki, D_jk), weight wb.   A pair {x,y} can be claimed by the adjacent edge itself (wa) and by at most 4
//        "between" uses (in/out edge of x and of y), so wa + 4 wb <= 1 keeps the bound valid.
//  * edges that no feasible order can contain (precedence / windows) are forbidden; the Hamiltonian path is relaxed
//    to an assignment (cycle cover) on N+1 nodes with a dummy node.
// Prints the bound for (wa,wb) = (1,0), (0.5,0.125), (0,0.25) and the smallest one, plus the assignment's S/e, R/e.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n; ll L0, B; vector<double> Q; vector<ll> O, PI, PO;
vector<vector<double>> S, R; vector<pair<int,int>> prec; vector<int> lo, hi;
double hungarianMax(const vector<vector<double>>& w, vector<int>& match) { // maximise sum w[i][match[i]], square
    int m = w.size(); const double INF = 1e18;
    vector<double> u(m + 1), v(m + 1); vector<int> p(m + 1), way(m + 1);
    for (int i = 1; i <= m; i++) {
        p[0] = i; int j0 = 0; vector<double> minv(m + 1, INF); vector<char> used(m + 1, 0);
        do {
            used[j0] = 1; int i0 = p[j0], j1 = 0; double delta = INF;
            for (int j = 1; j <= m; j++) if (!used[j]) {
                double cur = -w[i0 - 1][j - 1] - u[i0] - v[j];
                if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                if (minv[j] < delta) { delta = minv[j]; j1 = j; }
            }
            for (int j = 0; j <= m; j++) if (used[j]) { u[p[j]] += delta; v[j] -= delta; } else minv[j] -= delta;
            j0 = j1;
        } while (p[j0] != 0);
        do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
    }
    match.assign(m, -1); double tot = 0;
    for (int j = 1; j <= m; j++) { match[p[j] - 1] = j - 1; tot += w[p[j] - 1][j - 1]; }
    return tot;
}
int main(int argc, char** argv) {
    ifstream in(argv[1]); in >> n >> L0 >> B; Q.resize(n); O.resize(n); PI.resize(n); PO.resize(n);
    double Qs = 0; for (int i = 0; i < n; i++) { in >> Q[i] >> O[i] >> PI[i] >> PO[i]; Qs += Q[i]; }
    S.assign(n, vector<double>(n)); R.assign(n, vector<double>(n));
    for (auto& r : S) for (auto& x : r) in >> x; for (auto& r : R) for (auto& x : r) in >> x;
    int m; in >> m; prec.resize(m); for (auto& e : prec) { in >> e.first >> e.second; e.first--; e.second--; }
    lo.resize(n); hi.resize(n); for (int i = 0; i < n; i++) in >> lo[i] >> hi[i];
    double U = Qs + 100.0 * (n - 1);
    // reachability (precedence closure)
    vector<bitset<512>> reach(n), anc(n); vector<vector<int>> su(n); vector<int> deg(n), topo;
    for (auto& e : prec) { su[e.first].push_back(e.second); deg[e.second]++; }
    for (int i = 0; i < n; i++) if (!deg[i]) topo.push_back(i);
    for (size_t h = 0; h < topo.size(); h++) for (int v : su[topo[h]]) if (--deg[v] == 0) topo.push_back(v);
    for (int t = n - 1; t >= 0; t--) { int u = topo[t]; for (int v : su[u]) { reach[u] |= reach[v]; reach[u][v] = 1; } }
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (reach[i][j]) anc[j][i] = 1;
    // Smith
    vector<int> sm(n); iota(sm.begin(), sm.end(), 0);
    stable_sort(sm.begin(), sm.end(), [](int a, int b) { return (__int128)O[a] * PI[b] < (__int128)O[b] * PI[a]; });
    vector<int> rk(n); for (int k = 0; k < n; k++) rk[sm[k]] = k;
    auto costOf = [&](const vector<int>& ord) { ll T = L0; __int128 c = 0; for (int i : ord) { c += (__int128)PI[i] * T + (__int128)PO[i] * O[i]; T += O[i]; } return (double)c; };
    double Cmin = costOf(sm);
    auto D = [&](int a, int b) { return fabs((double)O[a] * PI[b] - (double)O[b] * PI[a]); };
    // penalties
    vector<vector<double>> padj(n, vector<double>(n, 0)), pbet(n, vector<double>(n, 0));
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) {
        if (rk[i] > rk[j]) padj[i][j] = D(i, j);
        else { double s = 0; for (int t = rk[i] + 1; t < rk[j]; t++) { int k = sm[t]; s += min(D(k, i), D(j, k)); } pbet[i][j] = s; }
    }
    // allowed adjacencies
    vector<vector<char>> ok(n + 1, vector<char>(n + 1, 0));
    for (int i = 0; i <= n; i++) for (int j = 0; j <= n; j++) {
        if (i == j) continue;
        if (i == n) ok[i][j] = lo[j] == 1;
        else if (j == n) ok[i][j] = hi[i] == n;
        else ok[i][j] = !reach[j][i] && hi[i] + 1 >= lo[j] && lo[i] < hi[j] && (!reach[i][j] || !(reach[i] & anc[j]).any());
    }
    auto evalOrder = [&](const vector<int>& ord, double& G, double& E, double& C) {
        G = E = 0; for (int k = 0; k + 1 < n; k++) { G += S[ord[k]][ord[k + 1]]; E += R[ord[k]][ord[k + 1]]; } C = costOf(ord);
        return log(Qs + G) - 0.002 * E - C / B; };
    printf("%s n=%d Smith/B=%.4f U=%.0f\n", argv[1], n, Cmin / B, U);
    double best = 1e300; double wl[3][2] = {{1, 0}, {0.5, 0.125}, {0, 0.25}};
    for (auto& ww : wl) {
        double bestHere = 1e300, bS = 0, bR = 0, bG = 0;
        for (double Gs = 20000; Gs <= 50000; Gs += 2500) {
            double den = Qs + Gs;
            vector<vector<double>> w(n + 1, vector<double>(n + 1, -1e9));
            for (int i = 0; i <= n; i++) for (int j = 0; j <= n; j++) if (ok[i][j]) {
                if (i == n || j == n) w[i][j] = 0;
                else w[i][j] = S[i][j] / den - 0.002 * R[i][j] - (ww[0] * padj[i][j] + ww[1] * pbet[i][j]) / B;
            }
            vector<int> mt; double A = hungarianMax(w, mt);
            double F = log(den) - Gs / den - Cmin / B + A;
            if (F < bestHere) {
                bestHere = F; bG = Gs; double sS = 0, sR = 0; int c = 0;
                for (int i = 0; i < n; i++) if (mt[i] != n) { sS += S[i][mt[i]]; sR += R[i][mt[i]]; c++; }
                bS = sS / c; bR = sR / c;
            }
        }
        printf("  UB(wa=%.3f,wb=%.3f) = %.4f pts  (G*=%.0f, assignment S/e %.2f R/e %.3f)\n", ww[0], ww[1], 100 / U * exp(bestHere), bG, bS, bR);
        best = min(best, bestHere);
    }
    printf("  UB = %.4f pts\n", 100 / U * exp(best));
    for (int a = 2; a < argc; a++) {
        ifstream fo(argv[a]); vector<int> ord(n); for (auto& x : ord) { fo >> x; x--; }
        double G, E, C; double F = evalOrder(ord, G, E, C);
        double inv = 0; vector<int> ps(n); for (int k = 0; k < n; k++) ps[ord[k]] = k;
        int adjInv = 0; for (int k = 0; k + 1 < n; k++) if (rk[ord[k]] > rk[ord[k + 1]]) adjInv++;
        printf("  %s: %.4f pts  S/e %.2f R/e %.3f C/B %.4f (Smith %.4f)  adjacent pairs against Smith %d/%d\n", argv[a],
               100 / U * exp(F), G / (n - 1), E / (n - 1), C / B, Cmin / B, adjInv, n - 1);
    }
}
