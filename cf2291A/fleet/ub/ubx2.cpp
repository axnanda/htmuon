// ubx (fleet/ub) = px13's ub13 + forced-pair cost lower bound (windows/precedence), forced-aware edge charges,
// sharper weights (each inverted pair is claimable by <=1 adjacency + its low-rank agent's out-edge + high-rank agent's in-edge:
// wa + 2wb <= 1), and a golden-section search over G*.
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
    // window tightening implied by precedence (valid for every feasible order)
    for (int it = 0; it < 100; it++) { bool ch = false;
        for (int t = 0; t < n; t++) { int v = topo[t]; int nl = max(lo[v], (int)anc[v].count() + 1); for (int u = 0; u < n; u++) if (reach[u][v]) nl = max(nl, lo[u] + 1); if (nl != lo[v]) { lo[v] = nl; ch = true; } }
        for (int t = n - 1; t >= 0; t--) { int u = topo[t]; int nh = min(hi[u], n - (int)reach[u].count()); for (int v = 0; v < n; v++) if (reach[u][v]) nh = min(nh, hi[v] - 1); if (nh != hi[u]) { hi[u] = nh; ch = true; } }
        if (!ch) break; }
    // forced order: f[a][b]=1 if a must precede b in every feasible order
    vector<vector<char>> f(n, vector<char>(n, 0));
    for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) if (a != b && (reach[a][b] || hi[a] < lo[b])) f[a][b] = 1;
    // Smith
    vector<int> sm(n); iota(sm.begin(), sm.end(), 0);
    stable_sort(sm.begin(), sm.end(), [](int a, int b) { return (__int128)O[a] * PI[b] < (__int128)O[b] * PI[a]; });
    vector<int> rk(n); for (int k = 0; k < n; k++) rk[sm[k]] = k;
    auto costOf = [&](const vector<int>& ord) { ll T = L0; __int128 c = 0; for (int i : ord) { c += (__int128)PI[i] * T + (__int128)PO[i] * O[i]; T += O[i]; } return (double)c; };
    double Cmin = costOf(sm);
    double CsmithOnly = Cmin;
    // forced inversions are paid by every feasible order
    { double add = 0; for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) if (f[a][b] && rk[a] > rk[b]) add += fabs((double)O[a] * PI[b] - (double)O[b] * PI[a]); Cmin += add; }
    auto D = [&](int a, int b) { return fabs((double)O[a] * PI[b] - (double)O[b] * PI[a]); };
    // penalties
    vector<vector<double>> padj(n, vector<double>(n, 0)), pbet(n, vector<double>(n, 0));
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) {
        if (rk[i] > rk[j]) padj[i][j] = (f[i][j] ? 0.0 : D(i, j));   // forced inversion already in Cmin
        else { double s = 0; for (int t = rk[i] + 1; t < rk[j]; t++) { int k = sm[t];
                // k cannot sit between adjacent i,j: either k before i (pair (k,i) inverted) or k after j (pair (j,k) inverted)
                bool kbi = f[k][i] || f[k][j], kaj = f[i][k] || f[j][k];   // forced side, if any
                if (f[k][i] || f[j][k]) continue;          // the inverted pair on that side is forced: already in Cmin
                if (kbi && !kaj) s += D(k, i); else if (kaj && !kbi) s += D(j, k); else s += min(D(k, i), D(j, k)); }
            pbet[i][j] = s; }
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
    printf("  Smith/B %.5f  forced-pair Cmin/B %.5f\n", CsmithOnly / B, Cmin / B);
    // ---- rigorous edge pruning with an incumbent (any feasible order, e.g. g4's): an optimal order has F >= Finc, and
    // F <= edgeUB - C/B, so C <= B*(edgeUB - Finc). An adjacency forcing (alone) more inversion cost than C_max - Cmin
    // cannot occur in an optimal order.  edgeUB = tangent-assignment bound of ln(Q+G)-0.002E over allowed edges.
    if (getenv("INC")) {
        ifstream fo(getenv("INC")); vector<int> ord(n); for (auto& x : ord) { fo >> x; x--; }
        double G0, E0, C0; double Finc = evalOrder(ord, G0, E0, C0);
        auto edgeUB = [&]() {
            double bestE = 1e300; double a = 0, b = 100.0 * (n - 1), gr = 0.6180339887;
            auto ev = [&](double Gs) { double den = Qs + Gs; vector<vector<double>> w(n + 1, vector<double>(n + 1, -1e9));
                for (int i = 0; i <= n; i++) for (int j = 0; j <= n; j++) if (ok[i][j]) w[i][j] = (i == n || j == n) ? 0 : S[i][j] / den - 0.002 * R[i][j];
                vector<int> mt; return log(den) - Gs / den + hungarianMax(w, mt); };
            double x1 = b - gr * (b - a), x2 = a + gr * (b - a), f1 = ev(x1), f2 = ev(x2);
            for (int it = 0; it < 20; it++) { if (f1 < f2) { b = x2; x2 = x1; f2 = f1; x1 = b - gr * (b - a); f1 = ev(x1); } else { a = x1; x1 = x2; f1 = f2; x2 = a + gr * (b - a); f2 = ev(x2); } }
            return min(f1, f2); };
        for (int round = 0; round < 6; round++) {
            double eub = edgeUB(); double Cmax = B * (eub - Finc); double slack = Cmax - Cmin; int removed = 0, allowed = 0;
            for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (ok[i][j]) { allowed++;
                double forced = rk[i] > rk[j] ? padj[i][j] : pbet[i][j];
                if (forced > slack) { ok[i][j] = 0; removed++; } }
            printf("  prune round %d: edgeUB-Finc = %.5f  (C_max-Cmin)/B = %.5f  removed %d of %d edges\n", round, eub - Finc, slack / B, removed, allowed);
            if (!removed) break;
        }
    }
    double best = 1e300; double wl[4][2] = {{1, 0}, {0.5, 0.25}, {0.2, 0.4}, {0, 0.5}};
    double muL[6] = {1, 1.5, 2.5, 5, 12, 40}; int nMu = getenv("UBMU1") ? 1 : 6;
    for (int im = 0; im < nMu; im++) { double mu = muL[im];
    for (auto& ww : wl) {
        double bestHere = 1e300, bS = 0, bR = 0, bG = 0;
        auto evalG = [&](double Gs, bool rec) {
            double den = Qs + Gs;
            vector<vector<double>> w(n + 1, vector<double>(n + 1, -1e9));
            for (int i = 0; i <= n; i++) for (int j = 0; j <= n; j++) if (ok[i][j]) {
                if (i == n || j == n) w[i][j] = 0;
                else w[i][j] = S[i][j] / den - 0.002 * R[i][j] - mu * (ww[0] * padj[i][j] + ww[1] * pbet[i][j]) / B;
            }
            vector<int> mt; double A = hungarianMax(w, mt);
            double F = log(den) - Gs / den - mu * Cmin / B + (mu - 1) + A;
            if (rec && F < bestHere) {
                bestHere = F; bG = Gs; double sS = 0, sR = 0; int c = 0;
                for (int i = 0; i < n; i++) if (mt[i] != n) { sS += S[i][mt[i]]; sR += R[i][mt[i]]; c++; }
                bS = sS / c; bR = sR / c;
            }
            return F; };
        // golden-section search over G* in [0, 100(n-1)] (the tangent bound is convex in G*)
        double a = 0, b = 100.0 * (n - 1), gr = 0.6180339887; double x1 = b - gr * (b - a), x2 = a + gr * (b - a);
        double f1 = evalG(x1, true), f2 = evalG(x2, true);
        for (int it = 0; it < 22; it++) { if (f1 < f2) { b = x2; x2 = x1; f2 = f1; x1 = b - gr * (b - a); f1 = evalG(x1, true); } else { a = x1; x1 = x2; f1 = f2; x2 = a + gr * (b - a); f2 = evalG(x2, true); } }
        if (getenv("UBV")) printf("  UB(mu=%.1f wa=%.3f,wb=%.3f) = %.4f pts  (G*=%.0f, assignment S/e %.2f R/e %.3f)\n", mu, ww[0], ww[1], 100 / U * exp(bestHere), bG, bS, bR);
        best = min(best, bestHere);
    }}
    printf("  UB = %.4f pts\n", 100 / U * exp(best));
    printf("UBPTS %.6f\n", 100 / U * exp(best));
    for (int a = 2; a < argc; a++) {
        ifstream fo(argv[a]); vector<int> ord(n); for (auto& x : ord) { fo >> x; x--; }
        double G, E, C; double F = evalOrder(ord, G, E, C);
        double inv = 0; vector<int> ps(n); for (int k = 0; k < n; k++) ps[ord[k]] = k;
        int adjInv = 0; for (int k = 0; k + 1 < n; k++) if (rk[ord[k]] > rk[ord[k + 1]]) adjInv++;
        printf("  %s: %.4f pts  S/e %.2f R/e %.3f C/B %.4f (Smith %.4f)  adjacent pairs against Smith %d/%d\n", argv[a],
               100 / U * exp(F), G / (n - 1), E / (n - 1), C / B, Cmin / B, adjInv, n - 1);
    }
}
