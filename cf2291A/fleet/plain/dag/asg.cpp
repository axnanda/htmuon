// asg.cpp — min-cost assignment of free agents to free slots (Hungarian, O(n^3)), cost-only model:
// cost(a, q) = sens_a * |q - ideal_a| (ideal = Smith rank), INF outside the window or on the wrong side of a pinned
// precedence partner. Prints the compartment index (between pins) of every agent (pinned: -1), agent order 0..N-1.
#include <bits/stdc++.h>
using namespace std;
int main(int argc, char** argv) {
    FILE* f = fopen(argv[1], "r"); int N; long long L0, B; fscanf(f, "%d %lld %lld", &N, &L0, &B);
    vector<double> Q(N), O(N), P(N), PO(N);
    for (int i = 0; i < N; i++) fscanf(f, "%lf %lf %lf %lf", &Q[i], &O[i], &P[i], &PO[i]);
    double x; for (long long i = 0; i < 2LL * N * N; i++) fscanf(f, "%lf", &x);
    int M; fscanf(f, "%d", &M); vector<pair<int, int>> E(M); for (auto& e : E) { fscanf(f, "%d %d", &e.first, &e.second); e.first--; e.second--; }
    vector<int> l(N), r(N); for (int i = 0; i < N; i++) fscanf(f, "%d %d", &l[i], &r[i]); fclose(f);
    vector<int> pinPos(N, 0); vector<char> isPin(N, 0), slotPinned(N + 2, 0);
    for (int a = 0; a < N; a++) if (l[a] == r[a]) { isPin[a] = 1; slotPinned[l[a]] = 1; }
    vector<int> pins; for (int q = 1; q <= N; q++) if (slotPinned[q]) pins.push_back(q);
    // bounds from pinned precedence partners (direct edges; good enough with tightened windows)
    vector<int> lo(l), hi(r);
    for (auto& e : E) { int u = e.first, v = e.second; if (isPin[v] && !isPin[u]) hi[u] = min(hi[u], l[v] - 1); if (isPin[u] && !isPin[v]) lo[v] = max(lo[v], l[u] + 1); }
    vector<int> so(N); iota(so.begin(), so.end(), 0); sort(so.begin(), so.end(), [&](int a, int b) { return (O[a] + 1e-9) / P[a] < (O[b] + 1e-9) / P[b]; });
    vector<int> ideal(N); for (int k = 0; k < N; k++) ideal[so[k]] = k + 1;
    double mO = 0, mP = 0; for (int a = 0; a < N; a++) { mO += O[a]; mP += P[a]; } mO /= N; mP /= N;
    vector<int> fa, fs; for (int a = 0; a < N; a++) if (!isPin[a]) fa.push_back(a); for (int q = 1; q <= N; q++) if (!slotPinned[q]) fs.push_back(q);
    int n = fa.size(); if ((int)fs.size() != n) { fprintf(stderr, "slot mismatch %d %zu\n", n, fs.size()); return 1; }
    const double INF = 1e18;
    vector<vector<double>> c(n + 1, vector<double>(n + 1, 0));
    for (int i = 0; i < n; i++) { int a = fa[i]; double sens = (P[a] * mO + O[a] * mP) / (double)B; for (int j = 0; j < n; j++) { int q = fs[j]; c[i + 1][j + 1] = (q < lo[a] || q > hi[a]) ? 1e9 : sens * fabs((double)q - ideal[a]); } }
    // Hungarian (e-maxx), minimisation
    vector<double> u(n + 1), v(n + 1); vector<int> p(n + 1), way(n + 1);
    for (int i = 1; i <= n; i++) { p[0] = i; int j0 = 0; vector<double> minv(n + 1, INF); vector<char> used(n + 1, 0);
        do { used[j0] = 1; int i0 = p[j0], j1 = 0; double delta = INF;
            for (int j = 1; j <= n; j++) if (!used[j]) { double cur = c[i0][j] - u[i0] - v[j]; if (cur < minv[j]) { minv[j] = cur; way[j] = j0; } if (minv[j] < delta) { delta = minv[j]; j1 = j; } }
            for (int j = 0; j <= n; j++) if (used[j]) { u[p[j]] += delta; v[j] -= delta; } else minv[j] -= delta;
            j0 = j1; } while (p[j0] != 0);
        do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0); }
    vector<int> slotOf(N, 0); for (int j = 1; j <= n; j++) slotOf[fa[p[j] - 1]] = fs[j - 1];
    for (int a = 0; a < N; a++) {
        if (isPin[a]) { printf("-1\n"); continue; }
        int q = slotOf[a], cidx = 0; for (int pp : pins) if (pp < q) cidx++;
        printf("%d\n", cidx);
    }
    return 0;
}
