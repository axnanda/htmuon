// wdp.cpp (fleet/sparse) — window DP polish: for every window of L consecutive positions, re-order its agents exactly
// (DP over subsets x last agent; context, neighbours outside the window fixed; windows/precedence enforced), with the
// objective linearised at the current G (edges S/G - 0.002R, cost exact); accept if the true F improves. Sliding passes.
// usage: wdp INSTANCE ORDER [L=16] [passes=3]   (OUT=file writes the polished order)
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int n; ll L0, B; vector<double> S, R; vector<ll> O, PI, PO; double Qs; vector<int> lo, hi; vector<vector<int>> pred;
double Fof(const vector<int>& o, double& G, double& E, ll& C) { G = E = 0; C = 0; ll T = L0;
  for (int k = 0; k < n; k++) { int i = o[k]; C += PI[i] * T + PO[i] * O[i]; T += O[i]; if (k) { G += S[(size_t)o[k-1]*n+i]; E += R[(size_t)o[k-1]*n+i]; } }
  return log(Qs + G) - (double)C / B - 0.002 * E; }
int main(int argc, char** argv) {
  FILE* f = fopen(argv[1], "r"); if (fscanf(f, "%d %lld %lld", &n, &L0, &B) != 3) return 2;
  O.resize(n); PI.resize(n); PO.resize(n); Qs = 0;
  for (int i = 0; i < n; i++) { double q; if (fscanf(f, "%lf %lld %lld %lld", &q, &O[i], &PI[i], &PO[i]) != 4) return 2; Qs += q; }
  S.resize((size_t)n*n); R.resize((size_t)n*n); for (auto& x : S) if (fscanf(f, "%lf", &x) != 1) return 2; for (auto& x : R) if (fscanf(f, "%lf", &x) != 1) return 2;
  int m; if (fscanf(f, "%d", &m) != 1) return 2; pred.assign(n, {}); for (int e = 0; e < m; e++) { int u, v; if (fscanf(f, "%d %d", &u, &v) != 2) return 2; pred[v-1].push_back(u-1); }
  lo.resize(n); hi.resize(n); for (int i = 0; i < n; i++) if (fscanf(f, "%d %d", &lo[i], &hi[i]) != 2) return 2; fclose(f);
  vector<int> o(n); FILE* g = fopen(argv[2], "r"); for (int k = 0; k < n; k++) { if (fscanf(g, "%d", &o[k]) != 1) return 3; o[k]--; } fclose(g);
  int L = argc > 3 ? atoi(argv[3]) : 16, passes = argc > 4 ? atoi(argv[4]) : 3;
  double G, E; ll C; double F0 = Fof(o, G, E, C), F = F0; double U = Qs + 100.0 * (n - 1);
  auto t0 = chrono::steady_clock::now(); int acc = 0;
  for (int ps = 0; ps < passes; ps++) { bool any = false;
    for (int a = 0; a + 1 < n; a += max(1, L / 2)) {
      int len = min(L, n - a); vector<int> w(o.begin() + a, o.begin() + a + len); int pv = a > 0 ? o[a-1] : -1, nx = a + len < n ? o[a+len] : -1;
      ll T0 = L0; for (int k = 0; k < a; k++) T0 += O[o[k]];
      vector<int> loc(n, -1); for (int t = 0; t < len; t++) loc[w[t]] = t;
      vector<unsigned> pm(len, 0); for (int t = 0; t < len; t++) for (int u : pred[w[t]]) if (loc[u] >= 0) pm[t] |= 1u << loc[u];
      double inv = 1.0 / (Qs + G); size_t NS = (size_t)1 << len;
      vector<double> dp(NS * len, -1e300); vector<signed char> bk(NS * len, -1); vector<ll> Tm(NS, T0);
      for (size_t X = 1; X < NS; X++) { int t = __builtin_ctzll(X); Tm[X] = Tm[X & (X - 1)] + O[w[t]]; }
      auto ev = [&](int x, int y) { return (x < 0 || y < 0) ? 0.0 : S[(size_t)x*n+y] * inv - 0.002 * R[(size_t)x*n+y]; };
      for (int t = 0; t < len; t++) { int x = w[t]; int posn = a + 1; if (posn < lo[x] || posn > hi[x] || pm[t]) continue;
        dp[((size_t)1 << t) * len + t] = ev(pv, x) - (double)PI[x] * T0 / B; }
      for (size_t X = 1; X < NS; X++) { int c = __builtin_popcountll(X); if (c == len) continue; int posn = a + c + 1;
        for (int l = 0; l < len; l++) { double cur = dp[X * len + l]; if (cur < -1e299) continue;
          for (int t = 0; t < len; t++) if (!((X >> t) & 1)) { int x = w[t]; if (posn < lo[x] || posn > hi[x] || (pm[t] & ~X)) continue;
            double v = cur + ev(w[l], x) - (double)PI[x] * Tm[X] / B; size_t Y = (X | ((size_t)1 << t)) * len + t;
            if (v > dp[Y]) { dp[Y] = v; bk[Y] = l; } } } }
      size_t FULL = NS - 1; int bl = -1; double bv = -1e300; for (int l = 0; l < len; l++) { double v = dp[FULL * len + l]; if (v < -1e299) continue; v += ev(w[l], nx); if (v > bv) { bv = v; bl = l; } }
      if (bl < 0) continue; vector<int> nw(len); size_t X = FULL; int l = bl; for (int k = len - 1; k >= 0; k--) { nw[k] = w[l]; int pl = bk[X * len + l]; X &= ~((size_t)1 << l); l = pl; }
      if (nw == w) continue; vector<int> o2 = o; copy(nw.begin(), nw.end(), o2.begin() + a);
      double G2, E2; ll C2; double F2 = Fof(o2, G2, E2, C2);
      if (C2 <= B && F2 > F + 1e-12) { o = o2; F = F2; G = G2; E = E2; C = C2; acc++; any = true; }
    }
    if (!any) break; }
  double sec = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
  printf("%.6f %.6f gain %.4f%% windows accepted %d (L=%d, %.1fs)\n", 100 * exp(F0) / U, 100 * exp(F) / U, 100 * (F - F0), acc, L, sec);
  if (getenv("OUT")) { FILE* h = fopen(getenv("OUT"), "w"); for (int x : o) fprintf(h, "%d ", x + 1); fprintf(h, "\n"); fclose(h); }
}
