# spp — throughput round, half P (everything in a step outside the scan kernels)

Base: `sol_final_r3_readable.cpp` (md5 e17d80e084e08c0c961f0aa26f6435a1); this build: `sol_spp_readable.cpp` md5 082a08ff3ae80cd1f4f0209b101ee500 (81,356 B), `sol_spp.cpp` md5 a49814f700506246f7058404498c9fc9 (48,149 B). Deliverable: `mk.sh` applies the step
patches in `steps/` to the base and writes `sol_spp_readable.cpp`; `MIN=1 ./mk.sh` also minifies to `sol_spp.cpp`.
Every delivered step is tier 1: byte-identical output for `MAXIT=300000 SEED=37` and `MAXIT=3000000 SEED=5` on all
68 stand-ins, 16 mid/small pv3 stand-ins (families 01 07 08 11 16 19 20 24, N 63–319), 18 small/tight/pinned inputs
from `fleet/ref/small/gen.cpp`, and both samples: **208/208 identical** (`tools/ident.py`).

## r5 — combined file (merge for the coordinator)

`sol_r5_readable.cpp` (89,683 B, md5 16ba6549e1fd82ff3a430e15b6edc242) and minified **`sol_r5.cpp` (50,514 B, md5
3f665952a540b15f15c1cfe53487fa37**, minify VERIFY PASSED: g++ and MinGW executables byte-identical to the readable
file's) = `cf2291A/sol_final_r4_readable.cpp` (claude/ecstatic-knuth-o41fzi, md5 212312c9) + lg1's line
`if((looseF||c3F)&&gp60&&gpSym)` (claude/fleet-lg1 @c1a422e) + spk steps `ins,lay,dns` (claude/fleet-spk @5c19b30,
`mkspk.py` default) + spp steps S1 S3 S4 S5 S7 S8 S9 S10 S11 S12. Rebuild: `./mk_r5.sh` (`MIN=1` to minify); it also
writes the identity reference `ref_r4lg1_readable.cpp` (r4 + lg1 line, md5 71204cd267c30b1075c8790db00258fe).
No overlaps needed resolving: all spp anchors are outside spk's kernels and layout, and every step applied unchanged
(spk's `lay` owns p, sl, sr, pl, eV, POf/PPf/POd/PPd; spp code only uses those names).

- **Identity:** 208/208 byte-identical to the reference r4 + lg1 line at `MAXIT=300000 SEED=37` and `MAXIT=3000000
  SEED=5` (68 stand-ins, 16 mid/small pv3, 18 small/tight/pinned, both samples). r4 itself differs from the reference
  only on p03_s1..s4 (8 of 208 runs), as lg1 states.
- **MinGW**, exact Codeforces command line: 0 errors (44 warnings; r4: 38). **wine**: the MinGW `sol_r5.cpp` equals the
  Linux reference output on 16/16 runs (p02 p03 p05 p12 s1, both samples, t8_n500, c12_n200 at both MAXIT settings).
- **Speed** (r5 against r4 + lg1 line, same trajectory):

| family | standalone whole run, MAXIT 3M (median of pairs) | standalone loop only (min T3M − min T300k) | in-process A/B, spp steps on top of r4+lg1+spk (TL 4.75, mean-based) | in-process A/B, everything but `lay` (TL 4.75) |
|---|---|---|---|---|
| p02 | 1.111 | 1.145 | 1.024 | 1.000 |
| p03 | 1.213 | 1.121 | 1.035 | 1.090 |
| p04 | 1.138 | 1.042 | 1.023 | 1.008 |
| p05 | 1.252 | 1.190 | 1.080 | 1.155 |
| p06 | 1.131 | 1.103 | 1.064 | 1.004 |
| p09 | 1.181 | 1.118 | 1.036 | 1.082 |
| p10 | 1.120 | 1.074 | 1.034 | 1.008 |
| p12 | 1.150 | 1.359 | 1.151 | 1.284 |
| p13 | 1.166 | 1.069 | 1.070 | 1.023 |
| p14 | 1.107 | 1.057 | 1.020 | 0.997 |
| p15 | 1.090 | 1.045 | 1.021 | 0.991 |
| p17 | 1.140 | 1.118 | 1.032 | 0.995 |
| p18 | 1.264 | 1.211 | 1.070 | 1.132 |
| p21 | 1.068 | 1.147 | 1.065 | 1.140 |
| p22 | 1.165 | 1.079 | 1.032 | 1.052 |
| p23 | 1.124 | 0.959 | 1.042 | 1.005 |
| p25 | 1.062 | 1.065 | 1.163 | 1.223 |
| **all 68** | **1.145** | **1.109** | **1.056** (n=34) | 1.067 (n=136) |

  The standalone columns time the two binaries in separate processes, interleaved on the same core, 4 reps (spk's
  method; loop-only takes the difference of the minimum CPU times of the 3M and 300k runs, so it is the noisiest).
  The in-process columns run both versions in one binary: "spp on top of spk" has spk's kernels and layout in both arms
  (it isolates this merge's own contribution); "everything but `lay`" also switches spk's kernels against r4's, with
  the `lay` struct shared — on loose/sparse families it reads about 1.00, below spk's own 1.02–1.04 there (which
  includes `lay`), and the duplicated two-kernel main may distort it; I report it but rely on the other columns.
- **Time mode** against r4 (`fleet/ref` harness copy, baseline r4 readable with CPU clock, candidate the minified
  `sol_r5.cpp`, 68 stand-ins x 2 seeds x 4 arms, core = (i + k + k // 68) % 4): **+0.028 ± 0.018 %** (cand−base),
  both copies +0.010 ± 0.012 %, floors +0.033 ± 0.018 / −0.004 ± 0.014; p03 +0.163 ± 0.129 (2+2 +0.176 ± 0.073, which
  includes lg1's p03 change). **0 invalid** in all four arms; max user CPU cand 4.750 s (base 4.746), user+sys max 4.754;
  max RSS cand 79.3 / 87.4 MB (base 83.1 / 87.7).

## Beam idle time (tier 2 item) — measured, not shipped

`tools/beaminst.py` prints annealer end, beam start/end, reserve, layer widths and K (time mode, r5, this VM):

| family | n | annealer stops | beam time | reserve tBm | idle at the end | layers with K at the 30,000 cap |
|---|---|---|---|---|---|---|
| p12 s1–s4 | 450 | 1.90 s | 1.00–1.24 s | 2.85 s | **1.61–1.85 s** | 353–404 of 450 |
| p25 s1–s4 | 479 | 1.90 s | 2.64–2.75 s | 2.85 s | 0.10–0.21 s | 9–23 |
| p21 s1–s4 | 358 | 2.61 s | 2.04–2.05 s | 2.14 s | 0.09–0.10 s | 5–10 |
| p08 s1–s2 | 319 | 2.61 s | 2.02–2.04 s | 2.14 s | 0.09–0.12 s | 11–12 |

(p21/p08 idle ≈ the fixed 0.06 s safety margin plus K-update granularity.) So the leftover is a p12-type effect. But
the p12 stand-ins have no headroom: every seed gives the identical final score (s1 27.501188 for all seeds, likewise
s2–s4, and two freshly generated instances p12_s11/s12 from `gen6.py` + `specs_v3.txt`), with or without the leftover:
a second beam pass from the first pass's output when ≥ 1.2x its duration remains (`r5_b2` variant) gave **+0.0000 %
on 16/16 paired runs**. Judge test 12 is not converged (27.44–27.53 across rounds in `seedlog/seedlog.tsv`), so the
stand-ins for this family are too easy to validate any use of its idle time; fresh p25 instances do have spread
(±0.04–0.14 % run to run) but only 0.1–0.2 s idle. I did not ship a change: none can pass the +0.03 % at 3 se line on
generated p12/p25/p08/p21 instances. If wanted, the cheapest candidate for the judge is a reserve sized from the beam's
own measured rate on p12-type runs (K is capped there, so the beam time is about n x 30,000 x cost per state), giving
the annealer the difference; it needs a harder p12 generator setting to be measurable.

## Half-P result (on r3)

Loop throughput, all delivered steps together (in-process A/B, see Measurement; >1 = faster):

| family (judge test) | time-based TL 4.75, 4 inst x 2 seeds | MAXIT=3M, 4 inst x 1 seed |
|---|---|---|
| 02 loose | 1.036 | 1.094 |
| 03 windowed+pins | 1.059 | 1.121 |
| 04 planted | 1.046 | 1.087 |
| 05 M~5N | 1.076 | 1.105 |
| 06 symmetric | 1.042 | 1.098 |
| 09 Q25 windowed | 1.053 | 1.103 |
| 10 sparse | 1.043 | 1.087 |
| 12 tight M=11N (+beam) | 1.179 | 1.201 |
| 13 copula | 1.049 | 1.132 |
| 14 loose | 1.030 | 1.064 |
| 15 loose | 1.036 | 1.065 |
| 17 windowed | 1.043 | 1.094 |
| 18 M~5N pins | 1.078 | 1.138 |
| 21 M~3N (+beam) | 1.077 | 1.103 |
| 22 Q25 windowed | 1.050 | 1.109 |
| 23 sparse | 1.044 | 1.072 |
| 25 tight M=11N (+beam) | 1.152 | 1.133 |
| **all 68 stand-ins** | **1.0635 ± 0.0034** (n=136) | **1.1058 ± 0.0043** (n=68) |
| mid/small pv3 (01 07 08 11 16 19 20 24) | 1.039 ± 0.004 (n=16; 01 1.032, 07 1.036, 08 1.074, 11 1.025, 16 1.049, 19 1.032, 20 1.017, 24 1.044) | – |

(mean-based estimator; the median-of-groups estimator gives 1.042 / 1.067 because it discounts the intermittent
harvest and rebuild costs that S3/S4 remove.) MAXIT=3M runs are 5x shorter than a real run, so the per-run events
(harvest, rebuilds) weigh more there; the time-based column is the one that matters.
On top of that, set-up (input to first step) is 15–28 ms shorter (S5 + S10; min of 5: p02 34.8→16.9 ms, p03 55.5→28.7, p06 57.1→28.8,
p09 35.6→16.4, p10 50.6→23.0, p12 36.0→21.4, p15 49.2→25.0, p18 48.3→28.2, p25 42.9→22.8), which in time mode becomes
annealing time (+0.3–0.6 %).

## Time-mode check (as asked: TL 4.75 against the base)

`fleet/ref` harness copy, baseline = `sol_final_r3_readable.cpp` (CPU clock, wallSlack=100), 68 stand-ins x 2 seeds x
4 arms (base, cand, base2, cand2), core = (i + k + k // 68) % 4; 100 ln(cand/base), mean ± se over 136 jobs:

| candidate | cand−base | both copies | floor base2−base | floor cand2−cand | invalid | max user CPU (cand/base) | max RSS cand |
|---|---|---|---|---|---|---|---|
| S1–S9 readable | +0.023 ± 0.016 % | +0.011 ± 0.011 % | +0.003 ± 0.019 | −0.020 ± 0.016 | 0 / 0 / 0 / 0 | 4.754 / 4.748 s | 80.5 MB |
| S1–S11 readable | +0.007 ± 0.018 % | −0.000 ± 0.013 % | −0.008 ± 0.015 | −0.022 ± 0.019 | 0 / 0 / 0 / 0 | 4.754 / 4.746 s | 77.6 MB |
| **final `sol_spp.cpp` (minified, S1–S12)** | −0.013 ± 0.018 % | −0.020 ± 0.013 % | −0.014 ± 0.019 | −0.030 ± 0.019 | 0 / 0 / 0 / 0 | 4.753 / 4.746 s | 71.6 MB |

Pooled: +0.006 ± 0.010 %. Expected from the time curve: +0.22 % x log2(1.06) ≈ +0.019 %, far below what 136 jobs
resolve (and the duplicate floors move by as much); the check confirms validity and the CPU cap, not the gain.
max user+sys 4.756 s in every arm.

Fixed-MAXIT CPU table, final build (`MAXIT=3000000 SEED=5`, min of 7 runs, 4 workers one per core; includes set-up and the beam).
On this VM the null column shows the noise floor; the in-process A/B table above is the precise number.

| instance | base CPU s | spp CPU s | base it/s | spp it/s | spp/base | null (base copy/base) |
|---|---|---|---|---|---|---|
| p02_s1 | 0.943 | 0.825 | 3.18M | 3.64M | 1.143 | 1.058 |
| p03_s1 | 1.093 | 0.984 | 2.74M | 3.05M | 1.111 | 1.062 |
| p04_s1 | 0.757 | 0.803 | 3.96M | 3.74M | 0.943 | 0.879 |
| p05_s1 | 0.635 | 0.638 | 4.72M | 4.70M | 0.995 | 0.915 |
| p06_s1 | 0.914 | 0.915 | 3.28M | 3.28M | 0.999 | 0.893 |
| p09_s1 | 0.631 | 0.615 | 4.75M | 4.88M | 1.026 | 0.849 |
| p10_s1 | 0.971 | 0.855 | 3.09M | 3.51M | 1.136 | 1.010 |
| p12_s1 | 1.091 | 1.074 | 2.75M | 2.79M | 1.016 | 0.909 |
| p13_s1 | 0.995 | 1.003 | 3.02M | 2.99M | 0.992 | 0.955 |
| p14_s1 | 0.914 | 0.828 | 3.28M | 3.62M | 1.104 | 1.126 |
| p15_s1 | 1.113 | 1.089 | 2.70M | 2.75M | 1.022 | 1.080 |
| p17_s1 | 1.040 | 0.963 | 2.88M | 3.12M | 1.080 | 1.054 |
| p18_s1 | 0.728 | 0.599 | 4.12M | 5.01M | 1.215 | 0.997 |
| p21_s1 | 1.860 | 1.624 | 1.61M | 1.85M | 1.145 | 1.009 |
| p22_s1 | 0.883 | 0.815 | 3.40M | 3.68M | 1.083 | 1.005 |
| p23_s1 | 0.958 | 0.833 | 3.13M | 3.60M | 1.150 | 1.006 |
| p25_s1 | 2.287 | 2.176 | 1.31M | 1.38M | 1.051 | 1.083 |
| geomean | | | | | **1.069** | 0.990 (per-instance 0.85–1.13) |


## Delivered steps (in `mk.sh` order; each is independent of the others and of the K half)

| step | what | gain (loop, time-based) | identity |
|---|---|---|---|
| S1 `s1_logtab` | Metropolis threshold: reject if dF < T·logtab[0], accept if dF ≥ T·logtab[65535], read the 256 KB table only in between (4–6 % of proposals). Same boolean for every dF. | +0.64 ± 0.19 % on the 11 families with Metropolis moves | 208/208 |
| S3 `s3_harvest` | record harvest: children walked and scored per segment of the parent tour (cuts after disagreeing nodes, depot, A[n]); next-segment tables per segment end (no toggling during walks); window intervals, internal cost, cross-segment predecessor lists per segment. G/E exact in any order (all S, R floats are multiples of 2^-33 and partial sums stay below 2^20). Same enumeration order, same hE count. | harvest 1.1–5.4x cheaper per call; loop share saved p12 11.7, p25 7.7, p21 4.8, p05 2.9, p18 1.6, p08 1.4, p09/p13 1.2, p06/p22 1.0, others 0.1–0.8 % | 208/208 + `-DS3CHECK` (re-runs base walk + evaluateOrder per child, bit-compares validity, cost, score) |
| S4 `s4_rebuildv` | rebuildV: V by 8-lane gathers (same mul/mul/sub, no FMA), VT written as the in-register 8x8 transpose of each block (VT is V transposed bit for bit; bonuses still added to both mirrors). | 1.2–1.9x per rebuild; p10 2.0, p23 1.3, p13 0.7, others 0.2–0.5 % | 208/208 |
| S5 `s5_nblists` | 8-NN lists by partial_sort (strict total order, same first 8). | one-off: 14→2.3 ms (p02), 21→3.4 (p15), 24→4.2 (p03), 10.7→3.1 (p12) | 208/208 |
| S7 `s7_glue` | V/VT reads via pl[x] instead of lab[p[x]] (invariant checked by `-DS7CHECK`); tournament carries the incumbent's float endpoint sum. | +0.49 ± 0.06 % (17 large families, 2 seeds); mid/small neutral | 208/208 + S7CHECK |
| S8 `s8_clock` | controller reads the CPU-time clock (a syscall, ~1,100 cycles here) every 4th tick; in between last reading + steady-clock delta (never behind the CPU clock; error < 0.2 ms). el does not use the clock under MAXIT, so fixed-MAXIT output is identical; in time mode the schedule moves by < 0.2 ms. | +0.73 ± 0.08 % | 208/208 |
| S9 `s9_metro_prefetch` | prefetch the W entries of a Metropolis proposal before its legality loops. | +0.20 ± 0.05 % on metro families | 208/208 |
| S10 `s10_assign` | Hungarian start (assignment): the two O(n) loops per augmenting step in AVX2 (same element-wise ops; argmin by the base's rule: last unmatched column at the minimum, else the first column at the minimum; u updates over the visited list, distinct owners). | one-off: 10.4→2.8 ms (p02), 20.6→6.6 (p03), 13.6→5.5 (p15), 12.9→3.8 (p10) | 208/208 |
| S11 `s11_precb` | legal-range bounds returned by value (registers) instead of through the static precOut[] array; single-element variant (no reduction loop) for the skip-insertion and swap moves. Same values. | +0.98 ± 0.10 % (17 large families x 2 seeds), mid/small +0.53 ± 0.34 % | 208/208 |
| S12 `s12_precfilter` | precedence tests of the swap move's candidate filter and of the skip insertion on the 16-bit position mirrors sPP/pPP (one vector compare per candidate instead of a loop over pred/succ with pos[] lookups; overflow neighbours beyond KSL still looped). Same booleans. | +1.00 ± 0.12 % on windowed/precedence-heavy families (03 05 18 09 22 04 17; p03 +1.4–1.9 %), +0.28 ± 0.16 % over all 17, mid/small +0.44 ± 0.47 % | 208/208 |

## Negatives (measured, not delivered)

- **S2 branchless pickCut** (`steps/s2_pickcut_NEGATIVE.py`): legality as a non-short-circuit expression and V read for
  every try: **−3.2 ± 0.2 %** (12 loose/sparse/mid instances). Two-phase variant (legality of all tries first, V only
  for legal ones, in order): **−1.7 ± 0.2 %**. pickCut is bound by the V misses, not by the mispredicts; the
  branchy base lets the legal tries' loads start early. Base kept.
- **S6 vectorised move application** (`steps/s6_apply_NEGATIVE.py`): displaced positions as shifted copies (pl, sl±len,
  sr∓len, PO/PP ± segment constant, exact double/float copies) with AVX2, only the moved segment recomputed: correct
  (BKCHECK of every derived array after every move, 208/208 identical) but **−0.13 ± 0.08 %**: the per-position work
  that remains (pos and predecessor references) dominates and moves are only ~2 % of steps.
- **S1 smaller than the profile suggested**: the eager logtab load was 3.6–4.5 % of samples but removing it gave
  +0.64 %: it overlapped with the W misses of the same proposal. Sample share of a load stall is not the gain.

## Profile of the base (sampling profiler, TL 4.75, inline attribution; no PMU in this VM)

P (outside the scan kernels) = 45–58 % of CPU on non-beam families (loose 52–56, windowed 45–55, sparse 57–58,
mid N 200–350 55–64), 75–84 % on beam families (beam 33–47 %). Per heat-bath step (TSC cycles): no candidate 265–570,
sampled but not moved 390–900, moved 900–3250; moves ≈ 2 % of steps ≈ 8 % of time. Largest P items (% of total CPU):
insertion set-up incl. pickCut 8–19 (pickCut 6–9 on loose/sparse/mid), precBounds 4–9, harvest + evaluateOrder
3.3–6.6, reverse-orientation set-up 3–6, move application 2–5, Metropolis W/logtab misses ~8 on 11 families,
rebuildV 1–4.7, controller clock 0.7, set-up 38–64 ms (neighbour sorts 10–25, assignment 13–21).
After the delivered steps (p02/p03/p09/p10/p12/p18/p13/p05): P = 44–56 % (beam families 77 %); harvest ≤ 0.7 %,
rebuildV 0.6–3.4 %; the rest is latency-bound set-up glue (precBounds 4.5–10, insertion set-up 3.6–10.5, scan glue
2.7–10.4, reverse set-up 3–6, swap set-up 1–7.5, apply 2–5).

## Measurement

This VM's speed drifts ±10–30 % between and within runs (same binary alone on one core: 0.71–0.94 s; per-window
timings vary 2x inside one run), so separate-process CPU timing cannot resolve a 2 % step (null: base vs byte-identical
copy, min of 5, per instance ±11 %, geomean 0.981–0.993). Tier-1 variants evolve identical state, so both versions are
compiled into one binary and alternated inside one run:
- `tools/abinst2.py`: the main loop becomes a generic lambda instantiated twice (old/new via `constexpr bool NEWV`);
  a driver runs it in chunks of 3072 steps in an ABBA pattern and times each chunk with the TSC; set-up and the final
  phase are shared. Harvest/rebuildV use the arm flag at function level.
- `tools/ab.py`: per run, speed-up = mean chunk time old / new ("mean-based"), or the median of ABBA-group ratios
  (robust, but discounts intermittent work). Null (no code difference): 1.0006 ± 0.0008 (time-based, 17 families).
- Per-call costs of harvest and rebuildV were also timed per arm (`tools/hhrun.sh`).
Identity: `tools/ident.py CAND_BIN` (cached base md5s). Profiles: `tools/sprof.c` (LD_PRELOAD sampler, 50 µs) +
`tools/sprof_tab.py` (llvm-symbolizer, inline chains). Cycle accounting per move type: `tools/instr.py`.

## For the K half / merge notes

- S4 relies on VT being the exact transpose of V and writes VT with 32-byte stores at stride ST; if the kernels change
  the V/VT layout or element type, S4's block loop must follow (or be dropped: it is independent).
- S7 relies on the invariant pl[x] == lab[p[x]] (true in the base at every step; `-DS7CHECK` verifies it).
- The scalar fallback loops of the insertion scans (short ranges, `qmax-qstart < simdMin`) and the sampling are not
  touched; on M~5N windowed families (05, 18) "scan glue" is ~9–10 % of CPU: worth a look from the K side.
- The beam (08/12/21/25: 33–47 % of the run) was not touched: in time mode its speed only changes its width.

## Checks

- Identity: 208/208 byte-identical (`tools/ident.py bin`), also for the `-DS3CHECK` and `-DS7CHECK` self-check builds.
- Codeforces command line `x86_64-w64-mingw32-g++ -Wall -Wextra -Wconversion -static -DONLINE_JUDGE
  -Wl,--stack=268435456 -O2 -std=c++20 sol_spp.cpp`: compiles, 0 errors (45 warnings vs 37 for sol_final_r3.cpp: new
  ones are misleading-indentation and unused(-but-set) variables, harmless).
- wine (`/usr/lib/wine/wine64`, `env -i HOME PATH WINEPREFIX`): the MinGW build of the final `sol_spp.cpp` gives the same
  output as the Linux base at `MAXIT=300000 SEED=37` on p02_s1, p05_s1, p12_s1, both samples, t8_n500, c12_n200_1;
  time-based runs (S1–S9 build) on p02_s1/p25_s1 valid, 4.5 s user.
- Minified: `sol_spp.cpp` 48,149 B (md5 a49814f700506246f7058404498c9fc9), `tools/minify.py` verification: g++ and
  MinGW executables byte-identical to the readable file's.
- Peak RSS ≤ 80.5 MB over all time-mode runs (≤ 110 MB).

