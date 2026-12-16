// rr.cpp INSTANCE STALLED OPT [mode] : ruin-and-recreate with exact subset-DP reinsertion on a stalled order (small N).
// Reinsertion DP: the kept agents stay in their relative order; the k removed agents are placed anywhere (2^k masks).
// It maximises the solver's linearised objective sum V(u,w) - Cost/B (V = S/G0 - 0.002 R, G0 = G of the current order)
// under windows and precedence; the result is then scored exactly (log score, budget checked).
// modes: oracle (ruin = agents outside the LCS of stalled and optimum), rand:K:T:SEED (iterated, accept if exact score
// improves, T tries), rel:K:T:SEED (ruin grown from a random seed agent through current order neighbours and S links).
// Output: one line: tries used until the optimum was reached (or -1), final gap %.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n; ll L0, B; vector<double> Q; vector<ll> O, PI, PO; vector<vector<double>> S, R; vector<vector<int>> pred; vector<int> lo, hi;
static double score(const vector<int>& p, bool& ok) {  // exact log points, p 0-based agents in order
    ok = true; vector<int> pos(n, -1);
    for (int k = 0; k < n; k++) pos[p[k]] = k;
    ll ctx = L0; ll C = 0; double G = 0, E = 0;
    for (int k = 0; k < n; k++) { int u = p[k]; if (k + 1 < lo[u] || k + 1 > hi[u]) ok = false; for (int v : pred[u]) if (pos[v] > k) ok = false;
        C += PI[u] * ctx + PO[u] * O[u]; ctx += O[u]; if (k) { G += S[p[k-1]][u]; E += R[p[k-1]][u]; } }
    if (C > B) ok = false;
    double qs = 0; for (double q : Q) qs += q;
    return log(qs + G + 1e-12) - (double)C / (double)B - 0.002 * E;
}
static vector<int> readOrder(const char* f) { vector<int> p; ifstream in(f); int x; while (in >> x) p.push_back(x - 1); return p; }
// exact subset DP reinsertion; returns new order (or empty if infeasible)
static vector<int> reinsert(const vector<int>& cur, const vector<int>& ruin) {
    int k = ruin.size(); vector<char> inR(n, 0); for (int y : ruin) inR[y] = 1;
    vector<int> fx; for (int u : cur) if (!inR[u]) fx.push_back(u);
    int m = fx.size(); double qs = 0; for (double q : Q) qs += q;
    double G0 = 0; for (int t = 1; t < n; t++) G0 += S[cur[t-1]][cur[t]];
    double iv = 1.0 / (qs + G0 + 1e-9), ib = 1.0 / (double)B;
    auto V = [&](int u, int w) { return S[u][w] * iv - 0.002 * R[u][w]; };
    vector<ll> pre(m + 1, 0); for (int i = 0; i < m; i++) pre[i+1] = pre[i] + O[fx[i]];
    vector<ll> om(1 << k, 0); for (int s = 1; s < (1 << k); s++) { int b = __builtin_ctz(s); om[s] = om[s & (s-1)] + O[ruin[b]]; }
    vector<int> fidx(n, -1); for (int i = 0; i < m; i++) fidx[fx[i]] = i;
    // predecessor masks for ruin agents (within ruin) and max fixed index of preds
    vector<int> pmR(n, 0), pmF(n, -1);
    for (int u = 0; u < n; u++) for (int v : pred[u]) { if (inR[v]) { for (int b = 0; b < k; b++) if (ruin[b] == v) pmR[u] |= 1 << b; } else pmF[u] = max(pmF[u], fidx[v]); }
    const double NEG = -1e300; int L = k + 1;  // last: 0 = fixed fx[i-1] (or start), 1+b = ruin[b]
    size_t NS = (size_t)(m + 1) << k; vector<double> dp(NS * L, NEG); vector<int> par(NS * L, -1);
    auto id = [&](int i, int s, int l) { return (((size_t)i << k) | s) * L + l; };
    dp[id(0, 0, 0)] = 0;
    for (int i = 0; i <= m; i++) for (int s = 0; s < (1 << k); s++) for (int l = 0; l < L; l++) {
        double cv = dp[id(i, s, l)]; if (cv == NEG) continue;
        int last = l == 0 ? (i ? fx[i-1] : -1) : ruin[l-1];
        int posn = i + __builtin_popcount(s) + 1; ll before = L0 + pre[i] + om[s];
        if (i < m) { int y = fx[i];  // place next fixed agent
            bool ok = posn >= lo[y] && posn <= hi[y] && (pmR[y] & ~s) == 0;
            if (ok) { double v = cv + (last >= 0 ? V(last, y) : 0) - (double)(PI[y] * before) * ib; size_t t = id(i+1, s, 0);
                if (v > dp[t]) { dp[t] = v; par[t] = (int)(id(i, s, l)); } } }
        for (int b = 0; b < k; b++) if (!(s >> b & 1)) { int y = ruin[b];
            if (posn < lo[y] || posn > hi[y] || (pmR[y] & ~s) != 0 || pmF[y] >= i) continue;
            double v = cv + (last >= 0 ? V(last, y) : 0) - (double)(PI[y] * before) * ib; size_t t = id(i, s | 1 << b, 1 + b);
            if (v > dp[t]) { dp[t] = v; par[t] = (int)(id(i, s, l)); } }
    }
    int full = (1 << k) - 1; double best = NEG; int bl = -1;
    for (int l = 0; l < L; l++) if (dp[id(m, full, l)] > best) { best = dp[id(m, full, l)]; bl = l; }
    if (bl < 0) return {};
    vector<int> out; size_t c = id(m, full, bl);
    while (c != id(0, 0, 0)) { size_t st = c / L; int l = c % L; int i = st >> k; int s = st & full;
        out.push_back(l == 0 ? fx[i-1] : ruin[l-1]); c = par[c]; if ((int)c < 0) return {}; }
    reverse(out.begin(), out.end()); return out;
}
int main(int argc, char** argv) {
    ifstream in(argv[1]); in >> n >> L0 >> B; Q.resize(n); O.resize(n); PI.resize(n); PO.resize(n);
    for (int i = 0; i < n; i++) in >> Q[i] >> O[i] >> PI[i] >> PO[i];
    S.assign(n, vector<double>(n)); R = S; for (auto& r : S) for (auto& x : r) in >> x; for (auto& r : R) for (auto& x : r) in >> x;
    int M; in >> M; pred.assign(n, {}); for (int e = 0; e < M; e++) { int u, v; in >> u >> v; pred[v-1].push_back(u-1); }
    lo.resize(n); hi.resize(n); for (int i = 0; i < n; i++) in >> lo[i] >> hi[i];
    vector<int> cur = readOrder(argv[2]), opt = readOrder(argv[3]); bool ok;
    double fo = score(opt, ok); double fc = score(cur, ok);
    string mode = argc > 4 ? argv[4] : "oracle";
    auto gap = [&](double f) { return 100.0 * (1.0 - exp(f - fo)); };
    if (mode == "oracle") {  // LCS of positions
        vector<int> po(n); for (int k = 0; k < n; k++) po[opt[k]] = k;
        vector<int> seq; for (int u : cur) seq.push_back(po[u]);
        vector<int> dpl(n, 1), pr(n, -1); int bi = 0;
        for (int a = 0; a < n; a++) { for (int b = 0; b < a; b++) if (seq[b] < seq[a] && dpl[b] + 1 > dpl[a]) { dpl[a] = dpl[b] + 1; pr[a] = b; } if (dpl[a] > dpl[bi]) bi = a; }
        vector<char> keep(n, 0); for (int a = bi; a >= 0; a = pr[a]) keep[cur[a]] = 1;
        vector<int> ruin; for (int u = 0; u < n; u++) if (!keep[u]) ruin.push_back(u);
        vector<int> nw = reinsert(cur, ruin); double fn = nw.empty() ? -1e300 : score(nw, ok);
        printf("oracle ruin=%zu start_gap %.3f%% -> gap %.4f%% %s\n", ruin.size(), gap(fc), nw.empty() ? 99.0 : gap(fn), ok ? "" : "INFEASIBLE");
        return 0;
    }
    char kind[8]; int K, T; unsigned sd; sscanf(mode.c_str(), "%7[a-z]:%d:%d:%u", kind, &K, &T, &sd); mt19937 rng(sd);
    string kd(kind); double f = fc; int t;
    vector<vector<int>> nb(n); for (int u = 0; u < n; u++) for (int w = 0; w < n; w++) if (w != u && (S[u][w] > 0 || S[w][u] > 0)) nb[u].push_back(w);
    for (t = 1; t <= T; t++) {
        vector<int> ruin; vector<char> in2(n, 0);
        if (kd == "rand") { vector<int> a(n); iota(a.begin(), a.end(), 0); shuffle(a.begin(), a.end(), rng); ruin.assign(a.begin(), a.begin() + min(K, n)); }
        else { vector<int> pos(n); for (int k = 0; k < n; k++) pos[cur[k]] = k;
            int x = rng() % n; ruin.push_back(x); in2[x] = 1;
            while ((int)ruin.size() < min(K, n)) { int y = ruin[rng() % ruin.size()], z;
                if (rng() % 2) { int d = (rng() % 2) ? 1 : -1; int q = pos[y] + d; if (q < 0 || q >= n) continue; z = cur[q]; }
                else { if (nb[y].empty()) continue; z = nb[y][rng() % nb[y].size()]; }
                if (!in2[z]) { in2[z] = 1; ruin.push_back(z); } } }
        vector<int> nw = reinsert(cur, ruin); if (nw.empty()) continue;
        bool ok2; double fn = score(nw, ok2);
        if (ok2 && fn > f + 1e-12) { f = fn; cur = nw; }
        if (f >= fo - 1e-9) break;
    }
    printf("%s K=%d tries %d start_gap %.3f%% final_gap %.4f%%\n", kd.c_str(), K, t <= T ? t : -1, gap(fc), gap(f));
}
