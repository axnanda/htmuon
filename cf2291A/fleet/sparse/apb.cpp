// apb.cpp (fleet/sparse) — path-cover upper bounds for the sparse-S tests (10/23), and patched feasible path covers.
// usage: apb INSTANCE [ORDER ...]
// Edge value used by the objective at tangent point G0:  v_ij = S_ij/(Q+G0) - 0.002 R_ij.
// AP(G0) = max-weight assignment on (n+1) nodes (dummy = path start/end) = max weight path+cycle cover >= any Hamiltonian path.
// Separable bound: for every order, F = ln(100/U) + ln(Q+G) - C/B - 0.002E <= ln(100/U) + ln(Q+G0) - 1 + G0... see below:
//   ln(Q+G) <= ln(Q+G0) + (G-G0)/(Q+G0)  =>  F <= ln(100/U) + ln(Q+G0) - (Q+G0... ) ; implemented exactly in Fub().
// Patching (Karp): merge subtours into the path by the cheapest 2-edge exchange -> a Hamiltonian path (windows/precedence
// ignored) whose value lower-bounds the max path cover; the AP-to-patched gap measures the bound's tightness.
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int n; ll L0, B; vector<double> Q, S, R; vector<ll> O, PI, PO; double Qs;
vector<int> hung(const vector<double>& a, int N) {        // min-cost assignment, a is N x N (0-based), returns row->col
  const double INF = 1e18; vector<double> u(N + 1), v(N + 1); vector<int> p(N + 1), way(N + 1);
  for (int i = 1; i <= N; i++) { p[0] = i; int j0 = 0; vector<double> minv(N + 1, INF); vector<char> used(N + 1, 0);
    do { used[j0] = 1; int i0 = p[j0], j1 = 0; double d = INF;
      for (int j = 1; j <= N; j++) if (!used[j]) { double c = a[(size_t)(i0 - 1) * N + (j - 1)] - u[i0] - v[j]; if (c < minv[j]) { minv[j] = c; way[j] = j0; } if (minv[j] < d) { d = minv[j]; j1 = j; } }
      for (int j = 0; j <= N; j++) if (used[j]) { u[p[j]] += d; v[j] -= d; } else minv[j] -= d;
      j0 = j1; } while (p[j0] != 0);
    do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0); }
  vector<int> r(N); for (int j = 1; j <= N; j++) r[p[j] - 1] = j - 1; return r;
}
struct Res { double ap, patched; int cycles, maxcyc; double Gap, Eap, Gpat, Epat; vector<int> path; };
// w(i,j) for i,j in 0..n-1 ; node n = dummy (w = 0 to/from dummy)
Res solve(function<double(int, int)> w) {
  int N = n + 1; vector<double> a((size_t)N * N);
  for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) a[(size_t)i * N + j] = (i == j) ? 1e12 : (i == n || j == n) ? 0.0 : -w(i, j);
  vector<int> s = hung(a, N); Res r{}; r.ap = 0; for (int i = 0; i < N; i++) if (i != n && s[i] != n) r.ap += w(i, s[i]);
  // cycles
  vector<int> cyc(N, -1); int nc = 0; vector<vector<int>> cl;
  for (int i = 0; i < N; i++) if (cyc[i] < 0) { vector<int> c; int x = i; while (cyc[x] < 0) { cyc[x] = nc; c.push_back(x); x = s[x]; } cl.push_back(c); nc++; }
  r.cycles = nc - 1; r.maxcyc = 0; for (auto& c : cl) if (find(c.begin(), c.end(), n) == c.end()) r.maxcyc = max(r.maxcyc, (int)c.size());
  for (int i = 0; i < n; i++) if (s[i] != n) { r.Gap += S[(size_t)i * n + s[i]]; r.Eap += R[(size_t)i * n + s[i]]; }
  // Karp patching: repeatedly merge the smallest subtour into another cycle by the best exchange
  auto W = [&](int i, int j) { return (i == n || j == n) ? 0.0 : w(i, j); };
  while (true) {
    vector<int> cid(N, -1); vector<vector<int>> cs; { vector<char> seen(N, 0); for (int i = 0; i < N; i++) if (!seen[i]) { vector<int> c; int x = i; while (!seen[x]) { seen[x] = 1; c.push_back(x); x = s[x]; } for (int y : c) cid[y] = cs.size(); cs.push_back(c); } }
    if (cs.size() == 1) break;
    int sm = -1; for (int k = 0; k < (int)cs.size(); k++) if (find(cs[k].begin(), cs[k].end(), n) == cs[k].end() && (sm < 0 || cs[k].size() < cs[sm].size())) sm = k;
    double best = -1e300; int ba = -1, bb = -1;
    for (int a_ : cs[sm]) for (int b_ = 0; b_ < N; b_++) if (cid[b_] != sm) {
      double g = W(a_, s[b_]) + W(b_, s[a_]) - W(a_, s[a_]) - W(b_, s[b_]); if (g > best) { best = g; ba = a_; bb = b_; } }
    int t = s[ba]; s[ba] = s[bb]; s[bb] = t;
  }
  r.patched = 0; int x = s[n]; vector<int> path; while (x != n) { path.push_back(x); r.patched += (s[x] == n ? 0 : w(x, s[x])); x = s[x]; }
  r.path = path; for (int k = 0; k + 1 < (int)path.size(); k++) { r.Gpat += S[(size_t)path[k] * n + path[k + 1]]; r.Epat += R[(size_t)path[k] * n + path[k + 1]]; }
  return r;
}
ll costOf(const vector<int>& o) { ll T = L0, C = 0; for (int i : o) { C += PI[i] * T + PO[i] * O[i]; T += O[i]; } return C; }
int main(int argc, char** argv) {
  FILE* f = fopen(argv[1], "r"); if (fscanf(f, "%d %lld %lld", &n, &L0, &B) != 3) return 2;
  Q.resize(n); O.resize(n); PI.resize(n); PO.resize(n); Qs = 0;
  for (int i = 0; i < n; i++) { if (fscanf(f, "%lf %lld %lld %lld", &Q[i], &O[i], &PI[i], &PO[i]) != 4) return 2; Qs += Q[i]; }
  S.resize((size_t)n * n); R.resize((size_t)n * n);
  for (auto& x : S) if (fscanf(f, "%lf", &x) != 1) return 2; for (auto& x : R) if (fscanf(f, "%lf", &x) != 1) return 2; fclose(f);
  double U = Qs + 100.0 * (n - 1), c0 = log(100.0 / U);
  vector<int> sm(n); iota(sm.begin(), sm.end(), 0); stable_sort(sm.begin(), sm.end(), [](int i, int j) { return O[i] * PI[j] < O[j] * PI[i]; });
  double CminB = (double)costOf(sm) / B; ll Cconst = 0;
  double zeroFrac = 0; for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j && S[(size_t)i * n + j] == 0) zeroFrac++; zeroFrac /= (double)n * (n - 1);
  printf("n=%d Q=%.1f zeroS=%.3f Smith C/B=%.4f\n", n, Qs, zeroFrac, CminB);
  // (a) pure G bound: AP on S
  Res g = solve([&](int i, int j) { return S[(size_t)i * n + j]; });
  printf("G only : AP max path-cover G = %.1f (S/edge %.2f, %d subtours, largest %d) ; patched Hamiltonian path G = %.1f (%.3f%% below AP)\n",
         g.ap, g.ap / (n - 1), g.cycles, g.maxcyc, g.patched, 100 * (1 - g.patched / g.ap));
  // (b) separable F bound, iterate G0 to the AP solution's G
  double G0 = g.ap * 0.88, Fub = 1e300; Res best{};
  for (int it = 0; it < 30; it++) {
    Res r = solve([&](int i, int j) { return S[(size_t)i * n + j] / (Qs + G0) - 0.002 * R[(size_t)i * n + j]; });
    // F <= c0 + ln(Q+G0) - 1 + (Q... ): ln(Q+G) <= ln(Q+G0) + (G - G0)/(Q+G0)
    double fb = c0 + log(Qs + G0) + (0 - G0) / (Qs + G0) + Qs * 0 + r.ap - CminB;   // r.ap = max sum (S/(Q+G0) - 0.002R)
    if (fb < Fub) { Fub = fb; best = r; }
    double Gn = r.Gap; if (fabs(Gn - G0) < 0.5) { G0 = Gn; break; } G0 = Gn;
  }
  printf("F bound: G0=%.1f  AP(v)=%.5f (G %.1f E %.2f, %d subtours) patched(v)=%.5f (G %.1f E %.2f)  Smith C/B %.4f\n",
         G0, best.ap, best.Gap, best.Eap, best.cycles, best.patched, best.Gpat, best.Epat, CminB);
  printf("   separable UB pts = %.4f   (ln: %.5f)\n", exp(Fub), Fub);
  if (getenv("BAND")) {
    int W = atoi(getenv("BAND")), WB = getenv("BACK") ? atoi(getenv("BACK")) : W; vector<int> sr(n); for (int k = 0; k < n; k++) sr[sm[k]] = k;
    double G1 = getenv("G0") ? atof(getenv("G0")) : G0;
    Res r = solve([&](int i, int j) { int d = sr[j] - sr[i]; if (d > W || d < -WB) return -1e3; return S[(size_t)i * n + j] / (Qs + G1) - 0.002 * R[(size_t)i * n + j]; });
    vector<int>& o = r.path; double G = 0, E = 0; int zeros = 0, forb = 0;
    for (int k = 0; k + 1 < n; k++) { int d = sr[o[k + 1]] - sr[o[k]]; G += S[(size_t)o[k] * n + o[k + 1]]; E += R[(size_t)o[k] * n + o[k + 1]]; zeros += S[(size_t)o[k] * n + o[k + 1]] == 0; forb += (d > W || d < -WB); }
    ll C = costOf(o); double F = c0 + log(Qs + G) - (double)C / B - 0.002 * E;
    printf("BAND %d/%d: AP %.5f (%d subtours) patched path: pts %.4f  G %.1f E %.2f C/B %.4f  zero-S %d  out-of-band edges %d\n", W, WB, r.ap, r.cycles, exp(F), G, E, (double)C / B, zeros, forb);
    if (getenv("OUT")) { FILE* g3 = fopen(getenv("OUT"), "w"); for (int x : o) fprintf(g3, "%d ", x + 1); fprintf(g3, "\n"); fclose(g3); }
  }
  for (int a = 2; a < argc; a++) {
    vector<int> o(n); FILE* g2 = fopen(argv[a], "r"); for (int k = 0; k < n; k++) { if (fscanf(g2, "%d", &o[k]) != 1) return 3; o[k]--; } fclose(g2);
    double G = 0, E = 0; int zeros = 0; for (int k = 0; k + 1 < n; k++) { double sv = S[(size_t)o[k] * n + o[k + 1]]; G += sv; E += R[(size_t)o[k] * n + o[k + 1]]; zeros += (sv == 0); }
    ll C = costOf(o); double F = c0 + log(Qs + G) - (double)C / B - 0.002 * E;
    double vsum = G / (Qs + G0) - 0.002 * E;
    printf("%s: pts %.4f  G %.1f (%.2f/edge, %.2f%% below G-AP)  E %.2f  C/B %.4f (Smith +%.4f)  zero-S edges %d | sum v %.5f vs AP(v) %.5f: edge slack %.3f%%, cost slack %.3f%%, total to UB %.3f%%\n",
           argv[a], exp(F), G, G / (n - 1), 100 * (1 - G / g.ap), E, (double)C / B, (double)C / B - CminB, zeros, vsum, best.ap, 100 * (best.ap - vsum), 100 * ((double)C / B - CminB), 100 * (Fub - F));
  }
}
