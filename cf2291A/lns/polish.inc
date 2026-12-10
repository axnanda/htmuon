// ====== lab: late-phase intensification procedures (included by lab.cpp before main) ======
// All procedures funnel through applyWindow(), which re-checks windows + precedence exactly, the budget exactly (long long)
// and the exact objective delta before touching the state.
static double gInvB, gInvQG;
static ll nApplyTry = 0, nApplyOk = 0, nRejValid = 0, nRejBudget = 0, nRejGain = 0;
static int npBuf[MAXN + 2];

static inline void setEdgeAll(int x) { int u1 = p[x], u2 = p[x + 1]; SR w = W[u1 * ST + u2]; eS[x] = w.s; eR[x] = w.r; eV[x] = V[u1 * ST + u2]; }

// Replace positions [i,k) by np[i..k-1] (a permutation of p[i..k-1]) if valid and exact gain > minGain.
static bool applyWindow(int i, int k, const int *np, double minGain) {
    nApplyTry++;
    for (int t = i; t < k; t++) { int v = np[t]; if (t < lo[v] || t > hi[v]) { nRejValid++; return false; } }
    for (int t = i; t < k; t++) pos[np[t]] = t;
    bool ok = true;
    for (int t = i; t < k && ok; t++) { int v = np[t]; for (int s : succ[v]) if (pos[s] <= t) { ok = false; break; } }
    if (!ok) { for (int t = i; t < k; t++) pos[p[t]] = t; nRejValid++; return false; }
    ll oldCs = 0, newCs = 0, run = PO[i];
    for (int t = i; t < k; t++) { oldCs += PIv[p[t]] * PO[t]; newCs += PIv[np[t]] * run; run += Ov[np[t]]; }
    ll dC = newCs - oldCs;
    if (curC + dC > B) { for (int t = i; t < k; t++) pos[p[t]] = t; nRejBudget++; return false; }
    double oldG = 0, oldE = 0, newG = 0, newE = 0;
    for (int t = i - 1; t < k; t++) { oldG += eS[t]; oldE += eR[t]; }
    int prev = p[i - 1];
    for (int t = i; t < k; t++) { SR w = W[prev * ST + np[t]]; newG += w.s; newE += w.r; prev = np[t]; }
    { SR w = W[prev * ST + p[k]]; newG += w.s; newE += w.r; }
    double dF = log((Qsum + curG + newG - oldG) / (Qsum + curG)) - 0.002 * (newE - oldE) - (double)dC * gInvB;
    if (!(dF > minGain)) { for (int t = i; t < k; t++) pos[p[t]] = t; nRejGain++; return false; }
    for (int t = i; t < k; t++) { int v = np[t]; p[t] = v; pos[v] = t; sl[t] = t - lo[v]; sr[t] = hi[v] - t; PO[t + 1] = PO[t] + Ov[v]; PP[t + 1] = PP[t] + PIv[v]; POd[t + 1] = (double)PO[t + 1]; PPd[t + 1] = (double)PP[t + 1]; }
    for (int t = i - 1; t < k; t++) setEdgeAll(t);
    curG += newG - oldG; curE += newE - oldE; curC += dC;
    nApplyOk++;
    return true;
}

// ---------- exact re-optimisation of w consecutive positions by subset DP (linearised gain, exact cost) ----------
static const int WMAX = 14;
static double dpv[1 << WMAX][16];
static double osumT[1 << WMAX];
static ll nDP = 0, nDPimp = 0;
static bool windowDP(int i, int w) {
    int k = i + w; int ids[16]; unsigned pm[16], slotOK[16]; double vin[16], vout[16], vv[16][16], pj[16], oj[16];
    nDP++;
    for (int t = 0; t < w; t++) ids[t] = p[i + t];
    for (int b = 0; b < w; b++) { pm[b] = 0; for (int a = 0; a < w; a++) if (a != b && reach[ids[a]][ids[b]]) pm[b] |= 1u << a; }
    int pv = p[i - 1], nx = p[k];
    for (int a = 0; a < w; a++) {
        vin[a] = V[pv * ST + ids[a]]; vout[a] = V[ids[a] * ST + nx]; pj[a] = (double)PIv[ids[a]] * gInvB; oj[a] = (double)Ov[ids[a]];
        for (int b = 0; b < w; b++) vv[a][b] = V[ids[a] * ST + ids[b]];
        unsigned m = 0; for (int s = 0; s < w; s++) if (i + s >= lo[ids[a]] && i + s <= hi[ids[a]]) m |= 1u << s; slotOK[a] = m;
    }
    int full = (1 << w) - 1;
    osumT[0] = 0;
    for (int mask = 1; mask <= full; mask++) {
        int lb = __builtin_ctz(mask); osumT[mask] = osumT[mask & (mask - 1)] + oj[lb];
        int c = __builtin_popcount(mask);
        double *row = dpv[mask];
        for (int mm = mask; mm; mm &= mm - 1) {
            int last = __builtin_ctz(mm);
            int rest = mask ^ (1 << last);
            double best = -1e18;
            if ((slotOK[last] >> (c - 1) & 1) && (pm[last] & ~rest) == 0) {
                if (rest == 0) best = vin[last];
                else {
                    const double *rr = dpv[rest];
                    for (int m2 = rest; m2; m2 &= m2 - 1) { int pr = __builtin_ctz(m2); double val = rr[pr] + vv[pr][last]; if (val > best) best = val; }
                    best -= pj[last] * osumT[rest];
                }
            }
            row[last] = best;
        }
    }
    double oldVal = vin[0] + vout[w - 1]; { double os = 0; for (int t = 0; t < w; t++) { if (t) oldVal += vv[t - 1][t]; oldVal -= pj[t] * os; os += oj[t]; } }
    double bestVal = -1e18; int bl = -1;
    for (int last = 0; last < w; last++) { double val = dpv[full][last] + vout[last]; if (val > bestVal) { bestVal = val; bl = last; } }
    if (bl < 0 || bestVal <= oldVal + 1e-10) return false;
    int mask = full, last = bl;
    for (int s = w - 1; s >= 0; s--) {
        npBuf[i + s] = ids[last]; int rest = mask ^ (1 << last); if (!rest) break;
        double bb = -1e300; int bp = -1;
        for (int m2 = rest; m2; m2 &= m2 - 1) { int pr = __builtin_ctz(m2); double val = dpv[rest][pr] + vv[pr][last]; if (val > bb) { bb = val; bp = pr; } }
        mask = rest; last = bp;
    }
    bool r = applyWindow(i, k, npBuf, 1e-12);
    if (r) nDPimp++;
    return r;
}

// ---------- assignment neighbourhood: remove an independent set of positions from a window, reinsert optimally (≤1 per gap) ----------
static const int AM = 130, AG = 260;
static double hA[AM + 1][AG + 1];
static double hu[AM + 1], hv[AG + 1], hminv[AG + 1]; static int hp[AG + 1], hway[AG + 1]; static char hused[AG + 1];
static ll nAsg = 0, nAsgCand = 0, nAsgImp = 0;
// rows 1..m, cols 1..G (m<=G), minimise. result: colOfRow[1..m]
static void hungarian(int m, int G, int *colOfRow) {
    const double INF = 1e100;
    for (int i = 0; i <= m; i++) hu[i] = 0; for (int j = 0; j <= G; j++) { hv[j] = 0; hp[j] = 0; }
    for (int i = 1; i <= m; i++) {
        hp[0] = i; int j0 = 0;
        for (int j = 0; j <= G; j++) { hminv[j] = INF; hused[j] = 0; }
        do {
            hused[j0] = 1; int i0 = hp[j0], j1 = 0; double delta = INF; const double *ar = hA[i0]; double ui = hu[i0];
            for (int j = 1; j <= G; j++) if (!hused[j]) {
                double cur = ar[j] - ui - hv[j];
                if (cur < hminv[j]) { hminv[j] = cur; hway[j] = j0; }
                if (hminv[j] < delta) { delta = hminv[j]; j1 = j; }
            }
            for (int j = 0; j <= G; j++) { if (hused[j]) { hu[hp[j]] += delta; hv[j] -= delta; } else hminv[j] -= delta; }
            j0 = j1;
        } while (hp[j0] != 0);
        do { int j1 = hway[j0]; hp[j0] = hp[j1]; j0 = j1; } while (j0);
    }
    for (int j = 1; j <= G; j++) if (hp[j]) colOfRow[hp[j]] = j;
}

static bool asgStep(int i0, int L, int qPct) {
    int k0 = i0 + L; if (k0 > n + 1) return false;
    static int remPos[AM + 2], hole[AM + 2], keptPos[AG + 2], gu[AG + 2], gv[AG + 2], colOf[AM + 2], ins[AG + 2], remBefore[AG + 2];
    static double KO[AG + 2], KP[AG + 2], gb[AG + 2];
    int m = 0, nk = 0; bool prevPicked = false;
    for (int a = i0; a < k0; a++) {
        bool pick = !prevPicked && (int)rnk(100) < qPct && m < AM;
        if (pick) { remPos[m] = a; hole[m] = nk; m++; } else keptPos[nk++] = a;
        prevPicked = pick;
    }
    if (m < 2 || nk + 1 > AG) return false;
    nAsg++;
    int G = nk + 1;
    KO[0] = KP[0] = 0;
    for (int g = 0; g < nk; g++) { int v = p[keptPos[g]]; KO[g + 1] = KO[g] + (double)Ov[v]; KP[g + 1] = KP[g] + (double)PIv[v]; }
    for (int g = 0; g <= nk; g++) { gu[g] = g == 0 ? p[i0 - 1] : p[keptPos[g - 1]]; gv[g] = g == nk ? p[k0] : p[keptPos[g]]; gb[g] = V[gu[g] * ST + gv[g]]; }
    { int r = 0; for (int g = 0; g <= nk; g++) { while (r < m && hole[r] < g) r++; remBefore[g] = r; } }
    const double BIG = 1e6;
    for (int r = 0; r < m; r++) {
        int x = p[remPos[r]]; const float *rowT = VT + x * ST, *row = V + x * ST;
        int gmin = 0, gmax = nk;
        if (!pred[x].empty() || !succ[x].empty()) for (int g = 0; g < nk; g++) { int kn = p[keptPos[g]]; if (reach[kn][x]) gmin = max(gmin, g + 1); else if (reach[x][kn]) gmax = min(gmax, g); }
        double px = (double)PIv[x] * gInvB, ox = (double)Ov[x] * gInvB; double *ar = hA[r + 1];
        int h = hole[r];
        for (int g = 0; g <= nk; g++) {
            int posx = i0 + g + remBefore[g] - (h < g ? 1 : 0);
            if (g < gmin || g > gmax || posx < lo[x] || posx > hi[x]) { ar[g + 1] = BIG; continue; }
            double val = (double)rowT[gu[g]] + row[gv[g]] - gb[g] - (px * KO[g] - ox * KP[g]);
            ar[g + 1] = -val;
        }
    }
    hungarian(m, G, colOf);
    double gain = 0; bool moved = false;
    for (int r = 0; r < m; r++) { int c = colOf[r + 1] - 1; if (c != hole[r]) { moved = true; gain += hA[r + 1][hole[r] + 1] - hA[r + 1][c + 1]; } }
    if (!moved || gain < 1e-10) return false;
    nAsgCand++;
    for (int g = 0; g <= nk; g++) ins[g] = -1;
    for (int r = 0; r < m; r++) ins[colOf[r + 1] - 1] = p[remPos[r]];
    int t = i0;
    for (int g = 0; g <= nk; g++) { if (ins[g] >= 0) npBuf[t++] = ins[g]; if (g < nk) npBuf[t++] = p[keptPos[g]]; }
    bool r = applyWindow(i0, k0, npBuf, 1e-12);
    if (r) nAsgImp++;
    return r;
}

static double exactF() { return log(Qsum + curG) - (double)curC / (double)B - 0.002 * curE; }

// mode: 1 = window DP sweeps (w = P1), 2 = assignment LNS (L = P2, q = P3), 3 = alternate
static void runPolish(double tStart, double tEnd, int mode, int w, int L, int q, bool verbose) {
    double f0 = exactF(); double lastLog = tStart; ll steps = 0;
    if (verbose) fprintf(stderr, "polish start F=%.7f\n", f0);
    int stride = max(1, w / 2); bool dpDone = false;
    while (true) {
        double t = now(); if (t >= tEnd) break;
        if (verbose && t - lastLog > 0.05) { lastLog = t; fprintf(stderr, "  t=%.3f dF=%.3e dp=%lld/%lld asg=%lld/%lld/%lld\n", t - tStart, exactF() - f0, nDPimp, nDP, nAsgImp, nAsgCand, nAsg); }
        if (mode == 1 || (mode == 3 && !dpDone)) {
            if (w > n) w = n;
            int off = 1 + rnk(stride); bool any = false;
            for (int i = off; i + w <= n + 1; i += stride) { if (windowDP(i, w)) any = true; if ((steps++ & 15) == 0 && now() >= tEnd) break; }
            if (windowDP(1, w)) any = true; if (windowDP(n + 1 - w, w)) any = true;
            if (!any) { static int quiet = 0; if (++quiet >= 3) { dpDone = true; quiet = 0; if (mode == 1) break; } }
        } else {
            int LL = min(L, n); int i0 = 1 + rnk(n - LL + 1);
            for (int rep = 0; rep < 8; rep++) asgStep(i0, LL, q);
            steps++;
        }
    }
    if (verbose) fprintf(stderr, "polish end t=%.3f dF=%.3e dp=%lld/%lld asg=%lld/%lld/%lld apply=%lld/%lld rejValid=%lld rejBudget=%lld rejGain=%lld\n", now() - tStart, exactF() - f0, nDPimp, nDP, nAsgImp, nAsgCand, nAsg, nApplyOk, nApplyTry, nRejValid, nRejBudget, nRejGain);
}
