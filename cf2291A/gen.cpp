// Instance generator (guessed families). usage: gen seed N family
#include <bits/stdc++.h>
#include "families/genfam.h"   // families >= 40 (parametric presets, see families/README.md)
using namespace std;
typedef long long ll;
int main(int argc, char **argv) {
    int seed = atoi(argv[1]), n = atoi(argv[2]), fam = atoi(argv[3]);
    if (fam >= 40) return genfam::genFamilyMain(seed, n, fam);
    mt19937_64 rng(seed * 1000003ULL + n * 131 + fam);
    auto U = [&](double a, double b) { return uniform_real_distribution<double>(a, b)(rng); };
    auto UI = [&](ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); };
    ll L0 = UI(1, fam == 3 ? 20000 : 200000);
    vector<double> Q(n); vector<ll> O(n), pi(n), po(n);
    for (int i = 0; i < n; i++) { Q[i] = U(0, 100); O[i] = UI(0, 50000); pi[i] = UI(1, 10000); po[i] = UI(1, 10000);
        if (fam == 6) { O[i] = (ll)(50000 * pow(U(0, 1), 4)); pi[i] = 1 + (ll)(9999 * pow(U(0, 1), 3)); } }
    vector<vector<double>> S(n, vector<double>(n)), R(n, vector<double>(n));
    int nc = max(2, n / 10); vector<int> cl(n); for (int i = 0; i < n; i++) cl[i] = UI(0, nc - 1);
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) {
        double s = U(0, 100), r = U(0, 1);
        if (fam == 1) r = U(0, 0.05);
        if (fam == 2) s = U(45, 55);
        if (fam == 3) { s = U(40, 60); r = U(0, 0.1); }
        if (fam == 5) { bool same = cl[i] == cl[j]; s = same ? U(60, 100) : U(0, 50); r = min(1.0, max(0.0, s / 100 * 0.8 + U(-0.2, 0.2))); }
        if (fam == 6) { s = 100 * pow(U(0, 1), 3); r = pow(U(0, 1), 0.5); }
        S[i][j] = s; R[i][j] = r;
    }
    vector<int> hp(n); iota(hp.begin(), hp.end(), 0); shuffle(hp.begin(), hp.end(), rng);
    if (fam == 3 || fam == 6) { vector<double> key(n); for (int i = 0; i < n; i++) key[i] = (O[i] + 1.0) / pi[i] * exp(U(-0.7, 0.7)); sort(hp.begin(), hp.end(), [&](int a, int b) { return key[a] < key[b]; }); }
    if (fam == 7 || fam == 8 || fam == 9) { sort(hp.begin(), hp.end(), [&](int a, int b) { return O[a] * pi[b] < O[b] * pi[a]; }); }
    vector<int> ps(n); for (int k = 0; k < n; k++) ps[hp[k]] = k;
    ll cost = 0, ctx = L0; for (int k = 0; k < n; k++) { int a = hp[k]; cost += pi[a] * ctx + po[a] * O[a]; ctx += O[a]; }
    double mult = fam == 3 ? U(1.005, 1.05) : (fam == 6 ? U(1.02, 1.3) : U(0.8, 1.3));
    if (fam != 3 && fam != 6) { // random hidden perm is expensive; smith is much cheaper. keep feasibility by using hidden cost when constraints tight
        mult = U(1.0, 1.4); }
    if (fam == 7 || fam == 9) mult = 1.0; if (fam == 8) mult = 1.0005;
    ll B = (ll)min(1e15, cost * mult) ; if (B < cost) B = cost;
    int M = 0; set<pair<int, int>> E;
    int wantM = (fam == 4 || fam == 9) ? min(5000, n * 10) : (int)UI(0, min(5000, n * 3)); if (fam == 1 || fam == 2) wantM = (int)UI(0, n);
    if (n >= 2) for (int t = 0; t < wantM * 3 && (int)E.size() < wantM; t++) { int a = UI(0, n - 1), b = UI(0, n - 1); if (a == b) continue; if (a > b) swap(a, b);
        if ((fam == 4 || fam == 9) && b - a > n / 3 + 2) continue; E.insert({hp[a], hp[b]}); }
    M = E.size();
    vector<int> l(n), r(n);
    for (int i = 0; i < n; i++) {
        int w1, w2;
        if (fam == 4 || fam == 9) { w1 = UI(0, max(2, n / 20)); w2 = UI(0, max(2, n / 20)); }
        else { int mode = UI(0, 3); if (mode == 0) { w1 = w2 = n; } else if (mode == 1) { w1 = UI(0, n); w2 = UI(0, n); } else { w1 = UI(0, max(3, n / 5)); w2 = UI(0, max(3, n / 5)); } }
        if (fam == 10) { w1 = UI(0, 2); w2 = UI(0, 2); }
        if (fam == 11) { if (UI(0, 1)) w1 = w2 = 0; else w1 = w2 = n; }
        if (fam == 12) { int g = UI(0, 2); if (g == 0) w1 = w2 = 0; else if (g == 1) { w1 = UI(0, 3); w2 = UI(0, 3); } else { w1 = UI(0, n / 4); w2 = UI(0, n / 4); } }
        l[i] = max(1, ps[i] + 1 - w1); r[i] = min(n, ps[i] + 1 + w2);
    }
    printf("%d %lld %lld\n", n, L0, B);
    for (int i = 0; i < n; i++) printf("%.3f %lld %lld %lld\n", Q[i], O[i], pi[i], po[i]);
    for (int i = 0; i < n; i++) { for (int j = 0; j < n; j++) printf("%.3f ", S[i][j]); puts(""); }
    for (int i = 0; i < n; i++) { for (int j = 0; j < n; j++) printf("%.3f ", R[i][j]); puts(""); }
    printf("%d\n", M); for (auto &e : E) printf("%d %d\n", e.first + 1, e.second + 1);
    for (int i = 0; i < n; i++) printf("%d %d\n", l[i], r[i]);
}
