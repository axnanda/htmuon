// dpx: exact optimum for N <= ~26 (layered version of ../rev/dpexact.cpp: same labels, dominance and bound pruning, but
// states live in a hash map per popcount layer, so memory follows the live states instead of 2^N * N).
// Label (C, G, E, path) for (subset, last); a dominates b if C_a <= C_b, G_a >= G_b, -C_a/B-0.002E_a >= -C_b/B-0.002E_b.
// Pruned when an optimistic completion cannot beat the incumbent (solver order) by 1e-12: G_x <= sum maxIn over the rest,
// E_x >= sum minInR, C_x >= Smith minimum of the rest (budget: C + Smith rest <= B).
// usage: dpx INSTANCE INCUMBENT_ORDER [ORDOUT]   prints: sol <pts> opt <pts> verdict OPTIMAL_CERT|SOL_SUBOPT labels <n>
#include <bits/stdc++.h>
using namespace std; typedef long long ll; typedef long double ld; typedef unsigned __int128 u128;
int n; ll L0, B; vector<ll> O, pin, pout; vector<vector<double>> S, R; ld Q = 0; vector<int> lo, hi; vector<uint32_t> predm;
struct Lab { ll c; double g, e; u128 p; };
int main(int argc, char** argv) {
    ifstream in(argv[1]); in >> n >> L0 >> B; O.resize(n); pin.resize(n); pout.resize(n);
    if (n > 25) { fprintf(stderr, "n too large\n"); return 1; }
    for (int i = 0; i < n; i++) { ld q; in >> q >> O[i] >> pin[i] >> pout[i]; Q += q; }
    S.assign(n, vector<double>(n)); R.assign(n, vector<double>(n));
    for (auto& r : S) for (auto& x : r) in >> x; for (auto& r : R) for (auto& x : r) in >> x;
    int m; in >> m; predm.assign(n, 0); for (int t = 0; t < m; t++) { int u, v; in >> u >> v; predm[v - 1] |= 1u << (u - 1); }
    lo.resize(n); hi.resize(n); for (int i = 0; i < n; i++) in >> lo[i] >> hi[i];
    vector<int> ps(n); { ifstream so(argv[2]); for (auto& x : ps) { so >> x; x--; } }
    ld Fs; bool oks = true; { ll c = 0, ctx = L0; ld g = 0, e = 0; uint32_t used = 0;
        for (int k = 0; k < n; k++) { int a = ps[k]; if (a < 0 || a >= n || (used >> a & 1) || k + 1 < lo[a] || k + 1 > hi[a] || (predm[a] & ~used)) oks = false;
            if (a < 0 || a >= n) a = 0; used |= 1u << a; c += pin[a] * ctx + pout[a] * O[a]; ctx += O[a]; if (k) { g += S[ps[k - 1]][a]; e += R[ps[k - 1]][a]; } }
        if (c > B) oks = false; Fs = logl(Q + g) - (ld)c / B - 0.002L * e; }
    double target = oks ? (double)Fs + 1e-12 : -1e300;
    vector<double> maxIn(n, 0), minInR(n, 1e9);
    for (int j = 0; j < n; j++) for (int i = 0; i < n; i++) if (i != j) { maxIn[j] = max(maxIn[j], S[i][j]); minInR[j] = min(minInR[j], R[i][j]); }
    vector<int> smith(n); iota(smith.begin(), smith.end(), 0);
    sort(smith.begin(), smith.end(), [](int a, int b) { return (__int128)O[a] * pin[b] < (__int128)O[b] * pin[a]; });
    auto osum = [&](uint32_t s) { ll t = 0; for (int j = 0; j < n; j++) if (s >> j & 1) t += O[j]; return t; };
    struct Rest { ll c; double g, e; };
    unordered_map<uint32_t, Rest> restCache;
    auto rest = [&](uint32_t s) -> Rest { auto it = restCache.find(s); if (it != restCache.end()) return it->second;
        ll ctx = L0 + osum(s), c = 0; double g = 0, e = 0;
        for (int a : smith) if (!(s >> a & 1)) { c += pin[a] * ctx + pout[a] * O[a]; ctx += O[a]; g += maxIn[a]; e += minInR[a]; }
        Rest r{c, g, e}; if (restCache.size() < 20000000) restCache[s] = r; return r; };
    const double iB = 1.0 / (double)B;
    auto optimistic = [&](const Rest& r, const Lab& a) { return log((double)Q + a.g + r.g) - (double)(a.c + r.c) * iB - 0.002 * (a.e + r.e); };
    unordered_map<uint64_t, vector<Lab>> cur, nxt; ll created = 0, peakLayer = 0;
    for (int j = 0; j < n; j++) if (!predm[j] && lo[j] <= 1) { uint32_t s = 1u << j; Lab a{pin[j] * L0 + pout[j] * O[j], 0, 0, (u128)j};
        Rest r = rest(s); if (a.c + r.c <= B && optimistic(r, a) > target) cur[((uint64_t)s << 5) | j].push_back(a); }
    double bestF = -1e300; u128 bestP = 0;
    for (int k = 1; k <= n; k++) {
        peakLayer = max(peakLayer, (ll)cur.size());
        for (auto& [key, vec] : cur) { uint32_t s = (uint32_t)(key >> 5); int last = (int)(key & 31);
            sort(vec.begin(), vec.end(), [](const Lab& a, const Lab& b) { return a.c != b.c ? a.c < b.c : a.g > b.g; });
            vector<Lab> keep;
            for (auto& b : vec) { bool dom = false; double hb = -(double)b.c * iB - 0.002 * b.e;
                for (auto& a : keep) if (a.c <= b.c && a.g >= b.g && -(double)a.c * iB - 0.002 * a.e >= hb) { dom = true; break; }
                if (!dom) keep.push_back(b); }
            if (k == n) { for (auto& a : keep) { double f = log((double)Q + a.g) - (double)a.c * iB - 0.002 * a.e; if (f > bestF) { bestF = f; bestP = a.p; } } continue; }
            ll ctx = L0 + osum(s);
            for (int j = 0; j < n; j++) { if (s >> j & 1) continue; if ((predm[j] & ~s) || k + 1 < lo[j] || k + 1 > hi[j]) continue;
                uint32_t ns = s | (1u << j); ll dc = pin[j] * ctx + pout[j] * O[j]; Rest r = rest(ns); vector<Lab>* dst = nullptr;
                for (auto& a : keep) { Lab b{a.c + dc, a.g + S[last][j], a.e + R[last][j], (a.p << 5) | (u128)j};
                    if (b.c + r.c > B) continue; if (optimistic(r, b) <= target) continue;
                    if (!dst) dst = &nxt[((uint64_t)ns << 5) | j]; dst->push_back(b); created++; } } }
        cur.clear(); swap(cur, nxt); restCache.clear();
    }
    ld U = Q + 100.0L * (n - 1); auto pts = [&](ld F) { return 100.0L * expl(F) / U; };
    if (bestF > -1e299) printf("sol %.10Lf opt %.10Lf verdict SOL_SUBOPT labels %lld layer %lld\n", oks ? pts(Fs) : 0.0L, pts(bestF), created, peakLayer);
    else printf("sol %.10Lf opt %.10Lf verdict OPTIMAL_CERT labels %lld layer %lld\n", pts(Fs), pts(Fs), created, peakLayer);
    if (argc > 3) { FILE* f = fopen(argv[3], "w");
        if (bestF > -1e299) { vector<int> o; u128 p = bestP; for (int k = 0; k < n; k++) { o.push_back((int)(p & 31)); p >>= 5; }
            for (int k = n - 1; k >= 0; k--) fprintf(f, "%d%c", o[k] + 1, k ? ' ' : '\n'); }
        else { for (int k = 0; k < n; k++) fprintf(f, "%d%c", ps[k] + 1, k + 1 < n ? ' ' : '\n'); }
        fclose(f); }
}
