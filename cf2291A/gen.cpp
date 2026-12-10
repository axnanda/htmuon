// Instance generator (guessed families). usage: gen seed N family
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ---------------------------------------------------------------------------------------------------------------------
// Constraint red-team families 20..39 (agent "constraints").  Constraints are always derived from a hidden order, so a
// feasible order exists.  Base data = family 0 (uniform Q/O/pin/pout, S in [0,100], R in [0,1]).
//   fam = 20 + s : structure s, hidden order random,            budget = hidden cost * U(1.0, 1.3)
//   fam = 30 + s : structure s, hidden order = exact Smith order (= minimum possible cost),
//                  budget = min cost * (1 + eps), eps = {0, 5e-4, 5e-3, 2e-2}[seed % 4]          (budget binding)
//   s: 0 pinned mix | 1 windows of total width 1-3 | 2 role windows (planners first 10 %, judges last 10 %)
//      3 precedence chains | 4 layered DAG | 5 out-tree (even seed) / in-tree (odd seed) | 6 dense random DAG (M up to 5000)
//      7 bipartite before/after blocks | 8 two-position windows + local pairs + some pinned | 9 mixture of everything
static int genConstraints(int seed, int n, int fam) {
    mt19937_64 rng(seed * 1000003ULL + n * 131 + fam);
    auto U = [&](double a, double b) { return uniform_real_distribution<double>(a, b)(rng); };
    auto UI = [&](ll a, ll b) { return b <= a ? a : uniform_int_distribution<ll>(a, b)(rng); };
    int s = fam % 10; bool tight = fam >= 30;
    ll L0 = UI(1, 200000);
    vector<double> Q(n); vector<ll> O(n), pi(n), po(n);
    for (int i = 0; i < n; i++) { Q[i] = U(0, 100); O[i] = UI(0, 50000); pi[i] = UI(1, 10000); po[i] = UI(1, 10000); }
    vector<vector<double>> S(n, vector<double>(n, 0.0)), R(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) { S[i][j] = U(0, 100); R[i][j] = U(0, 1); }
    vector<int> hp(n); iota(hp.begin(), hp.end(), 0); shuffle(hp.begin(), hp.end(), rng);
    if (tight) stable_sort(hp.begin(), hp.end(), [&](int a, int b) { return O[a] * pi[b] < O[b] * pi[a]; });
    vector<int> ps(n); for (int k = 0; k < n; k++) ps[hp[k]] = k;
    ll cost = 0, ctx = L0; for (int k = 0; k < n; k++) { int a = hp[k]; cost += pi[a] * ctx + po[a] * O[a]; ctx += O[a]; }
    static const double epsT[4] = {0.0, 5e-4, 5e-3, 2e-2};
    double mult = tight ? 1.0 + epsT[((seed % 4) + 4) % 4] : U(1.0, 1.3);
    ll B = (ll)min(1e15, (double)cost * mult); if (B < cost) B = cost;
    vector<int> wl(n, n), wr(n, n);            // window half-widths around the hidden position (per hidden position k)
    set<pair<int, int>> E;                     // edges as (agent u, agent v), u before v
    auto addE = [&](int a, int b) { if (a == b || (int)E.size() >= 5000) return; if (a > b) swap(a, b); E.insert({hp[a], hp[b]}); }; // a,b = hidden positions
    auto pinned = [&](int k) { wl[k] = wr[k] = 0; };
    auto narrow = [&](int k) { int w = (int)UI(1, 3), a = (int)UI(0, w); wl[k] = a; wr[k] = w - a; };
    auto chainsOver = [&](vector<int> pos, int maxLen) { // random interleaved chains over the given hidden positions (sorted)
        int m = pos.size(); vector<int> cid; int c = 0;
        while ((int)cid.size() < m) { int len = (int)UI(2, max(2, maxLen)); for (int t = 0; t < len && (int)cid.size() < m; t++) cid.push_back(c); c++; }
        shuffle(cid.begin(), cid.end(), rng); vector<int> last(c, -1);
        for (int t = 0; t < m; t++) { if (last[cid[t]] >= 0) addE(last[cid[t]], pos[t]); last[cid[t]] = pos[t]; } };
    auto bipart = [&](int cap) { if (n < 4) return; int x = (int)UI(1, n - 1); vector<int> A, Bv; for (int k = 0; k < x; k++) A.push_back(k); for (int k = x; k < n; k++) Bv.push_back(k);
        shuffle(A.begin(), A.end(), rng); shuffle(Bv.begin(), Bv.end(), rng); int sz = max(1, (int)sqrt((double)cap));
        int sa = min((int)A.size(), sz), sb = min((int)Bv.size(), sz); for (int i = 0; i < sa; i++) for (int j = 0; j < sb; j++) addE(A[i], Bv[j]); };
    switch (s) {
    case 0: { double f = U(0.2, 0.8); for (int k = 0; k < n; k++) { if (U(0, 1) < f) pinned(k); else if (UI(0, 1)) { wl[k] = (int)UI(0, max(3, n / 5)); wr[k] = (int)UI(0, max(3, n / 5)); } } break; }
    case 1: { for (int k = 0; k < n; k++) narrow(k); break; }
    case 2: { int np = max(1, n / 10), nj = max(1, n / 10); bool exact = UI(0, 1);
        for (int k = 0; k < n; k++) { if (k < np) { wl[k] = k; wr[k] = (exact ? np : min(n, 2 * np)) - 1 - k; } else if (k >= n - nj) { wr[k] = n - 1 - k; wl[k] = k - (exact ? n - nj : max(0, n - 2 * nj)); } }
        int ex = (int)UI(0, n / 2); for (int t = 0; t < ex; t++) addE((int)UI(0, n - 1), (int)UI(0, n - 1)); break; }
    case 3: { if (seed % 2 == 0) { vector<int> all(n); iota(all.begin(), all.end(), 0); chainsOver(all, min(40, max(2, n / 3))); }
        else { int blk = max(4, min(n, (int)UI(12, 60))); for (int st = 0; st < n; st += blk) { vector<int> pos; for (int k = st; k < min(n, st + blk); k++) pos.push_back(k); chainsOver(pos, max(2, blk / 3)); } } break; }
    case 4: { int K = (int)UI(4, max(4, min(25, n / 4))); vector<int> cut; for (int t = 0; t < K - 1; t++) cut.push_back((int)UI(1, max(1, n - 1))); cut.push_back(0); cut.push_back(n); sort(cut.begin(), cut.end()); cut.erase(unique(cut.begin(), cut.end()), cut.end());
        for (size_t t = 1; t + 1 < cut.size(); t++) for (int k = cut[t]; k < cut[t + 1]; k++) { int d = (int)UI(1, 4); for (int e = 0; e < d; e++) addE((int)UI(cut[t - 1], cut[t] - 1), k); } break; }
    case 5: { bool deep = (seed / 2) % 2; int span = deep ? max(2, n / 25) : n;
        if (seed % 2 == 0) { for (int k = 1; k < n; k++) addE((int)UI(max(0, k - span), k - 1), k); }
        else { for (int k = 0; k + 1 < n; k++) addE(k, (int)UI(k + 1, min(n - 1, k + span))); } break; }
    case 6: { int wantM = (int)min<ll>(5000, min<ll>(10LL * n, (ll)n * (n - 1) / 4)); bool band = seed % 2;
        for (int t = 0; t < wantM * 4 && (int)E.size() < wantM; t++) { int a = (int)UI(0, n - 1), b = (int)UI(0, n - 1); if (a == b) continue; if (band && abs(a - b) > n / 3 + 2) continue; addE(a, b); } break; }
    case 7: { int g = (int)UI(1, 3); for (int t = 0; t < g; t++) bipart(5000 / g); break; }
    case 8: { for (int k = 0; k < n; k++) { if (U(0, 1) < 0.15) pinned(k); else if (UI(0, 1)) { wl[k] = 1; wr[k] = 0; } else { wl[k] = 0; wr[k] = 1; } }
        for (int t = 0; t < n / 4; t++) { int a = (int)UI(0, n - 1), b = a + (int)UI(1, 3); if (b < n) addE(a, b); } break; }
    default: { for (int k = 0; k < n; k++) { double u = U(0, 1); if (u < 0.15) pinned(k); else if (u < 0.40) narrow(k); else if (u < 0.70) { wl[k] = (int)UI(0, max(2, n / 8)); wr[k] = (int)UI(0, max(2, n / 8)); } }
        { vector<int> pos; for (int k = 0; k < n; k++) if (U(0, 1) < 0.3) pos.push_back(k); chainsOver(pos, 10); }
        for (int t = 0; t < n / 2; t++) addE((int)UI(0, n - 1), (int)UI(0, n - 1));
        bipart(400); break; }
    }
    printf("%d %lld %lld\n", n, L0, B);
    for (int i = 0; i < n; i++) printf("%.3f %lld %lld %lld\n", Q[i], O[i], pi[i], po[i]);
    for (int i = 0; i < n; i++) { for (int j = 0; j < n; j++) printf("%.3f ", S[i][j]); puts(""); }
    for (int i = 0; i < n; i++) { for (int j = 0; j < n; j++) printf("%.3f ", R[i][j]); puts(""); }
    printf("%d\n", (int)E.size()); for (auto &e : E) printf("%d %d\n", e.first + 1, e.second + 1);
    for (int i = 0; i < n; i++) printf("%d %d\n", max(1, ps[i] + 1 - wl[ps[i]]), min(n, ps[i] + 1 + wr[ps[i]]));
    return 0;
}
int main(int argc, char **argv) {
    int seed = atoi(argv[1]), n = atoi(argv[2]), fam = atoi(argv[3]);
    if (fam >= 20 && fam <= 39) return genConstraints(seed, n, fam);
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
