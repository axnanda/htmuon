# fleet/gls: guided-local-search mirror of the persistence bonus

## Bottom line
- **Small confirmed gain on the mid (constrained) family; nothing on loose.**
- `sol_gls.cpp` (61,509 bytes) = sol_loo + a **quality-scaled persistence bonus**: a persistent edge's bonus is scaled
  by max(0, 1 − deficit/0.5).
  - deficit = reduced cost of the edge in the windowed assignment that the solver already solves at startup, in units of
    `base`. Fallback when the assignment did not run: mean of the row/column top-8 edge values minus the edge value.
  - It is active only on instances with **< 60% full windows**. Loose instances (≥ 60% full windows) are byte-identical to
    sol_loo.
- **Fresh-seed confirmation, v2 mid, fresh instances (seeds 3-4) and fresh solver seeds 641-644: +0.071% ± 0.023
  (3.1 se), 50/80 wins.**
  - Selection run, v2 mid seeds 1-2: +0.053 ± 0.027 (60 pairs).
  - Old proxies, mid: +0.045 ± 0.034 (40 pairs).
  - Pooled over all three: about +0.06%.
  - The gain is largest on p03 (+0.26 / +0.30 / +0.10) and p05 (+0.25 / +0.13 / +0.10). p04 is slightly negative in all
    three runs (−0.10 / −0.09 / −0.10).
- **Judge estimate: about +0.2 points** (about 12 mid tests × ~32 points × ~0.06%).
- **Gates pass:**
  - g++ and MinGW g++ 13 compile;
  - samples 14.0714859355 + 0.1836316438 = 14.2551175793;
  - CPU 4.60 s on v2 p03 (N=500);
  - zero invalid outputs on tight (16), pinned (24) and small (49);
  - tight+pinned paired vs sol_loo: −0.017 ± 0.014 (10/40 files differ), i.e. no harm;
  - zero invalid outputs in all paired runs.
- Proxy v2 = `claude/fleet-bb2` @b96427d (latest calibration: specs for tests 15 and 17 changed).

## Why the room is small: persistent edges are already good (measured, `GDBG` in `sol_gls_exp.cpp`)
Deficit is in units of `base`. Columns 4-6 use the row/column top-8 reference; the last column uses the assignment
reduced-cost reference.

| v2 instance | bonused edges (el 0.1 → 0.85) | mean deficit | share > 0.25 | share > 0.5 | share > 0.25, assignment reference |
|---|---|---|---|---|---|
| p02 (loose) | 132 → 368 | −0.02 → 0.04 | 4 → 11% | 0-1% | 11 → 21% |
| p10 (sparse) | 186 → 426 | −0.10 → −0.01 | 3 → 15% | 1-4% | – |
| p03 (mid) | 180 → 443 | 0.10 → 0.15 | 19 → 28% | 4-9% | 15 → 25% |
| p17 (mid) | – | – | – | – | 9 → 20% |

The bonus is at most 0.3·base. Persistence already selects good edges. "Persistent but poor" edges are about 10% on loose
and 20-28% on mid, and on mid many of them are poor only relative to unconstrained partners. That is why the
constraint-aware (assignment) reference is the one that works.

## All variants (concurrent pairs vs sol_loo, % log score)
| variant (env in `fleet/gls/sol_gls_exp.cpp`) | v2 loose (9 tests × 2 instances) | v2 mid (10 tests × 2 instances) |
|---|---|---|
| quality-scaled bonus, top-8 reference, scale 0.5 (`GQD=0.5`) | −0.004 ± 0.056 | +0.038 ± 0.039 |
| same, scale 0.25 | −0.016 ± 0.060 | – |
| **quality-scaled bonus, assignment reference (`GAP=1 GQD=0.5`)** | +0.008 ± 0.056 | **+0.053 ± 0.027; fresh: +0.071 ± 0.023** |
| GLS penalties: 0.2·base per count, top 3% of current edges by utility = deficit/(1+count) each 5% tick, active 0.3-0.8 (`GPW=0.2`) | **−0.137 ± 0.050** | +0.001 ± 0.038 |
| GLS penalties, mild and late (0.1·base, 2%, 0.5-0.85) | −0.015 ± 0.046 | – |
| late kick: bonus removed from the poorest 15% of persistent edges from 0.75 (`GKF=0.15`) | +0.045 ± 0.062 | −0.007 ± 0.033 |
| late kick 30% from 0.6 | −0.074 ± 0.063 | – |
| bonus ×1.33 with quality scaling | −0.017 ± 0.040 | – |
| bonus ×1.33 alone | +0.032 ± 0.049 | – |

Old proxies with the assignment-referenced scaling: loose +0.017 ± 0.093, mid +0.045 ± 0.034.

## Notes
- The GLS penalty does not translate from descent to annealing. In GLS the penalty is the only way out of a local
  optimum. In the annealer, Boltzmann acceptance already makes poor edges cheap to leave, so the penalty double-counts
  their badness and destabilises good structure (loose −0.14%).
- Exporting the assignment duals costs nothing at runtime: the Hungarian method already runs at startup (`apU`/`apV`,
  copied before patching). If the assignment is skipped (start over budget) or times out, the top-8 fallback is used.

## Files
- `sol_gls.cpp`: final, gated, lean.
- `fleet/gls/sol_gls_exp.cpp`: all variants and knobs (`GQD`, `GAP`, `GPW`/`GPF`/`GPS`/`GPE`, `GKF`/`GKS`, `GBM`, `GDBG`).
- `fleet/gls/run.sh`, `runL.sh`, `pair.sh`, `summ.py`: benchmarks.
- `fleet/gls/tools/deficit.py`: deficit distribution of finished solutions.
