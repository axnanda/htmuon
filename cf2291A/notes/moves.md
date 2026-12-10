# moves — move-set engineering inside the heat-bath SA

Branch `claude/cf2291a-moves`. Machine: 4 cores (Xeon 2.1 GHz), all timing runs with `P=4`, nothing else running.

## Current best / what to merge

(nothing verified yet — see log)

## Tools added on this branch

* `sol.cpp` built with `-DINSTR` prints per move class × phase decile: time share, cycles/proposal, scan length, number of
  candidates above the cut, mean P(stay), acceptance, sum of positive/negative exact ΔF, new-best counts, distance histogram
  (log2 buckets) of accepted moves, plus T / current F / best F at each decile. Zero cost without the macro (all macros empty).
  `g++ -O2 -std=c++17 -DINSTR -o sol_instr sol.cpp && VERB=1 ./sol_instr < inst/f0_n500.txt > /dev/null`
* `moves/runall.sh BIN TAG "SEEDS" [sets…]` — runs `benchp.sh` for every seed × set, results in `$RES/TAG_s<seed>_<set>`.

## Log (append-only)

### 2026-12-10 baseline on this machine (TL=4.6, P=4)

| set | SEED=1 | SEED=2 |
|---|---|---|
| main | 1953.776 | 1954.372 |
| small | 1661.868 | 1662.008 |
| tight | 348.529 | 348.616 |
| pinned | 742.570 | 742.366 |

### 2026-12-10 instrumentation of the baseline (N=500: f0, g3, f5, f4)

* **The best order is found at 40–55 % of the run; the second half of the wall-clock produces nothing.**
  `bestF` by decile, f0_n500: 10.2401 10.3176 10.3715 10.3980 10.4028 10.4028 … (constant from decile 4 on);
  g3_n500: constant from decile 4; f5_n500: constant from decile 5; f4_n500: constant from decile 4 and the *current* F
  ends 0.2 % below the best (10.1063 vs 10.1083) — the chain froze in a worse state than a fluctuation it had seen earlier.
  From decile 5 on, mean P(stay) ≥ 0.985 for every heat-bath class.
* Time shares (f0_n500, all deciles similar): hb1 22–27 %, hb2 17 %, hb3 13–15 %, hop 10–11 %, **hswap 30 %** (12 % of the
  proposals; 2.5–3× the cycles of an insertion scan: 4 struct gathers + exact `log1p` per candidate, not linearised),
  the five Metropolis classes together 5–6 % of the time.
* Metropolis classes at N=500: acceptance in decile 0 is 3.0 % (nb-block), 3.9 % (random block), 0.5 % (3-cycle), 1.7 % (swap),
  1.2 % (reverse) and essentially 0 from decile 3 on; they set a new best ≤ 11 times in a run (heat-bath classes: ≈1000 times).
* Accepted insertion distances: median ≈ 16–32 positions in the hot phase, 8–32 in the late phase; hswap likewise.

### 2026-12-10 checkpoint at fleet spin-down (work stopped here)

* Merge-ready: nothing. `sol.cpp` on this branch = baseline + `-DINSTR` instrumentation (macros empty by default) + `TQ`/`TQE`
  knob (default `TQ=0` = unchanged schedule). Default behaviour is identical to the baseline.
* Unfinished A/B (slow cool + final quench: main anneal ends at `T1·T1M`, last `TQ` of the run cools on to `T1·T1M·TQE`),
  `big`, **SEED=1 only, one run each — not verified** (seed noise ±0.3): base 965.924 · `T1M=8 TQ=0.15` 965.743 ·
  `T1M=4 TQ=0.15` 966.735. Seed 2 and the `T1M=8 TQ=0.3` / `T1M=16 TQ=0.2 TQE=0.0625` variants were cut off.
* Not started (planned next): linearised hswap scan (it costs 30 % of the time), ablation of hswap / Metropolis classes per
  set, lazy "stay" cache (skip the scan with the cached stay probability, invalidate on changed adjacent edges), and a
  deterministic final descent from the best order (f4_n500 ends 0.2 % below its own best-so-far state).
