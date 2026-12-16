// dagc.cpp (fleet/sparse) — forward-DAG path cover: edges i->j with 0 < smithRank(j)-smithRank(i) <= W, weight
// v = S/(Q+G0) - 0.002R (positive only); max-weight bipartite matching (Hungarian, 2n x 2n) = max-weight cover of the DAG by
// vertex-disjoint chains, each chain monotone in Smith rank. Chains are concatenated by aggregate ratio sum(O)/sum(pin).
// usage: dagc INSTANCE W G0 OUT     (windows/precedence NOT enforced here: repair with seed.py's list scheduler)
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int n; ll L0, B; vector<double> S, R; vector<ll> O, PI, PO; double Qs;
vector<int> hung(const vector<double>& a, int N) {
  const double INF = 1e18; vector<double> u(N + 1), v(N + 1); vector<int> p(N + 1), way(N + 1);
  for (int i = 1; i <= N; i++) { p[0] = i; int j0 = 0; vector<double> minv(N + 1, INF); vector<char> used(N + 1, 0);
    do { used[j0] = 1; int i0 = p[j0], j1 = 0; double d = INF;
      for (int j = 1; j <= N; j++) if (!used[j]) { double c = a[(size_t)(i0 - 1) * N + (j - 1)] - u[i0] - v[j]; if (c < minv[j]) { minv[j] = c; way[j] = j0; } if (minv[j] < d) { d = minv[j]; j1 = j; } }
      for (int j = 0; j <= N; j++) if (used[j]) { u[p[j]] += d; v[j] -= d; } else minv[j] -= d;
      j0 = j1; } while (p[j0] != 0);
    do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0); }
  vector<int> r(N); for (int j = 1; j <= N; j++) r[p[j] - 1] = j - 1; return r;
}
int main(int argc, char** argv) {
  FILE* f = fopen(argv[1], "r"); if (fscanf(f, "%d %lld %lld", &n, &L0, &B) != 3) return 2;
  O.resize(n); PI.resize(n); PO.resize(n); Qs = 0;
  for (int i = 0; i < n; i++) { double q; if (fscanf(f, "%lf %lld %lld %lld", &q, &O[i], &PI[i], &PO[i]) != 4) return 2; Qs += q; }
  S.resize((size_t)n*n); R.resize((size_t)n*n); for (auto& x : S) if (fscanf(f, "%lf", &x) != 1) return 2; for (auto& x : R) if (fscanf(f, "%lf", &x) != 1) return 2; fclose(f);
  int W = atoi(argv[2]); double G0 = atof(argv[3]);
  vector<int> sm(n); iota(sm.begin(), sm.end(), 0); stable_sort(sm.begin(), sm.end(), [](int i, int j) { return O[i] * PI[j] < O[j] * PI[i]; });
  vector<int> sr(n); for (int k = 0; k < n; k++) sr[sm[k]] = k;
  int N = 2 * n; const double BIG = 1e9; vector<double> a((size_t)N * N, 0.0);
  for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) { int d = sr[j] - sr[i]; double v = S[(size_t)i*n+j] / (Qs + G0) - 0.002 * R[(size_t)i*n+j];
      a[(size_t)i * N + j] = (d > 0 && d <= W && v > 0) ? -v : BIG; }
  vector<int> r = hung(a, N); vector<int> nx(n, -1), hasP(n, 0); double tot = 0; int ne = 0;
  for (int i = 0; i < n; i++) if (r[i] < n && a[(size_t)i * N + r[i]] < BIG / 2) { nx[i] = r[i]; hasP[r[i]] = 1; tot += -a[(size_t)i * N + r[i]]; ne++; }
  vector<vector<int>> ch; for (int i = 0; i < n; i++) if (!hasP[i]) { vector<int> c; for (int x = i; x >= 0; x = nx[x]) c.push_back(x); ch.push_back(c); }
  sort(ch.begin(), ch.end(), [](const vector<int>& x, const vector<int>& y) { double ox = 0, px = 0, oy = 0, py = 0;
    for (int i : x) { ox += O[i]; px += PI[i]; } for (int i : y) { oy += O[i]; py += PI[i]; } return ox * py < oy * px; });
  vector<int> o; for (auto& c : ch) for (int x : c) o.push_back(x);
  double G = 0, E = 0; ll C = 0, T = L0; for (int k = 0; k < n; k++) { int i = o[k]; C += PI[i] * T + PO[i] * O[i]; T += O[i]; if (k) { G += S[(size_t)o[k-1]*n+i]; E += R[(size_t)o[k-1]*n+i]; } }
  double U = Qs + 100.0 * (n - 1), F = log(100.0 / U) + log(Qs + G) - (double)C / B - 0.002 * E;
  size_t mxl = 0; for (auto& c : ch) mxl = max(mxl, c.size());
  printf("W=%d matched edges %d (sum v %.4f) chains %zu (max len %zu) | concatenated: pts %.4f G %.0f E %.1f C/B %.4f\n", W, ne, tot, ch.size(), mxl, exp(F), G, E, (double)C / B);
  FILE* g = fopen(argv[4], "w"); for (int x : o) fprintf(g, "%d ", x + 1); fprintf(g, "\n"); fclose(g);
}
