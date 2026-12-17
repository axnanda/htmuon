# integ: round-2 final file

Deliverable: `/tmp/claude-0/s/018152782287/scratchpad/round2/integ/sol_final_r2.cpp` (= `final.cpp`), 63,392 B, md5 d863ec50061714474723234c7d338f05,
sha1 prefix ae104cf5. wallSlack 3.75, TL 4.75, env knobs SEED / TL / MAXIT only. Base: `/home/user/htmuon/cf2291A/sol_final_ld.cpp` (61,950 B).
Rebuild chain: `s1.cpp` (item A, copy of screen_judge2/cand.cpp) -> `mk2.py` -> `s2.cpp` (A+B) -> `mk3.py` -> `s3.cpp` (A+B+C) -> `mk4.py` -> `s4.cpp`
(A+B+C+D) -> `golf.py` -> `final.cpp`.

## Changes versus sol_final_ld.cpp (line numbers in the new file; `diff sol_final_ld.cpp final.cpp` shows nothing else)

| lines | item | what |
|---|---|---|
| 574, 711 | A | `symC` = corr(S_ij, S_ji) over i<j; `gpSym = symC<=0.3`; the gap60 block (l.711) runs only if `gpSym`. Unchanged from screen_judge2/cand.cpp. |
| 570-572 | B | self-calibrating base rescale, inside the block that computes `base`. Over all ordered pairs i!=j it takes x = S/den, y = 0.002 R, v = x-y and the solver's own spread estimator e = max(mean abs deviation, 0.75 sd) of each. If `!looseF` and corr(S,R) > 0.5 (written `q0+q1-q2 > sqrt(q0*q1)`): `base *= e(v)/hypot(e(x),e(y))`. No RNG draw is added. |
| 509-525 | C | record harvest. `hI(A,F,Y)`: improve order A by alternating cycles against order Y (Gray-code enumeration of all subsets when <= 8 cycles, single cycles otherwise; every candidate goes through `evaluateOrder` + `cost<=B`; at most 4 rounds per call). `hH(x)`: merge the solver record into the record copy `hR` in both directions, then (x=1) harvest from the thermal state `p`. |
| 700 | C | trigger: n>=200, el>=0.3, once per 1/2000 of el, and only while `hE*200<iters` (hE = number of evaluateOrder calls; a deterministic cap of the harvest share, not binding on any stand-in). |
| 1277 | C | final merge + output choice: `hH(0)`, then `hR` replaces `bestP` only if `hF>bestF` and `evaluateOrder(hR)` passes again with cost<=B. The unused `double verified;ll actual;` line was removed. |
| 111-112, 131-132, 251-252, 670 | D | Metropolised-Gibbs kernel for n>=200 (`MGk`), second draw through the `rA()` mixer, acceptance targets `adA0, adA1` x1.24. Same code as screen_glass1/cand.cpp without its env knobs and stats. |
| 56-57, 603, 697, 713, 728, 747, 850.. (9x `CB`), 247, 253 | golf | two macros for text that was repeated 9x (`CB`, record update) and 5x (`PF`, prefix-sum sync), and `0x1p-53` for `(1.0/9007199254740992.0)`. Token-identical: `g++ -S` output is byte-identical before/after, with g++ 13.3 and x86_64-w64-mingw32-g++ 13. |

Deviations from the round-2 prototypes, all in C: (1) rounds per `hI` call 200 -> 4 (bounds the worst case; 29 of 3381 applied improvements hit the cap,
outputs unchanged on 68/68); (2) the single-cycle mode stores the cycle index instead of a `1u<<j` mask (the prototype shifted by >= 32 when more than
32 cycles exist; never happened on the stand-ins, max 30 cycles); (3) `t<=n` bound in the cycle walk; (4) eval-share cap `hE*200<iters`;
(5) the record copy is re-validated before it replaces the output.

## Measurements (4.75 s, referee protocol: 4 arms at once, one per core, CPU clock; gain = 100 ln(cand/base), paired)

- B, four p13 stand-ins x 5 seeds (20 jobs), base = A: fixed x0.2 +0.145 +- 0.018; shipped form (quadrature) +0.151 +- 0.023; sum form
  `e(v)/(e(x)+e(y))` +0.168 +- 0.017. Shipped - fixed x0.2 = +0.007 +- 0.016. Multiplier on the stand-ins 0.158-0.163 (sum form 0.112-0.115).
- B, weaker correlation (p13_s1/s2 with R redrawn by Gaussian copula, `mkrho.py`; 2 instances x 5 seeds each):
  corr 0.53: shipped -0.021 +- 0.048 (mult 0.62), fixed x0.2 -0.444 +- 0.061, sum form -0.087 +- 0.048;
  corr 0.79: shipped +0.161 +- 0.058 (mult 0.41); corr 0.89: shipped +0.122 +- 0.036 (mult 0.29).
  The sum form was dropped because of the corr 0.53 result.
- B identity, 213 files, SEED=37 MAXIT=300000, A+B vs A: 198 identical. Differ: p13_s1..s4 and the old local family-5 instances
  (inst/f5_n120 f5_n300 f5_n500 g5_n60 g5_n200 g5_n400 g5_n500, insts/s5_n45 s5_n60 s5_n90 s5_n140; S block-structured, corr 0.75-0.89, mult 0.53-0.93).
  On those 11: +0.020 +- 0.011 (33 jobs, 2+2 arms). The gate also fires on four tiny family-5 files (inst/f5_n30, insts/s5_n10 s5_n20 s5_n30,
  corr 0.90, mult 0.96-0.98) whose output did not change. Every other file has corr(S,R) below 0.2.
- C, fixed MAXIT (MAXIT = iterations of a 4.75 s run), 68 stand-ins, seed 1001: internal solver score equal to A+B on 68/68; output
  better on 56, equal on 12, worse on 0; exact passive gain +0.0328 +- 0.0041 %. Unchanged-semantics golf (rounds 200, no cap) reproduces
  screen_glass2/cand2 output byte for byte on the 60 non-06/13 instances. With D on: +0.0264 +- 0.0031 % (62 better, 6 equal, 0 worse).
  213 files at MAXIT=1e6, A+B+C vs A+B: n<200 90/90 byte-identical; n>=200: 100 better, 23 equal, 0 worse, 0 invalid.
  Harvest CPU: mean 0.12 s per run (2.5 %), max 0.45 s (p12_s4); longest single harvest 2.1 ms; final merge <= 0.04 ms.
- D, one default run, A+B+C+D vs A+B+C (68 jobs): +0.069 +- 0.029, both copies +0.058 +- 0.020, floors +0.010 +- 0.021 / -0.011 +- 0.024.
- Shipping build against the sol_final_ld harness (screen_glass2/ref_ld), logs `final_quick.log final_small.log final_default.log`:
  quick  `TOTAL 17 34.701 34.747 +0.140 ± 0.054 +0.128 ± 0.037 -0.009 ± 0.046 -0.033 ± 0.041`, 0 invalid;
  small  `TOTAL 60 29.631 29.634 +0.008 ± 0.009 +0.010 ± 0.005 -0.006 ± 0.006 -0.002 ± 0.010`, 0 invalid;
  default `TOTAL 68 34.663 34.687 +0.078 ± 0.025 +0.071 ± 0.019 +0.016 ± 0.027 +0.003 ± 0.021`, 0 invalid, 42/68 wins.
  Max CPU, default run: cand user 4.751 / user+sys 4.767 s, baseline 4.741 / 4.755 s.
- Validity: 912 short runs (152 instances x 3 seeds x TL 0.25 and 0.6), 213 fixed-MAXIT runs, both statement samples: 0 invalid.

## Not done / open
- The mingw build compiles (static exe) but was not executed (no wine here).
- The final merge runs after the solver's clock stops: measured <= 0.04 ms, bound about 2 calls x 4 rounds x 254 evaluations (about 10 ms at n=500, m=5000).
  A periodic harvest that starts just before the deadline can add its own duration (2.1 ms measured, bound about 3 calls x 4 x 254 evaluations).
- B was measured on A+B only; with D on, family 13 in the final default run is +0.182 +- 0.090 (4 jobs).
