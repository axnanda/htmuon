// Instance feature extractor + score decomposition for CF 2291A.
// usage: feat INSTANCE [OUTPUT]      -> one line "key=value ..." (machine readable)
//        feat -h                     -> prints the column legend
// Features are chosen so that a judge-side probe (see families/PROBES.md) can report the same quantities.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;
int main(int argc, char **argv) {
    if (argc < 2 || string(argv[1]) == "-h") {
        puts("n m L0 B | Q=sum Q | sM,sSD,rM,rSD: mean/sd of S and R (off-diagonal) | corSR: corr(S,R) | asyS: mean|S_ij-S_ji|/mean S\n"
             "oM,oCV,pM,pCV: mean and coefficient of variation of O and pin | corOP: corr(O,pin)\n"
             "cRand/B, cSmith/B: expected cost of a uniformly random order and unconstrained minimum (Smith) cost, over B\n"
             "cFix/B: order-independent part of the cost (L0*sum pin + sum pout*O) over B\n"
             "pinF: fraction of agents with l==r after tightening | w1F,w3F: width<=1 / <=3 | wMean: mean (r-l+1)/n (tightened)\n"
             "rawPin, rawW: same before tightening by precedence | dens: comparable pairs / C(n,2) | depth: longest chain\n"
             "nbS: mean over agents of (best outgoing S) | with OUTPUT: valid cost/B gEdge=G/(n-1) eEdge=E/(n-1) fQ fC fR points");
        return 0;
    }
    FILE *f = fopen(argv[1], "r"); if (!f) { fprintf(stderr, "cannot open %s\n", argv[1]); return 2; }
    int n; ll L0, B; if (fscanf(f, "%d %lld %lld", &n, &L0, &B) != 3) return 2;
    vector<double> Q(n); vector<ll> O(n), pi(n), po(n); double Qs = 0;
    for (int i = 0; i < n; i++) { if (fscanf(f, "%lf %lld %lld %lld", &Q[i], &O[i], &pi[i], &po[i]) != 4) return 2; Qs += Q[i]; }
    vector<vector<float>> S(n, vector<float>(n)), R(n, vector<float>(n));
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (fscanf(f, "%f", &S[i][j]) != 1) return 2;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (fscanf(f, "%f", &R[i][j]) != 1) return 2;
    int m; if (fscanf(f, "%d", &m) != 1) return 2;
    vector<vector<int>> su(n), pr(n); vector<pair<int, int>> ed(m);
    for (auto &e : ed) { if (fscanf(f, "%d %d", &e.first, &e.second) != 2) return 2; e.first--; e.second--; su[e.first].push_back(e.second); pr[e.second].push_back(e.first); }
    vector<int> l(n), r(n); for (int i = 0; i < n; i++) if (fscanf(f, "%d %d", &l[i], &r[i]) != 2) return 2;
    fclose(f);
    printf("n=%d m=%d L0=%lld B=%lld Q=%.1f", n, m, L0, B, Qs);
    // S / R statistics
    { double sm = 0, s2 = 0, rm = 0, r2 = 0, sr = 0, asy = 0; ll c = 0;
      for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) { double s = S[i][j], rr = R[i][j]; sm += s; s2 += s * s; rm += rr; r2 += rr * rr; sr += s * rr; asy += fabs(S[i][j] - S[j][i]); c++; }
      if (c == 0) c = 1; sm /= c; rm /= c; double sv = s2 / c - sm * sm, rv = r2 / c - rm * rm; double cov = sr / c - sm * rm;
      printf(" sM=%.2f sSD=%.2f rM=%.3f rSD=%.3f corSR=%.2f asyS=%.2f", sm, sqrt(max(0.0, sv)), rm, sqrt(max(0.0, rv)), (sv > 1e-12 && rv > 1e-12) ? cov / sqrt(sv * rv) : 0.0, sm > 1e-9 ? asy / c / sm : 0.0);
      double nb = 0, nbr = 0; for (int i = 0; i < n; i++) { float b = 0, br = 1e9; for (int j = 0; j < n; j++) if (i != j) { b = max(b, S[i][j]); br = min(br, R[i][j]); } nb += b; nbr += (n > 1 ? br : 0); }
      printf(" nbS=%.2f nbR=%.3f", nb / n, nbr / n); }
    // agent statistics
    { double om = 0, o2 = 0, pm = 0, p2 = 0, op = 0; for (int i = 0; i < n; i++) { om += O[i]; o2 += (double)O[i] * O[i]; pm += pi[i]; p2 += (double)pi[i] * pi[i]; op += (double)O[i] * pi[i]; }
      om /= n; pm /= n; double ov = o2 / n - om * om, pv = p2 / n - pm * pm;
      printf(" oM=%.0f oCV=%.2f pM=%.0f pCV=%.2f corOP=%.2f", om, om > 0 ? sqrt(max(0.0, ov)) / om : 0.0, pm, sqrt(max(0.0, pv)) / pm, (ov > 1e-9 && pv > 1e-9) ? (op / n - om * pm) / sqrt(ov * pv) : 0.0); }
    // cost landmarks
    { ld fix = 0, so = 0, sp = 0, sop = 0; for (int i = 0; i < n; i++) { fix += (ld)L0 * pi[i] + (ld)po[i] * O[i]; so += O[i]; sp += pi[i]; sop += (ld)O[i] * pi[i]; }
      ld randPair = (so * sp - sop) / 2;
      vector<int> id(n); iota(id.begin(), id.end(), 0); sort(id.begin(), id.end(), [&](int a, int b) { return O[a] * pi[b] < O[b] * pi[a]; });
      ld sm = 0, ctx = 0; for (int k = 0; k < n; k++) { sm += (ld)pi[id[k]] * ctx; ctx += O[id[k]]; }
      printf(" cRand/B=%.4f cSmith/B=%.4f cFix/B=%.4f", (double)((fix + randPair) / B), (double)((fix + sm) / B), (double)(fix / B)); }
    // constraints
    { int rawPin = 0; double rawW = 0; for (int i = 0; i < n; i++) { rawPin += l[i] == r[i]; rawW += (double)(r[i] - l[i] + 1) / n; }
      vector<int> deg(n), topo; for (int i = 0; i < n; i++) deg[i] = pr[i].size(); for (int i = 0; i < n; i++) if (!deg[i]) topo.push_back(i);
      for (size_t h = 0; h < topo.size(); h++) for (int v : su[topo[h]]) if (--deg[v] == 0) topo.push_back(v);
      vector<bitset<512>> reach(n), anc(n); vector<int> dep(n, 1); int depth = n ? 1 : 0;
      if ((int)topo.size() == n) {
          for (int t = n - 1; t >= 0; t--) { int u = topo[t]; for (int v : su[u]) { reach[u] |= reach[v]; reach[u][v] = 1; } }
          for (int t = 0; t < n; t++) { int v = topo[t]; for (int u : pr[v]) { anc[v] |= anc[u]; anc[v][u] = 1; dep[v] = max(dep[v], dep[u] + 1); } depth = max(depth, dep[v]); }
          vector<int> lo = l, hi = r;
          for (int t = 0; t < n; t++) { int v = topo[t]; lo[v] = max(lo[v], (int)anc[v].count() + 1); for (int u : pr[v]) lo[v] = max(lo[v], lo[u] + 1); }
          for (int t = n - 1; t >= 0; t--) { int u = topo[t]; hi[u] = min(hi[u], n - (int)reach[u].count()); for (int v : su[u]) hi[u] = min(hi[u], hi[v] - 1); }
          ll comp = 0; for (int i = 0; i < n; i++) comp += reach[i].count();
          // window-implied comparabilities too (hi[i] < lo[j] => i before j)
          ll compW = 0; for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j && (reach[i][j] || hi[i] < lo[j])) compW++;
          int pin = 0, w1 = 0, w3 = 0; double wm = 0; for (int i = 0; i < n; i++) { int w = hi[i] - lo[i]; pin += w == 0; w1 += w <= 1; w3 += w <= 3; wm += (double)(w + 1) / n; }
          double pairs = n > 1 ? (double)n * (n - 1) / 2 : 1;
          printf(" pinF=%.3f w1F=%.3f w3F=%.3f wMean=%.4f rawPin=%.3f rawW=%.4f dens=%.4f densW=%.4f depth=%d", (double)pin / n, (double)w1 / n, (double)w3 / n, wm / n, (double)rawPin / n, rawW / n, comp / pairs, compW / pairs, depth);
      } else printf(" CYCLE=1");
    }
    if (argc >= 3) {
        FILE *g = fopen(argv[2], "r"); vector<int> ord(n), ps(n, -1); bool ok = g != nullptr;
        for (int k = 0; k < n && ok; k++) { if (fscanf(g, "%d", &ord[k]) != 1 || ord[k] < 1 || ord[k] > n || ps[ord[k] - 1] >= 0) ok = false; else { ord[k]--; ps[ord[k]] = k; } }
        if (g) fclose(g);
        if (ok) { for (int i = 0; i < n; i++) if (ps[i] + 1 < l[i] || ps[i] + 1 > r[i]) ok = false; for (auto &e : ed) if (ps[e.first] >= ps[e.second]) ok = false; }
        if (ok) {
            ll ctx = L0, cost = 0; ld G = 0, E = 0;
            for (int k = 0; k < n; k++) { int a = ord[k]; cost += pi[a] * ctx + po[a] * O[a]; ctx += O[a]; if (k + 1 < n) { G += S[a][ord[k + 1]]; E += R[a][ord[k + 1]]; } }
            ld U = Qs + 100.0L * (n - 1); ld fq = U == 0 ? 1 : (Qs + G) / U, fc = expl(-(ld)cost / B), fr = expl(-0.002L * E);
            if (cost > B) ok = false;
            printf(" valid=%d cost/B=%.5f gEdge=%.3f eEdge=%.4f fQ=%.4f fC=%.4f fR=%.4f points=%.4f", (int)ok, (double)((ld)cost / B), n > 1 ? (double)(G / (n - 1)) : 0.0, n > 1 ? (double)(E / (n - 1)) : 0.0, (double)fq, (double)fc, (double)fr, ok ? (double)(100 * fq * fc * fr) : 0.0);
        } else printf(" valid=0 points=0");
    }
    puts("");
}
