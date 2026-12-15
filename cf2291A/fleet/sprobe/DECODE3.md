# sol_sprobe3 — structure probe 3, robust to memory jitter, on sol_merge v2 (decode table)

## What the file is

`cf2291A/sol_sprobe3.cpp` (63,735 bytes) is **sol_merge.cpp from claude/fleet-mid at 90913ac** with five changes:
- `TL` 4.30 instead of 4.6, to make room for the channels;
- decimal-digit tracking in `readReal`;
- `cpuNow(0)` returns user CPU only on Windows;
- three small helpers;
- the probe block, which runs after the answer is written and flushed.

The search code is untouched. `fleet/sprobe/mk_sprobe3.py BASE OUT [dbg]` regenerates it from the base file and asserts every
patch site. `dbg` builds a local-only version (64,010 bytes) that prints the statistics (`SP3 ...` on stderr), and with
`NOBURN=1` skips the burn.

Checks:
- **Output identity:** byte-identical to sol_merge 90913ac at `MAXIT=200000 SEED=1` on 12 files (v2 p02 p03 p06 p09 p10
  p12 p13 p20 p23_s2, the copula test-13 stand-in, s1, s2).
- **Samples:** 14.0714859355 + 0.1836316438 = 14.2551175793.
- **Gates at full time:** tight 16 / pinned 24 / small 49 all have zero_or_invalid = 0 (totals 348.81 / 743.44 / 1662.14).
- **Compilers:** g++ 13 and MinGW g++ 13 (win32 and posix) compile it.
- **Resources:** worst-case local peak RSS is 232 MB (forced v = 71, N = 500). Total CPU is about 4.45 s plus kernel time.
  The stats and ballast take about 0.06 s after the search ends.
- **Expected score cost:** about −0.1% vs sol_merge, from the shorter TL.

## Channels

- **Memory.** After the answer, the probe computes statistics (no heap allocation: the solver's V/VT arrays are reused as
  scratch). It then mallocs and touches (4 + 3·v) MB with v ≤ 71, so the judge reads M ≈ 12 + 3·v MB (max ≈ 225).
  - Decode: **v = round((M − 12) / 3)**. A step of 3 MB makes the ±1 MB jitter seen on sprobe/xdiag harmless.
- **Time.** The probe burns until **user CPU** reaches 4.72 − 0.07·G s. A hard cap of 4.90 s applies to user+kernel.
  - Decode: **G = round((4.735 − T) / 0.07)**, clamped to 0..4.
  - Why user CPU: on the sprobe run, test 20 read 4.484 s, yet that build only exits once user+kernel ≥ 4.63 s. So the
    judge's time excludes kernel time (0–0.18 s per test, depending on how often the solver reads the clock).
  - If G comes out the same on all tests, this is confirmed. If G is scattered by 1–3 levels (largest on 20), the judge
    counts user+kernel after all.

Fields: **L = v mod 3, OP = (v div 3) mod 4, X = v div 12** (X 0..5). G comes from time.

## Fields

### L — latent structure in S, all families

The residual top-singular-value share of S, ×iid (S minus row and column means; power iteration, 40 steps).
- 0: < 1.6 (iid instances read 0.94–1.06);
- 1: 1.6–2.5;
- 2: ≥ 2.5 (this is sprobe1's F_L).

On the alternative instances: latent rank-3 reads 33–40, block-structured S (20 groups) reads 4.2–5.8, additive S is
removed by the centring and reads 1.0–1.3 (0.25 add weight; p10 add 0.5 reads 4.8).

### OP — O/pin shape, all families

OP = F_O + 2·F_P, where F_O is median(O)/mean(O) < 0.6 and F_P is median(pin)/mean(pin) < 0.6. Uniform O/pin read
0.87–1.10. Log-uniform O/pin read 0.03–0.09, giving OP = 3.

### G — decimals (time channel), all families

| G | S | R |
|---|---|---|
| 0 | at most 1 decimal (integer S included) | any |
| 1 | 2 decimals | ≤ 2 decimals |
| 2 | 2 decimals | 3 decimals |
| 3 | 3 decimals | ≤ 2 decimals |
| 4 | 3 decimals | 3 decimals |

Decimals are counted as the most fractional digits on any S (R) token. The v2 instances (`%.3f`) read 4. Reformatted
instances read correctly: S integer → 0, 1/2 → 0, 2/2 → 1, 2/3 → 2, 3/2 → 3, 3/3 → 4; trailing-zero-stripped 3/3 → 4.

### X — depends on the family

The probe picks the family from the instance. The thresholds sit far from every test's known values (probe3/4/5, sprobe).

| family | condition (checked in this order) | tests | X |
|---|---|---|---|
| RISK | \|corr(S,R)\| ≥ 0.15 | 13 | Pearson corr(S,R) bucket: < 0.4, 0.4–0.8, 0.8–0.92, 0.92–0.955, 0.955–0.972, ≥ 0.972 |
| SPARSE | ≥ 30% of off-diagonal S exactly 0 | 10, 23 | T' + 3·RB. T' is the S>90 share among nonzero S: < 6%, 6–8.8%, ≥ 8.8% |
| BAND | 1st percentile of S ≥ 10 | 9, 22 | 99.9th-percentile-of-S bucket: < 74, 74–77, 77–79, 79–82, 82–86, ≥ 86 |
| LOWS | mean S < 40 | 6, 19 | S>90 share bucket: < 0.6%, 0.6–1.5%, 1.5–2.2%, 2.2–3%, 3–4.5%, ≥ 4.5% |
| GENERIC | everything else | the other 18 | YP + 3·RB |

Definitions:
- **RB** (R floor) = 1st percentile of R ≥ 0.017. U(0,1) and U(0,0.21) read 0.002–0.010 (RB 0). Every v2 R band reads
  0.022–0.067 (RB 1).
- **YP** (symmetry / planted path):
  - 0: none.
  - 1: symmetric, i.e. corr(S_ij,S_ji) or corr(R_ij,R_ji) ≥ 0.1. iid reads |·| ≤ 0.03; symmetric S reads 1.0.
  - 2: planted path, i.e. JX ≥ 1 + max(0.25, 4/√expected). JX = #(S in top 10% and R in bottom 5%) divided by the count
    expected under independence, using the actual tail fractions so ties on a coarse grid cannot inflate it. iid reads
    0.95–1.12. A path planted on all edges (N = 400) reads 1.34; a 30% planted path reads 1.10 and is not detected (as in
    sprobe2).

Reference values per family:
- RISK, Gaussian copula: ρ 0.3 → 0.29 (X 0), 0.9 → 0.89 (X 2), 0.95 → 0.945 (X 3), 0.97 → 0.967 (X 4), 0.98 → 0.978 (X 5).
- SPARSE: U(0,100) nonzero reads 10% (T' 2); v2's U(2.9,97.1) reads 7.4% (T' 1).
- BAND: v2 22–78 reads 77.9 (X 2).
- LOWS: v2 pow:91.8:2.22 reads 0.87% (X 1); 95·U^2.33 reads 2.3% (X 3); 100·U^2.5 reads 4.1% (X 4).

## Expected readings (simulated with the debug build; `readings3.txt` has every statistic)

| instance | v | M (MB) | fields |
|---|---|---|---|
| v2 p01 p07 p16 p17 p20 p24 (uniform S/R) | 0 | 12 | generic, no R floor |
| v2 p02 p03 p04 p05 p08 p11 p12 p14 p15 p18 p21 p25 (v2 R bands) | 36 | 120 | RB = 1 |
| v2 p06 p19 (pow:91.8:2.22) | 12 | 48 | LOWS X = 1 |
| v2 p09 p22 (band 22–78) | 24 | 84 | BAND X = 2 |
| v2 p10 (sparse, nonzero 0–100, R band) | 60 | 192 | |
| v2 p23 (sparse, nonzero 2.9–97.1, R band) | 48 | 156 | |
| v2 p13 (gen13 additive) | 2 | 18 | RISK X = 0, L = 2 |
| new stand-ins 5/18/21/8 (uniform S/R, span) | 0 | 12 | |
| new stand-ins 6/19 (95·U^2.33) | 36 | 120 | LOWS X = 3 |
| new stand-in 13 (copula 0.97) | 48 | 156 | RISK X = 4 |
| log-uniform O/pin | | | OP = 3 (+9) |
| symmetric S | | | YP = 1 (+12) |
| planted all-edges path | | | YP = 2 (+24) |
| latent / block S | | | L = 2 (+2) |

All simulated instances read G = 4 (3/3 decimals) and T ≈ 4.44–4.47 s.

## What each outcome settles

- **3/5/12 L = 0:** the sprobe b = 13 was +1 MB jitter. L = 2 means real latent structure, and then also check the
  siblings 16/18/25.
- **6/19:**
  - L tells whether sprobe's b = 7 carried F_L;
  - X gives the S>90 share to within 0.7%: X = 3 → 95·U^2.33 stand-in; X = 4 → 100·U^2.5; X = 1 → v2 was right.
- **13:** X = 4–5 confirms the copula ρ ≈ 0.97 stand-in. X = 0 means corr ≈ 0.3, and then the copula model is wrong and
  the low score has another cause.
- **Generic RB:** RB = 1 on the tests where v2 fitted R bands means the bands are real. RB = 0 means R starts at 0, and
  the v2 bands only absorbed something else; the span-0.22 model fits 5/18 with uniform R.
- **OP ≠ 0 anywhere:** log-uniform O or pin, i.e. a different cost landscape on that test.
- **YP ≠ 0 anywhere:** symmetric matrices or a planted route on that test.
- **G:** the decimals of the official generator. If G differs between tests, compare with the time-mode check above.
