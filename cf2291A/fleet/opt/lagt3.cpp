// lagt3: time-indexed Lagrangian walk bound with 2-cycle elimination (UPPER bound on points over all feasible orders).
// F = ln(Q+G) - C/B - 0.002E <= ln(Q+G0) - G0/(Q+G0) + sum_edges [S/(Q+G0) - 0.002R] - C/B   (tangent of ln at any G0 > -Q)
// C = sum_j pin_j*(L0 + sum_{i before j} O_i) + sum_i pout_i*O_i.  Time unit w: O'_i = floor(O_i/w), r_i = O_i - w*O'_i;
// for a permutation C >= sum_j pin_j*(L0 + w*T'_j) + const + Cr_min (Cr_min = Smith minimum of sum_{i before j} r_i*pin_j).
// Relaxation: walks over (agent, start time T') from T'=0 to T'_final = sum O'; agents may repeat or be skipped (each visit
// pays -lambda_a, + sum lambda), but no a->b->a (2-cycle elimination, exact via best / second-best-with-other-predecessor).
// Precedence u<v (given pairs + pairs induced by windows hi_u < lo_v, with lag = O'_u + forced in-between time): Lagrangian
// multipliers per (pair, time block) on F_v(t) <= F_u(t - lag). Position windows: time windows (closure + smallest O'),
// position-incompatible arcs removed, first agent needs lo<=1, last needs hi>=n. Agents with O'=0 live inside a time slice in
// chains of length <= #zero agents (no 2-cycle check inside chains: still a relaxation).
// usage: lagt3 INSTANCE ORDER K ITERS     env: NBLK (32) PAT (100) TH0 (0.5) NOIND NOMU NOR NO2C SHOWWALK
#include <bits/stdc++.h>
using namespace std; typedef long long ll; typedef long double ld;
static inline int envi(const char* k, int d) { return getenv(k) ? atoi(getenv(k)) : d; }
static inline double envd(const char* k, double d) { return getenv(k) ? atof(getenv(k)) : d; }
int main(int argc, char** argv) {
    if (argc < 5) { fprintf(stderr, "usage: lagt3 INSTANCE ORDER K ITERS\n"); return 1; }
    int n; ll L0, B; ifstream in(argv[1]); in >> n >> L0 >> B; vector<double> Qv(n); vector<ll> O(n), pin(n), pout(n); double Q = 0;
    for (int i = 0; i < n; i++) { in >> Qv[i] >> O[i] >> pin[i] >> pout[i]; Q += Qv[i]; }
    vector<float> S((size_t)n * n), R((size_t)n * n); for (auto& x : S) in >> x; for (auto& x : R) in >> x;
    int m; in >> m; vector<pair<int, int>> P; vector<vector<int>> suc(n); vector<int> indeg(n, 0);
    for (int e = 0; e < m; e++) { int u, v; in >> u >> v; suc[u - 1].push_back(v - 1); indeg[v - 1]++; P.push_back({u - 1, v - 1}); }
    vector<int> lo(n), hi(n); for (int i = 0; i < n; i++) in >> lo[i] >> hi[i];
    int nInd = 0; if (!getenv("NOIND")) { set<pair<int, int>> have(P.begin(), P.end());
        for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) if (a != b && hi[a] < lo[b] && !have.count({a, b})) { suc[a].push_back(b); indeg[b]++; P.push_back({a, b}); nInd++; } }
    vector<int> ord; { ifstream fo(argv[2]); int x; while (fo >> x) ord.push_back(x - 1); }
    ll K = atoll(argv[3]); int IT = atoi(argv[4]); bool useR = !getenv("NOR"), useMu = !getenv("NOMU"), no2c = getenv("NO2C");
    double G = 0, E = 0; ld C = 0; { ll ctx = L0; for (int k = 0; k < n; k++) { int a = ord[k]; C += (ld)pin[a] * ctx + (ld)pout[a] * O[a]; ctx += O[a];
        if (k) { G += S[(size_t)ord[k - 1] * n + a]; E += R[(size_t)ord[k - 1] * n + a]; } } }
    double Fbest = log(Q + G) - (double)(C / B) - 0.002 * E, U = Q + 100.0 * (n - 1);
    double G0 = G * envd("G0F", 1.0);
    // precedence closure
    vector<int> topo; { vector<int> d = indeg; for (int i = 0; i < n; i++) if (!d[i]) topo.push_back(i);
        for (size_t h = 0; h < topo.size(); h++) for (int v : suc[topo[h]]) if (--d[v] == 0) topo.push_back(v); }
    if ((int)topo.size() != n) { fprintf(stderr, "cycle in precedence\n"); return 1; }
    vector<vector<char>> rc(n, vector<char>(n, 0));
    for (int t = n - 1; t >= 0; t--) { int u = topo[t]; for (int v : suc[u]) { rc[u][v] = 1; for (int x = 0; x < n; x++) if (rc[v][x]) rc[u][x] = 1; } }
    ll sumO = 0; for (int i = 0; i < n; i++) sumO += O[i];
    ll w = max<ll>(1, sumO / K); vector<int> Op(n); vector<ll> r(n); ll Tf = 0; int Z = 0;
    for (int i = 0; i < n; i++) { Op[i] = (int)(O[i] / w); r[i] = O[i] - w * Op[i]; Tf += Op[i]; if (!Op[i]) Z++; }
    vector<int> so(Op); sort(so.begin(), so.end());
    vector<ll> lagP(P.size());
    for (size_t e = 0; e < P.size(); e++) { int u = P[e].first, v = P[e].second; ll bt = 0; for (int c = 0; c < n; c++) if (rc[u][c] && rc[c][v]) bt += Op[c];
        int gap = lo[v] - hi[u] - 1; ll g2 = 0; for (int k = 0; k < gap && k < n; k++) g2 += so[k];
        lagP[e] = Op[u] + max(bt, g2); }
    ld Crmin = 0; { vector<int> id(n); iota(id.begin(), id.end(), 0);
        sort(id.begin(), id.end(), [&](int a, int b) { return (__int128)r[a] * pin[b] < (__int128)r[b] * pin[a]; });
        ld acc = 0; for (int a : id) { Crmin += (ld)pin[a] * acc; acc += r[a]; } }
    vector<ll> tlo(n), thi(n);
    for (int a = 0; a < n; a++) { ll anc = 0, des = 0; int na = 0, nd = 0; vector<int> oth;
        for (int x = 0; x < n; x++) { if (rc[x][a]) { anc += Op[x]; na++; } else if (rc[a][x]) { des += Op[x]; nd++; } else if (x != a) oth.push_back(Op[x]); }
        sort(oth.begin(), oth.end());
        ll t1 = anc; for (int k = 0; k < lo[a] - 1 - na && k < (int)oth.size(); k++) t1 += oth[k];
        ll t2 = des; for (int k = 0; k < n - hi[a] - nd && k < (int)oth.size(); k++) t2 += oth[k];
        tlo[a] = t1; thi[a] = Tf - Op[a] - t2; }
    double iQG = 1.0 / (Q + G0), cst = log(Q + G0) - G0 * iQG; ld constC = 0; for (int i = 0; i < n; i++) constC += (ld)pout[i] * O[i];
    const float NEG = -1e30f, HNEG = -1e29f;
    vector<float> wt((size_t)n * n);
    for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) {
        float v = (float)(S[(size_t)a * n + b] * iQG - (useR ? 0.002 * R[(size_t)a * n + b] : 0.0));
        if (a == b || rc[b][a]) v = NEG; else if (rc[a][b]) { for (int c = 0; c < n; c++) if (rc[a][c] && rc[c][b]) { v = NEG; break; } }
        if (max(lo[a], lo[b] - 1) > min(hi[a], hi[b] - 1)) v = NEG;
        wt[(size_t)a * n + b] = v; }
    vector<int> pos, zer; for (int i = 0; i < n; i++) (Op[i] ? pos : zer).push_back(i);
    int NBLK = envi("NBLK", 32); ll bw = max<ll>(1, (Tf + NBLK) / NBLK); NBLK = (int)((Tf + bw) / bw);
    fprintf(stderr, "best: points %.6f G %.1f E %.2f C/B %.5f | n %d pairs %zu (induced %d) w %lld Tf %lld Z %d Crmin/B %.6f NBLK %d 2c %d\n",
            100 * exp(Fbest) / U, G, E, (double)(C / B), n, P.size(), nInd, w, Tf, Z, (double)(Crmin / B), NBLK, !no2c);
    size_t TS = (size_t)(Tf + 1);
    vector<float> v1(TS * n, NEG), v2(TS * n, NEG); vector<int16_t> p1(TS * n, -2);
    vector<float> nodeT((size_t)n * TS);
    vector<double> lam(n, 0.0), mub(P.size() * NBLK, 0.0), Me(Tf + 2);
    vector<float> b1(n), b2(n); vector<int16_t> bp(n);
    vector<float> g1(n), g2v(n); vector<int16_t> gp(n);           // gathered predecessor values for the current slice
    vector<vector<float>> zc(Z + 1, vector<float>(n, NEG)); vector<float> zf(n, NEG);
    double best = 1e30, theta = envd("TH0", 0.5); int noimp = 0, PAT = envi("PAT", 100);
    vector<int> vis(n), walk; vector<vector<ll>> vts(n); vector<double> dl, dm; double DEFL = envd("DEFL", 0.0);
    auto gather = [&](ll t) {   // predecessor candidates for agents starting at t: positive a ending at t
        for (int a = 0; a < n; a++) { if (Op[a] && t >= Op[a]) { size_t ix = (size_t)(t - Op[a]) * n + a; g1[a] = v1[ix]; g2v[a] = v2[ix]; gp[a] = p1[ix]; } else { g1[a] = NEG; g2v[a] = NEG; gp[a] = -2; } } };
    auto zslice = [&](ll t) {   // zero-length chains at slice t, fed by positives ending at t (g1/g2v/gp gathered) and start
        for (int c = 0; c <= Z; c++) fill(zc[c].begin(), zc[c].end(), NEG);
        if (!Z) return;
        const float* nT;
        for (int z : zer) { if (t < tlo[z] || t > thi[z]) continue; float bv = (t == 0 && lo[z] <= 1) ? 0.f : NEG;
            for (int a : pos) { float pv = (gp[a] == z && !no2c) ? g2v[a] : g1[a]; if (pv > HNEG) bv = max(bv, pv + wt[(size_t)a * n + z]); }
            nT = &nodeT[(size_t)z * TS]; if (bv > HNEG) zc[1][z] = bv - nT[t]; }
        for (int c = 2; c <= Z; c++) for (int z : zer) { if (t < tlo[z] || t > thi[z]) continue; float bv = NEG;
            for (int y : zer) if (zc[c - 1][y] > HNEG) bv = max(bv, zc[c - 1][y] + wt[(size_t)y * n + z]);
            nT = &nodeT[(size_t)z * TS]; if (bv > HNEG) zc[c][z] = bv - nT[t]; }
        for (int z : zer) { float bz = NEG; for (int c = 1; c <= Z; c++) bz = max(bz, zc[c][z]); zf[z] = bz; }
    };
    for (int it = 0; it < IT; it++) {
        // node costs
        for (int a = 0; a < n; a++) { double c0 = (double)pin[a] * L0 / B + lam[a], c1 = (double)pin[a] * w / B; float* nt = &nodeT[(size_t)a * TS];
            for (ll t = 0; t <= Tf; t++) nt[t] = (float)(c0 + c1 * t); }
        if (useMu) for (size_t e = 0; e < P.size(); e++) { int u = P[e].first, v = P[e].second; bool any = false;
            for (int b = 0; b < NBLK; b++) if (mub[e * NBLK + b] != 0) { any = true; break; } if (!any) continue;
            Me[Tf + 1] = 0; for (ll t = Tf; t >= 0; t--) Me[t] = Me[t + 1] + mub[e * NBLK + t / bw] / bw;
            float* nu = &nodeT[(size_t)u * TS]; float* nv = &nodeT[(size_t)v * TS];
            for (ll t = 0; t <= Tf; t++) { nv[t] += (float)Me[t]; ll tu = t + lagP[e]; nu[t] -= (float)(tu <= Tf ? Me[tu] : 0.0); } }
        // forward DP
        for (ll t = 0; t <= Tf; t++) {
            gather(t); zslice(t);
            if (t == Tf) break;
            fill(b1.begin(), b1.end(), NEG); fill(b2.begin(), b2.end(), NEG); fill(bp.begin(), bp.end(), (int16_t)-2);
            auto relax = [&](int a, float pv1, float pv2, int pa) {
                float* wr = &wt[(size_t)a * n]; float sv = 0; bool fix = (!no2c && pa >= 0);
                if (fix) { sv = wr[pa]; wr[pa] = NEG; }
                int16_t aa = (int16_t)a;
                for (int b = 0; b < n; b++) { float c = pv1 + wr[b]; bool gt = c > b1[b]; float nb2 = gt ? b1[b] : max(b2[b], c);
                    b1[b] = gt ? c : b1[b]; bp[b] = gt ? aa : bp[b]; b2[b] = nb2; }
                if (fix) { wr[pa] = sv; if (pv2 > HNEG) { float c = pv2 + sv; int b = pa; if (c > b1[b]) { b2[b] = b1[b]; b1[b] = c; bp[b] = aa; } else if (c > b2[b]) b2[b] = c; } }
            };
            for (int a : pos) if (g1[a] > HNEG) relax(a, g1[a], g2v[a], gp[a]);
            if (Z) for (int z : zer) if (zf[z] > HNEG) relax(z, zf[z], NEG, -2);
            for (int b : pos) { if (t < tlo[b] || t > thi[b]) continue;
                float c1v = b1[b], c2v = b2[b]; int16_t pb = bp[b];
                if (t == 0 && lo[b] <= 1) { float c = 0.f; if (c > c1v) { c2v = c1v; c1v = c; pb = -1; } else if (c > c2v) c2v = c; }
                if (c1v < HNEG) continue; float nc = nodeT[(size_t)b * TS + t]; size_t ix = (size_t)t * n + b;
                v1[ix] = c1v - nc; v2[ix] = c2v > HNEG ? c2v - nc : NEG; p1[ix] = pb; }
            // clear states of this slice for agents not set (stale from previous iteration)
            for (int b : pos) { size_t ix = (size_t)t * n + b; if (t < tlo[b] || t > thi[b] || b1[b] < HNEG) { if (!(t == 0 && lo[b] <= 1 && t >= tlo[b] && t <= thi[b])) { v1[ix] = NEG; v2[ix] = NEG; p1[ix] = -2; } } }
        }
        // final state
        float fv = NEG; int fa = -1, fc = 0;
        for (int a : pos) if (Tf >= Op[a] && hi[a] >= n) { float v = v1[(size_t)(Tf - Op[a]) * n + a]; if (v > fv) { fv = v; fa = a; fc = 0; } }
        for (int c = 1; c <= Z; c++) for (int z : zer) if (hi[z] >= n && zc[c][z] > fv) { fv = zc[c][z]; fa = z; fc = c; }
        double ls = 0; for (double x : lam) ls += x;
        double ub = cst + (double)fv + ls - (double)((constC + Crmin) / B);
        // backtrack: state (a, t, mode) for positives (mode 1 = best, 2 = second best), (z, t, c) for zero chains
        fill(vis.begin(), vis.end(), 0); for (auto& x : vts) x.clear(); walk.clear(); int steps = 0;
        { ll t = fc ? Tf : Tf - Op[fa]; int a = fa, c = fc, mode = 1; int succ = -1;
          auto near = [](float x, float y) { return fabsf(x - y) <= 2e-5f * (1.f + fabsf(y)); };
          while (a >= 0 && steps < 4 * n) { vis[a]++; vts[a].push_back(t); walk.push_back(a); steps++;
            if (c >= 1) {   // zero agent at slice t, chain level c: value zc[c][a]; predecessor zero at c-1, or positive ending at t (c==1), or start
                gather(t); zslice(t); float need = zc[c][a] + nodeT[(size_t)a * TS + t]; int pb = -1, pc = 0, pm = 1;
                if (c >= 2) { for (int y : zer) if (zc[c - 1][y] > HNEG && near(zc[c - 1][y] + wt[(size_t)y * n + a], need)) { pb = y; pc = c - 1; break; } }
                else { if (t == 0 && lo[a] <= 1 && near(0.f, need)) break;
                    for (int x : pos) { if (g1[x] > HNEG && gp[x] != a && near(g1[x] + wt[(size_t)x * n + a], need)) { pb = x; pm = 1; break; }
                        if (g2v[x] > HNEG && gp[x] == a && near(g2v[x] + wt[(size_t)x * n + a], need)) { pb = x; pm = 2; break; } } }
                if (pb < 0) break; succ = a; a = pb; c = pc; mode = pm; if (!pc) t -= Op[pb]; continue; }
            // positive a at t with mode
            size_t ix = (size_t)t * n + a; float cur = mode == 1 ? v1[ix] : v2[ix]; float need = cur + nodeT[(size_t)a * TS + t];
            if (t == 0 && lo[a] <= 1 && near(0.f, need) && (mode == 1 ? p1[ix] == -1 : true)) break;
            gather(t); int pb = -1, pm = 1, pc = 0; int excl = mode == 2 ? p1[ix] : -3;
            for (int x : pos) { if (x == excl) continue;
                if (g1[x] > HNEG && (gp[x] != a || no2c) && near(g1[x] + wt[(size_t)x * n + a], need)) { pb = x; pm = 1; break; }
                if (!no2c && g2v[x] > HNEG && gp[x] == a && near(g2v[x] + wt[(size_t)x * n + a], need)) { pb = x; pm = 2; break; } }
            if (pb < 0 && Z) { zslice(t); for (int z : zer) { if (z == excl) continue; for (int cc = 1; cc <= Z; cc++) if (zc[cc][z] > HNEG && near(zc[cc][z] + wt[(size_t)z * n + a], need)) { pb = z; pc = cc; break; } if (pb >= 0) break; } }
            if (pb < 0) break;
            succ = a; (void)succ; if (pc) { a = pb; c = pc; } else { t -= Op[pb]; a = pb; c = 0; mode = pm; } } }
        int viol = 0, pviol = 0; double gn2 = 0; for (int a = 0; a < n; a++) { viol += abs(vis[a] - 1); gn2 += (double)(vis[a] - 1) * (vis[a] - 1); }
        vector<double> gb(useMu ? P.size() * NBLK : 0, 0.0);
        if (useMu) for (size_t e = 0; e < P.size(); e++) { int u = P[e].first, v = P[e].second;
            auto addI = [&](ll from, double sg) { if (from > Tf) return; for (int b = (int)(from / bw); b < NBLK; b++) { ll b0 = (ll)b * bw, b1e = min(Tf, b0 + bw - 1);
                ll cnt = b1e - max(b0, from) + 1; if (cnt > 0) gb[e * NBLK + b] += sg * (double)cnt / bw; } };
            for (ll tu : vts[u]) addI(tu + lagP[e], 1.0); for (ll tv : vts[v]) addI(tv, -1.0);
            bool bad = false; for (int b = 0; b < NBLK; b++) { double g = gb[e * NBLK + b]; if (g < -1e-12) bad = true; if (g < 0 || mub[e * NBLK + b] > 0) gn2 += g * g; }
            if (bad) pviol++; }
        if (ub < best - 1e-9) { best = ub; noimp = 0; } else if (++noimp >= PAT) { theta *= 0.5; noimp = 0; }
        if (it % 25 == 0 || (viol == 0 && pviol == 0) || it == IT - 1)
            fprintf(stderr, "it %4d UB %.6f (pts %.4f) best %.6f (pts %.4f, +%.3f%%) viol %d pviol %d steps %d theta %.5f\n", it, ub, 100 * exp(ub) / U, best, 100 * exp(best) / U, 100 * (exp(best - Fbest) - 1), viol, pviol, steps, theta);
        if (viol == 0 && pviol == 0 && !getenv("NOSTOP")) break;
        if (theta < 1e-6) break;
        // deflected subgradient (Camerini-Fratta-Maffioli): d = g + beta*d_prev (beta = DEFL, 0 = plain Polyak)
        if (dl.empty()) { dl.assign(n, 0.0); dm.assign(gb.size(), 0.0); }
        double dn2 = 0; for (int a = 0; a < n; a++) { dl[a] = (vis[a] - 1) + DEFL * dl[a]; dn2 += dl[a] * dl[a]; }
        if (useMu) for (size_t i = 0; i < gb.size(); i++) { double d = -gb[i] + DEFL * dm[i]; if (mub[i] <= 0 && d < 0) d = 0; dm[i] = d; dn2 += d * d; }
        double stp = theta * max(1e-7, ub - Fbest) / max(1e-9, DEFL > 0 ? dn2 : gn2);
        if (DEFL > 0) { for (int a = 0; a < n; a++) lam[a] += stp * dl[a]; if (useMu) for (size_t i = 0; i < mub.size(); i++) mub[i] = max(0.0, mub[i] + stp * dm[i]); }
        else { for (int a = 0; a < n; a++) lam[a] += stp * (vis[a] - 1); if (useMu) for (size_t i = 0; i < mub.size(); i++) mub[i] = max(0.0, mub[i] - stp * gb[i]); }
    }
    if (getenv("SHOWWALK")) { fprintf(stderr, "walk:"); for (int k = (int)walk.size() - 1; k >= 0; k--) fprintf(stderr, " %d", walk[k] + 1); fprintf(stderr, "\n"); }
    printf("%s n %d w %lld Z %d best_pts %.5f lag_UB_pts %.5f gap %.3f%%\n", argv[1], n, w, Z, 100 * exp(Fbest) / U, 100 * exp(best) / U, 100 * (exp(best - Fbest) - 1));
}
