// dagdp.cpp — exact (or beam-capped) DP over downsets of the precedence DAG, for narrow / layered DAGs.
// State at level k: placed set P (|P| = k) encoded as (m, X) w.r.t. a fixed topological order tau:
//   P = tau[0..m-1] U { tau[m+1+j] : bit j of X },  tau[m] not in P;  plus the last placed agent.
// Objective (maximised): sum of W(a,b) over consecutive pairs - mu * Cost/B, W = S/(Q+G0) - 0.002 R (linearised ln).
// Cost is exact per transition: placing b after the set P costs pin_b*(L0 + O(P)) (+ constant pout*O).
// Windows are checked at placement; deadlines (r <= k) are enforced; precedence = downset condition.
// usage: dagdp INST [G0] [mu] [CAP] [D]   -> prints the order to stdout, stats to stderr.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef unsigned long long ull;

int N; ll L0, B; vector<double> Q, O, PIN, POUT; vector<float> S, R; vector<int> L, Rr; vector<vector<int>> preds, succs;

static char* buf; static size_t blen, bp;
static double rd() { while (bp < blen && (unsigned char)buf[bp] <= ' ') bp++; double v = 0; bool dot = false; double f = 0.1;
    while (bp < blen && (isdigit(buf[bp]) || buf[bp] == '.')) { if (buf[bp] == '.') dot = true; else if (!dot) v = v * 10 + (buf[bp] - '0'); else { v += f * (buf[bp] - '0'); f *= 0.1; } bp++; } return v; }

struct St { int m; ull X; int last; double val; double OP; double PPs; int par; };

int main(int argc, char** argv) {
    FILE* fi = fopen(argv[1], "rb"); fseek(fi, 0, SEEK_END); blen = ftell(fi); fseek(fi, 0, SEEK_SET); buf = (char*)malloc(blen + 1); fread(buf, 1, blen, fi); fclose(fi); bp = 0;
    N = (int)rd(); L0 = (ll)rd(); B = (ll)rd();
    Q.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N);
    double QS = 0; for (int i = 0; i < N; i++) { Q[i] = rd(); O[i] = rd(); PIN[i] = rd(); POUT[i] = rd(); QS += Q[i]; }
    S.resize((size_t)N * N); R.resize((size_t)N * N);
    for (size_t i = 0; i < (size_t)N * N; i++) S[i] = (float)rd();
    for (size_t i = 0; i < (size_t)N * N; i++) R[i] = (float)rd();
    int M = (int)rd(); preds.assign(N, {}); succs.assign(N, {});
    for (int e = 0; e < M; e++) { int u = (int)rd() - 1, v = (int)rd() - 1; preds[v].push_back(u); succs[u].push_back(v); }
    L.resize(N); Rr.resize(N); for (int i = 0; i < N; i++) { L[i] = (int)rd(); Rr[i] = (int)rd(); }
    double G0 = argc > 2 ? atof(argv[2]) : 0.8 * 100 * (N - 1);
    double mu = argc > 3 ? atof(argv[3]) : 1.0;
    size_t CAP = argc > 4 ? (size_t)atoll(argv[4]) : 2000000;
    int D = argc > 5 ? atoi(argv[5]) : 64; if (D > 64) D = 64;
    double invQG = 1.0 / (QS + G0), invB = 1.0 / (double)B;
    double FC = getenv("FC") ? atof(getenv("FC")) : 1.0; double totPin = 0; for (int i = 0; i < N; i++) totPin += PIN[i];
    // topological order: longest-path level, then Smith key
    vector<int> lev(N, 0), indeg(N, 0), topo; for (int v = 0; v < N; v++) indeg[v] = preds[v].size();
    { vector<int> q; for (int v = 0; v < N; v++) if (!indeg[v]) q.push_back(v); size_t h = 0; while (h < q.size()) { int u = q[h++]; for (int v : succs[u]) { lev[v] = max(lev[v], lev[u] + 1); if (--indeg[v] == 0) q.push_back(v); } } }
    vector<int> tau(N); iota(tau.begin(), tau.end(), 0);
    // windows: tightened by levels is not needed; order by (level, window centre, key)
    sort(tau.begin(), tau.end(), [&](int a, int b) { if (lev[a] != lev[b]) return lev[a] < lev[b]; double ca = L[a] + Rr[a], cb = L[b] + Rr[b]; if (ca != cb) return ca < cb; return O[a] / PIN[a] < O[b] / PIN[b]; });
    vector<int> idx(N); for (int i = 0; i < N; i++) idx[tau[i]] = i;
    // check tau is topological
    for (int v = 0; v < N; v++) for (int u : preds[v]) if (idx[u] >= idx[v]) { fprintf(stderr, "tau not topological\n"); return 1; }
    vector<vector<int>> pidx(N); vector<int> maxP(N, -1);
    for (int v = 0; v < N; v++) { for (int u : preds[v]) pidx[v].push_back(idx[u]); sort(pidx[v].rbegin(), pidx[v].rend()); if (!pidx[v].empty()) maxP[v] = pidx[v][0]; }
    vector<double> prefO(N + 1, 0); for (int i = 0; i < N; i++) prefO[i + 1] = prefO[i] + O[tau[i]];
    vector<vector<int>> dueAt(N + 1); for (int v = 0; v < N; v++) if (Rr[v] <= N) dueAt[Rr[v]].push_back(v);
    double constC = 0; for (int i = 0; i < N; i++) constC += POUT[i] * O[i] + (double)L0 * PIN[i];
    auto Wf = [&](int a, int b) -> double { if (a < 0) return 0.0; size_t k = (size_t)a * N + b; return S[k] * invQG - 0.002 * R[k]; };
    auto inP = [&](const St& s, int i) -> bool { if (i < s.m) return true; if (i == s.m) return false; int j = i - s.m - 1; return j < 64 && ((s.X >> j) & 1); };

    struct BPt { int par; int last; };
    vector<vector<BPt>> bps(N + 1);
    vector<St> curv; curv.push_back({0, 0, -1, 0.0, 0.0, 0.0, -1}); bps[0].push_back({-1, -1});
    size_t maxStates = 0; bool capped = false;
    for (int k = 0; k < N; k++) {
        vector<St>& cur = curv;
        unordered_map<ull, int> mp; mp.reserve(cur.size() * 4 + 16);
        vector<St> nxt; nxt.reserve(cur.size() * 2 + 16);
        for (int si = 0; si < (int)cur.size(); si++) {
            const St& s = cur[si];
            int hi = min(N - 1, s.m + D);
            for (int i = s.m; i <= hi; i++) {
                if (i > s.m && ((s.X >> (i - s.m - 1)) & 1)) continue;
                int b = tau[i];
                if (L[b] > k + 1 || Rr[b] < k + 1) continue;
                if (maxP[b] >= s.m) { bool ok = true; for (int pi : pidx[b]) { if (pi < s.m) break; if (!inP(s, pi)) { ok = false; break; } } if (!ok) continue; }
                St t; t.last = b; t.par = si;
                if (i == s.m) { ull X = s.X; int tz = 0; while (tz < 64 && ((X >> tz) & 1)) tz++; t.m = s.m + 1 + tz; t.X = (tz + 1 >= 64) ? 0 : (X >> (tz + 1)); }
                else { if (i - s.m - 1 >= 64) continue; t.m = s.m; t.X = s.X | (1ULL << (i - s.m - 1)); }
                t.OP = s.OP + O[b]; t.PPs = s.PPs + PIN[b];
                double cst = PIN[b] * ((double)L0 + s.OP);
                t.val = s.val + Wf(s.last, b) - mu * cst * invB;
                // deadline check for level k+1: every agent due at k+1 must be in P'
                bool okd = true; for (int v : dueAt[k + 1]) { if (!inP(t, idx[v])) { okd = false; break; } }
                if (!okd) continue;
                ull key = ((ull)t.m * 1000003ULL) ^ (t.X * 0x9E3779B97F4A7C15ULL) ^ ((ull)(t.last + 1) * 0xC2B2AE3D27D4EB4FULL);
                auto it = mp.find(key);
                if (it == mp.end()) { mp[key] = (int)nxt.size(); nxt.push_back(t); }
                else { St& o = nxt[it->second]; if (o.m == t.m && o.X == t.X && o.last == t.last) { if (t.val > o.val) o = t; } else { nxt.push_back(t); } }
            }
        }
        if (nxt.size() > CAP) { capped = true;
            // beam ranking with a future-cost correction: remaining agents pay at least pin_rem * O(P)
            auto key = [&](const St& a) { return a.val - FC * mu * invB * a.OP * (totPin - a.PPs); };
            nth_element(nxt.begin(), nxt.begin() + CAP, nxt.end(), [&](const St& a, const St& b) { return key(a) > key(b); }); nxt.resize(CAP); }
        maxStates = max(maxStates, nxt.size());
        if (nxt.empty()) { fprintf(stderr, "dead end at level %d\n", k + 1); return 2; }
        bps[k + 1].resize(nxt.size()); for (size_t i = 0; i < nxt.size(); i++) bps[k + 1][i] = {nxt[i].par, nxt[i].last};
        curv.swap(nxt);
    }
    // best final
    int bi = 0; for (int i = 1; i < (int)curv.size(); i++) if (curv[i].val > curv[bi].val) bi = i;
    vector<int> order(N); int cur = bi;
    for (int k = N; k >= 1; k--) { const BPt& s = bps[k][cur]; order[k - 1] = s.last; cur = s.par; }
    // exact evaluation
    double G = 0, E = 0, C = constC, T = 0; vector<int> pos(N);
    for (int k = 0; k < N; k++) { int a = order[k]; pos[a] = k + 1; C += PIN[a] * T; T += O[a]; if (k + 1 < N) { G += S[(size_t)a * N + order[k + 1]]; E += R[(size_t)a * N + order[k + 1]]; } }
    bool feas = C <= (double)B; for (int a = 0; a < N; a++) if (pos[a] < L[a] || pos[a] > Rr[a]) feas = false;
    for (int v = 0; v < N; v++) for (int u : preds[v]) if (pos[u] > pos[v]) feas = false;
    double F = log(QS + G) - C / (double)B - 0.002 * E;
    double pts = 100.0 * exp(F) / (QS + 100.0 * (N - 1));
    fprintf(stderr, "DP G0=%.0f mu=%.4g CAP=%zu D=%d maxStates=%zu capped=%d  G=%.1f E=%.3f C/B=%.6f feas=%d pts=%.6f S/e=%.2f R/e=%.4f\n",
            G0, mu, CAP, D, maxStates, (int)capped, G, E, C / (double)B, (int)feas, pts, G / (N - 1), E / (N - 1));
    for (int k = 0; k < N; k++) printf("%d%c", order[k] + 1, k + 1 < N ? ' ' : '\n');
    return 0;
}
