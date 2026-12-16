// Lagrangian time-indexed walk bound (upper bound on points for every feasible order).
// For any G0: F = ln(Q+G) - C/B - 0.002E <= ln(Q+G0) - G0/(Q+G0) + sum_k [ S(p_k,p_k+1)/(Q+G0) - 0.002R(..) ] - C/B.
// Relaxation: walks of length n through states (position k, agent a, bucket b of a LOWER bound on T_k); agent a may appear
// several times (elementarity relaxed) but each position holds one agent inside its (tightened) window. Each step pays
// pin_a * Tlow / B (Tlow <= true T_k because Tlow accumulates O of the walk's previous agents and buckets round down),
// plus pout_a O_a / B exactly. Multipliers lam_a subtract per visit and are added back once: UB(lam) >= max over
// permutations. Subgradient on lam (visits - 1).   usage: lagb INSTANCE G0 [iters] [nbuckets]
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int main(int argc, char** argv) {
    ifstream in(argv[1]); double G0 = atof(argv[2]); int IT = argc > 3 ? atoi(argv[3]) : 60, NB = argc > 4 ? atoi(argv[4]) : 48;
    int n; ll L0, B; in >> n >> L0 >> B; vector<double> Qv(n); vector<ll> O(n), pin(n), pout(n); double Q = 0;
    for (int i = 0; i < n; i++) { in >> Qv[i] >> O[i] >> pin[i] >> pout[i]; Q += Qv[i]; }
    vector<float> S(n * n), R(n * n); for (auto& x : S) in >> x; for (auto& x : R) in >> x;
    int m; in >> m; vector<vector<int>> suc(n); vector<int> indeg(n, 0);
    for (int e = 0; e < m; e++) { int u, v; in >> u >> v; suc[u - 1].push_back(v - 1); indeg[v - 1]++; }
    vector<int> lo(n), hi(n); for (int i = 0; i < n; i++) in >> lo[i] >> hi[i];
    // closure-based window tightening
    vector<int> topo; { vector<int> d = indeg; for (int i = 0; i < n; i++) if (!d[i]) topo.push_back(i);
        for (size_t h = 0; h < topo.size(); h++) for (int v : suc[topo[h]]) if (--d[v] == 0) topo.push_back(v); }
    vector<vector<char>> reach(n, vector<char>(n, 0));
    for (int t = n - 1; t >= 0; t--) { int u = topo[t]; for (int v : suc[u]) { reach[u][v] = 1; for (int w = 0; w < n; w++) if (reach[v][w]) reach[u][w] = 1; } }
    for (int v = 0; v < n; v++) { int a = 0, d = 0; for (int u = 0; u < n; u++) { a += reach[u][v]; d += reach[v][u]; } lo[v] = max(lo[v], a + 1); hi[v] = min(hi[v], n - d); }
    ll Tmax = L0; for (int i = 0; i < n; i++) Tmax += O[i];
    double bw = (double)(Tmax - L0) / NB + 1;               // bucket width on T - L0
    auto bucketLow = [&](int b) { return (double)L0 + b * bw; };
    double iQG = 1.0 / (Q + G0); double cst = log(Q + G0) - G0 * iQG; double constCost = 0;
    for (int i = 0; i < n; i++) constCost += (double)pout[i] * O[i] / B;
    vector<float> w(n * n); for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) w[i * n + j] = i == j ? -1e9f : (float)(S[i * n + j] * iQG - 0.002 * R[i * n + j]);
    // forbid adjacency a->b if b must precede a or something must lie between
    for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) if (a != b) { if (reach[b][a]) w[a * n + b] = -1e9f; else if (reach[a][b]) { for (int c = 0; c < n; c++) if (reach[a][c] && reach[c][b]) { w[a * n + b] = -1e9f; break; } } }
    vector<double> lam(n, 0.0); double best = 1e30; vector<int> visits(n);
    // state arrays: val[a*NB+b] at current position; parent pointers for the arg-max walk
    vector<float> cur(n * NB), nxt(n * NB); vector<int> par((size_t)n * n * NB, -1);
    int ncAnc = 0; (void)ncAnc;
    double step0 = 0.002;
    for (int it = 0; it < IT; it++) {
        // position 1: agent a with lo<=1, T = L0 exactly (bucket 0)
        fill(cur.begin(), cur.end(), -1e30f);
        for (int a = 0; a < n; a++) if (lo[a] <= 1 && hi[a] >= 1) cur[a * NB + 0] = (float)(-(double)pin[a] * L0 / B - lam[a]);
        for (int k = 2; k <= n; k++) {
            fill(nxt.begin(), nxt.end(), -1e30f);
            for (int a = 0; a < n; a++) for (int b = 0; b < NB; b++) { float v = cur[a * NB + b]; if (v < -1e29f) continue;
                // next T lower bound
                double tl = bucketLow(b) + O[a]; int b2 = (int)((tl - L0) / bw); if (b2 >= NB) b2 = NB - 1; double tlow = bucketLow(b2);
                const float* wr = &w[a * n];
                for (int j = 0; j < n; j++) { if (k < lo[j] || k > hi[j]) continue; float wv = wr[j]; if (wv < -1e8f) continue;
                    float nv = v + wv - (float)((double)pin[j] * tlow / B) - (float)lam[j];
                    float& t = nxt[j * NB + b2]; if (nv > t) { t = nv; par[((size_t)(k - 1) * n + j) * NB + b2] = a * NB + b; } } }
            swap(cur, nxt);
        }
        int bs = -1; float bv = -1e30f; for (int s = 0; s < n * NB; s++) if (cur[s] > bv) { bv = cur[s]; bs = s; }
        double lamSum = 0; for (double x : lam) lamSum += x;
        double ub = cst + bv + lamSum - constCost; best = min(best, ub);
        // walk back for visit counts
        fill(visits.begin(), visits.end(), 0); int s = bs;
        for (int k = n; k >= 1 && s >= 0; k--) { visits[s / NB]++; s = k > 1 ? par[((size_t)(k - 1) * n + s / NB) * NB + s % NB] : -1; }
        int dup = 0; for (int x : visits) dup += abs(x - 1);
        double U = Q + 100.0 * (n - 1);
        fprintf(stderr, "it %d UB %.4f best %.4f (points %.4f) viol %d\n", it, ub, best, 100 * exp(best) / U, dup);
        if (dup == 0) break;
        double stp = step0 * pow(0.93, it);
        for (int a = 0; a < n; a++) lam[a] += stp * (visits[a] - 1);
    }
    double U = Q + 100.0 * (n - 1);
    printf("%s lagUB_points %.5f\n", argv[1], 100 * exp(best) / U);
}
