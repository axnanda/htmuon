// Time-indexed Lagrangian walk bound (UPPER bound on points over all feasible orders).
// F = ln(Q+G) - C/B - 0.002E <= ln(Q+G0) - G0/(Q+G0) + sum_edges [S/(Q+G0) - 0.002R] - C/B   (tangent of the concave ln, any G0)
// C = sum_j pin_j*(L0 + sum_{i before j} O_i) + sum_i pout_i*O_i.  Time unit w: O'_i = floor(O_i/w), r_i = O_i - w*O'_i.
// For a permutation, C >= sum_j pin_j*(L0 + w*T'_j) + const + Cr_min, Cr_min = Smith minimum of sum_{i before j} r_i*pin_j.
// Relaxation: walks in (agent, start time T') from T'=0 to T'_final = sum O' (agents may repeat or be skipped), each visit pays
// -lambda_a; + sum lambda. Agents with O'=0 live inside a time slice in chains of length <= #zero agents.
// Time windows from position windows + precedence closure; forbidden arcs: b ancestor of a, or something forced between.
// usage: lagt INSTANCE ORDER K ITERS [noR]   (ORDER = best-known order, gives G0 and the Polyak target)
#include <bits/stdc++.h>
using namespace std; typedef long long ll; typedef long double ld;
int n; ll L0, B; vector<double> Qv; vector<ll> O, pin, pout; double Q = 0; vector<float> S, R; vector<int> lo, hi;
int main(int argc, char** argv) {
    ifstream in(argv[1]); in >> n >> L0 >> B; Qv.resize(n); O.resize(n); pin.resize(n); pout.resize(n);
    for (int i = 0; i < n; i++) { in >> Qv[i] >> O[i] >> pin[i] >> pout[i]; Q += Qv[i]; }
    S.resize(n * n); R.resize(n * n); for (auto& x : S) in >> x; for (auto& x : R) in >> x;
    int m; in >> m; vector<vector<int>> suc(n); vector<int> indeg(n, 0);
    vector<pair<int,int>> P; for (int e = 0; e < m; e++) { int u, v; in >> u >> v; suc[u - 1].push_back(v - 1); indeg[v - 1]++; P.push_back({u - 1, v - 1}); }
    lo.resize(n); hi.resize(n); for (int i = 0; i < n; i++) in >> lo[i] >> hi[i];
    // best-known order
    vector<int> ord; { ifstream fo(argv[2]); int x; while (fo >> x) ord.push_back(x - 1); }
    ll K = atoll(argv[3]); int IT = atoi(argv[4]); bool useR = !(argc > 5 && string(argv[5]) == "noR");
    double G = 0, E = 0; ld C = 0; { ll ctx = L0; for (int k = 0; k < n; k++) { int a = ord[k]; C += (ld)pin[a] * ctx + (ld)pout[a] * O[a]; ctx += O[a];
        if (k) { G += S[ord[k - 1] * n + a]; E += R[ord[k - 1] * n + a]; } } }
    double Fbest = log(Q + G) - (double)(C / B) - 0.002 * E, U = Q + 100.0 * (n - 1);
    double G0 = G; if (getenv("G0F")) G0 = G * atof(getenv("G0F"));
    fprintf(stderr, "best: points %.6f G %.1f E %.2f C/B %.5f\n", 100 * exp(Fbest) / U, G, E, (double)(C / B));
    // closure
    vector<int> topo; { vector<int> d = indeg; for (int i = 0; i < n; i++) if (!d[i]) topo.push_back(i);
        for (size_t h = 0; h < topo.size(); h++) for (int v : suc[topo[h]]) if (--d[v] == 0) topo.push_back(v); }
    vector<vector<char>> rc(n, vector<char>(n, 0));
    for (int t = n - 1; t >= 0; t--) { int u = topo[t]; for (int v : suc[u]) { rc[u][v] = 1; for (int x = 0; x < n; x++) if (rc[v][x]) rc[u][x] = 1; } }
    ll sumO = 0; for (int i = 0; i < n; i++) sumO += O[i];
    ll w = max<ll>(1, sumO / K); vector<int> Op(n); vector<ll> r(n); ll Tf = 0; int Z = 0;
    for (int i = 0; i < n; i++) { Op[i] = (int)(O[i] / w); r[i] = O[i] - w * Op[i]; Tf += Op[i]; if (!Op[i]) Z++; }
    // Cr_min: Smith order on (r_i, pin_i)
    ld Crmin = 0; { vector<int> id(n); iota(id.begin(), id.end(), 0);
        sort(id.begin(), id.end(), [&](int a, int b) { return (__int128)r[a] * pin[b] < (__int128)r[b] * pin[a]; });
        ld acc = 0; for (int a : id) { Crmin += (ld)pin[a] * acc; acc += r[a]; } }
    // time windows (start time in units)
    vector<ll> tlo(n), thi(n);
    { vector<int> so(Op); sort(so.begin(), so.end());
      for (int a = 0; a < n; a++) { ll anc = 0, des = 0; int na = 0, nd = 0; for (int x = 0; x < n; x++) { if (rc[x][a]) { anc += Op[x]; na++; } if (rc[a][x]) { des += Op[x]; nd++; } }
        // at least lo-1 agents before a: ancestors + the smallest others
        vector<int> oth; for (int x = 0; x < n; x++) if (x != a && !rc[x][a] && !rc[a][x]) oth.push_back(Op[x]); sort(oth.begin(), oth.end());
        ll t1 = anc; for (int k = 0; k < lo[a] - 1 - na && k < (int)oth.size(); k++) t1 += oth[k];
        ll t2 = des; for (int k = 0; k < n - hi[a] - nd && k < (int)oth.size(); k++) t2 += oth[k];
        tlo[a] = t1; thi[a] = Tf - Op[a] - t2; } }
    double iQG = 1.0 / (Q + G0); double cst = log(Q + G0) - G0 * iQG; ld constC = 0; for (int i = 0; i < n; i++) constC += (ld)pout[i] * O[i];
    const float NEG = -1e30f;
    vector<float> wt(n * n);
    for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) {
        float v = (float)(S[a * n + b] * iQG - (useR ? 0.002 * R[a * n + b] : 0.0));
        if (a == b || rc[b][a]) v = NEG; else if (rc[a][b]) { for (int c = 0; c < n; c++) if (rc[a][c] && rc[c][b]) { v = NEG; break; } }
        wt[a * n + b] = v; }
    vector<int> pos, zer; for (int i = 0; i < n; i++) (Op[i] ? pos : zer).push_back(i);
    fprintf(stderr, "n %d w %lld Tf %lld Z %d Crmin/B %.6f  (r-loss upper %.6f)\n", n, w, Tf, Z, (double)(Crmin / B), 0.0);
    vector<double> lam(n, 0.0); double best = 1e30; vector<int> vis(n); vector<double> mu(P.size(), 0.0); vector<double> vT(n); bool useMu = !getenv("NOMU");
    vector<float> val((size_t)(Tf + 1) * n, NEG);   // val[t*n+a]: best walk value with a starting at t (positive a only)
    double pinw = (double)w / (double)B;
    vector<float> nodeA(n), nodeB(n); // node(a,t) = nodeA[a] + nodeB[a]*t  (+lambda)
    vector<float> prev(n), acc(n), zf(n);
    double theta = 1.0; int noimp = 0;
    auto slice = [&](ll t, vector<float>& prevv, vector<vector<float>>& zc) {
        // prevv[a] = value of walks whose last positive agent a ends exactly at t (or NEG); returns zero-chain tables
        for (int c = 0; c <= Z; c++) fill(zc[c].begin(), zc[c].end(), NEG);
        if (!Z) return;
        for (int z : zer) { if (t < tlo[z] || t > thi[z]) continue; float bv = NEG;
            if (t == 0) bv = 0.f;
            for (int a : pos) if (prevv[a] > NEG / 2) bv = max(bv, prevv[a] + wt[a * n + z]);
            if (bv > NEG / 2) zc[1][z] = bv - nodeA[z] - nodeB[z] * (float)t; }
        for (int c = 2; c <= Z; c++) for (int z : zer) { if (t < tlo[z] || t > thi[z]) continue; float bv = NEG;
            for (int y : zer) if (zc[c - 1][y] > NEG / 2) bv = max(bv, zc[c - 1][y] + wt[y * n + z]);
            if (bv > NEG / 2) zc[c][z] = bv - nodeA[z] - nodeB[z] * (float)t; }
    };
    vector<vector<float>> zc(Z + 1, vector<float>(n, NEG));
    for (int it = 0; it < IT; it++) {
        vector<double> muIn(n, 0.0), muOut(n, 0.0); double muConst = 0;
        for (size_t e = 0; e < P.size(); e++) { muIn[P[e].second] += mu[e] / Tf; muOut[P[e].first] += mu[e] / Tf; muConst += mu[e] * Op[P[e].first] / Tf; }
        for (int a = 0; a < n; a++) { nodeA[a] = (float)((double)pin[a] * L0 / B + lam[a] + muOut[a] * Op[a]); nodeB[a] = (float)(pin[a] * pinw - muIn[a] + muOut[a]); }
        (void)muConst;
        fill(val.begin(), val.end(), NEG);
        for (ll t = 0; t <= Tf; t++) {
            for (int a = 0; a < n; a++) prev[a] = (Op[a] && t >= Op[a]) ? val[(size_t)(t - Op[a]) * n + a] : NEG;
            slice(t, prev, zc);
            if (t == Tf) break;
            fill(acc.begin(), acc.end(), NEG);
            for (int a = 0; a < n; a++) { float pv = prev[a];
                if (Z) for (int c = 1; c <= Z; c++) pv = pv; // positives handled below; zeros merged next
                if (pv < NEG / 2) continue; const float* wr = &wt[(size_t)a * n]; for (int b = 0; b < n; b++) acc[b] = max(acc[b], pv + wr[b]); }
            if (Z) for (int z : zer) { float bz = NEG; for (int c = 1; c <= Z; c++) bz = max(bz, zc[c][z]); zf[z] = bz;
                if (bz < NEG / 2) continue; const float* wr = &wt[(size_t)z * n]; for (int b = 0; b < n; b++) acc[b] = max(acc[b], bz + wr[b]); }
            for (int b : pos) { float v = acc[b]; if (t == 0) v = max(v, 0.f);
                if (t < tlo[b] || t > thi[b] || v < NEG / 2) continue;
                val[(size_t)t * n + b] = v - nodeA[b] - nodeB[b] * (float)t; }
        }
        // final: last positive agent ends at Tf, or a zero chain at slice Tf
        float fv = NEG; int fa = -1, fc = -1;
        for (int a : pos) if (Tf >= Op[a]) { float v = val[(size_t)(Tf - Op[a]) * n + a]; if (v > fv) { fv = v; fa = a; fc = 0; } }
        for (int c = 1; c <= Z; c++) for (int z : zer) if (zc[c][z] > fv) { fv = zc[c][z]; fa = z; fc = c; }
        double ls = 0; for (double x : lam) ls += x;
        double ub = cst + fv + ls - (double)((constC + Crmin) / B);
        // backtrack
        fill(vis.begin(), vis.end(), 0); int steps = 0;
        { ll t = Tf; int a = fa, c = fc; if (c == 0) t = Tf - Op[a];
          fill(vT.begin(), vT.end(), 0.0);
          while (a >= 0 && steps < 4 * n) { vis[a]++; vT[a] += (double)t; steps++;
            // value of current state
            float cur = c ? zc[c][a] : val[(size_t)t * n + a];
            float need = cur + nodeA[a] + nodeB[a] * (float)t; // = best predecessor value + edge
            if (c >= 2) { // predecessor zero at same slice, level c-1
                int pb = -1; for (int y : zer) if (zc[c - 1][y] > NEG / 2 && fabsf(zc[c - 1][y] + wt[y * n + a] - need) <= 1e-5f * (1 + fabsf(need))) { pb = y; break; }
                a = pb; c = c - 1; continue; }
            // c==1 (zero, first in chain) or positive a at slice t: predecessors are positives ending at t, or (positive only) zeros at slice t
            if (t == 0 && fabsf(need) <= 1e-5f) break;   // start
            for (int x = 0; x < n; x++) prev[x] = (Op[x] && t >= Op[x]) ? val[(size_t)(t - Op[x]) * n + x] : NEG;
            int pb = -1, pc = 0;
            for (int x : pos) if (prev[x] > NEG / 2 && fabsf(prev[x] + wt[x * n + a] - need) <= 1e-5f * (1 + fabsf(need))) { pb = x; break; }
            if (pb < 0 && c == 0 && Z) { slice(t, prev, zc);
                for (int cc = 1; cc <= Z && pb < 0; cc++) for (int y : zer) if (zc[cc][y] > NEG / 2 && fabsf(zc[cc][y] + wt[y * n + a] - need) <= 1e-5f * (1 + fabsf(need))) { pb = y; pc = cc; break; } }
            if (pb < 0) break;
            if (pc == 0) { t -= Op[pb]; a = pb; c = 0; } else { a = pb; c = pc; }
          } }
        int viol = 0, pviol = 0; double g2 = 0; for (int a = 0; a < n; a++) { viol += abs(vis[a] - 1); g2 += (double)(vis[a] - 1) * (vis[a] - 1); }
        if (useMu) for (size_t e = 0; e < P.size(); e++) { int u = P[e].first, v = P[e].second; double sl = (vT[v] - vT[u] - (double)Op[u] * vis[u]) / Tf;
            if (sl < 0 || mu[e] > 0) g2 += sl * sl; if (sl < 0) pviol++; }
        if (ub < best - 1e-9) { best = ub; noimp = 0; } else if (++noimp >= 15) { theta *= 0.5; noimp = 0; }
        if (it % 10 == 0 || viol == 0 || it == IT - 1)
            fprintf(stderr, "it %3d UB %.6f (pts %.4f) best %.6f (pts %.4f, +%.3f%%) viol %d pviol %d steps %d theta %.4f\n", it, ub, 100 * exp(ub) / U, best, 100 * exp(best) / U, 100 * (exp(best - Fbest) - 1), viol, pviol, steps, theta);
        if (viol == 0 && pviol == 0 && !getenv("NOSTOP")) break;
        double stp = theta * max(1e-6, ub - Fbest) / max(1.0, g2);
        for (int a = 0; a < n; a++) lam[a] += stp * (vis[a] - 1);
        if (useMu) for (size_t e = 0; e < P.size(); e++) { int u = P[e].first, v = P[e].second;
            double sl = (vT[v] - vT[u] - (double)Op[u] * vis[u]) / Tf; mu[e] = max(0.0, mu[e] - stp * sl); }
    }
    printf("%s n %d w %lld Z %d best_pts %.5f lag_UB_pts %.5f gap %.3f%%\n", argv[1], n, w, Z, 100 * exp(Fbest) / U, 100 * exp(best) / U, 100 * (exp(best - Fbest) - 1));
}
