# Hidden-structure hunt: lineage fingerprints of the loose and mid tests (syn, 2026-12-16)

**Question (coordinator).** Use the judge's lineage response (sol → d1 → submit7 → g4 → merge) as a fingerprint for every
loose and mid test. Does any structured family fit a test better than iid at equal g4 observables? Families: loo's
pure-interaction clusters, asymmetric bipartite clusters, and layered "pipeline stage" variants. Targets: 2, 10, 23 and
mid 3, 4, 16, 17.

## Verdict

- **Only test 6 prefers structure.**
  - At equal g4 observables, loo's candidate (95U^2.33 tail + 4 pure-interaction clusters, `clc=4:0.6`) cuts the
    lineage χ² from 48.1 to 12.9. This reproduces loo independently, now with merge in the lineage.
  - Test 19 moves only 14.5 → 12.4.
- **No other loose or mid test prefers structure.**
  - Outside 6 and 19, iid v2 fits every lineage within noise: χ² 29.1 over 56 terms with each test's own judge noise,
    44.4 with loo's 0.3 floor.
  - On the seven targets, no family (`clc`, `clb`, `clp` at strength 0.3 or 0.6) beats iid beyond the noise.
  - Two apparent signals at 4 samples vanished at 8: "structure preferred" on 17 and "structure disfavoured" on 3.
  - On the sparse-S tests 10 and 23, structure at strength ≥ 0.3 breaks the g4 observables (g4 1.6–6.6% low, S/edge
    down 0.9–5.1).
  - Test 10's iid misfit is pure common mode (pattern χ² 0.7), consistent with the judge's noisy g4 reference
    (0.74% run sd).
- **Clustered 6/19 do not hide brute-force headroom.**
  - Merge from 8.36 s (judge-equivalent of 4.40) to 60 s gains +0.45% / +0.17% on loo's clustered instances, against
    +0.56% / +0.24% on iid.
  - If 6/19 are clustered, any leader advantage there needs a structure-aware search, not more time.
- **Side flag, test 3: it looks harder, not structured.**
  - The judge's g4 gains +2.16% from 1.0 to 4.6 s; the proxy gains +1.29 ± 0.10 (z −2.0).
  - The judge's d1 lags g4 by 1.52%; on the proxy it lags by 0.60% (z +2.3).
  - This is the one test where the judge looks more time-sensitive than v2: a late-headroom candidate.
  - Before acting on it, check the CPU time of the judge's g4 TL 1.0 run on test 3. A starved run (as on test 4) would
    fake this signal.

## Method

Harness: `hs_fit.py`, derived from loo's `fleet/v3/fit.py` (claude/fleet-loo 8a49286).

**Instances.**
- Generator `gen6s.py` = loo's `gen6.py` plus two additions:
  - `clp=K:A`: cyclic pipeline stages. Stage labels 0..K−1; the block matrix is the cyclic shift k → k+1, double-centred
    and variance-normalised.
  - `rankU=1`: an exact empirical-CDF transform. With `clp`'s two-valued latent, Φ distorts the marginal (S>90 share 13.8%
    instead of 10%); `rankU` keeps it exact.
- A linear layered variant (`cll`) becomes exactly the cyclic matrix under the double-centring and normalisation, so it
  is the same family.
- Induced symmetry corr(S_ij, S_ji) at strength 0.6: clc +0.63, clb 0.00, clp −0.17. None of them has additive structure.

**Runs.**
- Each sample runs sol, d1 (at its judge CPU time D1MS), submit7 and g4 concurrently on 4 cores.
- Then merge (sol_merge **c6215e3** at TL 4.40, the judge's 907.978 run) and g4 at TL 1.0.
- All times are ×1.9 (judge-equivalent).
- Samples: 2 instance seeds × 2 run seeds, or 4 × 2 for the follow-ups.

**Statistics.**
- Lineage terms: d_X = 100·ln(X/g4) for X ∈ {sol, d1, s7, merge}, compared with the judge.
  - The judge's g4 is the mean of its runs: 3 runs, or 2 on tests 2 and 23.
  - z uses sd √(s² + s²/n + floor²).
  - floor = max(0.3, the test's own judge g4 run sd). This is the `--jnoise` option; loo's fixed 0.3 is also reported.
- Each test's lineage χ² is split into:
  - a *common mode*: a uniform shift of all four terms, which a noisy judge g4 reference produces;
  - a *pattern*: the rest, which is what structure would have to explain.
- (a) = g4 score plus S/edge and R/edge buckets. (c) = the g4 gain from 1.0 to 4.6 s.

## iid (v2) fingerprint, all 16 loose and mid tests (judge-equivalent time, per-test judge noise)

| test | n | g4 z | lineage χ² (4 terms) | pattern | common z | g4-obs χ² (a) | time χ² (c) |
|---|---|---|---|---|---|---|---|
| 1 | 4 | +3.7 | 0.3 | 0.1 | +0.4 | 14.1 | 0.4 |
| 2 | 4 | −0.1 | 3.1 | 1.1 | −0.9 | 0.0 | 0.0 |
| 3 | 8 | −0.5 | 6.2 | 3.5 | +1.3 | 0.2 | **4.0** |
| 4 | 4 | −1.4 | 2.1 | 2.1 | +0.1 | 1.9 | – |
| **6** | 4 | +0.4 | **48.1** | **8.3** | **−4.5** | 0.2 | 0.9 |
| 8 | 4 | −0.7 | 0.7 | 0.2 | −0.5 | 0.6 | 0.1 |
| 10 | 4 | −0.1 | 6.8 | 0.7 | −1.7 | 0.0 | 0.4 |
| 11 | 4 | +0.6 | 0.3 | 0.2 | +0.2 | 0.4 | 1.0 |
| 14 | 4 | +1.4 | 1.3 | 0.0 | −0.9 | 2.0 | 0.3 |
| 15 | 4 | +1.8 | 2.8 | 1.9 | −0.7 | 12.1 | 0.2 |
| 16 | 4 | −0.7 | 0.3 | 0.3 | +0.0 | 0.6 | 0.6 |
| 17 | 8 | +0.7 | 2.0 | 0.7 | −0.9 | 1.5 | 0.1 |
| **19** | 4 | +0.4 | **14.5** | **9.9** | −1.6 | 0.2 | 0.0 |
| 21 | 4 | −2.9 | 0.4 | 0.4 | −0.1 | 8.5 | 0.1 |
| 23 | 4 | −1.9 | 2.2 | 2.1 | +0.3 | 4.0 | 0.0 |
| 24 | 4 | +0.1 | 0.6 | 0.5 | +0.2 | 0.0 | 0.1 |

- With loo's fixed 0.3 floor, test 10 reads 19.8, all of it common mode. Test 10's judge g4 runs spread 0.74%, test 23's
  0.78%.
- The g4-observable misfits on 1, 15 and 21 are v2 fit errors at ×1.9 time. They are not lineage misfits.

## Structure screen on the seven targets (4 samples; Δχ² = lineage χ² − iid's; a = g4-observable χ²)

| test | iid χ² (a) | clc 0.6 | clc 0.3 | clb 0.6 | clb 0.3 | clp 0.6 | clp 0.3 |
|---|---|---|---|---|---|---|---|
| 2 | 3.1 (0.0) | −1.3 (0.1) | −1.0 (0.2) | +0.3 (1.9) | +3.8 (2.1) | +1.0 (0.6) | −0.2 (3.5) |
| 10 | 6.8 (0.0) | −4.6 (**326**) | −0.8 (14) | −4.5 (**50**) | −1.9 (4.7) | −1.5 (5.4) | −2.6 (4.6) |
| 23 | 2.2 (4.0) | −0.7 (**140**) | −0.4 (6.4) | −0.2 (16) | +0.7 (6.7) | −0.4 (7.7) | +2.7 (5.7) |
| 3 | 6.1 (0.3) | +5.7 (0.2) | +1.2 (0.3) | +5.6 (0.3) | +1.2 (0.4) | +4.1 (0.5) | +4.7 (0.8) |
| 4 | 2.1 (1.9) | −0.9 (0.1) | +0.1 (0.7) | −0.2 (5.5) | −0.8 (3.1) | −1.4 (1.0) | −0.5 (1.2) |
| 16 | 0.3 (0.6) | +0.4 (0.8) | +0.6 (1.4) | −0.0 (21) | −0.1 (0.7) | +0.4 (0.9) | −0.1 (0.3) |
| 17 | 4.7 (9.2) | −4.2 (1.5) | −3.0 (1.7) | −1.5 (0.9) | −4.1 (0.9) | −3.7 (0.1) | −3.2 (1.0) |

**8-sample follow-up** (instance seeds 1–4 × run seeds 1–2): the two 4-sample signals were noise.

| test | iid | iid, S band 3–97 | iid, S band 4.5–95.5 | clc 0.6 | clp 0.6 |
|---|---|---|---|---|---|
| 17 | 2.0 (a 1.5) | 1.8 (1.4) | 2.2 (14.9) | 0.6 (0.1) | 1.4 (0.1) |
| 3 | 6.2 (a 0.2) | – | – | 7.1 (0.2) | 4.9 (0.2) |

- **17:** iid's first two instances ran high (a 9.2). With 8 samples iid fits, and every family is within ±1.4.
- **3:** the families sit within −1.4..+0.9 of iid. What remains on 3 is d1 z +2.3 and a time z of −2.0, the same under
  every family: difficulty or time sensitivity, not structure.
- **Lesson:** with 4 samples, a family difference of |Δχ²| ≤ 4–6 is within instance noise. Treat the 4-sample table as
  a screen only.

## Tests 6 and 19: loo's candidate, with merge in the lineage (4 samples)

| model | test 6 lineage χ² (pattern, common z) | a | test 19 lineage χ² | a |
|---|---|---|---|---|
| iid v2 (91.8U^2.22) | 48.1 (8.3, −4.5) | 0.2 | 14.5 (9.9, −1.6) | 0.2 |
| 95U^2.33 tail only | 54.8 (13.0, −4.6) | **58.5** (g4 z +6.2) | 9.4 (8.2, −0.8) | **37.2** (g4 z +4.1) |
| **95U^2.33 + clc=4:0.6 (loo)** | **12.9** (1.9, −2.6) | 0.1 | 12.4 (8.9, −1.3) | 0.6 |

- Merge's own lineage term fits in every model (|z| ≤ 1.4).
- On test 6 the clusters do two things: they remove most of the common-mode "ceiling" misfit, and they bring the
  tail-only model's too-high g4 back to the judge's level.
- Test 19's pattern misfit (sol −2.5σ, d1 −2.1σ) survives every model tried.

**60 s headroom** (merge c6215e3, 8.36 s → 60 s, instance seeds 1–2, run seed 1):

| | test 6 | test 19 |
|---|---|---|
| clustered (loo619) | +0.45% | +0.17% |
| iid | +0.56% | +0.24% |

## Test 3 time-sensitivity flag

| | judge | proxy iid ×1.9, n = 8 |
|---|---|---|
| g4 gain 1.0 → 4.6 s | +2.16% | +1.29 ± 0.10% |
| d1 lag vs g4 | −1.52% | −0.60% |

- Every other loose/mid test is within ±0.6 on the gain. On most of them the judge is slightly *steeper*, by 0.1–0.3
  (1, 2, 11, 14, 15, 19); 6, 16 and 17 are slightly flatter.
- If real, test 3's late slope on the judge is about 1.4% per e-fold of time, three times the ≈0.44% average.

## Hand-offs

- **adv:** structure-aware search is only worth trying on 6 (and possibly 19). Use loo's clustered stand-in
  `S=pow:95:2.33 R=band:0.02:0.98 clc=4:0.6`; there, plain time is not the lever (+0.45% at 60 s).
- **pxb, probe channels:**
  - The cluster families separate cleanly by symmetry: corr(S_ij, S_ji) is ≈ +0.5..0.6 for clc, 0 for clb and −0.17 for
    clp at strength 0.6. A symmetry reading on 6 and 19 (sprobe2's Y field) would tell which cluster type it is, if any.
  - For test 3: the CPU time of the judge's g4 TL 1.0 run (starvation check).

## Files

- Harness: `hs_fit.py`, `hs_compare.py`, `gen6s.py`, `hs_judge.py` (loo's judge facts plus MERGE), `specs_v2.txt`.
- Run scripts: `hs_screen.sh`, `hs_follow1.sh`.
- Data: `data/res_<family>.csv` (t, instance seed, run seed, solver, points, gain, risk) and `data/h60.csv`.
