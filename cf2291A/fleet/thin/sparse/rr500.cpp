// rr500.cpp INSTANCE ORDER SECONDS K W MODE SEED : windowed exact ruin-and-recreate descent on a full-size order.
// Each try: pick a random centre position a, window [a-W, a+W]; ruin K agents inside the window (MODE rand: uniform;
// rel: grown from the centre agent through current order neighbours and S links inside the window); reinsert them by an
// exact subset DP over the window (agents outside keep their positions, so cost terms with them are exact); objective is
// the solver's linearisation sum V(u,w) - Cost/B (V = S/G0 - 0.002R). Candidates are re-scored exactly (log score,
// windows, precedence, budget) and accepted if strictly better. Prints the score trajectory; writes the final order to stdout.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n; ll L0, B; vector<double> Q; vector<ll> O, PI, PO; vector<vector<float>> S, R; vector<vector<int>> pred, succ; vector<int> lo, hi;
double qs = 0;
static double score(const vector<int>& p, bool& ok) {  // p: 1-based positions, p[1..n]
    ok = true; vector<int> pos(n, -1); for (int k = 1; k <= n; k++) pos[p[k]] = k;
    ll ctx = L0, C = 0; double G = 0, E = 0;
    for (int k = 1; k <= n; k++) { int u = p[k]; if (k < lo[u] || k > hi[u]) ok = false; for (int v : pred[u]) if (pos[v] > k) ok = false;
        C += PI[u] * ctx + PO[u] * O[u]; ctx += O[u]; if (k > 1) { G += S[p[k-1]][u]; E += R[p[k-1]][u]; } }
    if (C > B) ok = false;
    return log(qs + G + 1e-12) - (double)C / (double)B - 0.002 * E;
}
int main(int argc, char** argv) {
    ifstream in(argv[1]); in >> n >> L0 >> B; Q.resize(n); O.resize(n); PI.resize(n); PO.resize(n);
    for (int i = 0; i < n; i++) { in >> Q[i] >> O[i] >> PI[i] >> PO[i]; qs += Q[i]; }
    S.assign(n, vector<float>(n)); R = S; for (auto& r : S) for (auto& x : r) in >> x; for (auto& r : R) for (auto& x : r) in >> x;
    int M; in >> M; pred.assign(n, {}); succ.assign(n, {}); for (int e = 0; e < M; e++) { int u, v; in >> u >> v; pred[v-1].push_back(u-1); succ[u-1].push_back(v-1); }
    lo.resize(n); hi.resize(n); for (int i = 0; i < n; i++) in >> lo[i] >> hi[i];
    vector<int> p(n + 2, -1); { ifstream fo(argv[2]); for (int k = 1; k <= n; k++) { fo >> p[k]; p[k]--; } }
    double secs = atof(argv[3]); int K = atoi(argv[4]), W = atoi(argv[5]); string mode = argv[6]; mt19937 rng(atoi(argv[7]));
    bool ok; double f = score(p, ok), f0 = f; if (!ok) { fprintf(stderr, "start infeasible\n"); return 1; }
    vector<vector<int>> nb(n); for (int u = 0; u < n; u++) for (int w = 0; w < n; w++) if (w != u && (S[u][w] > 0 || S[w][u] > 0)) nb[u].push_back(w);
    auto t0 = chrono::steady_clock::now(); auto el = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); };
    long tries = 0, acc = 0, cSame = 0, cInf = 0, cWorse = 0, cNone = 0; bool dbg = getenv("DBG") != nullptr; double nextRep = 0.25;
    vector<int> pos(n); const double NEG = -1e300;
    vector<double> dp; vector<int> par;
    while (el() < secs) {
        tries++;
        for (int k = 1; k <= n; k++) pos[p[k]] = k;
        int a = 1 + rng() % n, Lw = max(1, a - W), Rw = min(n, a + W);
        vector<int> ruin; vector<char> inR(n, 0);
        if (mode == "rand") { vector<int> c; for (int k = Lw; k <= Rw; k++) c.push_back(p[k]); shuffle(c.begin(), c.end(), rng);
            for (int t = 0; t < K && t < (int)c.size(); t++) { ruin.push_back(c[t]); inR[c[t]] = 1; } }
        else { int x = p[a]; ruin.push_back(x); inR[x] = 1; int guard = 0;
            while ((int)ruin.size() < K && guard++ < 50 * K) { int y = ruin[rng() % ruin.size()], z;
                if (rng() % 2) { int q = pos[y] + ((rng() % 2) ? 1 : -1); if (q < Lw || q > Rw) continue; z = p[q]; }
                else { if (nb[y].empty()) continue; z = nb[y][rng() % nb[y].size()]; if (pos[z] < Lw || pos[z] > Rw) continue; }
                if (!inR[z]) { inR[z] = 1; ruin.push_back(z); } } }
        int k = ruin.size(); if (k < 2) continue;
        vector<int> fx; for (int q = Lw; q <= Rw; q++) if (!inR[p[q]]) fx.push_back(p[q]);
        int m = fx.size(), prevA = Lw > 1 ? p[Lw-1] : -1, nextA = Rw < n ? p[Rw+1] : -1;
        double G0 = 0; for (int q = 2; q <= n; q++) G0 += S[p[q-1]][p[q]];
        double iv = 1.0 / (qs + G0 + 1e-9), ib = 1.0 / (double)B;
        auto V = [&](int u, int w) { return (double)S[u][w] * iv - 0.002 * R[u][w]; };
        ll base = L0; for (int q = 1; q < Lw; q++) base += O[p[q]];
        vector<ll> pre(m + 1, 0); for (int i = 0; i < m; i++) pre[i+1] = pre[i] + O[fx[i]];
        vector<ll> om(1 << k, 0); for (int s = 1; s < (1 << k); s++) { int b = __builtin_ctz(s); om[s] = om[s & (s-1)] + O[ruin[b]]; }
        vector<int> fidx(n, -1); for (int i = 0; i < m; i++) fidx[fx[i]] = i;
        vector<int> pmR(k, 0), pmF(k, -1), fmR(m, 0);
        for (int b = 0; b < k; b++) for (int v : pred[ruin[b]]) { if (inR[v]) { for (int c = 0; c < k; c++) if (ruin[c] == v) pmR[b] |= 1 << c; } else if (fidx[v] >= 0) pmF[b] = max(pmF[b], fidx[v]); }
        for (int i = 0; i < m; i++) for (int v : pred[fx[i]]) if (inR[v]) for (int c = 0; c < k; c++) if (ruin[c] == v) fmR[i] |= 1 << c;
        int L = k + 1; size_t NS = (size_t)(m + 1) << k; dp.assign(NS * L, NEG); par.assign(NS * L, -1);
        auto id = [&](int i, int s, int l) { return (((size_t)i << k) | s) * L + l; };
        dp[id(0, 0, 0)] = 0;
        for (int i = 0; i <= m; i++) for (int s = 0; s < (1 << k); s++) for (int l = 0; l < L; l++) {
            double cv = dp[id(i, s, l)]; if (cv == NEG) continue;
            int last = l == 0 ? (i ? fx[i-1] : prevA) : ruin[l-1];
            int posn = Lw + i + __builtin_popcount(s); ll before = base + pre[i] + om[s];
            if (i < m) { int y = fx[i];
                if (posn >= lo[y] && posn <= hi[y] && (fmR[i] & ~s) == 0) {
                    double v = cv + (last >= 0 ? V(last, y) : 0) - (double)(PI[y] * before) * ib; size_t t = id(i+1, s, 0);
                    if (v > dp[t]) { dp[t] = v; par[t] = (int)id(i, s, l); } } }
            for (int b = 0; b < k; b++) if (!(s >> b & 1)) { int y = ruin[b];
                if (posn < lo[y] || posn > hi[y] || (pmR[b] & ~s) != 0 || pmF[b] >= i) continue;
                double v = cv + (last >= 0 ? V(last, y) : 0) - (double)(PI[y] * before) * ib; size_t t = id(i, s | 1 << b, 1 + b);
                if (v > dp[t]) { dp[t] = v; par[t] = (int)id(i, s, l); } }
        }
        int full = (1 << k) - 1; double best = NEG; int bl = -1;
        for (int l = 0; l < L; l++) { double v = dp[id(m, full, l)]; if (v == NEG) continue; int last = l == 0 ? (m ? fx[m-1] : prevA) : ruin[l-1];
            if (nextA >= 0 && last >= 0) v += V(last, nextA); if (v > best) { best = v; bl = l; } }
        if (bl < 0) { cNone++; continue; }
        double cur0 = 0; { int last = prevA; ll bf = base; for (int q = Lw; q <= Rw; q++) { int y = p[q]; if (last >= 0) cur0 += V(last, y); cur0 -= (double)(PI[y] * bf) * ib; bf += O[y]; last = y; } if (nextA >= 0) cur0 += V(last, nextA); }
        vector<int> seg; size_t c = id(m, full, bl);
        while (c != id(0, 0, 0)) { size_t st = c / L; int l = c % L; int i = (int)(st >> k); seg.push_back(l == 0 ? fx[i-1] : ruin[l-1]); c = (size_t)par[c]; }
        reverse(seg.begin(), seg.end());
        bool same = true; for (int q = Lw; q <= Rw; q++) if (p[q] != seg[q - Lw]) { same = false; break; }
        if (same) { cSame++; continue; }
        vector<int> np = p; for (int q = Lw; q <= Rw; q++) np[q] = seg[q - Lw];
        bool ok2; double fn = score(np, ok2);
        if (!ok2) cInf++; else if (fn <= f + 1e-12) { cWorse++; if (dbg && cWorse < 4) fprintf(stderr, "worse: dp best %.6g exact delta %.6g\n", best - cur0, fn - f); }
        if (ok2 && fn > f + 1e-12) { f = fn; p = np; acc++; }
        if (el() >= nextRep) { fprintf(stderr, "t=%.2f tries=%ld acc=%ld gain=%.4f%%\n", el(), tries, acc, 100 * (exp(f - f0) - 1)); nextRep += 0.25; }
    }
    fprintf(stderr, "final tries=%ld acc=%ld gain=%.4f%% same=%ld infeasible=%ld worse=%ld nodp=%ld\n", tries, acc, 100 * (exp(f - f0) - 1), cSame, cInf, cWorse, cNone);
    for (int k = 1; k <= n; k++) printf("%d%c", p[k] + 1, k == n ? '\n' : ' ');
}
