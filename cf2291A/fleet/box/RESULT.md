# fleet/box — self-narrowing windows (premise fails), profile of v5 moves, union heat-bath moves

Container: Intel Xeon @ 2.30 GHz (family 6 model 173), 4 cores, so judge-equivalent TL = 4.0 (per the brief).
All A/B tests are paired and concurrent: each pair runs A and B at the same time on two dedicated cores, two pairs at a time
(`tools/pairs.py`), summarized as mean 100·ln(B/A) ± se (`tools/abp.py`). Stand-ins: proxy v2.1 (claude/fleet-bb2 @3b00717,
`OUT=proxy21/inst SPECS=fleet/pv2/specs_v21.txt fleet/pv2/mk.sh`), tests 01 02 03 04 06 14 15 16 17 19.
Baseline: sol_merge v5 (claude/fleet-mid 96d86d8).

## 1. Hypothesis (self-narrowing windows): premise FAILS

**(a) Moves are already short; the cost per move is mostly fixed.** `prof.cpp` (built by `tools/mkprof.py` from the readable
v5; byte-identical to v5 at fixed MAXIT) uses rdtsc per move stage, which adds ~25–30 cycles per stage.
p06_s1 (N=500), TL 4.0:

| move type | share of moves | share of cycles | cycles/move | accepted/move | accepted per Mcycle |
|---|---|---|---|---|---|
| HB insertion (fast path) | 63% | 66% | 738–815 | 0.0188 | 23.8 |
| HB swap | 12% | 16% | 940–1004 | 0.0052 | 5.2 |
| skip insertion | 7% | 9% | 960–1014 | 0.0153 | 15.1 |
| Metropolis, top-8 partner lists (nbS/nbP) | 4.5% | 2.3% | 381 | 0.00076 | 2.0 |
| Metropolis, random block exchange | 5.4% | 2.3% | 317 | 0.00040 | 1.3 |
| Metropolis, swap/reverse/cycle | 8.1% | 4.0% | 372 | 0.00005 | 0.1 |

p02 / p14 / p03 accepted per Mcycle: HB insertion 23.7 / 24.6 / 39.5, HB swap 3.3 / 4.3 / 14.8, partner-list Metropolis 1.8 / 1.6 / –.

- HB insertion stages, cycles per move: prep (tournament, pickCut, precBounds) 105–237 (pickCut ≈ 90 of it on scan-gated
  files), scan 341–580, sample 66–83, tail 52–97.
- Positions scanned per HB move (both sides, SIMD): p06 104 (R 54 of a nominal 83, L 50 of 69), p02 76, p14 55, p03 24.
  The right end of the range is set by precedence (succMin) in 59–81% of moves (p03: 26%), by the block's own window in
  19–74%, and by the array end in 0%. The scan breaks early (shifted agent at its window edge) in 26–77% of scans.
- Only 3.4–6.1 candidates per move survive the −14T cut. 2.2–2.6 filtIns calls per move; 0.42–0.53 reversed-orientation
  passes per move.
- Fitting across files: scan cost ≈ 290 cycles fixed per move + 2.4 cycles per scanned position. Narrowing the range can
  only remove the 2.4-cycle part.
- Memory is not the bottleneck: rescanning the same move with hot caches gives 273–438 vs 323–538 cycles cold (−14..−19%);
  software prefetch of the rows gives nothing (same trajectory, time ±3%). Gathers cost 4–6 cycles each on this CPU.

Iterations at TL 4.0 with a ±w displacement cap from t=0 (prof.cpp `CAPW`), cap 0 → 120 / 80 / 40 / 20:
p06 11.76M → 12.75 / 14.07 / 15.27 (1.30×) / 17.61 (1.50×); p14 14.31 → 14.02 / 14.33 / 15.88 (1.11×) / 17.30 (1.21×);
p03 15.31 → 16.19 / 16.13 / 17.04 (1.11×) / 18.39 (1.20×); p02 12.90 → 14.48 / 13.54 / 13.37 (1.04×) / 16.16 (1.25×).
Literal version (instance copy with every window = ±40 around a v5 solution, `tools/winbox.py`, same forced knobs):
p06 1.31×, p02 1.27×. **±40 never reaches 2×**; even a zero-cost scan would give at most about 2.5×.

**(b) Long relocations matter, and their share grows late in the run.** Share of accepted HB relocations with |d| > w on
p06: >40: 20% at el 0, 22–24% at el 0.05–0.5, 25–32% at el 0.5–0.85; >80: 6–7% early, 10–14% at el 0.6–0.8; >120: 2% early,
5–6.5% at el 0.65–0.75 (overall >10 66%, >20 45%, >40 24%, >80 7.6%, >120 2.7%). Swaps look similar. So a ±40 box drops about
a quarter of the accepted relocations, and the speed-up it buys (≤1.3×) is worth at most +0.09% by the 0.35%-per-e-fold
rule. Single-seed scores with cap 40 were below cap 0 on all four files. The sliding box was not built.

The brief's other suggested direction, cached top-K partner lists with exact acceptance, already exists in v5 (nbS/nbP,
KN=8, Metropolis). It is 2× cheaper per proposal than an HB move but 12–15× less productive per cycle (table above).
Lazy updates cannot help much: the tail after sampling is ~8% of a move.

## 2. What the profile does point to: union moves

Because the fixed cost per move dominates and HB acceptance is only 1–2%, one heat-bath sample over the union of the
insertion positions of the blocks of length 1, 2 and 3 starting at the same position is worth about three proposals,
while sharing prep, sampling and loop overhead. The controller counts a union move as Lto proposals (`virt`), and so do
the short/long statistics. With this accounting the temperature path stays the same as v5's (checked T/base per 5% of
schedule on p03 and p06). Prototype: `tools/mkunion.py` → `sol_un.cpp` (env UNION, UL, UNREV, UNSKIP, FUSE).

- **Value per proposal is preserved.** Work-matched test with fixed MAXIT 12M: union runs on only 1/3 of short moves, so
  proposal counts match v5's. Result: −0.009 ± 0.026 (80 pairs).
- **Speed**, proposals per second at fixed MAXIT, union with reversal: p06 +14..+21%, p02 +6..+8%, p14 +10..+25%,
  p03 +4..+27%.
- **Fused SIMD kernel (one pass over all length/orientation combos): negative.** It is byte-identical to the unfused union
  on 20 files, but slower in both a generic and a specialised version: about 107 cycles per vector for 5 combos against
  about 20 per combo-vector in filtIns. The unfused calls also stop at each combo's own, shorter range.
  Code: `tools/fuse_kernels.txt`, `tools/fuse_block.txt`.

Screen (TL 4.0, s1–s4, run seeds 1,2, 80 pairs each, same binary for A and B):

| union variant | mean % | se |
|---|---|---|
| lengths {1,2,3}, with reversed orientation | +0.030 | 0.029 |
| lengths {1,2} | +0.021 | 0.023 |
| lengths {1..5} | −0.002 | 0.021 |
| **lengths {1,2,3}, no reversed orientation inside union moves** | **+0.050** | 0.025 |

Confirmation of the best variant (fresh instance seeds s5–s8, run seeds 11–14, same binary): **+0.050 ± 0.019, 160 pairs,
t 2.6, 96/160 wins** (01 +0.07, 02 +0.05, 03 −0.15, 04 +0.03, 06 +0.25, 14 +0.07, 15 +0.05, 16 −0.07, 17 +0.10, 19 +0.09).

Independent replication with the ship binaries, compact sol_box vs compact v5 (fresh instance seeds s9–s12, run seeds
41–44): **+0.011 ± 0.016, 160 pairs** (01 +0.01, 02 +0.02, 03 +0.03, 04 −0.06, 06 +0.17, 14 +0.07, 15 −0.10, 16 +0.02,
17 −0.11, 19 +0.06).

Second replication, ship binaries (fresh instance seeds s13–s16, run seeds 51–56): **+0.016 ± 0.014, 240 pairs**
(01 −0.01, 02 +0.08, 03 +0.01, 04 −0.05, 06 +0.16, 14 +0.01, 15 −0.02, 16 −0.06, 17 −0.03, 19 +0.09).

Third replication, ship binaries (fresh instance seeds s17–s20, run seeds 81–84): **+0.015 ± 0.017, 160 pairs**
(01 +0.05, 02 −0.00, 03 −0.03, 04 −0.00, 06 +0.13, 14 +0.04, 15 −0.05, 16 +0.00, 17 +0.02, 19 −0.01).
A post-hoc "no union on mid-gated files" split (suggested by the first three fresh sets) is not supported here:
mid −0.003 ± 0.029 (64 pairs), non-mid +0.027 ± 0.021 (96 pairs). No gate is added.

**Pooled fresh evidence:** the four fresh estimates (+0.050, +0.011, +0.016, +0.015) are mutually consistent (χ² ≈ 2.9 on
3 df). All 720 pairs: about **+0.021 ± 0.008**. Ship binaries only (560 pairs): **+0.014 ± 0.009**.
Per test, first three fresh sets pooled (56 pairs each): 06 +0.19, 19 +0.08, 02 +0.05, 14 +0.05, 01 +0.02, 17 −0.02,
15 −0.02, 04 −0.03, 03 −0.03, 16 −0.04. **p06 (N=500, loose, mean S low) is positive in all five runs (+0.13 .. +0.25).**

Safety check on the 15 stand-ins not used above (ship binaries, s1–s2, run seeds 61–62, 60 pairs): −0.000 ± 0.022, with
no test clearly hurt (4 pairs per test). Sparse family with more pairs (p10/p23, s1–s8, 32 pairs each):
union vs v5 +0.109 ± 0.072, v6+union vs v6 +0.045 ± 0.056.

## 3. Ship candidate and gates

`sol_box.cpp` = v5 + union moves (lengths 1..3, no reversal inside union moves), built by `tools/mkship.py` on the readable
v5 and compacted by the merge tooling's `compact.py` (`merge_tools/`). `sol_box6.cpp` is the same patch on v6 (9129828).

- Size: 61,428 bytes (v5+union) and 61,931 bytes (v6+union), both under 64,000.
- Compact equals readable at fixed MAXIT on 109 files. UNION=0 equals v5 on 109 files, and equals v6 for the v6 port on
  spot checks.
- Feature off means fast mode never engages (N<100 or Q+G ≤ 8000): outputs are byte-identical to v5 on 72 of 109 files
  (small, tight t7/t9, pinned c10). Fast mode is on for every N ≥ 100 judge-like test, i.e. 24 of 25 judge tests (not 20).
- Samples: s1 + s2 = 14.0714859355 + 0.1836316438 = 14.2551175793.
- 0 invalid on tight, pinned and small (benchp.sh, seeds 1 and 2). Also 0 invalid with forced phase 0 (BADSTART=1, readable
  build) on tight, pinned and the stand-ins, and on a 52-instance random stress set (13 generator families × N 100–400).
- MinGW g++ 13.2 `-O2 -std=gnu++20` compiles both files. CPU at default TL on N=500: user+sys 4.58–4.63 s.
- Candidate buffer enlarged to 8·MAXN: a union move can produce up to 6n candidates, more than v5's 4·MAXN array holds.

## 4. Verdict

- The self-narrowing-window premise fails: ±40 gives 1.04–1.31× iterations, not 2×, and drops 24–32% of accepted
  relocations.
- No exact change makes moves 3× cheaper. The cost is spread over fixed per-move work: prep, per-call scan setup and
  branch exits, sampling. Scan length is not the cost.
- Union moves are the one lever the profile suggests. The gain is real but small: about +0.02% on average (pooled fresh
  +0.021 ± 0.008; ship binaries alone +0.014 ± 0.009, i.e. roughly +0.15 judge points over 25 tests). p06-like instances
  (N=500, loose) gain +0.13..+0.25% in every run. No family is clearly hurt. The files have passed every gate and are
  ready if wanted (`sol_box.cpp` on v5, `sol_box6.cpp` on v6).
- Not done: a faster fused union kernel. The cost model says a good one could make union moves 15–30% cheaper, worth
  maybe +0.03% more. My two attempts were correct but slower than separate filtIns calls.
