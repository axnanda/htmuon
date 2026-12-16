// width.cpp — how wide is the feasible-order lattice? (fleet/hr21, proxy v2.1)
// usage: width INSTANCE [capStates=1e6] [timeCapSeconds=120]
// 1) precedence closure + window tightening to a fixpoint (ancestor/descendant counts, pred/succ bounds, Hall-type
//    prefix/suffix counting), forced order a<b if hi_a<lo_b folded into the closure;
// 2) per boundary p (p agents placed): band A_p = {a : lo_a <= p < hi_a} (the agents whose side is undecided);
//    max antichain (Dilworth, bipartite matching) of the forced-order poset globally and on the largest bands;
// 3) exact count of frontier states (placed subsets reachable by valid placements) per boundary, layered BFS with
//    128-bit masks, until a layer exceeds capStates.  An exact DP over (frontier, last agent) costs about
//    sum_p states_p * band_p * transitions; a beam over frontier states is the near-exact variant.
#include <bits/stdc++.h>
using namespace std; typedef long long ll; typedef unsigned long long ull; typedef unsigned __int128 u128;
int n; vector<int> lo, hi; vector<vector<int>> pred, succ; vector<bitset<512>> anc, desc_;
struct H { size_t operator()(const u128& x) const { ull a = (ull)x, b = (ull)(x >> 64); return std::hash<ull>()(a * 0x9E3779B97F4A7C15ULL ^ b); } };
int maxAntichain(const vector<int>& S) {   // Dilworth: |S| - max matching in comparability bipartite graph (u<v)
  int m = S.size(); vector<vector<int>> adj(m);
  for (int i = 0; i < m; i++) for (int j = 0; j < m; j++) if (i != j && desc_[S[i]][S[j]]) adj[i].push_back(j);
  vector<int> mt(m, -1); int res = 0;
  for (int i = 0; i < m; i++) { vector<char> vis(m, 0);
    function<bool(int)> dfs = [&](int u) { for (int v : adj[u]) if (!vis[v]) { vis[v] = 1; if (mt[v] < 0 || dfs(mt[v])) { mt[v] = u; return true; } } return false; };
    if (dfs(i)) res++; }
  return m - res;
}
int main(int argc, char** argv) {
  FILE* f = fopen(argv[1], "r"); ll L0, B; if (fscanf(f, "%d %lld %lld", &n, &L0, &B) != 3) return 2;
  ll capStates = argc > 2 ? atoll(argv[2]) : 1000000; double tcap = argc > 3 ? atof(argv[3]) : 120.0;
  for (int i = 0; i < n; i++) { double q; ll a, b, c; if (fscanf(f, "%lf %lld %lld %lld", &q, &a, &b, &c) != 4) return 2; }
  for (int i = 0; i < 2 * n * n; i++) { double x; if (fscanf(f, "%lf", &x) != 1) return 2; }
  int m; if (fscanf(f, "%d", &m) != 1) return 2; pred.assign(n, {}); succ.assign(n, {});
  for (int e = 0; e < m; e++) { int u, v; if (fscanf(f, "%d %d", &u, &v) != 2) return 2; u--; v--; succ[u].push_back(v); pred[v].push_back(u); }
  lo.resize(n); hi.resize(n); for (int i = 0; i < n; i++) if (fscanf(f, "%d %d", &lo[i], &hi[i]) != 2) return 2; fclose(f);
  vector<int> lo0 = lo, hi0 = hi;
  anc.assign(n, {}); desc_.assign(n, {});
  auto closure = [&]() {   // transitive closure of the current relation (stored in desc_)
    bool ch = true; while (ch) { ch = false;
      for (int a = 0; a < n; a++) { bitset<512> d = desc_[a]; for (int b = 0; b < n; b++) if (desc_[a][b]) d |= desc_[b]; if (d != desc_[a]) { desc_[a] = d; ch = true; } } }
    for (int a = 0; a < n; a++) anc[a].reset(); for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) if (desc_[a][b]) anc[b][a] = 1;
  };
  for (int u = 0; u < n; u++) for (int v : succ[u]) desc_[u][v] = 1;
  for (int round = 0; round < 20; round++) {
    closure();
    bool ch = false;
    for (int it = 0; it < 200; it++) { bool c2 = false;
      for (int v = 0; v < n; v++) { int nl = max(lo[v], (int)anc[v].count() + 1); for (int u = 0; u < n; u++) if (anc[v][u]) nl = max(nl, lo[u] + (int)(anc[v] & desc_[u]).count() + 1); if (nl != lo[v]) { lo[v] = nl; c2 = true; } }
      for (int u = 0; u < n; u++) { int nh = min(hi[u], n - (int)desc_[u].count()); for (int v = 0; v < n; v++) if (desc_[u][v]) nh = min(nh, hi[v] - (int)(desc_[u] & anc[v]).count() - 1); if (nh != hi[u]) { hi[u] = nh; c2 = true; } }
      // Hall: if #{hi<=x} == x then everyone else has lo > x ; if #{lo>=x} == n-x+1 then everyone else has hi < x
      vector<int> ch_(n + 2, 0), cl(n + 2, 0); for (int i = 0; i < n; i++) { ch_[hi[i]]++; cl[lo[i]]++; }
      int c = 0; for (int x = 1; x <= n; x++) { c += ch_[x]; if (c == x) for (int i = 0; i < n; i++) if (hi[i] > x && lo[i] <= x) { lo[i] = x + 1; c2 = true; } }
      c = 0; for (int x = n; x >= 1; x--) { c += cl[x]; if (c == n - x + 1) for (int i = 0; i < n; i++) if (lo[i] < x && hi[i] >= x) { hi[i] = x - 1; c2 = true; } }
      for (int i = 0; i < n; i++) if (lo[i] > hi[i]) { printf("INFEASIBLE window agent %d\n", i); return 1; }
      ch |= c2; if (!c2) break; }
    // window-forced order
    bool add = false; for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) if (a != b && hi[a] < lo[b] && !desc_[a][b]) { desc_[a][b] = 1; add = true; }
    if (!add && !ch) break;
  }
  ll comp = 0; for (int a = 0; a < n; a++) comp += desc_[a].count();
  vector<int> w(n), w0(n); for (int i = 0; i < n; i++) { w[i] = hi[i] - lo[i] + 1; w0[i] = hi0[i] - lo0[i] + 1; }
  auto q = [&](vector<int> v, double p) { sort(v.begin(), v.end()); return v[min(n - 1, (int)(p * n))]; };
  vector<vector<int>> A(n + 1); int bmax = 0, bargmax = 0; double bmean = 0;
  for (int p = 0; p <= n; p++) { for (int a = 0; a < n; a++) if (lo[a] <= p && p < hi[a]) A[p].push_back(a); if ((int)A[p].size() > bmax) { bmax = A[p].size(); bargmax = p; } bmean += A[p].size(); }
  bmean /= (n + 1);
  vector<int> all(n); iota(all.begin(), all.end(), 0);
  int wglob = maxAntichain(all), wband = maxAntichain(A[bargmax]);
  int wbandmax = wband; for (int p = 0; p <= n; p += max(1, n / 25)) wbandmax = max(wbandmax, maxAntichain(A[p]));
  printf("N=%d M=%d comparable=%.3f width q50 %d q90 %d max %d (orig q50 %d) | band mean %.1f max %d | max antichain: global %d, bands %d\n",
         n, m, 2.0 * comp / ((double)n * (n - 1)), q(w, .5), q(w, .9), *max_element(w.begin(), w.end()), q(w0, .5), bmean, bmax, wglob, wbandmax);
  if (bmax > 128) { printf("frontier count: band > 128, not enumerated (log2 lower bound from antichain: %d)\n", wbandmax); return 0; }
  // layered BFS over frontier masks
  vector<vector<int>> idx(n + 1, vector<int>(n, -1)); for (int p = 0; p <= n; p++) for (int t = 0; t < (int)A[p].size(); t++) idx[p][A[p][t]] = t;
  unordered_set<u128, H> cur, nxt; cur.insert(0); double tot = 1, work = 0; ll mx = 1; int mxp = 0; double t0 = clock();
  for (int p = 0; p < n; p++) {
    nxt.clear(); nxt.reserve(cur.size() * 2 + 16);
    vector<int> cand = A[p]; for (int b = 0; b < n; b++) if (lo[b] == p + 1) cand.push_back(b); // entrants (incl. pinned)
    for (const u128& mk : cur) {
      auto placed = [&](int u) { if (hi[u] <= p) return true; if (lo[u] > p) return false; return (bool)((mk >> idx[p][u]) & 1); };
      int must = -1, nm = 0; for (int t = 0; t < (int)A[p].size(); t++) if (hi[A[p][t]] == p + 1 && !((mk >> t) & 1)) { must = A[p][t]; nm++; }
      for (int b : cand) if (lo[b] == p + 1 && hi[b] == p + 1) { must = (nm == 0) ? b : -2; nm++; }
      if (nm > 1) continue;
      for (int b : cand) {
        if (placed(b) || lo[b] > p + 1 || hi[b] < p + 1) continue; if (nm == 1 && b != must) continue;
        bool ok = true; for (int u : pred[b]) if (!placed(u)) { ok = false; break; } if (!ok) continue;
        u128 nmk = 0; for (int t = 0; t < (int)A[p + 1].size(); t++) { int a = A[p + 1][t]; if (a == b || (lo[a] <= p && placed(a))) nmk |= (u128)1 << t; }
        nxt.insert(nmk); work++;
      }
    }
    swap(cur, nxt); tot += cur.size(); if ((ll)cur.size() > mx) { mx = cur.size(); mxp = p + 1; }
    if (cur.empty()) { printf("frontier: dead at layer %d (window/precedence inconsistency in enumeration)\n", p + 1); return 1; }
    if ((clock() - t0) / CLOCKS_PER_SEC > tcap) { printf("frontier: time cap %.0f s at layer %d/%d (max layer so far %lld at p=%d; total %.3g)\n", tcap, p + 1, n, mx, mxp, tot); return 0; }
    if ((ll)cur.size() > capStates) { printf("frontier: layer %d exceeds cap %lld (states at that layer %zu; total so far %.3g; %.1f s)\n", p + 1, capStates, cur.size(), tot, (clock() - t0) / CLOCKS_PER_SEC); return 0; }
  }
  printf("frontier: exact count done: max layer %lld at p=%d, total %.4g states, %.4g transitions, %.2f s (masks only)\n", mx, mxp, tot, work, (clock() - t0) / CLOCKS_PER_SEC);
}
