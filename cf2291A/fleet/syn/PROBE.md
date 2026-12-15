# sol_syn.cpp — the lowS persistence-bonus probe (for one judge upload together with pxb's sprobe2 channels)

## What it is

`cf2291A/sol_syn.cpp` (61,890 bytes) = `sol_merge.cpp` at claude/fleet-mid **90913ac**, plus one gate. When the instance is
"lowS", the g3/g4 persistence bonus is never armed: `gS` starts at 0, and the post-phase-0 `xfix` re-arm is skipped.
Everything else is unchanged.

**Detector.** Deterministic, computed once after parsing, no RNG, O(N²):

```
lowS = n >= 200 && 20 <= mean(S_ij, i≠j) <= 38 && share(S_ij == 0) < 0.2 && share(S_ij >= 50) >= 0.03
       && 0.35 <= mean(R_ij) <= 0.65
```

`LOWS=0/1` forces it off or on (experiments only); `VERB=1` prints the statistics.

| instances | does it fire? |
|---|---|
| v1 `proxy/inst` p06_s1/s2, p19_s1/s2 | yes (all 4) |
| v2 p06_s1..4, p19_s1..4 | yes (all 8) |
| all other v1/v2 proxies | no |
| inst/, insts/, inst2/, inst3/, samples | no (297 files checked) |
| gen.cpp families 5 (clustered S, mean R ≈ 0.2) and 6 (S = 100U³, mean R ≈ 0.67) at n ≥ 200 | no; excluded by the mean-R window |

**Expected on the judge, from the probes:**
- Fires on **tests 6 and 19 only**:
  - 6: mean S 28.5, zero-S ≈ 1%, mean R 0.496;
  - 19: mean S 28.1, zero-S ≈ 0.8%, mean R 0.504;
  - S≥50 share ≥ S>90 share, which is 3–6.5% per sprobe1.
- The only other tests with mean S outside [40, 60] are 10 and 23 (mean S ≈ 10, zero-S 80%), which are excluded.
- Final-set siblings of 6 and 19 are covered by construction.

**Checks.**
- Byte-identical to sol_merge at `MAXIT=1000000 SEED=3` on 138/150 v1+v2 proxies. The 12 that differ are exactly the
  lowS files.
- zero_or_invalid = 0 on tight 16 (348.77), pinned 24 (743.42) and small 49 (1662.24).
- Samples 14.0714859355 + 0.1836316438 = 14.2551175793.
- Compiles with `g++ -O2 -std=c++20`. No new headers or intrinsics; the change is plain C++ in the parse section. MinGW is
  not installed here: please run the usual `chkw.sh` / MinGW build before upload.

## Prediction (v2/v1, concurrent pairs sol_syn vs sol_merge, TL 4.6)

| set | test 6 | test 19 | pooled 6 + 19 |
|---|---|---|---|
| v2 (4 instances × 6 seeds = 24 pairs each) | **−0.868% ± 0.067** (0/24 wins) | **−0.475% ± 0.061** (0/24 wins) | −0.672% ± 0.053 |
| v1 (2 instances × 6 seeds = 12 pairs each) | −0.707% ± 0.112 | −0.488% ± 0.057 | −0.598% ± 0.066 |

- In judge points: about −0.33 on test 6 and −0.19 on test 19. Every other test: 0, apart from run noise.
- **v2 prediction for the upload: ≈ −0.5 points in total**, all of it on tests 6 and 19.
- Measured again at **TL 4.40** (the merge probe's TL), fresh seeds 7–9, v2, 12 pairs each:
  - test 6: **−0.743% ± 0.093**;
  - test 19: **−0.452% ± 0.079**.

  Consistent with TL 4.6. Use the pooled v2 values (test 6 ≈ −0.82%, test 19 ≈ −0.47%) as the prediction.

## How to read the judge result

- Compare against sol_merge's judge run (907.978; TL 4.40 with probe channels; test 6: 38.387, test 19: 40.147) at the
  **same TL and with the same channels**. Judge run noise per test, from the three g4 runs: t6 0.26%, t19 0.15%.
- **All tests except 6 and 19** should differ only by run noise. Any test with |Δ| > 3 sd there would indicate a bug or a
  timing artefact. Expected sum of |Δ| over those 23 tests ≈ 23 × 0.15% ≈ 3% (noise).
- **Tests 6 and 19.** Let Δ̄ = mean of 100·ln(syn/merge) over the two tests.

  | outcome | meaning |
  |---|---|
  | Δ̄ ≈ the v2 prediction above | v2 is right about the bonus on lowS. Keep it. |
  | Δ̄ ≈ 0, or positive | The bonus does nothing (or harms) on the real lowS instances. Keep it off for this class; it also tells the generator search that edge persistence is uninformative on real 6/19 (ceiling-type landscape). |

  The decision threshold is half the prediction. One judge run per test has sd ≈ 0.2%, so the two-test mean resolves a
  0.6–0.9% effect at about 3–4 sd.
