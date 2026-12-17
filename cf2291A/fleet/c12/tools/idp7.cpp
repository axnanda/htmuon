// idp4.cpp: fast beam / exact DP over precedence ideals (slot-mask states) with Smith potential and regret shaping.
// usage: idp4 INST CAP [QG=0] [SHAPE=1] [REF_SA_OUT]
#include <bits/stdc++.h>
#include <immintrin.h>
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
struct Child { double v; int par; int c; };
int main(int argc, char** argv) {
    FILE* f = fopen(argv[1], "rb"); fseek(f, 0, SEEK_END); blen = ftell(f); fseek(f, 0, SEEK_SET); buf = (char*)malloc(blen + 1); if (fread(buf, 1, blen, f) != blen) return 1; buf[blen] = 0; fclose(f);
    long CAP = argc > 2 ? atol(argv[2]) : 0; double QG = argc > 3 ? atof(argv[3]) : 0; int SHAPE = argc > 4 ? atoi(argv[4]) : 1;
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
    double tPre = cpu() - t0;
    vector<int> ref; if (argc > 5) { FILE* g = fopen(argv[5], "r"); int x; while (fscanf(g, "%d", &x) == 1) ref.push_back(x - 1); fclose(g); if ((int)ref.size() != n) ref.clear(); }
    if (argc > 6 && !ref.empty()) { int D = atoi(argv[6]); for (int k = 0; k < n; k++) { int x = ref[k]; lo[x] = max(lo[x], k + 1 - D); hi[x] = min(hi[x], k + 1 + D); }
        for (int t = 0; t < n; t++) { int v = topo[t]; for (int u : pr[v]) lo[v] = max(lo[v], lo[u] + 1); }
        for (int t = n - 1; t >= 0; t--) { int u = topo[t]; for (int v : su[u]) hi[u] = min(hi[u], hi[v] - 1); } }
    // ---- beam DP ----
    vector<int> slot(n, -1), byLo(n); iota(byLo.begin(), byLo.end(), 0);
    sort(byLo.begin(), byLo.end(), [&](int a, int b) { return lo[a] < lo[b]; });
    { int freeAt[64]; for (int k = 0; k < 64; k++) freeAt[k] = 0;
      for (int x : byLo) { int s = -1; for (int k = 0; k < 64; k++) if (freeAt[k] < lo[x]) { s = k; break; } if (s < 0) { fprintf(stderr, "overlap>64\n"); return 2; } slot[x] = s; freeAt[s] = hi[x]; } }
    vector<int> sm(n), rk(n); iota(sm.begin(), sm.end(), 0);
    stable_sort(sm.begin(), sm.end(), [&](int i, int j) { return O[i] * PIN[j] < O[j] * PIN[i]; });
    for (int i = 0; i < n; i++) rk[sm[i]] = i;
    vector<double> prefPin(n + 1, 0), prefO(n + 1, 0);
    for (int i = 0; i < n; i++) { prefPin[i + 1] = prefPin[i] + PIN[sm[i]]; prefO[i + 1] = prefO[i] + O[sm[i]]; }
    double qs = 0; for (double v : Q) qs += v;
    if (QG < 0 && !ref.empty()) { double G = 0; for (int k = 1; k < n; k++) G += S[ref[k - 1] * n + ref[k]]; QG = qs + G; }
    if (QG <= 0) { double ub = 0; for (int i = 0; i < n; i++) { float mx = 0; for (int j = 0; j < n; j++) mx = max(mx, S[i * n + j]); ub += mx; } QG = qs + 0.88 * ub; }
    double iQG = 1.0 / QG, iB = 1.0 / (double)B;
    vector<float> V(n * n); for (int i = 0; i < n * n; i++) V[i] = (float)(S[i] * iQG - 0.002 * R[i]);
    // regret shaping: bestIn[y], bestOut[x] over window-compatible, precedence-compatible partners
    vector<double> bIn(n, 0), bOut(n, 0);
    if (SHAPE) for (int y = 0; y < n; y++) { double bi = -1e9, bo = -1e9; for (int x = 0; x < n; x++) if (x != y) {
        if (!reach[y][x] && lo[x] < hi[y] && hi[x] >= lo[y] - 1) bi = max(bi, (double)V[x * n + y]);
        if (!reach[x][y] && lo[x] <= hi[y] + 1 && hi[x] > lo[y]) bo = max(bo, (double)V[y * n + x]); }
        bIn[y] = bi > -1e8 ? 0.5 * bi : 0; bOut[y] = bo > -1e8 ? 0.5 * bo : 0; }
    // per-position data
    vector<vector<int>> cand(n + 2); vector<ull> leave(n + 2, 0);
    for (int x = 0; x < n; x++) { for (int k = lo[x]; k <= hi[x]; k++) cand[k].push_back(x); leave[hi[x]] |= 1ULL << slot[x]; }
    // forced (hi<=k) rank-prefix sums: for stage k, F_k = {hi<=k}; we need for candidate x: pin/O sums of F_k with rk<rk[x]
    // maintain Fenwick over ranks as k increases
    vector<double> fwP(n + 1, 0), fwO(n + 1, 0);
    auto fwAdd = [&](vector<double>& fw, int i, double v) { for (i++; i <= n; i += i & -i) fw[i] += v; };
    auto fwSum = [&](vector<double>& fw, int i) { double s = 0; for (; i > 0; i -= i & -i) s += fw[i]; return s; }; // sum of ranks < i
    vector<vector<int>> byHi(n + 2); for (int x = 0; x < n; x++) byHi[hi[x]].push_back(x);
    // state arrays
    vector<ull> cm{0}; vector<short> cl{-1}; vector<double> cv{0.0};
    vector<vector<int>> par(n + 1); vector<vector<short>> lastA(n + 1);
    size_t maxStates = 1, totStates = 0, totChildren = 0; bool trunc = false;
    vector<Child> ch; vector<ull> hk; vector<int> hv;
    short agentAt[64]; int refPrev = ref.empty() ? -1 : 0;
    for (int k = 0; k < n; k++) {
        int pos = k + 1;
        for (int x : byHi[k]) { fwAdd(fwP, rk[x], PIN[x]); fwAdd(fwO, rk[x], O[x]); } // F_k includes hi==k
        // alive agents at stage k: lo<=k, hi>=k+1 -> slot map
        for (int s = 0; s < 64; s++) agentAt[s] = -1;
        // (cheap: from cand of pos k and k+1) alive = cand[k] ∩ cand[k+1] effectively
        if (k >= 1) for (int x : cand[k]) if (hi[x] >= k + 1) agentAt[slot[x]] = (short)x;
        // alive slots in rank order
        int aliveS[64], na = 0; for (int s = 0; s < 64; s++) if (agentAt[s] >= 0) aliveS[na++] = s;
        sort(aliveS, aliveS + na, [&](int a, int b) { return rk[agentAt[a]] < rk[agentAt[b]]; });
        const vector<int>& cd = cand[pos]; int nc = cd.size(); ull lv = leave[pos];
        vector<ull> xb(nc), pm(nc, 0), lowM(nc, 0); vector<double> baseC(nc), Ox(nc), Px(nc), shIn(nc);
        for (int c = 0; c < nc; c++) {
            int x = cd[c]; xb[c] = 1ULL << slot[x];
            for (int u : pr[x]) if (hi[u] >= pos) pm[c] |= 1ULL << slot[u];
            double fP = fwSum(fwP, rk[x]), fO = fwSum(fwO, rk[x]);
            double A = (double)O[x] * prefPin[rk[x]] - (double)PIN[x] * prefO[rk[x]];
            baseC[c] = (A - ((double)O[x] * fP - (double)PIN[x] * fO)) * iB;
            for (int j = 0; j < na; j++) if (rk[agentAt[aliveS[j]]] < rk[x]) lowM[c] |= 1ULL << aliveS[j];
            Ox[c] = (double)O[x] * iB; Px[c] = (double)PIN[x] * iB; shIn[c] = bIn[x];
        }
        // pass 1: children
        ch.clear(); Child refChild{0, 0, 0}; bool haveRef = false;
        double cumP[66], cumO[66];
        int ncp = (nc + 3) & ~3; xb.resize(ncp, ~0ULL); pm.resize(ncp, 0);
        for (size_t si = 0; si < cm.size(); si++) {
            ull mk = cm[si];
            ull missing = lv & ~mk; int nmiss = __builtin_popcountll(missing);
            if (nmiss >= 2) continue;
            int last = cl[si]; double v0 = cv[si] - (last >= 0 ? bOut[last] : 0.0);
            int j = 0; cumP[0] = cumO[0] = 0;
            for (int a = 0; a < na; a++) { int s = aliveS[a]; int y = agentAt[s]; int bit = (int)(mk >> s & 1); cumP[j + 1] = cumP[j] + PIN[y]; cumO[j + 1] = cumO[j] + O[y]; j += bit; }
            const float* vrow = last >= 0 ? &V[last * n] : nullptr;
            __m256i M = _mm256_set1_epi64x((long long)mk); __m256i Z = _mm256_setzero_si256();
            for (int c0 = 0; c0 < nc; c0 += 4) {
                __m256i X = _mm256_loadu_si256((const __m256i*)&xb[c0]), P = _mm256_loadu_si256((const __m256i*)&pm[c0]);
                __m256i a1 = _mm256_cmpeq_epi64(_mm256_and_si256(M, X), Z), a2 = _mm256_cmpeq_epi64(_mm256_and_si256(M, P), P);
                int bits = _mm256_movemask_pd(_mm256_castsi256_pd(_mm256_and_si256(a1, a2)));
                while (bits) {
                    int c = c0 + __builtin_ctz(bits); bits &= bits - 1;
                    if (c >= nc) break;
                    if (nmiss && xb[c] != missing) continue;
                    int q = __builtin_popcountll(mk & lowM[c]);
                    double dc = baseC[c] - (Ox[c] * cumP[q] - Px[c] * cumO[q]);
                    double v = v0 + (vrow ? vrow[cd[c]] : 0.0f) - shIn[c] - dc;
                    ch.push_back(Child{v, (int)si, c});
                    if ((int)si == refPrev && cd[c] == ref[k]) refChild = ch.back(), haveRef = true;
                }
            }
        }
        totChildren += ch.size();
        if (ch.empty()) { fprintf(stderr, "dead at position %d\n", pos); return 3; }
        // threshold: keep top 2*CAP children before dedupe
        if (CAP > 0 && (long)ch.size() > 2 * CAP) {
            nth_element(ch.begin(), ch.begin() + 2 * CAP, ch.end(), [](const Child& a, const Child& b) { return a.v > b.v; });
            ch.resize(2 * CAP); trunc = true;
            if (haveRef) ch.push_back(refChild);
        }
        // pass 2: dedupe by (mask2,last)
        size_t hc = 1; while (hc < ch.size() * 2 + 16) hc <<= 1;
        hk.assign(hc, ~0ULL); hv.assign(hc, -1);
        vector<ull> nm; vector<short> nl; vector<double> nv; vector<int> np; nm.reserve(ch.size()); nl.reserve(ch.size()); nv.reserve(ch.size()); np.reserve(ch.size());
        for (const Child& h : ch) {
            int x = cd[h.c]; ull m2 = (cm[h.par] | xb[h.c]) & ~lv;
            ull key = m2 * 0x9E3779B97F4A7C15ULL ^ (ull)x * 0xC2B2AE3D27D4EB4FULL;
            size_t i = (key >> 20) & (hc - 1);
            while (hv[i] >= 0 && !(nm[hv[i]] == m2 && nl[hv[i]] == x)) i = (i + 1) & (hc - 1);
            if (hv[i] < 0) { hv[i] = nm.size(); nm.push_back(m2); nl.push_back((short)x); nv.push_back(h.v); np.push_back(h.par); }
            else { int id = hv[i]; if (nv[id] < h.v) { nv[id] = h.v; np[id] = h.par; } }
        }
        int refId = -1;
        if (haveRef) { ull m2 = (cm[refChild.par] | xb[refChild.c]) & ~lv; for (size_t i = 0; i < nm.size(); i++) if (nm[i] == m2 && nl[i] == ref[k]) { refId = (int)i; break; } }
        refPrev = refId;
        if (CAP > 0 && (long)nm.size() > CAP) {
            trunc = true; vector<int> id(nm.size()); iota(id.begin(), id.end(), 0);
            nth_element(id.begin(), id.begin() + CAP, id.end(), [&](int a, int b) { return nv[a] > nv[b]; }); id.resize(CAP);
            if (refId >= 0) { int at = -1; for (int i = 0; i < CAP; i++) if (id[i] == refId) at = i; if (at < 0) { id[CAP - 1] = refId; at = CAP - 1; } refPrev = at; }
            vector<ull> a1(CAP); vector<short> a2(CAP); vector<double> a3(CAP); vector<int> a5(CAP);
            for (int i = 0; i < CAP; i++) { a1[i] = nm[id[i]]; a2[i] = nl[id[i]]; a3[i] = nv[id[i]]; a5[i] = np[id[i]]; }
            nm.swap(a1); nl.swap(a2); nv.swap(a3); np.swap(a5);
        }
        maxStates = max(maxStates, nm.size()); totStates += nm.size();
        par[pos] = np; lastA[pos] = nl;
        cm.swap(nm); cl.swap(nl); cv.swap(nv);
    }
    // final: evaluate top few truly
    vector<int> id(cm.size()); iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](int a, int b) { return cv[a] - bOut[cl[a]] > cv[b] - bOut[cl[b]]; });
    double bestPts = -1; vector<int> bestOrd; ll bc = 0; double bG = 0, bE = 0;
    for (int t = 0; t < (int)id.size() && t < 8; t++) {
        vector<int> ord(n); int ci = id[t]; for (int k = n; k >= 1; k--) { ord[k - 1] = lastA[k][ci]; ci = par[k][ci]; }
        ll c; double G, E; double pts = evalTrue(ord, c, G, E);
        if (c <= B && pts > bestPts) { bestPts = pts; bestOrd = ord; bc = c; bG = G; bE = E; }
    }
    fprintf(stderr, "cap %ld QG %.1f -> Q+G %.1f maxStates %zu totStates %zu children %zu trunc %d pts %.6f cost/B %.6f G %.2f E %.3f pre %.2f cpu %.2f\n",
            CAP, QG, qs + bG, maxStates, totStates, totChildren, (int)trunc, bestPts, (double)bc / B, bG, bE, tPre, cpu() - t0);
    for (int k = 0; k < n; k++) printf("%d ", bestOrd[k] + 1); printf("\n");
}
