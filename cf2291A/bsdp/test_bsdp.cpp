// Brute-force validation of the Balas–Simonetti DP (bsdp.h).
// Random tiny instances with windows + precedence; for every K and random sub-windows [L,R] enumerate all permutations
// of the window items that satisfy the BS(K) rule, windows and precedence, and compare the best linearised objective
// with the DP result (value and returned order).  usage: test_bsdp [cases] [seed]
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MAXN = 502, ST = 512;
static int n; static ll L0, B;
static ll Ov[MAXN], PIv[MAXN];
static int lo[MAXN], hi[MAXN];
static bitset<MAXN> anc[MAXN];
static int p[MAXN + 2];
static ll PO[MAXN + 3];
static float V[MAXN * ST], VT[MAXN * ST];
#include "bsdp.h"

static mt19937_64 rng(12345);
static ll UI(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
static double U(double a, double b) { return uniform_real_distribution<double>(a, b)(rng); }

// linearised objective of the arrangement q[L..R] (positions outside as in p), double precision
static double objective(const int *q, int L, int R, double lam) {
    double v = 0; ll T = L0 + PO[L]; double c = 0;
    int prev = p[L - 1];
    for (int x = L; x <= R; x++) { v += (double)V[prev * ST + q[x]]; c += (double)PIv[q[x]] * (double)T; T += Ov[q[x]]; prev = q[x]; }
    v += (double)V[prev * ST + p[R + 1]];
    return v - lam * c / (double)B;
}

int main(int argc, char **argv) {
    int cases = argc > 1 ? atoi(argv[1]) : 2000; if (argc > 2) rng.seed(atoll(argv[2]));
    ll bad = 0, checked = 0, improved = 0; double maxErr = 0;
    for (int cs = 0; cs < cases; cs++) {
        n = (int)UI(2, 10);
        L0 = UI(1, 200000);
        vector<int> items(n); iota(items.begin(), items.end(), 0); shuffle(items.begin(), items.end(), rng);
        for (int i = 0; i < n; i++) { Ov[i] = UI(0, 50000); PIv[i] = UI(1, 10000); anc[i].reset(); }
        Ov[n] = 0; PIv[n] = 0; lo[n] = 0; hi[n] = n + 1; anc[n].reset();
        double scale = cs % 3 == 0 ? 3000.0 : (cs % 3 == 1 ? 300.0 : 30000.0);
        for (int i = 0; i <= n; i++) for (int j = 0; j <= n; j++) {
            float v = (i == j || i == n || j == n) ? 0.f : (float)(U(0, 100) / scale - 0.002 * U(0, 1));
            V[i * ST + j] = v; VT[j * ST + i] = v;
        }
        p[0] = p[n + 1] = n; for (int x = 1; x <= n; x++) p[x] = items[x - 1];
        PO[0] = PO[1] = 0; for (int x = 1; x <= n; x++) PO[x + 1] = PO[x] + Ov[p[x]];
        { ll cost = 0, T = L0; for (int x = 1; x <= n; x++) { cost += PIv[p[x]] * T; T += Ov[p[x]]; } B = max<ll>(1, (ll)(cost * U(0.3, 2.0))); }
        // windows
        int wmode = (int)UI(0, 3);
        for (int x = 1; x <= n; x++) { int it = p[x]; int w1, w2;
            if (wmode == 0) { w1 = w2 = n; } else if (wmode == 1) { w1 = (int)UI(0, n); w2 = (int)UI(0, n); } else if (wmode == 2) { w1 = (int)UI(0, 2); w2 = (int)UI(0, 2); } else { if (UI(0, 2) == 0) w1 = w2 = 0; else { w1 = (int)UI(0, 3); w2 = (int)UI(0, 3); } }
            lo[it] = max(1, x - w1); hi[it] = min(n, x + w2); }
        // precedence (consistent with the reference), transitive closure
        { int me = (int)UI(0, 2) == 0 ? 0 : (int)UI(0, 2 * n);
          for (int e = 0; e < me; e++) { int a = (int)UI(1, n), b = (int)UI(1, n); if (a == b) continue; if (a > b) swap(a, b); anc[p[b]][p[a]] = 1; }
          for (int x = 1; x <= n; x++) for (int y = 1; y < x; y++) if (anc[p[x]][p[y]]) anc[p[x]] |= anc[p[y]]; }
        for (int rep = 0; rep < 6; rep++) {
            int L = 1, R = n;
            if (rep >= 2) { L = (int)UI(1, n); R = (int)UI(L, n); }
            int K = (int)UI(2, min(bsdp::KMAX, n + 1));
            double lam = rep % 2 ? U(0.0, 20.0) : 1.0;
            bsdp::useSimd = (int)UI(0, 1);
            static int out[MAXN + 2];
            float g = bsdp::run(K, L, R, lam, out);
            int Keff = K; if (Keff > R - L + 1) Keff = max(2, R - L + 1);
            // brute force
            vector<int> idx; for (int x = L; x <= R; x++) idx.push_back(x);
            static int q[MAXN + 2]; double best = -1e300; double refv = objective(p, L, R, lam);
            do {
                bool ok = true; int len = (int)idx.size();
                // idx[t] = reference position of the item placed at position L+t
                for (int t = 0; t < len && ok; t++) { int it = p[idx[t]]; int ps = L + t; if (ps < lo[it] || ps > hi[it]) ok = false; }
                for (int t = 0; t < len && ok; t++) for (int t2 = t + 1; t2 < len; t2++) {
                    if (idx[t2] + Keff <= idx[t]) { ok = false; break; }           // BS rule: i + K <= j => i before j
                    if (anc[p[idx[t]]][p[idx[t2]]]) { ok = false; break; }         // precedence
                }
                if (!ok) continue;
                for (int t = 0; t < len; t++) q[L + t] = p[idx[t]];
                double v = objective(q, L, R, lam); if (v > best) best = v;
            } while (next_permutation(idx.begin(), idx.end()));
            checked++;
            // validate the DP's order
            bool okOrd = true; { vector<int> cnt(n + 1, 0); for (int x = L; x <= R; x++) cnt[out[x]]++; for (int x = L; x <= R; x++) if (cnt[p[x]] != 1) okOrd = false; }
            static int rp[MAXN]; for (int x = L; x <= R; x++) rp[p[x]] = x;
            if (okOrd) for (int x = L; x <= R && okOrd; x++) { int it = out[x]; if (x < lo[it] || x > hi[it]) okOrd = false;
                for (int x2 = x + 1; x2 <= R; x2++) { if (rp[out[x2]] + Keff <= rp[it]) okOrd = false; if (anc[it][out[x2]]) okOrd = false; } }
            double dpv = okOrd ? objective(out, L, R, lam) : -1e300;
            double tol = 2e-5 * (1.0 + lam);
            double err = fabs(dpv - best); if (okOrd && err > maxErr) maxErr = err;
            if (best - refv > tol) improved++;
            if (!okOrd || err > tol || fabs((double)g - (best - refv)) > tol) {
                bad++;
                if (bad <= 20) fprintf(stderr, "MISMATCH case %d rep %d n=%d K=%d(%d) L=%d R=%d lam=%.3f simd=%d okOrd=%d brute=%.7f dp=%.7f ref=%.7f g=%.7f\n",
                                       cs, rep, n, K, Keff, L, R, lam, bsdp::useSimd, (int)okOrd, best, dpv, refv, (double)g);
            }
        }
    }
    printf("checked %lld DP runs, %lld mismatches, %lld had an improving neighbour, max |dp-brute| = %.3g\n", checked, bad, improved, maxErr);
    return bad ? 1 : 0;
}
