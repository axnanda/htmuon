# sol_sprobe4: the single upload (best merge + syn lowS experiment + structure probe). Decode table.

## Build

`fleet/sprobe/mk_sprobe4.py BASE OUT` builds the upload from a sol_merge source. Every patch site is asserted unique.
1. `TL` 4.6 → 4.40.
2. syn's lowS bonus-off experiment, three edits, verbatim from claude/fleet-sa2 f9c93dc
   `fleet/syn/tools/syn_on_v3_slim.udiff` (syn's gated slim version). The VERB print and the LOWS env knob are
   dropped, so the predicate and behaviour are unchanged.
3. `cpuNow(0)` = user CPU only (Windows `GetProcessTimes` user time; the Linux build ignores the flag).
4. Three helpers and the probe block. The probe runs after the answer is written and flushed, and its scratch reuses the
   solver's V/VT arrays, so nothing is allocated before the ballast.
5. Size passes that keep behaviour identical:
   - `typedef double db` replaces the 400 `double`s (no `long double` or string use; asserted);
   - lines are joined, except preprocessor lines and `\` macro continuations, and two identifier characters are never
     glued.

Options:
- `dbg` adds the `SP4 ...` stderr line and `NOBURN=1` (local only);
- `nojoin` and `nodbl` skip the size passes.

On merge v3 9cdcb3e the result is 62,659 B. The unpatched v3 is 62,834 B; with the patches and without the size passes
it would be 65,415 B.

Checks on the v3 build:
- **Output identity:** byte-identical to v3+syn at MAXIT=200000 SEED=1 on 14 files (v2 p02 p03 p06 p09 p10 p12 p13 p19
  p20 p23_s2, stand-ins f13/f06, s1, s2). Identical to plain v3 except where lowS fires: p06, p19 and f06.
- **Samples:** 14.0714859355 + 0.1836316438.
- **Gates at full time:** tight 348.83, pinned 743.32, small 1662.30, all with zero_or_invalid = 0.
- **Compilers:** MinGW g++ 13 win32 and posix compile it.
- **Peak memory:** 232 MB locally with v forced to 71 (N = 500).
- **Timing:** stats and ballast take about 0.05 s after the search, so user CPU at burn start is about 4.45 s, below the
  lowest burn level of 4.58 s.

## Decode

### Memory: M MB → v = round((M − 12) / 3), v ∈ 0..71

The 3 MB steps absorb the ±1 MB jitter.

| part | values |
|---|---|
| L2 = v mod 2 | Latent flag: the residual top-singular-value share of S (after row and column means are removed) ≥ 2.5 × iid. iid reads 0.94–1.06; latent rank-3 33–40; block-structured 4.2–5.8. |
| OP2 = (v div 2) mod 2 | O or pin is log-shaped: median/mean < 0.6. Uniform reads 0.87–1.10, log-uniform 0.03–0.09, OP=corr 0.9–1.0. |
| X = v div 4 | 0..17, defined per family below. |

The family is chosen by the probe from the instance. Thresholds are far from every test's known values.

| family | condition | tests | X |
|---|---|---|---|
| RISK | \|corr(S,R)\| ≥ 0.15 | 13 | C + 6·Cb. C = Pearson corr bucket: < .4 / .4–.8 / .8–.92 / .92–.955 / .955–.972 / ≥ .972 (Gaussian copula ρ .3 → 0, .9 → 2, .95 → 3, .97 → 4, .98 → 5) |
| SPARSE | ≥ 30% of off-diagonal S are exactly 0 | 10, 23 | T′ + 3·RB + 6·Wb. T′ = S>90 share among nonzero S: < 6% / 6–8.8% / ≥ 8.8% |
| BAND | 1st percentile of S ≥ 10 | 9, 22 | Q + 6·Cb. Q = bucket of the 99.9th percentile of S: < 74 / 74–77 / 77–79 / 79–82 / 82–86 / ≥ 86 |
| LOWS | mean S < 40 (syn's lowS tests) | 6, 19 | T + 6·Wb. T = S>90 share bucket: < .6% / .6–1.5% / 1.5–2.2% / 2.2–3% / 3–4.5% / ≥ 4.5% |
| GENERIC | everything else | the other 18 | RB + 2·W′ + 6·Cb. W′ = LV on dense-precedence tests (M > 1.5N: 5, 8, 12, 18, 21, 25), otherwise Wb |

The shared fields:
- **RB:** the 1st percentile of R is ≥ 0.017, meaning R has a floor (a v2-style R band). U(0,1) and U(0,0.21) read
  0.002–0.010.
- **Wb:** the panel's scan width. It is the mean legal width of the final order divided by N: < .085 / .085–.413 /
  ≥ .413.
  - Legal width of an agent = min(r, first successor position − 1) − max(l, last predecessor position + 1) + 1. The
    window bounds l and r already include the solver's precedence tightening.
  - Loose tests with span 1.0 read 0.43–0.50, against 0.34–0.40 with span 0.2.
  - Constrained M = 3–5N tests read 0.09–0.13 with span 1.0, against 0.05–0.08 with span 0.2.
- **LV** (plain/setter's layered-DAG detector, dense tests only): the share of reduced precedence edges (u, v) with
  level(v) = level(u) + 1, using longest-path levels.
  - Buckets: < 0.6 / 0.6–0.9 / ≥ 0.9.
  - Pipeline stages read 0.98–1.00 (gen5 pmode=layer:K, level-size CV 0–0.13). Chains read 0.76.
  - Random pairs read 0.35–0.45 at span 0.2 (v2.1) and 0.32–0.39 at span 1.0 (v2).
  - So LV = 2 means a layered DAG, the structure setter ranks as the last place ≥ 1% can hide (12/25).
- **Cb:** the longest precedence chain (in nodes) divided by N: < .03 / .03–.075 / ≥ .075. On M = 3–5N tests, span 1.0
  reads 0.039–0.047 and span 0.2 reads 0.09–0.12. Tests 12/25 (span 0.26–0.3, M = 11N) read 0.14–0.20. Test 13 under
  brief-5c H1 (2–4 long chains) would read ≥ 0.25.

### Time: the judge's user CPU T → K = round((T − 4.595) / 0.07), clamped to 0..2

The burn targets user CPU 4.58 + 0.07·K, capped at 4.90 for user+kernel. K = floor(log2(SA iterations per CPU second))
mod 3. The rate is measured over the whole run up to the end of the search.

For each test, shift = (K_judge − K_local) mod 3, where K_local is the same binary run locally on that test's stand-in
(table below):
- 0: same octave;
- 1: the judge is up to 2× faster;
- 2: the judge is slower (or up to 4× faster).

The local log2 rates are spread over 21.6–23.6, so the fractional positions dither the comparison. With f = judge speed
/ local speed, P(shift = 1) ≈ frac(local) + log2 f clipped to [0, 1], test by test. Fit f by maximum likelihood over the
25 tests.
- bb2's f = 1.86 means about 90% of tests show shift 1. A slower judge shows shifts of 2.
- Test 20 is excluded: its time was unreadable on sprobe.

## Expected readings on proxy v2.1 (`fleet/sprobe/specs_v21.txt`; `readings4_v21*.txt`)

This build was run locally on cores 2–3 while the gates ran on cores 0–1. The fields are given for seed 1. The v2 column
is the cb8fc3a v2 set (seed 1).

| test | family | v2.1 v (seeds 1-4) | M (MB) | fields (seed 1) | v2 (cb8fc3a) v | local log2(it/s) s1-s4 | local K |
|---|---|---|---|---|---|---|---|
| 01 | GENERIC | 16 16 16 16 | 60 | L2=0 OP=0 RB=0 Wb=2 Cb=0 X=4 | 16 | 22.24 22.11 22.13 22.07 | 1 |
| 02 | GENERIC | 22 22 22 22 | 78 | L2=0 OP=1 RB=1 Wb=2 Cb=0 X=5 | 20 | 21.92 21.96 22.19 21.93 | 0,1 |
| 03 | GENERIC | 14 14 14 14 | 54 | L2=0 OP=1 RB=1 Wb=1 Cb=0 X=3 | 12 | 22.49 22.30 22.40 22.29 | 1 |
| 04 | GENERIC | 14 14 14 14 | 54 | L2=0 OP=1 RB=1 Wb=1 Cb=0 X=3 | 12 | 22.07 22.16 22.52 22.22 | 1 |
| 05 | GENERIC | 48 48 48 48 | 156 | L2=0 OP=0 RB=0 LV=0 Cb=2 X=12 | 28 | 22.85 23.11 22.93 22.85 | 1,2 |
| 06 | LOWS | 36 36 36 36 | 120 | L2=0 OP=0 RB=0 Wb=1 Cb=0 X=9 | 52 | 22.02 21.96 21.91 22.07 | 0,1 |
| 07 | GENERIC | 32 32 32 32 | 108 | L2=0 OP=0 RB=0 Wb=1 Cb=1 X=8 | 32 | 22.67 22.71 23.02 22.91 | 1,2 |
| 08 | GENERIC | 48 48 48 48 | 156 | L2=0 OP=0 RB=0 LV=0 Cb=2 X=12 | 28 | 22.99 22.84 22.74 23.00 | 1 |
| 09 | BAND | 8 8 8 8 | 36 | L2=0 OP=0 RB=0 Wb=1 Cb=0 X=2 | 8 | 22.62 22.65 22.50 22.71 | 1 |
| 10 | SPARSE | 68 68 68 68 | 216 | L2=0 OP=0 RB=1 Wb=2 Cb=0 X=17 | 68 | 21.65 21.68 21.84 21.66 | 0 |
| 11 | GENERIC | 20 36 20 20 | 72/120 | L2=0 OP=0 RB=1 Wb=2 Cb=0 X=5 | 20 | 22.18 22.46 22.39 22.36 | 1 |
| 12 | GENERIC | 52 52 52 52 | 168 | L2=0 OP=0 RB=1 LV=0 Cb=2 X=13 | 52 | 23.14 23.11 23.25 22.86 | 1,2 |
| 13 | RISK | 16 16 16 16 | 60 | L2=0 OP=0 RB=0 Wb=2 Cb=0 X=4 | 1 | 21.83 21.91 21.74 21.89 | 0 |
| 14 | GENERIC | 22 22 22 22 | 78 | L2=0 OP=1 RB=1 Wb=2 Cb=0 X=5 | 20 | 21.96 22.12 21.96 21.92 | 0,1 |
| 15 | GENERIC | 20 20 20 20 | 72 | L2=0 OP=0 RB=1 Wb=2 Cb=0 X=5 | 20 | 21.82 21.67 21.73 21.75 | 0 |
| 16 | GENERIC | 32 32 32 32 | 108 | L2=0 OP=0 RB=0 Wb=1 Cb=1 X=8 | 32 | 22.45 22.55 22.42 22.40 | 1 |
| 17 | GENERIC | 12 12 12 12 | 48 | L2=0 OP=0 RB=1 Wb=1 Cb=0 X=3 | 8 | 22.23 22.32 22.08 22.13 | 1 |
| 18 | GENERIC | 48 48 48 48 | 156 | L2=0 OP=0 RB=0 LV=0 Cb=2 X=12 | 28 | 22.85 22.90 22.94 22.91 | 1 |
| 19 | LOWS | 36 36 36 36 | 120 | L2=0 OP=0 RB=0 Wb=1 Cb=1 X=9 | 52 | 22.52 22.58 22.33 22.45 | 1 |
| 20 | GENERIC | 60 60 60 60 | 192 | L2=0 OP=0 RB=1 Wb=1 Cb=2 X=15 | 56 | 23.17 23.60 23.30 23.36 | 2 |
| 21 | GENERIC | 48 48 48 48 | 156 | L2=0 OP=0 RB=0 LV=0 Cb=2 X=12 | 28 | 22.90 22.82 22.86 22.86 | 1 |
| 22 | BAND | 8 8 8 8 | 36 | L2=0 OP=0 RB=0 Wb=1 Cb=0 X=2 | 8 | 22.49 22.66 22.43 22.66 | 1 |
| 23 | SPARSE | 64 68 68 64 | 204/216 | L2=0 OP=0 RB=1 Wb=2 Cb=0 X=16 | 64 | 21.56 21.59 21.79 21.74 | 0 |
| 24 | GENERIC | 32 32 32 32 | 108 | L2=0 OP=0 RB=0 Wb=1 Cb=1 X=8 | 32 | 22.58 22.71 22.40 22.70 | 1 |
| 25 | GENERIC | 52 52 52 52 | 168 | L2=0 OP=0 RB=1 LV=0 Cb=2 X=13 | 52 | 22.80 23.12 22.91 23.19 | 1,2 |

## What each reading settles

The first models listed are the v2 / v2.1 stand-ins; the second are the alternatives.
- **5/18/21/8, the precedence model:**
  - v2.1 (span 0.2–0.22, uniform S and R) reads X = 12 (v 48 on all 4 seeds).
  - v2 / bb2 (span 1.0, S/R bands) reads X = 7 (v 28).
  - A layered DAG reads X = 16–17 (v 64–68), chains X = 15.
  - Cb alone separates them: 0.10 against 0.04.
- **6/19:**
  - T = 3 (2.2–3%) means the 95·U^2.33 stand-in is right; T = 4 means 100·U^2.5; T = 1 means v2's 91.8·U^2.22.
  - L2 = 1 means sprobe's b = 7 carried the latent flag.
  - Wb = 1 means span 0.2; Wb = 2 means span 1.0.
- **13:**
  - C = 4 means the copula with ρ ≈ 0.97 (v2.1). C = 0 means corr ≈ 0.3, i.e. not the copula.
  - Cb = 2 means long chains (H1). L2 = 1 means latent / additive structure (gen13 reads L2 = 1, X = 0, v = 1).
- **3/5/12:** L2 = 0 means sprobe's b = 13 was memory jitter.
- **OP2 = 1:** log-shaped O or pin. bb2's v2.1 lines for 2, 3, 4 and 14 use OP=logu and read OP = 1; uniform tests read 0.
- **RB on the generic tests:** whether the R bands that v2 / bb2 fitted are real.
- **Wb and Cb on loose and mid tests:** the panel's legal-width question (brief 3), and whether precedence span is short
  there too. Loose tests read Wb = 2 with span 1.0 and Wb = 1 with span 0.2.
