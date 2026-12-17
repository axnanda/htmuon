// idp2.cpp: fast DP over precedence ideals x last agent (slot-mask states), linearised objective
//   value = sum_edges (S/QG - 0.002 R) - Cost/B. Exact when no state cap is hit.
// usage: idp2 INST [CAP=0 unlimited] [QG=0 auto] [ITER=2]
// CAP>0: per-stage beam on value + h (admissible-ish potential: none yet) -> heuristic
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef unsigned long long ull;
int n; ll L0, B; vector<double> Q; vector<ll> O, PIN, POUT; vector<float> S, R; vector<int> lo, hi;
vector<vector<int>> su, pr;
static char* buf; static size_t blen, bp;
static double rd() { while (bp < blen && isspace(buf[bp])) bp++; char* e; double v = strtod(buf + bp, &e); bp = e - buf; return v; }
double cpu() { timespec t; clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
double evalTrue(const vector<int>& ord, ll& c, double& G, double& E) {
    c = 0; ll T = L0; G = 0; E = 0;
    for (int k = 0; k < n; k++) { int x = ord[k]; c += PIN[x] * T + POUT[x] * O[x]; T += O[x]; if (k) { G += S[ord[k - 1] * n + x]; E += R[ord[k - 1] * n + x]; } }
    double q = 0; for (double v : Q) q += v; double U = q + 100.0 * (n - 1);
    return 100.0 * (q + G) / U * exp(-(double)c / B) * exp(-0.002 * E);
}
// open-addressing table keyed by (mask,last)
struct HT {
    vector<ull> km; vector<int> kl, val; size_t cap = 0, cnt = 0;
    void init(size_t want) { cap = 1; while (cap < want * 2) cap <<= 1; km.assign(cap, 0); kl.assign(cap, -1); val.assign(cap, -1); cnt = 0; }
    // returns slot; found flag
    inline size_t find(ull m, int l, bool& found) {
        ull h = (m ^ ((ull)l * 0x9E3779B97F4A7C15ULL)) * 0xD6E8FEB86659FD93ULL; size_t i = (h >> 17) & (cap - 1);
        while (kl[i] >= 0) { if (km[i] == m && kl[i] == l) { found = true; return i; } i = (i + 1) & (cap - 1); }
        found = false; return i;
    }
};
int main(int argc, char** argv) {
    FILE* f = fopen(argv[1], "rb"); fseek(f, 0, SEEK_END); blen = ftell(f); fseek(f, 0, SEEK_SET); buf = (char*)malloc(blen + 1); if (fread(buf, 1, blen, f) != blen) return 1; buf[blen] = 0; fclose(f);
    long CAP = argc > 2 ? atol(argv[2]) : 0; double QG = argc > 3 ? atof(argv[3]) : 0; int ITER = argc > 4 ? atoi(argv[4]) : 2;
    n = (int)rd(); L0 = (ll)rd(); B = (ll)rd();
    Q.resize(n); O.resize(n); PIN.resize(n); POUT.resize(n);
    for (int i = 0; i < n; i++) { Q[i] = rd(); O[i] = (ll)rd(); PIN[i] = (ll)rd(); POUT[i] = (ll)rd(); }
    S.resize(n * n); R.resize(n * n);
    for (int i = 0; i < n * n; i++) S[i] = rd();
    for (int i = 0; i < n * n; i++) R[i] = rd();
    int m = (int)rd(); su.assign(n, {}); pr.assign(n, {});
    for (int e = 0; e < m; e++) { int u = (int)rd() - 1, v = (int)rd() - 1; su[u].push_back(v); pr[v].push_back(u); }
    lo.resize(n); hi.resize(n); for (int i = 0; i < n; i++) { lo[i] = (int)rd(); hi[i] = (int)rd(); }
    double t0 = cpu();
    vector<int> deg(n), topo; for (int i = 0; i < n; i++) deg[i] = pr[i].size(); for (int i = 0; i < n; i++) if (!deg[i]) topo.push_back(i);
    for (size_t h = 0; h < topo.size(); h++) for (int v : su[topo[h]]) if (--deg[v] == 0) topo.push_back(v);
    vector<bitset<512>> reach(n), anc(n);
    for (int t = n - 1; t >= 0; t--) { int u = topo[t]; for (int v : su[u]) { reach[u] |= reach[v]; reach[u][v] = 1; } }
    for (int t = 0; t < n; t++) { int v = topo[t]; for (int u : pr[v]) { anc[v] |= anc[u]; anc[v][u] = 1; } }
    for (int t = 0; t < n; t++) { int v = topo[t]; lo[v] = max(lo[v], (int)anc[v].count() + 1); for (int u : pr[v]) lo[v] = max(lo[v], lo[u] + 1); }
    for (int t = n - 1; t >= 0; t--) { int u = topo[t]; hi[u] = min(hi[u], n - (int)reach[u].count()); for (int v : su[u]) hi[u] = min(hi[u], hi[v] - 1); }
    if (argc > 6) { // corridor around a reference order
        int D = atoi(argv[6]); FILE* g = fopen(argv[5], "r"); vector<int> pr0(n);
        for (int k = 0; k < n; k++) { int x; if (fscanf(g, "%d", &x) != 1) return 4; pr0[x - 1] = k + 1; } fclose(g);
        for (int x = 0; x < n; x++) { lo[x] = max(lo[x], pr0[x] - D); hi[x] = min(hi[x], pr0[x] + D); }
        // re-tighten by precedence (monotone)
        for (int t = 0; t < n; t++) { int v = topo[t]; for (int u : pr[v]) lo[v] = max(lo[v], lo[u] + 1); }
        for (int t = n - 1; t >= 0; t--) { int u = topo[t]; for (int v : su[u]) hi[u] = min(hi[u], hi[v] - 1); }
    }
    // slots: interval coloring of [lo,hi]
    vector<int> slot(n, -1), byLo(n); iota(byLo.begin(), byLo.end(), 0);
    sort(byLo.begin(), byLo.end(), [&](int a, int b) { return lo[a] < lo[b]; });
    { vector<int> freeAt(64, 0); // slot free from position freeAt (exclusive end of previous interval)
      for (int x : byLo) { int s = -1; for (int k = 0; k < 64; k++) if (freeAt[k] < lo[x]) { s = k; break; } if (s < 0) { fprintf(stderr, "more than 64 overlapping windows\n"); return 2; } slot[x] = s; freeAt[s] = hi[x]; } }
    // per position: candidates, leave mask (agents with hi == pos), pred masks
    vector<vector<int>> cand(n + 2); vector<ull> leave(n + 2, 0);
    for (int x = 0; x < n; x++) { for (int k = lo[x]; k <= hi[x]; k++) cand[k].push_back(x); leave[hi[x]] |= 1ULL << slot[x]; }
    vector<ull> pmask(n, 0); // preds that are still undecided at some point: their slots; a pred u of x has hi[u] < hi[x] and lo[u] < lo[x]
    // pred u is checked at placement of x at position k: u must be placed: if hi[u] < k, u is forced (placed) automatically; else need bit. Since slot of u is unique while u alive, use bit.
    // but slot of u may be reused after u leaves; u leaves at hi[u] (< k) -> forced placed -> no need to check. So check only preds with hi[u] >= k.
    vector<vector<pair<int, int>>> predHi(n); // (hi[u], slot) per x
    for (int x = 0; x < n; x++) for (int u : pr[x]) predHi[x].push_back({hi[u], slot[u]});
    double qs = 0; for (double v : Q) qs += v;
    if (QG <= 0) { double ub = 0; for (int i = 0; i < n; i++) { float mx = 0; for (int j = 0; j < n; j++) mx = max(mx, S[i * n + j]); ub += mx; } QG = qs + 0.88 * ub; }
    double iB = 1.0 / (double)B;
    size_t maxStates = 0, totStates = 0; bool trunc = false; vector<int> bestOrd; double bestPts = -1;
    for (int it = 0; it < ITER; it++) {
        double iQG = 1.0 / QG;
        vector<float> V(n * n); for (int i = 0; i < n * n; i++) V[i] = (float)(S[i] * iQG - 0.002 * R[i]);
        // states: arrays per stage
        vector<ull> cm{0}; vector<short> cl{-1}; vector<double> cv{0.0}; vector<ll> cT{L0};
        vector<vector<int>> par(n + 1); vector<vector<short>> lastA(n + 1);
        HT ht; maxStates = 0; totStates = 0; trunc = false;
        for (int k = 0; k < n; k++) {
            int pos = k + 1; const vector<int>& cd = cand[pos]; ull lv = leave[pos];
            size_t want = cm.size() * 3 + 64; ht.init(want);
            vector<ull> nm; vector<short> nl; vector<double> nv; vector<ll> nT; vector<int> np;
            nm.reserve(want); nl.reserve(want); nv.reserve(want); nT.reserve(want); np.reserve(want);
            // precompute pred masks for candidates at this position (preds with hi >= pos)
            vector<ull> pm(cd.size(), 0); vector<ull> xb(cd.size());
            for (size_t c = 0; c < cd.size(); c++) { int x = cd[c]; xb[c] = 1ULL << slot[x]; for (auto& ph : predHi[x]) if (ph.first >= pos) pm[c] |= 1ULL << ph.second; }
            for (size_t si = 0; si < cm.size(); si++) {
                ull mk = cm[si]; int last = cl[si]; double v0 = cv[si]; ll T = cT[si];
                const float* vrow = last >= 0 ? &V[last * n] : nullptr;
                for (size_t c = 0; c < cd.size(); c++) {
                    int x = cd[c];
                    if (mk & xb[c]) continue;
                    if ((mk & pm[c]) != pm[c]) continue;
                    ull m2 = mk | xb[c];
                    if ((m2 & lv) != lv) continue;
                    m2 &= ~lv;
                    double v = v0 + (vrow ? vrow[x] : 0.0f) - (double)(PIN[x] * T + POUT[x] * O[x]) * iB;
                    bool found; size_t h = ht.find(m2, x, found);
                    if (!found) { ht.km[h] = m2; ht.kl[h] = x; ht.val[h] = (int)nm.size(); nm.push_back(m2); nl.push_back((short)x); nv.push_back(v); nT.push_back(T + O[x]); np.push_back((int)si); }
                    else { int id = ht.val[h]; if (nv[id] < v) { nv[id] = v; np[id] = (int)si; } }
                }
            }
            if (nm.empty()) { fprintf(stderr, "dead at position %d\n", pos); return 3; }
            maxStates = max(maxStates, nm.size()); totStates += nm.size();
            if (CAP > 0 && (long)nm.size() > CAP) {
                trunc = true; vector<int> id(nm.size()); iota(id.begin(), id.end(), 0);
                nth_element(id.begin(), id.begin() + CAP, id.end(), [&](int a, int b) { return nv[a] > nv[b]; }); id.resize(CAP);
                vector<ull> a1; vector<short> a2; vector<double> a3; vector<ll> a4; vector<int> a5;
                for (int i : id) { a1.push_back(nm[i]); a2.push_back(nl[i]); a3.push_back(nv[i]); a4.push_back(nT[i]); a5.push_back(np[i]); }
                nm.swap(a1); nl.swap(a2); nv.swap(a3); nT.swap(a4); np.swap(a5);
            }
            par[pos] = np; lastA[pos] = nl;
            cm.swap(nm); cl.swap(nl); cv.swap(nv); cT.swap(nT);
        }
        int bi = 0; for (int i = 1; i < (int)cm.size(); i++) if (cv[i] > cv[bi]) bi = i;
        vector<int> ord(n); int ci = bi; for (int k = n; k >= 1; k--) { ord[k - 1] = lastA[k][ci]; ci = par[k][ci]; }
        ll c; double G, E; double pts = evalTrue(ord, c, G, E);
        fprintf(stderr, "iter %d QG %.1f -> Q+G %.1f  maxStates %zu totStates %zu trunc %d lin %.6f pts %.6f cost/B %.6f G %.2f E %.3f cpu %.2f\n", it, QG, qs + G, maxStates, totStates, (int)trunc, cv[bi], pts, (double)c / B, G, E, cpu() - t0);
        if (pts > bestPts) { bestPts = pts; bestOrd = ord; }
        if (fabs(qs + G - QG) < 0.5) break;
        QG = qs + G;
    }
    for (int k = 0; k < n; k++) printf("%d ", bestOrd[k] + 1); printf("\n");
}
