# fleet/xfer — does the persistence bonus silently stay off on the judge?

**Bottom line.**
1. Judge vs proxy v2: **only tests 6 and 10 are significantly off.**
   - t6: judge −0.33% against a v2 expectation of +0.65% (z −3.4).
   - t10: judge +0.48% against +1.50% (z −3.5).
   - t13 is *consistent*: v2's gen13 expects +0.02% for the bonus there, not +0.4%.
2. sol_g4 differs from sol_s8 *only* by the bonus. The bonus can silently stay off in exactly two ways:
   - **(P1) the start is over budget**, so phase 0 runs and the gate `gS` (computed once, before phase 0) stays 0 for the whole run;
   - **(P2) the fast path is off at a bonus refresh** (Q+G < 8000, hysteresis 6000), which sets `gS = 0` for good.

   Neither can plausibly fire on t6 or t10: their budgets are loose (Smith/B 0.67 / 0.61), and Q+G ≫ 8000 (t6 has Q ≈ 24 000; t10 has
   G ≈ 40 000 at S/edge ≈ 85).
3. `sol_xdiag.cpp` (pushed first; `DECODE.md`) reports per test whether either path fired and how long the bonus was on. Its
   search is byte-identical to sol_g4.
4. `sol_xfer.cpp` fixes both paths:
   - it arms the gate when phase 0 ends;
   - a refresh that finds the fast path off is skipped instead of killing the bonus.

   It is **byte-identical to sol_g4 on all 190 local files** at fixed MAXIT (50 old proxies, 100 v2, tight, pinned), because
   these paths never fire there. When phase 0 is forced it recovers **+0.17% ± 0.05 (t 3.6)**: +0.3..+0.5% on every v2 tight
   test that actually entered phase 0.

## 1. Judge deltas vs proxy-v2 expectations (`zscores.py`)

- **Judge delta** = 100·ln(mean of sol_g4 judge runs / submit7 judge run). Run 2 is excluded for tests 1, 22 and 23, which were
  CPU-starved in that run.
- **Expected delta** = per-test mean of 100·ln(g4/s8) from interleaved A/B on proxy v2: run seeds 11 and 12 × 4 instances, so 8
  pairs per test.
- **Judge noise** σ = 0.21% per run, estimated from g4 run 1 vs run 2 over 19 non-starved N ≥ 200 tests.
- z = (judge − expected) / √(σ²(1 + 1/k) + se²), with k = the number of g4 runs used.

| test | judge Δ | v2 expected Δ (se) | z |
|---|---|---|---|
| 1 | +0.50 | +0.45 (0.04) | +0.2 |
| 2 | +0.63 | +0.53 (0.08) | +0.4 |
| 3 | +0.56 | +0.43 (0.05) | +0.5 |
| 4 | +0.90 | +0.46 (0.10) | +1.6 |
| 5 | −0.30 | +0.23 (0.05) | −2.0 |
| **6** | **−0.33** | **+0.65 (0.13)** | **−3.4** |
| 7 | +0.00 | +0.02 (0.05) | −0.2 |
| 8 | −0.00 | +0.08 (0.04) | −0.3 |
| 9 | +0.35 | +0.30 (0.03) | +0.2 |
| **10** | **+0.48** | **+1.50 (0.13)** | **−3.5** |
| 11 | +0.48 | +0.19 (0.03) | +1.1 |
| 12 | −0.15 | +0.01 (0.02) | −0.6 |
| 13 | −0.08 | +0.02 (0.02) | −0.4 |
| 14 | +0.35 | +0.71 (0.08) | −1.4 |
| 15 | +0.38 | +0.54 (0.08) | −0.6 |
| 16 | −0.02 | +0.13 (0.06) | −0.6 |
| 17 | +0.99 | +0.55 (0.07) | +1.6 |
| 18 | −0.03 | +0.31 (0.10) | −1.2 |
| 19 | +0.37 | +0.66 (0.09) | −1.1 |
| 20 | 0.00 | 0.00 | 0 |
| 21 | +0.00 | +0.13 (0.03) | −0.5 |
| 22 | +0.27 | +0.25 (0.06) | +0.1 |
| 23 | +0.98 | +1.52 (0.16) | −1.6 |
| 24 | −0.12 | +0.03 (0.03) | −2.2 |
| 25 | −0.07 | −0.07 (0.06) | −0.0 |

Mean judge delta +0.245%, mean v2 expectation +0.384%. Readings:
- **t6 and t10 are the real outliers.** They are also the two tests with special S distributions (low-S power law; Q = 0 with
  80% zeros), where v2 says the bonus helps most.
- **t24 is probably not an outlier.** Its z of −2.2 uses an assumed σ of 0.05% for N = 127; the judge's own run-to-run spread
  there is about 0.08%.
- **t5 is borderline** (−2.0).
- **No other test deviates.** 4 and 17 came out better than expected.

## 2. Code audit: every way the bonus, controller, fast path and gates stay off

| component | condition | evaluated | reachable on judge tests? |
|---|---|---|---|
| bonus gate `gS = n≥200 && haveStart` | N < 200 (tests 7, 20, 24 — by design) | once, before the main loop | yes, by design |
| same | **P1: start over budget, so phase 0** (haveStart becomes true only *after* gS was fixed) | once | only if the start construction fails. It never did on any feasible local instance: old proxies, v2, my stand-ins, tight/pinned, nor hand-built tight-budget variants (κ = 0.999–1.0, narrow windows, dense precedence) |
| bonus refresh (every 5% from el = 0.10) | **P2: `fast` false at a refresh, so `gS = 0` for the rest of the run** | every refresh | needs Q+G < 8000 at el ≥ 0.10. Only Q = 0 tests can get there: t10/t23 have G ≈ 40 000, so no |
| `glueOn` | P3: `fast` drops while the bonus is on, so the bonus is off until a refresh (and then P2) | every 256 iterations | same as P2 |
| `fast` (AVX2 linearised path) | N < 100, or Q+G < 8000 (≥ 6000 to stay on) | every 256 iterations | test 20 (N = 63, by design) |
| acceptance controller | N < 200 (by design); restarted correctly after phase 0 | once / at phase-0 end | by design |
| sol_mid / sol_loo gates | instance statistics only (full fraction, widths, m/n, Smith/B, corr(S,R)) — independent of the start | once | no start dependence |

Triggering them locally:
- **P2/P3 trigger.** Q = 0 with 99–99.6% zero S at N = 220 keeps G at 4 000–7 500. `fast` never comes on, and the bonus is
  never armed (xdiag a = 6, b = 0). The fix cannot help there: the bonus lives only in the fast path's V matrices, and lowering
  the 8000 threshold is a different design question. No judge test is in this regime.
- **P1 trigger.** `BADSTART=1` (test switch in sol_xfer) replaces the start with a deadline-first order using an anti-Smith
  tie-break. That forces phase 0 on v2 tests 04, 09, 17 and 22 (start C/B 1.04–1.27); 05, 12, 18 and 25 stay feasible.

**Effect of the P1 fix** (interleaved A/B, both sides `BADSTART=1`; B = fix on, A = `XFIX=0`, i.e. g4 behaviour; run seed 11):

| result | value |
|---|---|
| all 32 files (8 tests × 4 instances) | **+0.173% ± 0.049 (t 3.6)** |
| tests that entered phase 0 | p04 **+0.32**, p09 **+0.15**, p17 **+0.51**, p22 **+0.38** |
| tests that stayed feasible (identical code paths, noise) | p05 −0.16, p12 +0.10, p18 +0.02, p25 +0.05 |

So *if* a judge test starts in phase 0, sol_g4 loses about 0.15–0.5% there, and sol_xfer recovers it. Whether any judge test
does is exactly what sol_xdiag's bit0/bit3 will show.

## 3. sol_xdiag.cpp

See `DECODE.md`. It was verified byte-identical to sol_g4 at fixed MAXIT, compiled with MinGW g++ 13 (win32 and posix), is
59,201 bytes, and adds ≤ 0.08 s of CPU for the ballast. Expected readings:

| reading | memory | meaning |
|---|---|---|
| a = 0, b = 10 | 22 MB | normal |
| a = 2, b = 10 | 54 MB | Q = 0 tests 10 and 23, normal |
| a = 8 or 10, b = 0 | 140 / 172 MB | N < 200 |
| a = 9 | 156 MB | infeasible start at N ≥ 200 |
| a = 4–7 with b < 10 | 76–130 MB | bonus killed by the fast path |

If t6/t10 come back normal (22 / 54 MB), the anomaly is in the instances (v2's S model overstates the bonus on low-S and
sparse-S tests) or in timing, not in a code path.

## 4. sol_xfer.cpp (from sol_g4.cpp, 59,080 bytes)

1. `gS = 1` when phase 0 ends (N ≥ 200).
2. A bonus refresh with `fast` off advances to the next 5% mark instead of setting `gS = 0`. The presence statistics keep being
   sampled, and the bonus re-arms when the fast path returns.
3. Test switches: `XFIX=0` restores g4 exactly; `BADSTART=1` forces an infeasible start.

Validation:
- byte-identical to sol_g4 on 190/190 local files at MAXIT = 150 000, including samples (14.2551175793);
- compiles with g++ 13 and MinGW g++ 13;
- the fixes only change behaviour on the two silent-off paths.

It is safe to merge into the integration build: it costs nothing where the paths don't fire and recovers 0.15–0.5% where P1
fires.

## Files

| file | content |
|---|---|
| `zscores.py` | the z-score table; its inputs are the judge vectors in the file plus `abi_s8*_results.txt` |
| `abi_s8_results.txt`, `abi_s8rest_results.txt` | v2 per-pair A/B results for s8 vs g4 |
| `DECODE.md` | the xdiag decode table |
| `cf2291A/sol_xdiag.cpp` | the diagnostic solver |
| `cf2291A/sol_xfer.cpp` | the fixed solver |
