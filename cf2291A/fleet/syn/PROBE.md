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
| pxb's corrected stand-ins (claude/fleet-pxb a685220, `fleet/sprobe/standins.txt`), instance seeds 1–4: f06, f19 | yes (8/8): mean S 28.39–28.61, zero-S 0.53–0.58%, S≥50 share 0.239–0.242, mean R 0.498–0.501 |
| same: f05, f18, f21, f08, f13 | no (0/20): mean S 49.9–50.1 |

**Expected on the judge, from the probes:**
- Fires on **tests 6 and 19 only**:
  - 6: mean S 28.5, zero-S ≈ 1%, mean R 0.496;
  - 19: mean S 28.1, zero-S ≈ 0.8%, mean R 0.504;
  - S≥50 share ≥ S>90 share, which is 1.5–3% per sprobe1 (b = 7, so T = 3; up to 6.5% allowing for the +1 MB memory
    jitter). *Corrected 23:45: this line said 3–6.5% before.*
  - pxb's corrected stand-ins (S = 95·U^2.333, which reproduce the judge's score and S/e on 6/19) have an S≥50 share of
    0.24, eight times the 0.03 floor. To fall under 3% while S>90 is ≥ 1.5%, the [50, 90] band would have to be nearly
    empty, which the judge's S/e of 79–81 rules out.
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

## Rebase onto sol_merge v3 (claude/fleet-mid 9cdcb3e), for pxb's combined upload (23:50 UTC)

pxb is folding these three edits into one upload together with the sprobe3 channels, on top of the integrator's next
merge (v3 plus final100's mid-gate patch) at TL 4.40. This section checks that the edits survive the move to v3.

**There is no dependency on v3's changes.**
- v3 adds two things, and both only change the bonus *while it is armed*; the lowS gate keeps it unarmed:
  - `sparseS`: GB = 0.45·base when more than half the S entries are zero;
  - `gQD`: a deficit-scaled bonus on constrained instances. `computeDef` runs only inside the gS branch.
- `sparseS` needs more than 50% zero S and lowS needs less than 20%, so the two never coincide.
- All three anchors occur exactly once in v3, and the unified diff applies with line offsets only (+1 / +16 / +17).

**Patch files.** Both reproduce the tested sources byte for byte from `9cdcb3e:cf2291A/sol_merge.cpp`.

| file | contents | size |
|---|---|---|
| `tools/syn_on_v3.udiff` | the three edits exactly as in sol_syn.cpp | +497 bytes (62,834 → 63,331) |
| `tools/syn_on_v3_slim.udiff` | same predicate, without the `VERB` print and the `LOWS` override | +306 bytes (→ 63,140) |

**Checks.** All at `MAXIT=1000000 SEED=3` unless stated.
- v3+syn vs v3: identical on 138/150 v1+v2 proxies. The 12 that differ are exactly v1/v2 p06/p19
  (`data/ident_synv3_vs_v3_MAXIT1M.txt`).
- On those 12 files, v3 ≡ merge 90913ac and v3+syn ≡ sol_syn(90913ac), byte for byte. So v3 changes nothing on 6/19.
- Slim ≡ full on all 178 files: 150 proxies plus pxb's 28 corrected stand-ins (`data/ident_slim_vs_full_v3.txt`).
- Gates at full time, all with zero_or_invalid = 0:

  | build | tight | pinned | small |
  |---|---|---|---|
  | full | 348.85 | 743.27 | 1662.30 |
  | slim | 348.83 | 743.21 | 1662.23 |

- Samples sum to 14.2551175793 for both builds.
- MinGW: not installed here. The change is plain C++ in the parse section.

**Prediction for the combined upload.** Concurrent pairs v3+syn (slim) vs v3, fresh seeds 11–16; % = mean 100·ln(syn / merge)
± se. TL 8.4 is the judge-equivalent of TL 4.40 (judge ≈ 1.9× faster).

| instances | TL | test 6 | test 19 |
|---|---|---|---|
| pxb corrected stand-ins f06/f19, 4 instances × 6 seeds | 4.40 | −0.852 ± 0.048 (0/24 wins) | −0.430 ± 0.078 (3/24) |
| same | **8.4** | **−0.927 ± 0.053** (0/24) | **−0.508 ± 0.042** (1/24) |
| v2 p06/p19, 4 instances × 3 seeds | 8.4 | −1.005 ± 0.059 (0/12) | −0.623 ± 0.071 (0/12) |
| v2 (earlier, 90913ac base) | 4.40 | −0.743 ± 0.093 (12) | −0.452 ± 0.079 (12) |

- Use the corrected stand-ins at TL 8.4 as the reference: **test 6 ≈ −0.93% (−0.36 pts), test 19 ≈ −0.51% (−0.20 pts),
  ≈ −0.56 points in total.** This assumes the bonus transfers to the judge the way it does on every proxy.
- Judge-run noise per test is about 0.26% (t6) and 0.15% (t19). Against sol_merge's single judge run, that gives a
  difference sd of about 0.37% (t6) and 0.21% (t19).
  - A result near 0 on test 6 alone is a ~2.5σ departure from this prediction.
  - Near 0 on 6 and 19 together (−0.56 ± 0.17 points predicted) is a ~3.4σ departure.
  - Either reading would support the "bonus does not transfer on 6/19" hypothesis.
- Data: `data/pred_syn_v3_6_19_standins_v2_TL4.40_8.4.csv`. Scripts: `tools/pair_v3.sh`, `tools/pred_an.py`.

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
