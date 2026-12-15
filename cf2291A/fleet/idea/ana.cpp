// ana: structure of solutions relative to the Smith order.  usage: ana INSTANCE OUT...
// Per output: score parts, Smith-rank displacement statistics, |rank(next)-rank(cur)| of adjacencies,
// excess cost split by inversion distance (pairs whose Smith ranks differ by <=8, <=32, <=128, more),
// rank of the chosen successor among all successors by linear value v = S/(Q+G) - 0.002 R.
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int n; ll L0, B; vector<double> Q; vector<ll> O, PI, PO; vector<vector<double>> S, R;
int main(int argc, char** argv) {
    ifstream in(argv[1]); in >> n >> L0 >> B; Q.resize(n); O.resize(n); PI.resize(n); PO.resize(n);
    double Qs = 0; for (int i = 0; i < n; i++) { in >> Q[i] >> O[i] >> PI[i] >> PO[i]; Qs += Q[i]; }
    S.assign(n, vector<double>(n)); R.assign(n, vector<double>(n));
    for (auto& r : S) for (auto& x : r) in >> x; for (auto& r : R) for (auto& x : r) in >> x;
    vector<int> sm(n); iota(sm.begin(), sm.end(), 0);
    stable_sort(sm.begin(), sm.end(), [](int a, int b) { return (__int128)O[a] * PI[b] < (__int128)O[b] * PI[a]; });
    vector<int> rk(n); for (int k = 0; k < n; k++) rk[sm[k]] = k;
    auto costOf = [&](const vector<int>& o) { ll T = L0; __int128 c = 0; for (int i : o) { c += (__int128)PI[i] * T + (__int128)PO[i] * O[i]; T += O[i]; } return (double)c; };
    double Cmin = costOf(sm); double U = Qs + 100.0 * (n - 1);
    for (int a = 2; a < argc; a++) {
        ifstream fo(argv[a]); vector<int> o(n); for (auto& x : o) { fo >> x; x--; }
        double G = 0, E = 0; for (int k = 0; k + 1 < n; k++) { G += S[o[k]][o[k + 1]]; E += R[o[k]][o[k + 1]]; }
        double C = costOf(o); double F = log(Qs + G) - 0.002 * E - C / B;
        vector<int> pos(n); for (int k = 0; k < n; k++) pos[o[k]] = k;
        // displacement
        vector<int> disp(n); for (int i = 0; i < n; i++) disp[i] = abs(pos[i] - rk[i]);
        vector<int> ds = disp; sort(ds.begin(), ds.end());
        // adjacency rank distance
        vector<int> ad; int inv = 0; for (int k = 0; k + 1 < n; k++) { int d = rk[o[k + 1]] - rk[o[k]]; ad.push_back(abs(d)); inv += d < 0; }
        sort(ad.begin(), ad.end());
        // excess cost by Smith-rank distance of inverted pairs
        double ex[5] = {0, 0, 0, 0, 0}; int lim[4] = {8, 32, 128, 100000};
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (rk[i] < rk[j] && pos[i] > pos[j]) {
            double d = fabs((double)O[i] * PI[j] - (double)O[j] * PI[i]); int dist = rk[j] - rk[i];
            int b = 0; while (b < 3 && dist > lim[b]) b++; ex[b] += d; ex[4] += d; }
        // successor rank by linear value
        double den = Qs + G; vector<int> srk;
        for (int k = 0; k + 1 < n; k++) { int i = o[k], j = o[k + 1]; double vj = S[i][j] / den - 0.002 * R[i][j]; int c = 0;
            for (int t = 0; t < n; t++) if (t != i && S[i][t] / den - 0.002 * R[i][t] > vj) c++; srk.push_back(c); }
        sort(srk.begin(), srk.end());
        auto q = [](vector<int>& v, double p) { return v[(size_t)(p * (v.size() - 1))]; };
        printf("%s\n  pts %.4f  lnQG %.5f  risk %.5f  cost %.5f | S/e %.2f R/e %.4f C/B %.4f (Smith %.4f, excess %.4f)\n", argv[a],
               100 / U * exp(F), log(Qs + G), -0.002 * E, -C / B, G / (n - 1), E / (n - 1), C / B, Cmin / B, (C - Cmin) / B);
        printf("  excess by inversion distance <=8 %.4f  <=32 %.4f  <=128 %.4f  >128 %.4f  (check %.4f)\n", ex[0] / B, ex[1] / B, ex[2] / B, ex[3] / B, ex[4] / B);
        printf("  displacement median %d p90 %d max %d | adjacency |drank| median %d p90 %d, against Smith %d/%d\n",
               q(ds, .5), q(ds, .9), ds.back(), q(ad, .5), q(ad, .9), inv, n - 1);
        printf("  successor rank by value: median %d p75 %d p90 %d; top1 %d top5 %d top20 %d of %d\n", q(srk, .5), q(srk, .75), q(srk, .9),
               (int)count_if(srk.begin(), srk.end(), [](int x) { return x == 0; }), (int)count_if(srk.begin(), srk.end(), [](int x) { return x < 5; }),
               (int)count_if(srk.begin(), srk.end(), [](int x) { return x < 20; }), n - 1);
    }
}
