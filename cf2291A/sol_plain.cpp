// sol_plain.cpp — CF 2291A: penalty-based simulated annealing on the permutation (fleet worker "plain").
// Objective F = ln(Q+G) - Cost/B - 0.002E.  Moves: block swap (insert / segment move), point swap.
// Constraints (precedence, windows, budget) are penalties with geometrically increasing weights; the
// answer is the best fully feasible state seen (exact check), else a constructed feasible fallback.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

static const int MAXN = 500;
static const int STR = 512;  // matrix row stride
static chrono::steady_clock::time_point T_START;
static inline double elapsed() { return chrono::duration<double>(chrono::steady_clock::now() - T_START).count(); }
static double envd(const char* k, double d) { const char* v = getenv(k); return v ? atof(v) : d; }

// ---------------- input ----------------
static char* ibuf; static size_t ilen, ipos;
static inline void skipws() { while (ipos < ilen && (unsigned char)ibuf[ipos] <= ' ') ipos++; }
static inline ll readInt() { skipws(); ll x = 0; while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { x = x * 10 + (ibuf[ipos] - '0'); ipos++; } return x; }
static inline double readReal() {
    skipws(); ll ip = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { ip = ip * 10 + (ibuf[ipos] - '0'); ipos++; }
    double v = (double)ip;
    if (ipos < ilen && ibuf[ipos] == '.') {
        ipos++; double f = 0.1;
        while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { v += f * (ibuf[ipos] - '0'); f *= 0.1; ipos++; }
    }
    return v;
}

// ---------------- instance ----------------
static int N, SENT;
static ll L0v, Bv;
static double QS, constCost, invB;
static ll Oi[MAXN + 1], Pi[MAXN + 1], POi[MAXN + 1];
static double Od[MAXN + 1], Pd[MAXN + 1], keyS[MAXN + 1];
static float Sm[(MAXN + 1) * STR], Rm[(MAXN + 1) * STR], Wm[(MAXN + 1) * STR];
static int Lw[MAXN + 1], Rw[MAXN + 1], nonfull[MAXN + 1];
static vector<int> adjS, adjL;            // CSR: value = nb*2 + (nb is successor)
static vector<pair<int, int>> edges;
static vector<vector<int>> preds, succs;

// ---------------- state ----------------
struct State {
    int perm[MAXN + 2], pos[MAXN + 1];
    double PO[MAXN + 3], PP[MAXN + 3];  // PO[t] = sum O over positions 1..t-1
    int LLp[MAXN + 2], RRp[MAXN + 2], NF[MAXN + 3];
    double G, E, vc;  // vc = variable cost part
    int vW, vP;
};
static State st;

static inline int violOf(int p, int l, int r) { return max(0, l - p) + max(0, p - r); }

static void recompute(State& s) {
    s.perm[0] = SENT; s.perm[N + 1] = SENT;
    for (int t = 1; t <= N; t++) s.pos[s.perm[t]] = t;
    s.PO[1] = 0; s.PP[1] = 0; s.NF[1] = 0;
    for (int t = 1; t <= N; t++) {
        int a = s.perm[t];
        s.PO[t + 1] = s.PO[t] + Od[a]; s.PP[t + 1] = s.PP[t] + Pd[a]; s.NF[t + 1] = s.NF[t] + nonfull[a];
        s.LLp[t] = Lw[a]; s.RRp[t] = Rw[a];
    }
    s.G = 0; s.E = 0; s.vc = 0; s.vW = 0; s.vP = 0;
    for (int t = 1; t < N; t++) { int a = s.perm[t], b = s.perm[t + 1]; s.G += Sm[a * STR + b]; s.E += Rm[a * STR + b]; }
    for (int t = 1; t <= N; t++) { s.vc += Pd[s.perm[t]] * s.PO[t]; s.vW += violOf(t, Lw[s.perm[t]], Rw[s.perm[t]]); }
    for (auto& e : edges) if (s.pos[e.first] > s.pos[e.second]) s.vP++;
}

// exact evaluation (long double) of a permutation (1-based perm[1..N]); returns -inf if invalid
static long double exactF(const int* perm, bool* feasible = nullptr) {
    static int pos[MAXN + 1];
    vector<char> seen(N, 0);
    bool ok = true;
    for (int t = 1; t <= N; t++) { int a = perm[t]; if (a < 0 || a >= N || seen[a]) return -1e18L; seen[a] = 1; pos[a] = t; }
    for (int a = 0; a < N; a++) if (pos[a] < Lw[a] || pos[a] > Rw[a]) ok = false;
    for (auto& e : edges) if (pos[e.first] > pos[e.second]) ok = false;
    long double G = 0, E = 0, C = 0, T = (long double)L0v;
    for (int t = 1; t <= N; t++) {
        int a = perm[t];
        C += (long double)Pi[a] * T + (long double)POi[a] * Oi[a];
        T += Oi[a];
        if (t < N) { int b = perm[t + 1]; G += Sm[a * STR + b]; E += Rm[a * STR + b]; }
    }
    if (C > (long double)Bv) ok = false;
    if (feasible) *feasible = ok;
    long double qg = QS + G;
    long double F = (qg > 0 ? logl(qg) : -1e9L) - C / (long double)Bv - 0.002L * E;
    return F;
}

static ull rs = 88172645463325252ULL;
static inline ull rng() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }

// ---------------- feasible construction (precedence + windows) ----------------
// modified release/deadlines, then list scheduling: prefer smallest Smith key unless that breaks EDF feasibility.
static vector<int> topo;
static vector<int> lmod, rmod;
static bool edfFeasibleFrom(const vector<char>& placed, int startPos, vector<int>* out) {
    // EDF on remaining agents from position startPos, using lmod/rmod and precedence among remaining.
    static vector<int> indeg; indeg.assign(N, 0);
    for (auto& e : edges) if (!placed[e.first] && !placed[e.second]) indeg[e.second]++;
    // agents ready by precedence, bucketed by lmod
    vector<vector<int>> rel(N + 2);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;  // (rmod, agent)
    for (int a = 0; a < N; a++) if (!placed[a] && indeg[a] == 0) { if (lmod[a] <= startPos) pq.push({rmod[a], a}); else rel[min(lmod[a], N + 1)].push_back(a); }
    for (int k = startPos; k <= N; k++) {
        for (int a : rel[k]) pq.push({rmod[a], a});
        rel[k].clear();
        if (pq.empty()) return false;
        auto [d, a] = pq.top(); pq.pop();
        if (d < k) return false;
        if (out) out->push_back(a);
        for (int i = adjS[a]; i < adjS[a + 1]; i++) {
            int v = adjL[i] >> 1;
            if (!(adjL[i] & 1) || placed[v]) continue;
            if (--indeg[v] == 0) { if (lmod[v] <= k + 1) pq.push({rmod[v], v}); else rel[min(lmod[v], N + 1)].push_back(v); }
        }
    }
    return true;
}

static vector<int> buildFeasible() {
    // topo order
    vector<int> indeg(N, 0); for (auto& e : edges) indeg[e.second]++;
    topo.clear(); { vector<int> q; for (int a = 0; a < N; a++) if (!indeg[a]) q.push_back(a); size_t h = 0; while (h < q.size()) { int a = q[h++]; topo.push_back(a); for (int v : succs[a]) if (--indeg[v] == 0) q.push_back(v); } }
    lmod.assign(N, 1); rmod.assign(N, N);
    for (int a = 0; a < N; a++) { lmod[a] = Lw[a]; rmod[a] = Rw[a]; }
    for (int a : topo) for (int v : succs[a]) lmod[v] = max(lmod[v], lmod[a] + 1);
    for (int i = (int)topo.size() - 1; i >= 0; i--) { int a = topo[i]; for (int v : succs[a]) rmod[a] = min(rmod[a], rmod[v] - 1); }
    vector<char> placed(N, 0);
    vector<int> order; order.reserve(N);
    vector<int> cand(N); iota(cand.begin(), cand.end(), 0);
    sort(cand.begin(), cand.end(), [](int a, int b) { return keyS[a] < keyS[b]; });
    vector<int> npred(N, 0); for (auto& e : edges) npred[e.second]++;
    double t0 = elapsed();
    for (int k = 1; k <= N; k++) {
        int chosen = -1;
        bool timeUp = elapsed() - t0 > 0.5;
        if (!timeUp) {
            for (int a : cand) {
                if (placed[a] || npred[a] > 0 || lmod[a] > k || rmod[a] < k) continue;
                placed[a] = 1;
                bool ok = edfFeasibleFrom(placed, k + 1, nullptr);
                placed[a] = 0;
                if (ok) { chosen = a; break; }
            }
        }
        if (chosen < 0) {  // pure EDF choice
            int best = -1;
            for (int a = 0; a < N; a++) if (!placed[a] && npred[a] == 0 && lmod[a] <= k) { if (best < 0 || rmod[a] < rmod[best] || (rmod[a] == rmod[best] && keyS[a] < keyS[best])) best = a; }
            if (best < 0) for (int a = 0; a < N; a++) if (!placed[a] && npred[a] == 0) { if (best < 0 || lmod[a] < lmod[best]) best = a; }
            if (best < 0) for (int a = 0; a < N; a++) if (!placed[a]) { best = a; break; }
            chosen = best;
        }
        placed[chosen] = 1; order.push_back(chosen);
        for (int v : succs[chosen]) npred[v]--;
    }
    return order;
}

// ---------------- annealer ----------------
static double LNT[65536];
static int DT[4096];  // distance table

int main() {
    T_START = chrono::steady_clock::now();
    double TLIM = envd("TL", 4.6);
    // read input
    {
        size_t cap = 1 << 22; ibuf = (char*)malloc(cap); ilen = 0;
        while (true) { if (ilen == cap) { cap *= 2; ibuf = (char*)realloc(ibuf, cap); } size_t r = fread(ibuf + ilen, 1, cap - ilen, stdin); if (r == 0) break; ilen += r; }
        ipos = 0;
    }
    N = (int)readInt(); L0v = readInt(); Bv = readInt(); SENT = N;
    QS = 0;
    for (int i = 0; i < N; i++) { double q = readReal(); QS += q; Oi[i] = llround(readReal()); Pi[i] = llround(readReal()); POi[i] = llround(readReal()); }
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) Sm[i * STR + j] = (float)readReal();
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) Rm[i * STR + j] = (float)readReal();
    for (int i = 0; i < N; i++) { Sm[i * STR + i] = 0; Rm[i * STR + i] = 0; }
    int M = (int)readInt();
    preds.assign(N, {}); succs.assign(N, {});
    for (int e = 0; e < M; e++) { int u = (int)readInt() - 1, v = (int)readInt() - 1; edges.push_back({u, v}); succs[u].push_back(v); preds[v].push_back(u); }
    for (int i = 0; i < N; i++) { Lw[i] = (int)readInt(); Rw[i] = (int)readInt(); nonfull[i] = (Lw[i] > 1 || Rw[i] < N) ? 1 : 0; }
    Od[SENT] = Pd[SENT] = 0; Oi[SENT] = Pi[SENT] = 0; Lw[SENT] = 1; Rw[SENT] = N; nonfull[SENT] = 0;
    double sumPin = 0, sumPO = 0;
    for (int i = 0; i < N; i++) { Od[i] = (double)Oi[i]; Pd[i] = (double)Pi[i]; keyS[i] = (Od[i] + 1e-9) / Pd[i]; sumPin += Pd[i]; sumPO += (double)POi[i] * Oi[i]; }
    constCost = (double)L0v * sumPin + sumPO;
    invB = 1.0 / (double)Bv;
    adjS.assign(N + 2, 0);
    for (int a = 0; a < N; a++) adjS[a + 1] = adjS[a] + (int)preds[a].size() + (int)succs[a].size();
    adjS[N + 1] = adjS[N];
    adjL.resize(adjS[N]);
    for (int a = 0; a < N; a++) { int k = adjS[a]; for (int v : succs[a]) adjL[k++] = v * 2 + 1; for (int u : preds[a]) adjL[k++] = u * 2; }

    if (N == 1) { printf("1\n"); return 0; }

    // ---- feasible construction ----
    vector<int> feas = buildFeasible();
    static int fallback[MAXN + 2];
    for (int t = 1; t <= N; t++) fallback[t] = feas[t - 1];
    bool fbFeas = false; long double fbF = exactF(fallback, &fbFeas);

    // ---- brute force for tiny N ----
    if (N <= 8) {
        vector<int> p(N); iota(p.begin(), p.end(), 0);
        static int tmp[MAXN + 2]; long double best = -1e30L; vector<int> bp;
        do {
            for (int t = 1; t <= N; t++) tmp[t] = p[t - 1];
            bool f; long double F = exactF(tmp, &f);
            if (f && F > best) { best = F; bp = p; }
        } while (next_permutation(p.begin(), p.end()));
        if (bp.empty()) bp = feas;
        for (int t = 0; t < N; t++) printf("%d%c", bp[t] + 1, t + 1 < N ? ' ' : '\n');
        return 0;
    }

    // ---- SA setup ----
    for (int i = 0; i < 65536; i++) LNT[i] = log((i + 0.5) / 65536.0);
    {
        // distance distribution: mixture
        double pS = envd("DS", 0.35), pM = envd("DM", 0.45);  // short U[1,4], medium log-uniform [1,DMAX], else log-uniform [1,N]
        double dmax = envd("DMAX", 64);
        for (int i = 0; i < 4096; i++) {
            double u = (i + 0.5) / 4096.0; int d;
            if (u < pS) d = 1 + (int)(u / pS * 4);
            else if (u < pS + pM) { double v = (u - pS) / pM; d = (int)exp(v * log(dmax + 1)); }
            else { double v = (u - pS - pM) / (1 - pS - pM); d = (int)exp(v * log((double)N + 1)); }
            d = max(1, min(d, N - 1)); DT[i] = d;
        }
        // shuffle so table index bits are uniform
        for (int i = 4095; i > 0; i--) { int j = rng() % (i + 1); swap(DT[i], DT[j]); }
    }
    for (int t = 1; t <= N; t++) st.perm[t] = fallback[t];
    if (getenv("INIT")) { FILE* fi = fopen(getenv("INIT"), "r"); if (fi) { for (int t = 1; t <= N; t++) { int a; if (fscanf(fi, "%d", &a) == 1) st.perm[t] = a - 1; } fclose(fi); } }
    recompute(st);

    // temperature scale from the data: mean absolute deviation of S (in ln units) and of R
    double baseT;
    {
        double ms = 0, mr = 0; ll cnt = 0;
        for (int a = 0; a < N; a++) for (int b = 0; b < N; b++) if (a != b) { ms += Sm[a * STR + b]; mr += Rm[a * STR + b]; cnt++; }
        ms /= cnt; mr /= cnt;
        double ds = 0, dr = 0;
        for (int a = 0; a < N; a++) for (int b = 0; b < N; b++) if (a != b) { ds += fabs(Sm[a * STR + b] - ms); dr += fabs(Rm[a * STR + b] - mr); }
        ds /= cnt; dr /= cnt;
        double gGuess = 0.85 * 100.0 * (N - 1);
        baseT = ds / (QS + gGuess) + 0.002 * dr;
        if (baseT < 1e-7) baseT = 1e-7;
    }
    double T0 = envd("T0", -1), T1 = envd("T1", -1);
    if (T0 < 0) T0 = envd("A0", 0.5) * baseT;
    if (T1 < 0) T1 = envd("A1", 0.05) * baseT;
    double lamP0 = envd("LP0", 0.01), lamP1 = envd("LP1", 1.0);
    double lamW0 = envd("LW0", 0.003), lamW1 = envd("LW1", 0.3);
    double lamB0 = envd("LB0", 2.0), lamB1 = envd("LB1", 2000.0);
    int pIns = (int)(envd("PINS", 0.55) * 256), pSwp = (int)(envd("PSWP", 0.25) * 256);  // rest: segment
    int LMAX = (int)envd("LMAX", 6);
    int verbose = (int)envd("VERB", 0);

    // W matrix
    double Gw = -1;
    auto rebuildW = [&]() {
        double inv = 1.0 / (QS + st.G);
        float fi = (float)inv;
        for (int a = 0; a < N; a++) {
            float* w = Wm + a * STR; const float* s = Sm + a * STR; const float* r = Rm + a * STR;
            for (int b = 0; b < N; b++) w[b] = s[b] * fi - 0.002f * r[b];
            w[SENT] = 0;
        }
        for (int b = 0; b <= N; b++) Wm[SENT * STR + b] = 0;
        Gw = st.G;
    };
    rebuildW();
    // ---- candidate lists (targeted moves): top-K successors / predecessors by W minus Smith displacement cost ----
    int KN = (int)envd("KN", 8);
    double PT = envd("PT", 0.8);
    int pTgt = (int)(PT * 256);
    static int CS[MAXN][32], CP[MAXN][32];
    {
        vector<int> so(N); iota(so.begin(), so.end(), 0);
        sort(so.begin(), so.end(), [](int a, int b) { return keyS[a] < keyS[b]; });
        vector<int> sr(N); for (int r2 = 0; r2 < N; r2++) sr[so[r2]] = r2;
        vector<double> POs(N + 1, 0), PPs(N + 1, 0);
        for (int r2 = 0; r2 < N; r2++) { POs[r2 + 1] = POs[r2] + Od[so[r2]]; PPs[r2 + 1] = PPs[r2] + Pd[so[r2]]; }
        // displacement cost of moving x from its Smith rank to rank rt (passing the agents in between)
        auto dcost = [&](int x, int rt) {
            int rx = sr[x];
            if (rt > rx) { double o = POs[rt + 1] - POs[rx + 1], pp = PPs[rt + 1] - PPs[rx + 1]; return Pd[x] * o - Od[x] * pp; }
            if (rt < rx) { double o = POs[rx] - POs[rt], pp = PPs[rx] - PPs[rt]; return Od[x] * pp - Pd[x] * o; }
            return 0.0;
        };
        // W with a guessed final G
        vector<float> sv; sv.reserve((size_t)N * N); for (int a = 0; a < N; a++) for (int b = 0; b < N; b++) if (a != b) sv.push_back(Sm[a * STR + b]);
        nth_element(sv.begin(), sv.begin() + sv.size() * 95 / 100, sv.end());
        double gG = sv[sv.size() * 95 / 100] * (N - 1);
        double inv = 1.0 / (QS + gG);
        double cw = envd("CW", 1.0);
        KN = min(KN, min(32, N - 1));
        vector<pair<double, int>> v;
        for (int x = 0; x < N; x++) {
            v.clear();
            for (int y = 0; y < N; y++) if (y != x) v.push_back({Sm[x * STR + y] * inv - 0.002 * Rm[x * STR + y] - cw * min(dcost(x, sr[y]), dcost(y, sr[x])) * invB, y});
            partial_sort(v.begin(), v.begin() + KN, v.end(), greater<pair<double, int>>());
            for (int k2 = 0; k2 < KN; k2++) CS[x][k2] = v[k2].second;
            v.clear();
            for (int y = 0; y < N; y++) if (y != x) v.push_back({Sm[y * STR + x] * inv - 0.002 * Rm[y * STR + x] - cw * min(dcost(x, sr[y]), dcost(y, sr[x])) * invB, y});
            partial_sort(v.begin(), v.begin() + KN, v.end(), greater<pair<double, int>>());
            for (int k2 = 0; k2 < KN; k2++) CP[x][k2] = v[k2].second;
        }
    }

    // ---- scan ("best insertion") move parameters ----
    int pScan = (int)(envd("PSCAN", 0.0) * 256), SD = (int)envd("SD", 60);
    static signed char relM[MAXN * STR];
    for (auto& e : edges) { relM[e.second * STR + e.first] = 1; relM[e.first * STR + e.second] = -1; }  // relM[x][m]=+1: m pred of x
    float wmaxAll = -1e30f, wminAll = 1e30f;
    for (int a = 0; a < N; a++) for (int b = 0; b < N; b++) if (a != b) { wmaxAll = max(wmaxAll, Wm[a * STR + b]); wminAll = min(wminAll, Wm[a * STR + b]); }
    ull nScan = 0, nScanAcc = 0;

    double tStart = elapsed();
    double tEnd = TLIM - 0.05;
    double dur = max(0.01, tEnd - tStart);
    double T = T0, lamP = lamP0, lamW = lamW0, lamB = lamB0;
    auto penB = [&](double vc) { double over = vc + constCost - (double)Bv; return over > 0 ? over * invB * lamB : 0.0; };

    static int bestPerm[MAXN + 2]; long double bestF = -1e30L; bool haveBest = false;
    if (fbFeas) { memcpy(bestPerm, fallback, sizeof(int) * (N + 2)); bestF = fbF; haveBest = true; }
    // tracked score (exact components): F = ln(QS+G) - (vc+const)/B - 0.002E
    auto curF = [&]() { return log(QS + st.G) - (st.vc + constCost) * invB - 0.002 * st.E; };

    ull iters = 0, acc = 0, accFar = 0, nIns = 0, nSwp = 0, nSeg = 0;
    double progress = 0;
    int* perm = st.perm; int* pos = st.pos; double* PO = st.PO; double* PP = st.PP;
    int* LLp = st.LLp; int* RRp = st.RRp; int* NF = st.NF;
    const int* AS = adjS.data(); const int* AL = adjL.data();
    const float* W = Wm;
    while (true) {
        if ((iters & 1023) == 0) {
            double el = elapsed();
            progress = (el - tStart) / dur;
            if (progress >= 1.0) break;
            T = T0 * pow(T1 / T0, progress);
            lamP = lamP0 * pow(lamP1 / lamP0, min(1.0, progress / 0.85));
            lamW = lamW0 * pow(lamW1 / lamW0, min(1.0, progress / 0.85));
            lamB = lamB0 * pow(lamB1 / lamB0, min(1.0, progress / 0.85));
            if (fabs(st.G - Gw) > 0.001 * (QS + st.G)) rebuildW();
            if (verbose >= 2 && (iters & ((1 << 22) - 1)) == 0)
                fprintf(stderr, "t=%.2f T=%.2e acc=%llu F=%.5f G=%.0f E=%.2f C/B=%.4f vW=%d vP=%d lamP=%.2e best=%.5Lf\n", el, T, acc, curF(), st.G, st.E, (st.vc + constCost) * invB, st.vW, st.vP, lamP, bestF);
            // best tracking
            if (st.vW == 0 && st.vP == 0 && st.vc + constCost <= (double)Bv) {
                double f = curF();
                if (f > (double)bestF + 1e-12) {
                    bool fe; long double F = exactF(perm, &fe);
                    if (fe && F > bestF) { bestF = F; memcpy(bestPerm, perm, sizeof(int) * (N + 2)); haveBest = true; }
                }
            }
        }
        iters++;
        ull r = rng();
        int mt = (int)(r & 255);
        int p = 1 + (int)((((r >> 8) & 0xffff) * (unsigned)N) >> 16);
        int d = DT[(r >> 24) & 4095];
        bool fwd = (r >> 36) & 1;
        double thr = T * LNT[r >> 48];
        const bool feasNow = (st.vW == 0 && st.vP == 0);
        const bool doScan = pScan > 0 && (int)((r >> 44) & 255) < pScan;
        if (doScan || mt < pIns + (256 - pIns - pSwp)) {
            // block swap: A=[i,j), M=[j,k)
            int i, j, k;
            bool forced = false;
            if (doScan) {
                // best-insertion scan over [p-SD, p+SD] with soft walls (penalties), Metropolis on the best gap
                nScan++;
                int x = perm[p];
                int pv = perm[p - 1], nx = perm[p + 1];
                const float* Wx = W + x * STR;
                const signed char* RX = relM + x * STR;
                double wrem = (double)W[pv * STR + nx] - W[pv * STR + x] - Wx[nx];
                double Ox = Od[x], Px = Pd[x];
                int lx = Lw[x], rx = Rw[x];
                int vx0 = violOf(p, lx, rx);
                double curOver = st.vc + constCost - (double)Bv;
                double curPB = curOver > 0 ? curOver * invB * lamB : 0.0;
                double wb = wrem + 2.0 * wmaxAll - wminAll + 30.0 * T;
                double bestD = 0; int bestQ = p;
                {
                    double dc = 0; int dvp = 0, dvw = 0;
                    int qmin = max(1, p - SD);
                    for (int q = p - 1; q >= qmin; q--) {
                        int m = perm[q];
                        dc += Ox * Pd[m] - Od[m] * Px;
                        if (dc * invB > wb) break;
                        dvp += RX[m];
                        dvw += violOf(q + 1, LLp[q], RRp[q]) - violOf(q, LLp[q], RRp[q]);
                        int prv = perm[q - 1];
                        double dWv = wrem + (double)W[prv * STR + x] + (double)Wx[m] - (double)W[prv * STR + m];
                        double over = curOver + dc;
                        double tot = dWv - dc * invB - lamP * dvp - lamW * (dvw + violOf(q, lx, rx) - vx0) - ((over > 0 ? over * invB * lamB : 0.0) - curPB);
                        if (tot > bestD || bestQ == p) { if (tot > bestD || bestQ == p) { bestD = tot; bestQ = q; } }
                    }
                }
                {
                    double dc = 0; int dvp = 0, dvw = 0;
                    int qmax = min(N, p + SD);
                    for (int q = p + 1; q <= qmax; q++) {
                        int m = perm[q];
                        dc += Od[m] * Px - Ox * Pd[m];
                        if (dc * invB > wb) break;
                        dvp -= RX[m];
                        dvw += violOf(q - 1, LLp[q], RRp[q]) - violOf(q, LLp[q], RRp[q]);
                        int nxt = perm[q + 1];
                        double dWv = wrem + (double)W[m * STR + x] + (double)Wx[nxt] - (double)W[m * STR + nxt];
                        double over = curOver + dc;
                        double tot = dWv - dc * invB - lamP * dvp - lamW * (dvw + violOf(q, lx, rx) - vx0) - ((over > 0 ? over * invB * lamB : 0.0) - curPB);
                        if (tot > bestD || bestQ == p) { bestD = tot; bestQ = q; }
                    }
                }
                if (bestQ == p || bestD < thr) continue;
                if (bestQ < p) { i = bestQ; j = p; k = p + 1; } else { i = p; j = p + 1; k = bestQ + 1; }
                forced = true; nScanAcc++;
            } else if (((r >> 41) & 255) < (ull)pTgt) {
                // targeted insert: x lands next to a candidate partner y (or y next to x)
                int x = perm[p];
                int kk = (int)(((r >> 24) & 0xffff) * (unsigned)KN >> 16);
                bool succSide = (r >> 40) & 1;
                int y = succSide ? CS[x][kk] : CP[x][kk];
                int py = pos[y];
                int mv, tgt; bool before;  // agent at position mv lands before/after agent at tgt
                if (fwd) { mv = p; tgt = py; before = succSide; }
                else { mv = py; tgt = p; before = !succSide; }
                if (before) {
                    if (mv < tgt) { if (tgt - 1 == mv) continue; i = mv; j = mv + 1; k = tgt; }
                    else { i = tgt; j = mv; k = mv + 1; }
                } else {
                    if (mv < tgt) { i = mv; j = mv + 1; k = tgt + 1; }
                    else { if (tgt + 1 == mv) continue; i = tgt + 1; j = mv; k = mv + 1; }
                }
            } else if (mt < pIns) {
                if (fwd) { i = p; j = p + 1; k = p + 1 + d; if (k > N + 1) continue; }
                else { i = p - d; j = p; k = p + 1; if (i < 1) continue; }
            } else {
                int L = 2 + (int)(((r >> 37) & 0x7ff) % (unsigned)(LMAX - 1));
                if (fwd) { i = p; j = p + L; k = p + L + d; if (k > N + 1) continue; }
                else { i = p - d; j = p; k = p + L; if (i < 1 || k > N + 1) continue; }
            }
            int a0 = perm[i - 1], ai = perm[i], aj1 = perm[j - 1], aj = perm[j], ak1 = perm[k - 1], ak = perm[k];
            double dW = (double)(W[a0 * STR + aj] + W[ak1 * STR + ai] + W[aj1 * STR + ak]) - (double)(W[a0 * STR + ai] + W[aj1 * STR + aj] + W[ak1 * STR + ak]);
            double OA = PO[j] - PO[i], OM = PO[k] - PO[j], PA = PP[j] - PP[i], PM = PP[k] - PP[j];
            double dC = OM * PA - OA * PM;
            double base = dW - dC * invB;
            double dPB = 0;
            if (dC > 0 || st.vc + constCost > (double)Bv) dPB = penB(st.vc + dC) - penB(st.vc);
            double delta = base - dPB;
            if (!forced && feasNow && delta < thr) continue;
            // penalties
            int dvW = 0, dvP = 0;
            int L1 = j - i, L2 = k - j;
            if (NF[k] - NF[i] > 0) {
                for (int t = i; t < j; t++) dvW += violOf(t + L2, LLp[t], RRp[t]) - violOf(t, LLp[t], RRp[t]);
                for (int t = j; t < k; t++) dvW += violOf(t - L1, LLp[t], RRp[t]) - violOf(t, LLp[t], RRp[t]);
            }
            if (L1 <= L2) {
                for (int t = i; t < j; t++) { int a = perm[t]; for (int e = AS[a]; e < AS[a + 1]; e++) { int v = AL[e]; int pn = pos[v >> 1]; if ((unsigned)(pn - j) < (unsigned)L2) dvP += (v & 1) ? 1 : -1; } }
            } else {
                for (int t = j; t < k; t++) { int a = perm[t]; for (int e = AS[a]; e < AS[a + 1]; e++) { int v = AL[e]; int pn = pos[v >> 1]; if ((unsigned)(pn - i) < (unsigned)L1) dvP += (v & 1) ? -1 : 1; } }
            }
            delta -= lamW * dvW + lamP * dvP;
            if (!forced && delta < thr) continue;
            // accept
            acc++;
            if (L1 == 1 || L2 == 1) { nIns++; if (max(L1, L2) > 15) accFar++; } else nSeg++;
            st.G += (double)(Sm[a0 * STR + aj] + Sm[ak1 * STR + ai] + Sm[aj1 * STR + ak]) - (double)(Sm[a0 * STR + ai] + Sm[aj1 * STR + aj] + Sm[ak1 * STR + ak]);
            st.E += (double)(Rm[a0 * STR + aj] + Rm[ak1 * STR + ai] + Rm[aj1 * STR + ak]) - (double)(Rm[a0 * STR + ai] + Rm[aj1 * STR + aj] + Rm[ak1 * STR + ak]);
            st.vc += dC; st.vW += dvW; st.vP += dvP;
            std::rotate(perm + i, perm + j, perm + k);
            for (int t = i; t < k; t++) { int a = perm[t]; pos[a] = t; LLp[t] = Lw[a]; RRp[t] = Rw[a]; }
            for (int t = i + 1; t < k; t++) { int a = perm[t - 1]; PO[t] = PO[t - 1] + Od[a]; PP[t] = PP[t - 1] + Pd[a]; NF[t] = NF[t - 1] + nonfull[a]; }
        } else {
            // point swap p < q
            int q;
            if (fwd) { q = p + d; if (q > N) continue; } else { q = p; p = p - d; if (p < 1) continue; }
            if (q == p + 1) continue;  // adjacent handled by insert
            int x = perm[p], y = perm[q];
            int a = perm[p - 1], b = perm[p + 1], c = perm[q - 1], e = perm[q + 1];
            double dW = (double)(W[a * STR + y] + W[y * STR + b] + W[c * STR + x] + W[x * STR + e]) - (double)(W[a * STR + x] + W[x * STR + b] + W[c * STR + y] + W[y * STR + e]);
            double PPM = PP[q] - PP[p + 1], POM = PO[q] - PO[p + 1];
            double dC = (Od[y] - Od[x]) * PPM + (Pd[x] - Pd[y]) * POM + Od[y] * Pd[x] - Od[x] * Pd[y];
            double base = dW - dC * invB;
            double dPB = 0;
            if (dC > 0 || st.vc + constCost > (double)Bv) dPB = penB(st.vc + dC) - penB(st.vc);
            double delta = base - dPB;
            if (feasNow && delta < thr) continue;
            int dvW = violOf(q, Lw[x], Rw[x]) - violOf(p, Lw[x], Rw[x]) + violOf(p, Lw[y], Rw[y]) - violOf(q, Lw[y], Rw[y]);
            int dvP = 0;
            {
                int len = q - p;  // x passes (p, q]
                for (int t = AS[x]; t < AS[x + 1]; t++) { int v = AL[t]; int pn = pos[v >> 1]; if ((unsigned)(pn - p - 1) < (unsigned)len) dvP += (v & 1) ? 1 : -1; }
                int len2 = q - p - 1;  // y passes (p, q)
                for (int t = AS[y]; t < AS[y + 1]; t++) { int v = AL[t]; int pn = pos[v >> 1]; if ((unsigned)(pn - p - 1) < (unsigned)len2) dvP += (v & 1) ? -1 : 1; }
            }
            delta -= lamW * dvW + lamP * dvP;
            if (delta < thr) continue;
            acc++; nSwp++; if (q - p > 15) accFar++;
            st.G += (double)(Sm[a * STR + y] + Sm[y * STR + b] + Sm[c * STR + x] + Sm[x * STR + e]) - (double)(Sm[a * STR + x] + Sm[x * STR + b] + Sm[c * STR + y] + Sm[y * STR + e]);
            st.E += (double)(Rm[a * STR + y] + Rm[y * STR + b] + Rm[c * STR + x] + Rm[x * STR + e]) - (double)(Rm[a * STR + x] + Rm[x * STR + b] + Rm[c * STR + y] + Rm[y * STR + e]);
            st.vc += dC; st.vW += dvW; st.vP += dvP;
            perm[p] = y; perm[q] = x; pos[y] = p; pos[x] = q;
            LLp[p] = Lw[y]; RRp[p] = Rw[y]; LLp[q] = Lw[x]; RRp[q] = Rw[x];
            double dO = Od[y] - Od[x], dP = Pd[y] - Pd[x]; int dN = nonfull[y] - nonfull[x];
            for (int t = p + 1; t <= q; t++) { PO[t] += dO; PP[t] += dP; NF[t] += dN; }
        }
    }
    // final check of current state
    {
        bool fe; long double F = exactF(st.perm, &fe);
        if (fe && F > bestF) { bestF = F; memcpy(bestPerm, st.perm, sizeof(int) * (N + 2)); haveBest = true; }
    }
    if (verbose) {
        State chk; memcpy(chk.perm, st.perm, sizeof(st.perm)); recompute(chk);
        fprintf(stderr, "base=%.3e T0=%.3e T1=%.3e iters=%llu (%.1f M/s) acc=%llu (%.2f%%) acc/s=%.0f far/s=%.0f ins=%llu swp=%llu seg=%llu scan=%llu/%llu  drift G %.3f E %.5f vc %.1f vW %d/%d vP %d/%d best=%.6Lf fb=%.6Lf(%d) have=%d\n",
                baseT, T0, T1, iters, iters / dur / 1e6, acc, 100.0 * acc / max<ull>(1, iters), acc / dur, accFar / dur, nIns, nSwp, nSeg, nScanAcc, nScan,
                st.G - chk.G, st.E - chk.E, st.vc - chk.vc, st.vW, chk.vW, st.vP, chk.vP, bestF, fbF, (int)fbFeas, (int)haveBest);
    }
    const int* outp = haveBest ? bestPerm : fallback;
    string out; out.reserve(N * 4);
    for (int t = 1; t <= N; t++) { out += to_string(outp[t] + 1); out += (t < N ? ' ' : '\n'); }
    fputs(out.c_str(), stdout);
    return 0;
}
