# fleet/pxb — stand-ins for hidden tests 9, 22, 12, 25, 20 and what limits them

**Bottom line.**
- **Stand-ins.** I built generators that reproduce the judge numbers for 9, 22, 12 and 25: score, S/edge and R/edge, plus the
  0.2 s probe score and the scores of four older solvers. Test 20 is reproduced as an instance the solver solves the same way
  every run.
- **The budget is not what binds.** The judge's own numbers already show this, with no stand-in needed: on 9/22 our output
  costs 0.91–0.93 B, and on 12/25 at most 0.99 B.
- **Why the scores are low:**
  - 9/22 have a narrow gain matrix (S ~ U(22,78)).
  - On 12/25 the precedence DAG fixes about 90% of all pair orders.
  - 20 is already solved: same output every run.
- **Headroom for any method is about 0.3% on these tests,** not the ~9 points hoped for.
- **No solver change helped.** `sol_pxb.cpp` is `sol_g4.cpp` plus a warm-start hook, `INIT=file`, for experiments. Without
  `INIT` its output is byte-identical to g4 (checked at fixed MAXIT). It is not a submission candidate.

## 1. What the judge numbers imply on their own

log pts = ln(100 (Q+G)/U) − C/B − 0.002 E. Inputs: mean Q from probe 3, N from probe 1, R/edge and S/edge bins from sol_r3, and
the hard floor C ≥ Smith cost (probe 2). Solving for C/B gives:

| test | judge pts | S/edge | R/edge | implied C/B | Smith/B | budget binds? |
|---|---|---|---|---|---|---|
| 9  | 29.26 | 67.6–71 | 0.09–0.11 | 0.906–0.934 | 0.906 | **no** (≥ 6.6% slack) |
| 22 | 29.76 | 66.4–71 | 0.07–0.09 | 0.890–0.929 | 0.8905 | **no** (≥ 7% slack) |
| 12 | 27.52 | 79.7–81 | 0.19–0.20 | 0.977–0.990 | 0.976 | at most marginally |
| 25 | 27.76 | ~81 | 0.17–0.19 | 0.988–0.990 | 0.988 | at most marginally |

On 9/22, S/edge is low but R/edge is *as low as or lower than* on the old proxy. Any loss of freedom would push R/edge **up**:
narrow windows, short precedence spans, chains or layers all do. So the gain matrix itself must be less selectable.

## 2. The stand-ins (`gen4.py`, `standins.txt`, `mk_standins.sh`, commands in `COMMANDS.md`)

`gen4.py` extends `proxy/gen3.py` with knobs for:
- the S and R models (band, beta, additive row/column effects, copula correlation);
- the O/pin distribution;
- precedence span and mode (pairs, near, chains, layers);
- window extent distribution and pinned agents;
- a fixed hidden-order noise.

Every model tried is in `match_log.md`. `out/t2/gen3c.py` is not in the repository, so `span` was re-implemented.

| stand-in | model (N M full rho kappa + keys) |
|---|---|
| s09 | 400 410 0.25 0.906 **0.93** `S=band:22:78` |
| s22 | 440 449 0.25 0.8905 **0.91** `S=band:22:78` |
| s12 | 450 4941 0.5 0.976 0.98 `span=0.26 R=band:0.03:0.97` |
| s25 | 479 4960 0.5 0.988 0.988 `span=0.3 R=band:0.03:0.97 hnoise=0` (hidden order = Smith order) |
| s20 | 63 78 0.25 0.9375 1.0 `npin=8` (s07 = sibling 7: 127 156 0.25 0.891 0.963 `npin=8`) |

Each pair uses one family. 9/22 share hidden cost ≈ 1.025 × Smith and B ≈ 1.08 × hidden. 12/25 share a hidden order that is
the Smith order (or within 0.4% of its cost) and about 4950 precedence pairs of span ≤ 0.26–0.3 N. 7/20 share hidden ≈ 1.07 ×
Smith.

The 12/25 variant A (`standinsA.txt`, uniform R) misses R/edge by 0.015. That is within the decoder's ±0.02, but variant B
fits better.

**Match (4 instance seeds each; judge first, stand-in second):**

| test | 0.2 s probe | sol.cpp | sol_d1 | submit7 / s8 | g4 pts | g4 S/e | g4 R/e | g4 C/B |
|---|---|---|---|---|---|---|---|---|
| 9  | 28.74 / 28.76 | 29.07 / 29.01 | 29.16 / 29.14 | 29.22 / 29.12 | 29.26 / **29.24** | ≤71 / 69.7 | .10 / .089 | .906–.934 / .932 |
| 22 | 29.22 / 29.22 | 29.55 / 29.44 | 29.71 / 29.71 | 29.72 / 29.64 | 29.76 / **29.80** | ≤71 / 69.5 | .08 / .079 | .890–.929 / .915 |
| 12 | 27.15 / 27.32 | 27.44 / 27.52 | 27.44 / 27.53 | 27.54 / 27.52 | 27.52 / **27.52** | 80 / 81.2 | .20 / .194 | .977–.990 / .983 |
| 25 | 27.50 / 27.41 | 27.67 / 27.55 | – / 27.66 | 27.78 / 27.63 | 27.76 / **27.65** | 80 / 81.6 | .18 / .171 | .988–.990 / .992 |
| 20 | 29.28 / 29.15 (seed 1) | identical | identical | identical | 29.28 / 29.15–30.52 per seed | – | – | – / .994 |

The stand-ins also reproduce the *time and version profile*:
- 9/22 gain about 1.5% from 0.2 s to 4.6 s and gain from sol → d1.
- On 12, every solver from sol.cpp to g4 scores the same, exactly as on the judge.
- On 20 the output is byte-identical for solver seeds 11/12, TL 0.2 s, and four 30 s runs.

Rejected alternatives for 9/22, each giving the wrong S/R signature:

| alternative | S/e | R/e |
|---|---|---|
| narrow windows | 84 | 0.17 |
| precedence span 0.01 | 81.5 | 0.19 |
| S–R correlation 0.4 | 82 | 0.17 |
| S = 100·Beta(2,2) | 81 | – |

Rejected for 12/25: a full S–R correlation does not fit. Every freedom reduction (span, chains, layers) lies on one S/R curve,
and the judge point sits 0.015 R/edge above it.

## 3. What limits the score (seed-1 instances unless noted)

| | s09 | s22 | s12 | s25 |
|---|---|---|---|---|
| g4 4.6 s (4 solver seeds) | 29.05–29.16 | 29.67 | 27.21–27.25 | 27.54 |
| g4 **300 s** | 29.22 (+0.4%) | 29.80 (+0.4%) | 27.28 (+0.17%) | 27.65 (+0.4%) |
| g4 18.4 s, 4 instances (vs 4.6 s) | +0.24% | +0.27% | – | – |
| C/B of output / min C/B under constraints (S=R=0 run) / Smith | .934 / .915 / .906 | .912 / .896 / .891 | .983 / .978 / .976 | .991 / .988 / .988 |
| quality with cost ignored (B=1e15) vs actual | +0.55% | +0.9% | −0.4% (SA finds worse) | −0.4% |
| optimistic bound: max quality × exp(−min cost) | 29.93 (+2.4%) | 30.54 (+2.5%) | 27.40 (+0.44%) | 27.73 (+0.31%) |
| windows removed | +4.5% | +3.8% | +1.9% | +1.9% |
| precedence removed | +0.3% | −0.1% | **+14%** | **+11%** |
| precedence closure (share of all pairs ordered) | 1.3% | 1.1% | **90%** | **87%** |
| free range per agent in the output, median | 44 | 47 | 11 | 18 |
| shared edges between independent 4.6 s runs | 44–55% | – | 59–72% | – |
| window DP K=12 on the 300 s output | – | – | +0.006% | +0.005% |

**Near-exact optimum for 12** (`beamdp.cpp`): beam search over order ideals, i.e. (placed set, last agent) states, with ln(Q+G)
linearised and a Smith-relaxed cost-to-go.

| beam K | s12_s1 result |
|---|---|
| 1000 | 27.09 |
| 3000 | 27.22 |
| 10000 | 27.30 |
| 40000 | 27.306 |
| 150000 | 27.307 (310 of 450 levels exact) |

g4 reaches 27.24 at 4.6 s and 27.28 at 300 s, so **the gap to the optimum is about 0.25% at 4.6 s**.

Over 4 instances, K=10000 vs g4:
- s12: +0.22, +0.08, +0.28, +0.22% (mean +0.20%);
- s25: +0.15, 0.00, −0.28, +0.07% (mean 0.0).

Reading per regime:
- **9/22:** gain is capped by the narrow S. Windows (75% of agents at ±0.1 N around a hidden order costing 1.025 × Smith) fix
  the cost near 0.93 B. Ignoring cost raises quality by under 1%. Scaling the cost weight by 0.95, 0.97 or 1.03 leaves C/B at
  0.932–0.935 and the score within ±0.3%. Realistic headroom is about 0.3–0.5%: 18 s gives +0.25%, 300 s +0.4%.
- **12/25:** the DAG is close to a total order, leaving about 11–18 free positions per agent. Removing precedence would be
  worth +11–14%; the budget is irrelevant by comparison. Headroom is about 0.25% (s12) and about 0.0–0.3% (s25), measured
  against the near-exact DP and the decomposition bound.
- **20:** solved; no headroom.
- **Budget-bound siblings** (12/25 family with rho 0.995 / 0.999 / 1.0, 3 seeds each) are always valid: 27.40 / 26.73 / 15.27,
  and 26.51 for the 12-type at 0.999. A 60 s run adds only 0.15–0.55%.

## 4. Which weakness of sol_g4 the regime exposes

No weakness here costs more than about 0.3%.

The one visible quirk is on dense-precedence instances (12/25), seen in the VERB trace:
- Most proposals are infeasible, so the acceptance-rate controller cannot reach its 3% → 0.4% target.
- It sits at its upper temperature cap for the whole run (T/base rises from 0.22 to 0.29).
- The search is therefore a constant-temperature walk plus the final quench from the best state. The best was found at 65% of
  the run, and the quench added nothing.

Fixing the schedule does not help (4 seeds, s12 / s25; g4 = 27.520 / 27.650):

| variant | s12 | s25 |
|---|---|---|
| `ADA=0` (geometric schedule) | 27.524 | 27.695 |
| `AHI1=4` | 27.504 | 27.675 |
| `AHI1=2` | 27.500 | 27.669 |
| `RUNS=3` | 27.505 | 27.639 |
| `QF=0.3` | 27.514 | 27.639 |

The landscape is small and the walk samples it well. On 9/22 the same knobs move nothing beyond ±0.1% (`ADA=0` 29.20 / 29.71,
`AHI1=4` 29.23 / 29.76).

## 5. Improvement attempts (`sol_pxb.cpp`) — negative

| attempt | result |
|---|---|
| Schedule / restart / quench variants above | ±0.15%, noise |
| Beam DP over ideals as construction (`beam2.cpp`, optimised: K=10000 in 2.97 s, K=3000 in 0.84 s single-threaded with `-march=native`) | Equal to SA at equal time: s12 K=3000 27.22 vs SA 27.24. Beats SA only at ≥ 3 s of beam, +0.2% on s12-type and 0 on s25-type. Not integrated: at most ~+0.1% on one family, for a time split that costs the SA. |
| SA polish from the beam start (`INIT=` hook, T0M 0.03–1) | +0.013% over the beam result; identical for every T0M |
| Beam with exact budget pruning on budget-bound instances (rho 0.999) | Much worse than SA (19.7–21.9 vs 26.5–26.9). The μ-multiplier SA is the right tool there. |
| Cost-weight scaling on 9/22 | Cost does not move; score within ±0.3% |

`sol_pxb.cpp` differences from g4:
- the `INIT` hook only, 58,581 bytes;
- validity gates pass: samples 14.0714859355 + 0.1836316438 = 14.2551175793; zero_or_invalid = 0 on tight (16), pinned (24),
  small (49) and the 50 proxies (total 1854.95);
- the hook uses only fopen/fscanf, so the Windows build should be unaffected (MinGW is not installed here, so not tested);
- validity is unchanged.

## 6. Recommendations

1. **Do not look for points on 9, 22, 12, 25 or 20.** Their low scores are structural:
   - narrow S on 9/22;
   - a near-total-order DAG on 12/25;
   - 20 is solved.

   The six-test "budget-bound" story only remains open for **test 13**, which is not covered here. Its signature (S/e 55,
   R/e 0.35, loose budget, 80% full windows) does not match any family above.
2. Replace `proxy/inst/p09, p22, p12, p25, p20` with the stand-ins (`./mk_standins.sh DIR` writes `q09_s1.txt` …) when
   checking for regressions. The old ones are 1–2 points too easy and in the wrong regime: on the old p12, precedence closure
   is 72% (stand-in 90%) and its budget binds.
3. If someone wants the last ~0.2% on the 12/25 family, the path is a faster beam over ideals: K≈10000 in under 1 s, then SA.
   The tools are here (`beam2.cpp`, `INIT=` hook). The expected total is under 0.1 point on the preliminary set.

## Files

All files are in `fleet/pxb/`, except `sol_pxb.cpp`, which sits next to `sol_g4.cpp` in `cf2291A/`.

| file | purpose |
|---|---|
| `gen4.py` | generator |
| `standins.txt`, `standinsA.txt` | stand-in specs |
| `mk_standins.sh` | writes proxy-named stand-ins |
| `batch.py` | generate + run + summarise |
| `run1.sh`, `runset.sh`, `exp.sh`, `longrun.sh` | run helpers |
| `modinst.py` (costonly / nocost / nowin / noprec), `modB.py`, `decomp.py` | decomposition |
| `mobility.py` | closure density and free ranges |
| `overlap.py` | shared edges between outputs |
| `beamdp.cpp`, `beam2.cpp` | beam search over ideals |
| `match_log.md` | every model tried |
| `base_g4_standins.txt`, `s8_standins.txt` | baseline numbers |
| `COMMANDS.md` | exact commands |
| `sol_pxb.cpp` | g4 + `INIT` warm-start hook |

Instances are not committed; they are deterministic from the commands.
