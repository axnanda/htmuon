// trapmoves: classify a stalled (trapped) order against the optimum. For each compound move type, scan the whole neighbourhood
// of the stalled order: number of improving feasible moves, best improvement (% points), and whether some improving move
// followed by best-improvement descent with insertions+swaps reaches the optimum value ("escape").
// Types: INS insertion, SWP swap (the annealer's own moves: a true trap has none improving), SEG segment relocation (len>=2,
// plain), SEGR segment relocation reversed, REV segment reversal, BX block exchange (lengths 1..4 x 1..4, not 1x1),
// PP pair-with-pair exchange (2x2, subset of BX), ROT3 3-agent rotation, INS2 two insertions.
// Also: positions/edges that differ between stalled and optimum, and whether one move of each type maps stalled -> optimum.
// usage: trapmoves INSTANCE STALLED OPT   (one output line: key=value ...)
#include <bits/stdc++.h>
using namespace std; typedef long long ll; typedef long double ld;
int n; ll L0, B; vector<ll> O, pin, pout; vector<double> S, R; ld Q = 0; vector<int> lo, hi; vector<vector<int>> predl;
const ld NEGF = -1e300L;
ld evalF(const vector<int>& o) {
    static vector<int> posv; posv.assign(n, -1);
    for (int k = 0; k < n; k++) { int a = o[k]; if (posv[a] >= 0) return NEGF; posv[a] = k; if (k + 1 < lo[a] || k + 1 > hi[a]) return NEGF; }
    for (int v = 0; v < n; v++) for (int u : predl[v]) if (posv[u] > posv[v]) return NEGF;
    ll c = 0, ctx = L0; ld g = 0, e = 0;
    for (int k = 0; k < n; k++) { int a = o[k]; c += pin[a] * ctx + pout[a] * O[a]; ctx += O[a]; if (k) { g += S[o[k - 1] * n + a]; e += R[o[k - 1] * n + a]; } }
    if (c > B) return NEGF; if (Q + g <= 0) return NEGF;
    return logl(Q + g) - (ld)c / B - 0.002L * e;
}
ld descend(vector<int> o) {   // best-improvement descent over insertions and swaps
    ld f = evalF(o);
    while (true) { ld bf = f; vector<int> bo;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) { vector<int> t = o; int a = t[i]; t.erase(t.begin() + i); t.insert(t.begin() + j, a); ld g = evalF(t); if (g > bf + 1e-13L) { bf = g; bo = t; } }
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) { vector<int> t = o; swap(t[i], t[j]); ld g = evalF(t); if (g > bf + 1e-13L) { bf = g; bo = t; } }
        if (bo.empty()) return f; o = bo; f = bf; }
}
// exact best order of the window st[i..i+k) with prefix/suffix fixed (labels (C,G,E) per (subset,last) with dominance)
pair<ld, vector<int>> windowBest(const vector<int>& st, int i, int k) {
    vector<int> W(st.begin() + i, st.begin() + i + k);
    ll ctx0 = L0; ll cpre = 0; ld gpre = 0, epre = 0; uint32_t preset = 0;
    vector<char> inPre(n, 0), inSuf(n, 0);
    for (int p = 0; p < i; p++) { int a = st[p]; cpre += pin[a] * ctx0 + pout[a] * O[a]; ctx0 += O[a]; if (p) { gpre += S[st[p - 1] * n + a]; epre += R[st[p - 1] * n + a]; } inPre[a] = 1; }
    for (int p = i + k; p < n; p++) inSuf[st[p]] = 1;
    ll osumW = 0; for (int a : W) osumW += O[a];
    ll ctx1 = ctx0 + osumW, csuf = 0; ld gsuf = 0, esuf = 0;
    { ll cx = ctx1; for (int p = i + k; p < n; p++) { int a = st[p]; csuf += pin[a] * cx + pout[a] * O[a]; cx += O[a]; if (p > i + k) { gsuf += S[st[p - 1] * n + a]; esuf += R[st[p - 1] * n + a]; } } }
    int prevA = i > 0 ? st[i - 1] : -1, nextA = i + k < n ? st[i + k] : -1;
    struct L { ll c; ld g, e; unsigned __int128 path; };
    int K = k; size_t NS = (size_t)1 << K;
    vector<vector<L>> lab(NS * K);
    vector<ll> osub(NS, 0); for (size_t s2 = 1; s2 < NS; s2++) { int j = __builtin_ctzll(s2); osub[s2] = osub[s2 & (s2 - 1)] + O[W[j]]; }
    auto okPrec = [&](int a, size_t sub) { for (int u : predl[a]) { if (inPre[u]) continue; if (inSuf[u]) return false; int idx = find(W.begin(), W.end(), u) - W.begin(); if (!(sub >> idx & 1)) return false; } return true; };
    for (int j = 0; j < K; j++) { int a = W[j]; int posn = i + 1; if (posn < lo[a] || posn > hi[a] || !okPrec(a, 0)) continue;
        L l{pin[a] * ctx0 + pout[a] * O[a], prevA >= 0 ? (ld)S[prevA * n + a] : 0, prevA >= 0 ? (ld)R[prevA * n + a] : 0, (unsigned __int128)j}; lab[((size_t)1 << j) * K + j].push_back(l); }
    for (size_t sub = 1; sub < NS; sub++) { int cnt = __builtin_popcountll(sub);
        for (int last = 0; last < K; last++) { auto& vec = lab[sub * K + last]; if (vec.empty()) continue;
            sort(vec.begin(), vec.end(), [](const L& x, const L& y) { return x.c != y.c ? x.c < y.c : x.g > y.g; });
            vector<L> keep; for (auto& b : vec) { bool dom = false; for (auto& a : keep) if (a.c <= b.c && a.g >= b.g && -(ld)a.c / B - 0.002L * a.e >= -(ld)b.c / B - 0.002L * b.e) { dom = true; break; } if (!dom) keep.push_back(b); }
            vec.swap(keep); if (cnt == K) continue;
            ll ctx = ctx0 + osub[sub];
            for (int j = 0; j < K; j++) { if (sub >> j & 1) continue; int a = W[j]; int posn = i + cnt + 1; if (posn < lo[a] || posn > hi[a] || !okPrec(a, sub)) continue;
                for (auto& x : vec) { L y{x.c + pin[a] * ctx + pout[a] * O[a], x.g + S[W[last] * n + a], x.e + R[W[last] * n + a], (x.path << 5) | (unsigned __int128)j}; lab[(sub | ((size_t)1 << j)) * K + j].push_back(y); } } } }
    ld best = NEGF; vector<int> bo;
    for (int last = 0; last < K; last++) for (auto& x : lab[(NS - 1) * K + last]) {
        ld g = gpre + x.g + gsuf + (nextA >= 0 ? (ld)S[W[last] * n + nextA] : 0), e = epre + x.e + esuf + (nextA >= 0 ? (ld)R[W[last] * n + nextA] : 0);
        ll c = cpre + x.c + csuf; if (c > B || Q + g <= 0) continue; ld f = logl(Q + g) - (ld)c / B - 0.002L * e;
        if (f > best) { best = f; vector<int> wo; unsigned __int128 p = x.path; for (int t = 0; t < K; t++) { wo.push_back(W[p & 31]); p >>= 5; } reverse(wo.begin(), wo.end());
            bo = st; for (int t = 0; t < K; t++) bo[i + t] = wo[t]; } }
    return {best, bo};
}
int main(int argc, char** argv) {
    ifstream in(argv[1]); in >> n >> L0 >> B; O.resize(n); pin.resize(n); pout.resize(n);
    for (int i = 0; i < n; i++) { ld q; in >> q >> O[i] >> pin[i] >> pout[i]; Q += q; }
    S.resize(n * n); R.resize(n * n); for (auto& x : S) in >> x; for (auto& x : R) in >> x;
    int m; in >> m; predl.assign(n, {}); for (int t = 0; t < m; t++) { int u, v; in >> u >> v; predl[v - 1].push_back(u - 1); }
    lo.resize(n); hi.resize(n); for (int i = 0; i < n; i++) in >> lo[i] >> hi[i];
    auto rd = [&](const char* fn) { vector<int> o(n); ifstream f(fn); for (auto& x : o) { f >> x; x--; } return o; };
    vector<int> st = rd(argv[2]), op = rd(argv[3]);
    ld fs = evalF(st), fo = evalF(op); ld U = Q + 100.0L * (n - 1); auto pts = [&](ld F) { return (double)(100.0L * expl(F) / U); };
    double gap = 100.0 * (1.0 - pts(fs) / pts(fo));
    int posdiff = 0; for (int k = 0; k < n; k++) posdiff += st[k] != op[k];
    set<pair<int, int>> es, eo; for (int k = 1; k < n; k++) { es.insert({st[k - 1], st[k]}); eo.insert({op[k - 1], op[k]}); }
    int ediff = 0; for (auto& e : eo) ediff += !es.count(e);
    int nzs = 0, nzo = 0; for (int k = 1; k < n; k++) { nzs += S[st[k - 1] * n + st[k]] > 0; nzo += S[op[k - 1] * n + op[k]] > 0; }
    // minimal ruin set = agents outside a longest common subsequence of stalled and optimum (they must move; the rest keep order)
    int lcs; { vector<vector<int>> L(n + 1, vector<int>(n + 1, 0)); for (int a = 1; a <= n; a++) for (int b = 1; b <= n; b++) L[a][b] = st[a - 1] == op[b - 1] ? L[a - 1][b - 1] + 1 : max(L[a - 1][b], L[a][b - 1]); lcs = L[n][n]; }
    printf("n=%d gap=%.4f posdiff=%d edgediff=%d ruin=%d nzS_stalled=%d nzS_opt=%d", n, gap, posdiff, ediff, n - lcs, nzs, nzo);
    struct Acc { int imp = 0; ld best = 0; bool esc = false, direct = false; };
    map<string, Acc> acc;
    vector<string> order = {"INS", "SWP", "SEG", "SEGR", "REV", "BX", "PP", "ROT3", "INS2"};
    for (auto& t : order) acc[t];
    auto consider = [&](const string& type, const vector<int>& t) {
        ld g = evalF(t); Acc& A = acc[type];
        if (fabsl(g - fo) < 1e-12L && t == op) A.direct = true;
        if (g > fs + 1e-13L) { A.imp++; A.best = max(A.best, g - fs); if (!A.esc) { ld d = descend(t); if (d > fo - 1e-12L) A.esc = true; } }
    };
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) { vector<int> t = st; int a = t[i]; t.erase(t.begin() + i); t.insert(t.begin() + j, a); consider("INS", t); }
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) { vector<int> t = st; swap(t[i], t[j]); consider("SWP", t); }
    for (int L = 2; L < n; L++) for (int i = 0; i + L <= n; i++) {
        vector<int> seg(st.begin() + i, st.begin() + i + L), rest; for (int k = 0; k < n; k++) if (k < i || k >= i + L) rest.push_back(st[k]);
        for (int j = 0; j <= (int)rest.size(); j++) { if (j == i) { vector<int> t = rest; vector<int> sr(seg.rbegin(), seg.rend()); t.insert(t.begin() + j, sr.begin(), sr.end()); consider("SEGR", t); continue; }
            vector<int> t = rest; t.insert(t.begin() + j, seg.begin(), seg.end()); consider("SEG", t);
            vector<int> t2 = rest; t2.insert(t2.begin() + j, seg.rbegin(), seg.rend()); consider("SEGR", t2); } }
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) { vector<int> t = st; reverse(t.begin() + i, t.begin() + j + 1); consider("REV", t); }
    for (int L1 = 1; L1 <= 4; L1++) for (int L2 = 1; L2 <= 4; L2++) { if (L1 == 1 && L2 == 1) continue;
        for (int i = 0; i + L1 <= n; i++) for (int j = i + L1; j + L2 <= n; j++) {
            vector<int> t; t.insert(t.end(), st.begin(), st.begin() + i); t.insert(t.end(), st.begin() + j, st.begin() + j + L2);
            t.insert(t.end(), st.begin() + i + L1, st.begin() + j); t.insert(t.end(), st.begin() + i, st.begin() + i + L1); t.insert(t.end(), st.begin() + j + L2, st.end());
            consider("BX", t); if (L1 == 2 && L2 == 2) consider("PP", t); } }
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) {
        vector<int> t = st; t[i] = st[k]; t[j] = st[i]; t[k] = st[j]; consider("ROT3", t);
        vector<int> u = st; u[i] = st[j]; u[j] = st[k]; u[k] = st[i]; consider("ROT3", u); }
    { // two insertions (all pairs): O(n^4) evaluations
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) { vector<int> t = st; int a = t[i]; t.erase(t.begin() + i); t.insert(t.begin() + j, a);
            for (int i2 = 0; i2 < n; i2++) for (int j2 = 0; j2 < n; j2++) if (i2 != j2) { vector<int> u = t; int b = u[i2]; u.erase(u.begin() + i2); u.insert(u.begin() + j2, b); consider("INS2", u); } } }
    // window DP moves: one window (best over positions) and iterated window-DP descent; sizes 6, 8, 10, 12
    for (int k : {6, 8, 10, 12, 14, 16}) { if (k > n) continue; string nm = "WIN" + to_string(k); order.push_back(nm); acc[nm];
        for (int i = 0; i + k <= n; i++) { auto [f, t] = windowBest(st, i, k); if (f > NEGF) consider(nm, t); }
        // iterated: sweep windows until no improvement, then insertion/swap descent
        vector<int> cur = st; ld fc = fs; bool imp = true; int sweeps = 0;
        while (imp && sweeps < 50) { imp = false; sweeps++; for (int i = 0; i + k <= n; i++) { auto [f, t] = windowBest(cur, i, k); if (f > fc + 1e-13L) { fc = f; cur = t; imp = true; } } }
        ld fd = descend(cur); string nm2 = nm + "it"; order.push_back(nm2); Acc& A = acc[nm2]; if (fd > fs + 1e-13L) { A.imp = 1; A.best = fd - fs; } A.esc = fd > fo - 1e-12L; }
    for (auto& tname : order) { Acc& A = acc[tname]; printf(" %s=%d/%.4f/%d%s", tname.c_str(), A.imp, A.imp ? 100.0 * (double)(expl(A.best) - 1) : 0.0, (int)A.esc, A.direct ? "/D" : ""); }
    printf("\n");
}
