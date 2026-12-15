# fleet/rev — fresh-eyes audit (INTERIM checkpoint, final version follows)

Status: statement re-derived, small-N exactness campaign done, small judge tests checked, clock analysed.
Block-exchange move experiment in progress.

Findings so far (details and numbers will be in the final version of this file):
1. Model: no missed degree of freedom. Score, cost (incl. constants), budget equality, open path (no first/last terms),
   output format all match the statement and local_scorer. Brute force N<=11 (5,300 instances, 16 families incl. proxy-like,
   unconstrained and adversarial): sol_g4 = exact optimum on 100%, 0 invalid.
2. Exact certification N=12..20 (new tools dpexact.cpp, validated 192/192 vs brute force): sol_g4 optimal on 382/384 at TL=1;
   failures are (a) budget == unconstrained minimum cost with tiny cost violations: relaxed budget wall keeps the walker
   just outside the feasible set (z_20_1: default 21.9..23.6 vs optimum 24.056; WALL=0 or MUR=0 always optimal);
   (b) a two-block exchange trap past narrow windows (f2_18_3, both g4 and rev fail ~50% even at 4.6 s).
3. sol_rev.cpp = g4 + exact-wall final phase for n<200 (last 10% of each run; reset to best if over budget; mu=1).
   Byte-identical to g4 in MAXIT mode on p07/p20/p24 proxies (no-op there); fixes z_20_1 (8/8 runs optimal).
4. Small judge tests: p20 proxies solved (all seeds, 1 s/4.6 s/30 s identical). p07: 40 s beats 4.6 s mean by ~0.06%;
   p24: by ~0.18%. RUNS=1/4 vs default 2 at N=127: flat (+0.001 +/- 0.018, -0.021 +/- 0.012).
   Judge history already shows test 24 is NOT identical across submissions (47.59 / 47.65 / 47.75).
5. Clock: correct. Starvation cost measured: 2.2 s CPU -0.32% +/- 0.12, 3.4 s -0.13% +/- 0.07 vs 4.6 s (~0.2 pts/run).
