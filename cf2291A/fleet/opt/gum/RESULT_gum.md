# gum: threshold-first (Gumbel-max) heat-bath on sol_merge v7 — steps 1 and 2

Prototype: claude/ecstatic-knuth-o41fzi e21be96 `fleet/gum/smgum.cpp` (= v7 compact + GUM, fast insertion path only),
copied here as `smgum.cpp`; `smgum_ab.cpp` adds env WSL (wallSlack) for a CPU-only clock; `smgum_test.cpp` adds the
exactness harness (env GTEST; GND draws).

## Step 1: exactness (`chisq2.py`, `chisq_run1.txt`, `chisq_run2.txt`, raw `gt/`)

Frozen state and T at 20 anchors per run (every 250k iterations from 1.5M on), insertion candidate list from the base scan,
then N draws each from the old sampler (sampleHB, as in v7), the new sampler (prototype code path: table Gumbels G0 and
M = ln K + Gumbel, cut max(-cutK T, T (G0 - M)), uniform slot J holds M, truncated Gumbels for the other survivors) and the
exact softmax in double. Slot map valid and injective in 160/160 anchors.

| run | anchors | draws | old vs exact: p<0.001 / Fisher p | new vs exact: p<0.001 / Fisher p |
|---|---|---|---|---|
| 1 (p03 p02 p06 p14, seed 5) | 80 | 1e6 | 0 / 0.0065 | 1 / 0.0011 |
| 2 (p03, seeds 5-8) | 80 | 4e6 | 4 / 1.4e-8 | 0 (min 0.0006) / 0.18 |

Both samplers sit within ~0.1% (relative) of the exact distribution on the hottest anchors (e.g. P(stay) 0.78345 exact,
0.78252 old, 0.78434 new); the old one is the measurably biased one at 4e6 draws (its exptab is floor-quantised at 1/128).
Verdict: PASS (the new sampler is as exact as the old).
Caution: a control that drew every Gumbel from consecutive rnd() calls failed badly (54/80 anchors) while an independent
numpy simulation of the same scheme is exact: the solver's 2-shift xorshift (rs^=rs<<7; rs^=rs>>9) has correlated
consecutive outputs. Keep the prototype's bit-field use; do not "simplify" it to consecutive rnd() calls.

## Step 2: 150 interleaved triples (`gumab.py`, `ab150.csv`, `ab150_stat.txt`, `ab150_byspec.txt`)

25 v2.1 specs x 2 instances x 3 seeds, TL 4.8, arms A (GUM 0), B (GUM 1), A2 (GUM 0 duplicate) consecutive in one queue
(order rotated per triple), 4 workers on 4 cores, CPU-only clock (WSL=1000) in all arms. Classes from v7's gates
(VERB): mid = midF (12 specs), loose = loose or open-route scan gate (01 02 06 10 11 13 14 15 23), constrained = rest
(07 19 20 24).

| class | n | B vs mean(A,A2) | B vs A | A2 vs A (null) | iterations B/base |
|---|---|---|---|---|---|
| loose | 54 | +0.006 +- 0.030% | -0.004 +- 0.033% | -0.020 +- 0.032% | 1.129 |
| mid | 72 | +0.047 +- 0.015% (+3.1 se) | +0.033 +- 0.017% | -0.028 +- 0.017% | 1.232 |
| constrained | 24 | +0.006 +- 0.020% | -0.008 +- 0.027% | -0.028 +- 0.036% | 1.105 |
| total | 150 | +0.026 +- 0.013% (+1.9 se) | +0.013 +- 0.015% | -0.025 +- 0.015% | 1.175 |

Kill criteria: chi-square passes; iteration ratio 1.175 >= 1.12; total +0.026% < +0.03% (borderline kill on the total).
The prototype's mid warning (-0.05) is not reproduced: mid is the only class with signal (+0.047%, 3.1 se); step 3 (mid
negative) does not apply.

## Step 2b: mid replication on fresh instances (`ab_midrep.csv`, `ab_all_stat.txt`)

Same protocol, the 12 mid specs x instances 3-4 (new files) x 3 seeds = 72 triples:
B vs mean(A,A2) +0.025 +- 0.018% (+1.4 se), iterations x1.245. The first mid estimate (+0.047) shrinks on replication.
Combined mid (144 triples): +0.036 +- 0.012% (+3.1 se), B vs A alone +0.025 +- 0.013%; all 222 triples: +0.026 +- 0.011%
(+2.4 se), iterations x1.198. The duplicated base arm reads A2 - A = -0.022 +- 0.013% overall: a small position effect
in the queue, removed by using mean(A, A2) as the base.

## Step 4 (coordinator GO at 04:30): swap and skip kernels, clean patch, final stack

Swap kernel: K = bhi - blo + 1 position slots (slot = b - blo); skip-insertion kernel: K = qmax - qmin + 1 (slot = h - qmin);
insertion as in the prototype (2 gW slots, orientation offset). Bit-field Gumbel draws as in the prototype. A slot-range
counter stayed 0 on every test run. `mkgum.py` applies all three kernels to sol_final (claude/fleet-mid 878a446):
`sol_final_gum.cpp`, 62,709 bytes, byte-identical output to the test build (`smgum_s3.cpp`, GUM=7) at fixed MAXIT on 3/3
instances. Only TL/SEED/MAXIT are read; no env knob is left in the patch.

Cumulative vs v7 on FRESH instances each step (interleaved A/B/A2, CPU-only clock, TL 4.75; B vs mean(A,A2)):

| step | triples | loose | mid | constrained | total | iterations |
|---|---|---|---|---|---|---|
| insertion only (GUM=1, steps 2-2b) | 222 | +0.006 +- 0.030 | +0.036 +- 0.012 | +0.006 +- 0.020 | +0.026 +- 0.011 | x1.198 |
| + swap (GUM=3, instances s5) | 75 | +0.020 +- 0.043 | +0.039 +- 0.034 | +0.055 +- 0.026 | +0.035 +- 0.023 | x1.246 |
| + skip (GUM=7, instances s6) | 75 | +0.017 +- 0.034 | -0.001 +- 0.025 | +0.072 +- 0.045 | +0.017 +- 0.018 | x1.234 |
| final stack GUM=7 (instances s7, s8) | 150 | +0.054 +- 0.027 | +0.050 +- 0.016 | +0.018 +- 0.022 | **+0.046 +- 0.013 (3.6 se)** | x1.255 |
| GUM=7 pooled (s6 + s7 + s8) | 225 | see `ab_g7_all_stat.txt` | | | | |

Final stack, B vs A alone: +0.055 +- 0.016 (3.4 se); duplicated base A2 - A: +0.017 +- 0.016.
Not done: the precBounds position cache (step 3) and box's union move (step 4): the union move samples over lengths 1-3
at one start, so stacking needs a joint slot map across the three lengths; mkship.py targets the readable file. No time.

Gates on `sol_final_gum.cpp` (benchp.sh, SEED 1): tight 16 / pinned 24 / small 49 instances, zero_or_invalid 0 / 0 / 0
(348.80 / 743.59 / 1662.23 vs sol_final's 348.82 / 743.79 / 1662.50); samples 14.0714859355 + 0.1836316438 =
14.2551175793. Not run here: stress, forced gates on the readable build, MinGW, contention (integrator's gates_v.sh).

## Step 4b (coordinator 04:53): precBounds position cache — KILLED (exact but slower)

Two exact variants on top of `sol_final_gum.cpp`, both byte-identical to it at fixed MAXIT (18/18 and 12/12 instances,
all classes incl. M ~ 5N precedence-heavy specs):
- `sol_final_gpc.cpp` (audit design): per-agent min successor / max predecessor position kept exact inside setPos (every
  position change already goes through it: compare on write, row recompute when the old extreme is overwritten),
  copied into position-indexed short arrays; precBounds uses them unless the segment has an internal pair or overflow.
  Throughput at fixed MAXIT (CPU time, 48 concurrent pairs over 24 specs): gum/gpc = 0.963 +- 0.013 -> 3.7% SLOWER.
- `sol_final_gpc2.cpp` (lean: owner index precomputed per slot, agent-indexed arrays, no position cache):
  0.940 +- 0.005 -> 6.1% SLOWER.
The maintenance cost sits in setPos, which runs for every agent of every accepted move's range; it outweighs the
precBounds saving. Kill criterion (< +4% throughput) met.

Steady-state callgrind of the gum build (3M iterations; `profile_gum_p03.txt`, `profile_gum_p02.txt`): precBounds ~10% of
instructions on p03 and ~11% on p02, kernels (AVX intrinsics inlined in main) 16-20%, pickCut lambda 10% on loose (1% on
mid), log 1-2% (gumPick truncated Gumbels plus table init). No other exact saving was attempted in the time left.
