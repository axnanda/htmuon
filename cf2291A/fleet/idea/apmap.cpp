// asg: assignment-based construction with cost-aware edge weights (prototype, ignores windows/precedence).
// usage: asg INSTANCE OUT kappa [G0]
// w_ij = S_ij/(Q+G0) - 0.002 R_ij - kappa * pen_ij / B, pen_ij = inversion cost forced by the adjacency i->j:
//   own pair if inverted, plus for every k with Smith rank strictly between: min(D_ki, D_jk) (forward) or min(D_kj, D_ik)
// Hungarian on N+1 nodes (dummy = path ends), then greedy patching of cycles (best successor swap between two cycles).
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int n; ll L0, B; vector<double> Q; vector<ll> O, PI, PO; vector<vector<double>> S, R;
vector<double> gU, gV;
double hungarianMax(const vector<vector<double>>& w, vector<int>& match) {
    int m = w.size(); const double INF = 1e18;
    vector<double> u(m + 1), v(m + 1); vector<int> p(m + 1), way(m + 1);
    for (int i = 1; i <= m; i++) {
        p[0] = i; int j0 = 0; vector<double> minv(m + 1, INF); vector<char> used(m + 1, 0);
        do { used[j0] = 1; int i0 = p[j0], j1 = 0; double delta = INF;
            for (int j = 1; j <= m; j++) if (!used[j]) { double cur = -w[i0 - 1][j - 1] - u[i0] - v[j];
                if (cur < minv[j]) { minv[j] = cur; way[j] = j0; } if (minv[j] < delta) { delta = minv[j]; j1 = j; } }
            for (int j = 0; j <= m; j++) if (used[j]) { u[p[j]] += delta; v[j] -= delta; } else minv[j] -= delta;
            j0 = j1; } while (p[j0] != 0);
        do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
    }
    gU.assign(u.begin() + 1, u.end()); gV.assign(v.begin() + 1, v.end());
    match.assign(m, -1); double tot = 0; for (int j = 1; j <= m; j++) { match[p[j] - 1] = j - 1; tot += w[p[j] - 1][j - 1]; }
    return tot;
}
int main(int argc, char** argv) {
    ifstream in(argv[1]); in >> n >> L0 >> B; Q.resize(n); O.resize(n); PI.resize(n); PO.resize(n);
    double Qs = 0; for (int i = 0; i < n; i++) { in >> Q[i] >> O[i] >> PI[i] >> PO[i]; Qs += Q[i]; }
    S.assign(n, vector<double>(n)); R.assign(n, vector<double>(n));
    for (auto& r : S) for (auto& x : r) in >> x; for (auto& r : R) for (auto& x : r) in >> x;
    double kappa = atof(argv[3]); int win = argc > 5 ? atoi(argv[5]) : 100000; double G0 = argc > 4 ? atof(argv[4]) : 90.0 * (n - 1);
    vector<int> sm(n); iota(sm.begin(), sm.end(), 0);
    stable_sort(sm.begin(), sm.end(), [](int a, int b) { return (__int128)O[a] * PI[b] < (__int128)O[b] * PI[a]; });
    vector<int> rk(n); for (int k = 0; k < n; k++) rk[sm[k]] = k;
    auto D = [&](int a, int b) { return fabs((double)O[a] * PI[b] - (double)O[b] * PI[a]); };
    int N1 = n + 1; vector<vector<double>> w(N1, vector<double>(N1, -1e9));
    double den = Qs + G0;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) {
        double pen = 0;
        if (rk[i] > rk[j]) { pen = D(i, j); for (int t = rk[j] + 1; t < rk[i]; t++) { int k = sm[t]; pen += min(D(k, j), D(i, k)); } }
        else for (int t = rk[i] + 1; t < rk[j]; t++) { int k = sm[t]; pen += min(D(k, i), D(j, k)); }
        w[i][j] = abs(rk[i] - rk[j]) > win ? -1e9 : S[i][j] / den - 0.002 * R[i][j] - kappa * pen / B;
    }
    for (int i = 0; i < n; i++) { w[i][n] = 0; w[n][i] = 0; }
    vector<int> nx; double A = hungarianMax(w, nx);
    { ofstream fa(argv[2]); for (int i = 0; i < n; i++) fa << nx[i] << "\n"; }
    if (argc > 6) { ifstream fs(argv[6]); vector<int> o(n); for (auto& x : o) { fs >> x; x--; }
      vector<int> rr, rv; for (int k = 0; k + 1 < n; k++) { int i = o[k], j = o[k + 1];
        double rc = -w[i][j] - gU[i] - gV[j]; double vv = S[i][j] / den - 0.002 * R[i][j]; int a = 0, b = 0;
        for (int t = 0; t < n; t++) if (t != i) { if (-w[i][t] - gU[i] - gV[t] < rc - 1e-12) a++; if (S[i][t] / den - 0.002 * R[i][t] > vv) b++; }
        rr.push_back(a); rv.push_back(b); }
      sort(rr.begin(), rr.end()); sort(rv.begin(), rv.end());
      auto q = [](vector<int>& v, double p) { return v[(size_t)(p * (v.size() - 1))]; };
      int c1 = 0, c5 = 0, d1 = 0, d5 = 0; for (int x : rr) { c1 += x == 0; c5 += x < 5; } for (int x : rv) { d1 += x == 0; d5 += x < 5; }
      fprintf(stderr, "%s: successor rank by AP reduced cost median %d p75 %d p90 %d top1 %d top5 %d | by raw value median %d p75 %d p90 %d top1 %d top5 %d\n",
        argv[6], q(rr, .5), q(rr, .75), q(rr, .9), c1, c5, q(rv, .5), q(rv, .75), q(rv, .9), d1, d5); }
    { double sS = 0, sR = 0; int c = 0; for (int i = 0; i < n; i++) if (nx[i] != n) { sS += S[i][nx[i]]; sR += R[i][nx[i]]; c++; }
      fprintf(stderr, "win=%d AP: S/e %.2f R/e %.4f  lnQG(path-equiv) %.5f risk %.5f\n", win, sS / c, sR / c, log(Qs + sS / c * (n - 1)), -0.002 * sR / c * (n - 1)); }
    // patch cycles
    int cyc0 = 0;
    for (;;) {
        vector<int> comp(N1, -1); int cnt = 0;
        for (int i = 0; i < N1; i++) if (comp[i] < 0) { for (int j = i; comp[j] < 0; j = nx[j]) comp[j] = cnt; cnt++; }
        if (!cyc0) cyc0 = cnt;
        if (cnt == 1) break;
        double best = -1e30; int a = -1, b = -1;
        for (int i = 0; i < N1; i++) for (int j = 0; j < N1; j++) if (comp[i] != comp[j]) {
            double f = w[i][nx[j]] + w[j][nx[i]] - w[i][nx[i]] - w[j][nx[j]]; if (f > best) { best = f; a = i; b = j; } }
        swap(nx[a], nx[b]);
    }
    vector<int> o; for (int c = nx[n]; c != n; c = nx[c]) o.push_back(c);

    fprintf(stderr, "kappa=%g assignment cycles=%d A=%.5f\n", kappa, cyc0, A);
}
